#include <cmath>
#include <QMimeData>
#include <QDropEvent>
#include <QGridLayout>
#include <QListWidget>
#include <QMouseEvent>
#include <QToolButton>
#include <QJsonDocument>
#include <QSignalBlocker>

#include "EData.h"
#include "EBusiness.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
constexpr int Gap = 10;

QRect gridRect(const QVariantMap &panel)
{
    return QRect(
        panel.value("x").toInt(), panel.value("y").toInt(), panel.value("w").toInt(), panel.value("h").toInt());
}

bool gridNumber(const QVariant &value)
{
    if (value.userType() == QMetaType::Bool || value.userType() == QMetaType::QString)
        return false;
    bool ok      = false;
    const auto n = value.toDouble(&ok);
    return ok && qIsFinite(n) && n >= 0 && n <= 2147483647 && std::floor(n) == n;
}
}

EDashboardLayout::EDashboardLayout(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}
bool EDashboardLayout::editable() const
{
    return m_editable;
}
int EDashboardLayout::columns() const
{
    return m_columns;
}
QVariantList EDashboardLayout::panels() const
{
    return m_panels;
}
QSize EDashboardLayout::sizeHint() const
{
    return QSize(680, qMax(0, rowCount() * (m_height + Gap) - Gap));
}
int EDashboardLayout::rowCount() const
{
    int count = 0;
    for (const auto &entry : m_panels)
        count = qMax(count, gridRect(entry.toMap()).bottom() + 1);
    return count;
}
int EDashboardLayout::indexOf(const QVariant &id) const
{
    for (int i = 0; i < m_panels.size(); ++i)
        if (QJsonValue::fromVariant(m_panels.at(i).toMap().value("id")) == QJsonValue::fromVariant(id))
            return i;
    return -1;
}
void EDashboardLayout::setEditable(bool editable)
{
    m_editable = editable;
    m_active   = -1;
    arrange();
}
void EDashboardLayout::setColumns(int columns)
{
    if (columns < 1 || columns > 65536)
        return;
    const int previous = m_columns;
    m_columns          = columns;
    if (!valid(m_panels))
        m_columns = previous;
    arrange();
}
void EDashboardLayout::setRowHeight(int height)
{
    if (height < 1 || height > 65536)
        return;
    const int previous = m_height;
    m_height           = height;
    if (!valid(m_panels))
        m_height = previous;
    arrange();
    updateGeometry();
}
bool EDashboardLayout::valid(const QVariantList &panels) const
{
    QList<QRect> rects;
    QList<QJsonValue> ids;
    for (const auto &entry : panels)
    {
        const auto panel = entry.toMap();
        const auto id    = QJsonValue::fromVariant(panel.value("id"));
        if ((!id.isString() && !id.isDouble()) || (id.isString() && id.toString().isEmpty()) || ids.contains(id))
            return false;
        if (id.isDouble() && (!qIsFinite(id.toDouble()) || std::floor(id.toDouble()) != id.toDouble()))
            return false;
        for (const auto *key : {"x", "y", "w", "h"})
            if (!gridNumber(panel.value(key)))
                return false;
        if (panel.value("x").toLongLong() + panel.value("w").toLongLong() > m_columns ||
            panel.value("y").toLongLong() + panel.value("h").toLongLong() > 2147483647 / (m_height + Gap))
            return false;
        const auto area = gridRect(panel);
        if (area.isEmpty())
            return false;
        for (const auto &other : rects)
            if (area.intersects(other))
                return false;
        rects.append(area);
        ids.append(id);
    }
    return true;
}
bool EDashboardLayout::setPanels(const QVariantList &panels)
{
    if (!valid(panels))
        return false;
    QList<QWidget *> widgets;
    for (const auto &entry : panels)
    {
        const auto panel = entry.toMap();
        const auto id    = panel.value("id");
        auto *card       = m_widgets.value(indexOf(id));
        if (!card)
        {
            auto *frame = new QFrame(this);
            frame->setFrameShape(QFrame::StyledPanel);
            auto *box = new QVBoxLayout(frame);
            box->setContentsMargins(10, 6, 10, 12);
            auto *label = new QLabel(frame);
            label->setTextFormat(Qt::PlainText);
            label->setAttribute(Qt::WA_TransparentForMouseEvents);
            box->addWidget(label);
            auto *grip = new QLabel(QStringLiteral("◢"), frame);
            grip->setObjectName("grip");
            grip->setAttribute(Qt::WA_TransparentForMouseEvents);
            frame->setMouseTracking(true);
            frame->installEventFilter(this);
            card = frame;
        }
        auto *title = qobject_cast<QLabel *>(card->layout()->itemAt(0)->widget());
        title->setText(panel.value("title", id).toString());
        widgets.append(card);
        card->show();
    }
    for (auto *widget : m_widgets)
        if (!widgets.contains(widget))
        {
            widget->hide();
            widget->deleteLater();
        }
    m_active  = -1;
    m_widgets = widgets;
    m_panels  = panels;
    arrange();
    updateGeometry();
    emit layoutChanged();
    return true;
}
bool EDashboardLayout::setContent(const QVariant &id, QWidget *widget)
{
    auto *frame = m_widgets.value(indexOf(id));
    if (!frame || !widget || widget == this || widget == frame || widget->isAncestorOf(frame))
        return false;
    auto *layout = frame->layout();
    if (layout->count() > 1)
    {
        auto *old = layout->itemAt(1)->widget();
        if (old == widget)
            return true;
        layout->removeWidget(old);
        old->hide();
        old->deleteLater();
    }
    layout->addWidget(widget);
    return true;
}
void EDashboardLayout::arrange()
{
    const qreal stride = qreal(width() + Gap) / m_columns;
    for (int i = 0; i < m_widgets.size(); ++i)
    {
        const auto area = gridRect(m_panels.at(i).toMap());
        auto *card      = m_widgets.at(i);
        const int x     = qRound(stride * area.x());
        card->setGeometry(x,
                          (m_height + Gap) * area.y(),
                          qMax(1, qRound(stride * (area.right() + 1)) - x - Gap),
                          area.height() * (m_height + Gap) - Gap);
        auto *grip = card->findChild<QLabel *>("grip", Qt::FindDirectChildrenOnly);
        grip->setGeometry(card->width() - 14, card->height() - 15, 14, 14);
        grip->setVisible(m_editable && !m_panels.at(i).toMap().value("locked").toBool());
    }
}
void EDashboardLayout::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    arrange();
}
QByteArray EDashboardLayout::saveLayout() const
{
    return QJsonDocument::fromVariant(m_panels).toJson(QJsonDocument::Compact);
}
bool EDashboardLayout::restoreLayout(const QByteArray &json)
{
    const auto doc = QJsonDocument::fromJson(json);
    return doc.isArray() && setPanels(doc.toVariant().toList());
}
bool EDashboardLayout::movePanel(const QVariant &id, int x, int y)
{
    return change(id, x, y, false);
}
bool EDashboardLayout::resizePanel(const QVariant &id, int w, int h)
{
    return change(id, w, h, true);
}
bool EDashboardLayout::change(const QVariant &id, int a, int b, bool resize)
{
    if (!isEnabled() || !m_editable)
        return false;
    const int index = indexOf(id);
    auto item       = m_panels.value(index).toMap();
    if (index < 0 || item.value("locked").toBool())
        return false;
    item[resize ? "w" : "x"] = a;
    item[resize ? "h" : "y"] = b;
    auto next                = m_panels;
    next[index]              = item;
    if (!valid(next))
    {
        emit conflict(id);
        return false;
    }
    m_panels = next;
    arrange();
    updateGeometry();
    emit layoutChanged();
    return true;
}
bool EDashboardLayout::eventFilter(QObject *target, QEvent *event)
{
    auto *widget    = qobject_cast<QWidget *>(target);
    const int index = m_widgets.indexOf(widget);
    if (index < 0 || !m_editable || !isEnabled() || m_panels.at(index).toMap().value("locked").toBool())
        return false;
    if (event->type() != QEvent::MouseMove && event->type() != QEvent::MouseButtonPress &&
        event->type() != QEvent::MouseButtonRelease)
        return false;
    auto *mouse       = static_cast<QMouseEvent *>(event);
    const auto point  = widget->mapTo(this, mouse->pos());
    const bool corner = mouse->pos().x() > widget->width() - 18 && mouse->pos().y() > widget->height() - 18;
    if (event->type() == QEvent::MouseButtonPress && mouse->button() == Qt::LeftButton)
    {
        m_active   = index;
        m_resizing = corner;
        m_origin   = point;
        m_initial  = gridRect(m_panels.at(index).toMap());
        return true;
    }
    if (event->type() == QEvent::MouseButtonRelease)
    {
        m_active = -1;
        return false;
    }
    if (m_active == index && (mouse->buttons() & Qt::LeftButton))
    {
        const auto delta = point - m_origin;
        const int x      = qRound(qreal(delta.x()) * m_columns / (width() + Gap));
        const int y      = qRound(qreal(delta.y()) / (m_height + Gap));
        const auto id    = m_panels.at(index).toMap().value("id");
        if (m_resizing)
            resizePanel(id, m_initial.width() + x, m_initial.height() + y);
        else
            movePanel(id, m_initial.x() + x, m_initial.y() + y);
        return true;
    }
    widget->setCursor(corner ? Qt::SizeFDiagCursor : Qt::SizeAllCursor);
    return false;
}

EPivotPanel::EPivotPanel(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *grid = new QGridLayout;
    m_list     = new QListWidget(this);
    m_list->setFlow(QListView::LeftToRight);
    m_list->setDragEnabled(true);
    m_list->setFixedHeight(40);
    box->addWidget(m_list);
    box->addLayout(grid);
    m_row = new QToolButton(this);
    m_row->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_column = new QComboBox(this);
    m_metric = new QComboBox(this);
    m_method = new QComboBox(this);
    m_filter = new QComboBox(this);
    m_match  = new QComboBox(this);
    m_method->addItems({"sum", "count", "avg", "max", "min", "distinct"});
    grid->addWidget(new QLabel(EConfigProvider::textFor(this, "PivotRows"), this), 0, 0);
    grid->addWidget(m_row, 0, 1);
    grid->addWidget(new QLabel(EConfigProvider::textFor(this, "PivotColumns"), this), 0, 2);
    grid->addWidget(m_column, 0, 3);
    grid->addWidget(new QLabel(EConfigProvider::textFor(this, "PivotValues"), this), 0, 4);
    grid->addWidget(m_metric, 0, 5);
    grid->addWidget(new QLabel(EConfigProvider::textFor(this, "PivotFilter"), this), 1, 0);
    grid->addWidget(m_filter, 1, 1);
    grid->addWidget(m_match, 1, 2, 1, 2);
    grid->addWidget(m_method, 1, 4, 1, 2);
    for (auto *widget : QList<QWidget *>{m_row, m_column, m_metric})
    {
        widget->setAcceptDrops(true);
        widget->installEventFilter(this);
    }
    m_source = new ETable(this);
    m_source->hide();
    m_table = new ETable(this);
    box->addWidget(m_table, 1);
    connect(m_row,
            &QToolButton::clicked,
            this,
            [this]
            {
                if (m_list->currentItem())
                    assign("row", m_list->currentItem()->text());
            });
    connect(
        m_list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *item) { assign("row", item->text()); });
    connect(m_column, &QComboBox::currentTextChanged, this, &EPivotPanel::refresh);
    connect(m_metric, &QComboBox::currentTextChanged, this, &EPivotPanel::refresh);
    connect(m_method, &QComboBox::currentTextChanged, this, &EPivotPanel::refresh);
    connect(m_filter, &QComboBox::currentTextChanged, this, &EPivotPanel::updateFilter);
    connect(m_match,
            qOverload<int>(&QComboBox::activated),
            this,
            [this] { filter(m_filter->currentText(), m_match->currentData()); });
}
QVariantMap EPivotPanel::result() const
{
    return m_result;
}
ETable *EPivotPanel::table() const
{
    return m_table;
}
QString EPivotPanel::method() const
{
    return m_method->currentText();
}
QStringList EPivotPanel::fields() const
{
    return m_fields;
}
QVariantList EPivotPanel::rows() const
{
    return m_rows;
}
void EPivotPanel::setRows(const QVariantList &rows)
{
    m_rows = rows;
    updateFilter();
    refresh();
}
void EPivotPanel::setMethod(const QString &method)
{
    m_method->setCurrentText(method);
}
void EPivotPanel::setFields(const QStringList &fields)
{
    m_fields = fields;
    m_fields.removeAll(QString());
    m_fields.removeDuplicates();
    m_group.clear();
    m_filters.clear();
    m_list->clear();
    m_list->addItems(m_fields);
    m_list->setCurrentRow(0);
    for (auto *combo : {m_column, m_metric, m_filter})
    {
        const QSignalBlocker block(combo);
        combo->clear();
        combo->addItems(m_fields);
        combo->setCurrentIndex(-1);
    }
    updateFilter();
    refresh();
}
void EPivotPanel::updateFilter()
{
    const QSignalBlocker block(m_match);
    const auto field = m_filter->currentText();
    m_match->clear();
    m_match->addItem(QStringLiteral("—"));
    if (field.isEmpty())
        return;
    for (const auto &item : m_rows)
    {
        const auto value = item.toMap().value(field);
        if (value.isValid() && m_match->findData(value) < 0)
            m_match->addItem(value.toString(), value);
    }
    m_match->setCurrentIndex(qMax(0, m_match->findData(m_filters.value(field))));
}
bool EPivotPanel::filter(const QString &field, const QVariant &value)
{
    if (!isEnabled() || !m_fields.contains(field))
        return false;
    if (value.isValid())
        m_filters[field] = value;
    else
        m_filters.remove(field);
    m_filter->setCurrentText(field);
    updateFilter();
    refresh();
    return true;
}
bool EPivotPanel::assign(const QString &role, const QString &field)
{
    if (!isEnabled() || !m_fields.contains(field))
        return false;
    if (role == "row")
    {
        if (!m_group.removeAll(field))
            m_group.append(field);
        refresh();
    }
    else if (role == "column")
        m_column->setCurrentText(field);
    else if (role == "value")
        m_metric->setCurrentText(field);
    else
        return false;
    return true;
}
bool EPivotPanel::eventFilter(QObject *target, QEvent *event)
{
    if (event->type() == QEvent::DragEnter || event->type() == QEvent::Drop)
    {
        auto *drop = static_cast<QDropEvent *>(event);
        if (drop->source() == m_list && m_list->currentItem())
        {
            if (event->type() == QEvent::Drop)
                assign(target == m_row      ? "row"
                       : target == m_column ? "column"
                                            : "value",
                       m_list->currentItem()->text());
            drop->setDropAction(Qt::CopyAction);
            drop->accept();
            return true;
        }
    }
    return QWidget::eventFilter(target, event);
}
void EPivotPanel::refresh()
{
    m_row->setText(m_group.isEmpty() ? "+" : m_group.join(" / "));
    QVariantList source;
    for (const auto &entry : m_rows)
    {
        const auto row = entry.toMap();
        bool keep      = true;
        for (auto it = m_filters.cbegin(); it != m_filters.cend(); ++it)
        {
            const auto value = row.value(it.key());
            if (it.value().userType() == QMetaType::QVariantList ? !it.value().toList().contains(value)
                                                                 : it.value() != value)
            {
                keep = false;
                break;
            }
        }
        if (keep)
            source.append(entry);
    }
    m_source->setRows(source);
    if (!m_group.isEmpty() && m_column->currentIndex() >= 0 && m_metric->currentIndex() >= 0)
        m_result = m_source->pivot(m_group, m_column->currentText(), m_metric->currentText(), method());
    else
        m_result = {{"rows", QVariantList()}, {"columns", QVariantList()}};
    m_table->setColumnDefinitions(m_result.value("columns").toList());
    m_table->setRows(m_result.value("rows").toList());
    emit configured();
}
}
