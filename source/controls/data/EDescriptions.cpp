#include <cmath>
#include <QFrame>
#include <QtMath>
#include <limits>
#include <QPainter>
#include <QGridLayout>
#include <QResizeEvent>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class DescriptionBody : public EContainer
{
public:
    explicit DescriptionBody(EDescriptions *owner);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    EDescriptions *m_owner;
};
DescriptionBody::DescriptionBody(EDescriptions *owner) : EContainer(owner), m_owner(owner)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
}
void DescriptionBody::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    if (m_owner->bordered())
        EControlStyle::drawSurface(painter, rect(), 4, EControlStyle::tokens().border);
    painter.end();
    EContainer::paintEvent(event);
}
class DescriptionGrid : public QGridLayout
{
public:
    DescriptionGrid(EDescriptions *owner, QWidget *parent);

    QSize minimumSize() const override;
    void setGeometry(const QRect &rect) override;

private:
    EDescriptions *m_owner;
};

DescriptionGrid::DescriptionGrid(EDescriptions *owner, QWidget *parent) : QGridLayout(parent), m_owner(owner)
{
}
QSize DescriptionGrid::minimumSize() const
{
    const auto hint = QGridLayout::minimumSize();
    return QSize(0, hint.height());
}
void DescriptionGrid::setGeometry(const QRect &rect)
{
    QGridLayout::setGeometry(rect);
    const auto area      = rect.marginsRemoved(contentsMargins());
    const auto metrics   = m_owner->measureColumns();
    const auto positions = metrics.value("positions").toList();
    const auto widths    = metrics.value("widths").toList();
    const auto weights   = metrics.value("weights").toList();
    qreal fixed = 0, weight = 0;
    for (int column = 0; column < widths.size(); ++column)
    {
        fixed += widths[column].toDouble();
        if (widths[column].toDouble() <= 0)
            weight += weights[column].toDouble();
    }
    const qreal remaining = qMax(qreal(0), area.width() - horizontalSpacing() * (widths.size() - 1) - fixed);
    QVector<int> starts;
    int offset = area.x();
    for (int column = 0; column < widths.size(); ++column)
    {
        starts.append(offset);
        offset +=
            qCeil(widths[column].toDouble() > 0 ? widths[column].toDouble()
                                                : remaining * weights[column].toDouble() / qMax(qreal(1), weight)) +
            horizontalSpacing();
    }
    for (int index = 0; index < count() && index < positions.size(); ++index)
        if (auto *widget = itemAt(index)->widget())
        {
            auto geometry = widget->geometry();
            geometry.moveLeft(starts.value(positions[index].toMap().value("column").toInt()));
            geometry.setWidth(qCeil(m_owner->cellWidth(index, area.width(), horizontalSpacing())));
            widget->setGeometry(geometry);
            auto *label = widget->findChild<EContainer *>("descriptionLabelHost", Qt::FindDirectChildrenOnly);
            auto *value = widget->findChild<EContainer *>("descriptionValueHost", Qt::FindDirectChildrenOnly);
            if (!label || !value)
                continue;
            const bool vertical   = m_owner->direction() == "vertical";
            const int extent      = qRound(widget->property("descriptionLabelExtent").toDouble());
            const int labelHeight = widget->property("descriptionLabelHeight").toInt();
            label->setGeometry(0, 0, vertical ? geometry.width() : extent, vertical ? labelHeight : geometry.height());
            value->setGeometry(vertical ? 0 : extent,
                               vertical ? labelHeight : 0,
                               vertical ? geometry.width() : qMax(0, geometry.width() - extent),
                               vertical ? qMax(0, geometry.height() - labelHeight) : geometry.height());
        }
}

Qt::Alignment descriptionAlignment(const QVariant &value)
{
    if (value.userType() != QMetaType::QString && value.isValid())
        return Qt::Alignment(value.toInt());
    const auto text = value.toString();
    return text == "center" ? Qt::AlignHCenter : text == "right" ? Qt::AlignRight : Qt::AlignLeft;
}
QString descriptionText(const QVariantMap &entry, bool label)
{
    const auto value = entry.value(label ? "label" : "value");
    if (label && value.userType() != QMetaType::QString && value.canConvert<double>() &&
        (!value.toDouble() || std::isnan(value.toDouble())))
        return {};
    return value.toString();
}
}
EDescriptions::EDescriptions(QWidget *parent) : QWidget(parent)
{
    m_column  = new QVBoxLayout(this);
    m_heading = new QWidget(this);
    m_body    = new DescriptionBody(this);
    m_body->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_grid = new DescriptionGrid(this, nullptr);
    static_cast<DescriptionBody *>(m_body)->contentLayout()->addLayout(m_grid);
    m_titleText = new EText(m_heading);
    m_extraText = new EText(m_heading);
    m_column->setContentsMargins(0, 0, 0, 0);
    m_column->setSpacing(16);
    m_column->setAlignment(Qt::AlignTop);
    m_column->addWidget(m_heading);
    m_column->addWidget(m_body);
    connect(ETheme::instance(), &ETheme::changed, this, &EDescriptions::rebuild);
    rebuild();
}
QVariantList EDescriptions::model() const
{
    return m_model;
}
int EDescriptions::columns() const
{
    return m_columns;
}
bool EDescriptions::bordered() const
{
    return m_border;
}
QString EDescriptions::direction() const
{
    return m_direction;
}
qreal EDescriptions::labelWidth() const
{
    return m_labelWidth;
}
QVariantMap EDescriptions::measureColumns() const
{
    QVariantList positions, widths, weights;
    for (int c = 0; c < m_columns; ++c)
    {
        widths.append(0);
        weights.append(1);
    }
    QSet<QPair<int, int>> occupied;
    int row = 0, column = 0;
    for (const auto &raw : m_model)
    {
        const auto entry  = raw.toMap();
        const int span    = qBound(1, entry.value("span", 1).toInt(), m_columns),
                  rowspan = qBound(1, entry.value("rowspan", 1).toInt(), 256);
        for (;;)
        {
            if (column + span > m_columns)
            {
                ++row;
                column = 0;
            }
            bool free = true;
            for (int c = column; c < column + span; ++c)
                if (occupied.contains({row, c}))
                {
                    free = false;
                    ++column;
                    break;
                }
            if (free)
                break;
        }
        positions.append(QVariantMap{{"row", row}, {"column", column}, {"span", span}, {"rowspan", rowspan}});
        for (int r = row; r < row + rowspan; ++r)
            for (int c = column; c < column + span; ++c)
                occupied.insert({r, c});
        for (int c = column; c < column + span; ++c)
        {
            const qreal width  = entry.value("width").toDouble() / span,
                        weight = entry.value("minWidth").toDouble() / span;
            if (std::isfinite(width) && width > 0)
                widths[c] = qMax(widths[c].toDouble(), width);
            if (std::isfinite(weight) && weight > 0)
                weights[c] = qMax(weights[c].toDouble(), weight);
        }
        column += span;
    }
    return {{"positions", positions}, {"widths", widths}, {"weights", weights}};
}
qreal EDescriptions::cellWidth(int index, qreal availableWidth, qreal spacing) const
{
    const auto metrics   = measureColumns();
    const auto positions = metrics.value("positions").toList(), widths = metrics.value("widths").toList(),
               weights = metrics.value("weights").toList();
    if (index < 0 || index >= positions.size() || !std::isfinite(availableWidth) || !std::isfinite(spacing))
        return 0;
    qreal fixed = 0, weight = 0;
    for (int c = 0; c < m_columns; ++c)
    {
        fixed += widths[c].toDouble();
        if (widths[c].toDouble() <= 0)
            weight += weights[c].toDouble();
    }
    const auto place = positions[index].toMap();
    const int span = place.value("span").toInt(), column = place.value("column").toInt();
    const qreal remaining = qMax(qreal(0), availableWidth - spacing * (m_columns - 1) - fixed);
    qreal result          = spacing * (span - 1);
    for (int c = column; c < column + span; ++c)
        result += widths[c].toDouble() > 0 ? widths[c].toDouble()
                                           : remaining * weights[c].toDouble() / qMax(qreal(1), weight);
    return qMax(qreal(0), result);
}
void EDescriptions::setItems(const QVariantMap &items)
{
    QVariantList model;
    for (auto it = items.cbegin(); it != items.cend(); ++it)
        model.append(QVariantMap{{"label", it.key()}, {"value", it.value()}});
    setModel(model);
}
void EDescriptions::setModel(const QVariantList &model)
{
    m_model = model;
    rebuild();
}
void EDescriptions::setColumns(int columns)
{
    m_columns = qBound(1, columns, 256);
    rebuild();
}
void EDescriptions::setBordered(bool bordered)
{
    m_border = bordered;
    rebuild();
}
void EDescriptions::setLabelWidth(qreal width)
{
    if (!std::isfinite(width))
        return;
    m_labelWidth = qMax(qreal(0), width);
    rebuild();
}
void EDescriptions::setDirection(const QString &direction)
{
    if (direction != "horizontal" && direction != "vertical")
        return;
    m_direction = direction;
    rebuild();
}
void EDescriptions::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    rebuild();
}
void EDescriptions::setTitle(const QString &title)
{
    m_title = title;
    refreshHeading();
}
void EDescriptions::setExtra(const QString &extra)
{
    m_extra = extra;
    refreshHeading();
}
void EDescriptions::setTitleWidget(QWidget *widget)
{
    replaceHeading(m_customTitle, widget);
}
void EDescriptions::setExtraWidget(QWidget *widget)
{
    replaceHeading(m_customExtra, widget);
}
void EDescriptions::replaceHeading(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget || widget && (widget == this || widget->isAncestorOf(this) || widget == m_heading ||
                                     widget == m_body || widget == m_titleText || widget == m_extraText ||
                                     widget == m_customTitle || widget == m_customExtra))
        return;
    const QPointer<EDescriptions> guard(this);
    const QPointer<QWidget> previous(slot);
    const QPointer<QWidget> replacement(widget);
    slot = widget;
    if (widget)
    {
        connect(
            widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EDescriptions::refreshHeading); });
        widget->setParent(m_heading);
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (guard && slot == replacement)
        refreshHeading();
}
void EDescriptions::setLabelFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_labelFactory = std::move(factory);
    rebuild();
}
void EDescriptions::setValueFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_valueFactory = std::move(factory);
    rebuild();
}
void EDescriptions::refreshHeading()
{
    if (!m_heading)
        return;
    const QPointer<EDescriptions> guard(this);
    const auto tokens = EControlStyle::tokens();
    auto headingFont  = font();
    headingFont.setBold(true);
    m_titleText->setFont(headingFont);
    m_extraText->setFont(font());
    m_titleText->setText(m_title);
    m_extraText->setText(m_extra);
    m_titleText->setColor(tokens.textPrimary);
    m_extraText->setColor(tokens.textSecondary);
    m_titleText->setVisible(!m_customTitle && !m_title.isEmpty());
    m_extraText->setVisible(!m_customExtra && !m_extra.isEmpty());
    const auto titleSize = m_titleText->sizeHint(), extraSize = m_extraText->sizeHint();
    m_titleText->setGeometry(0, 0, qMax(0, width() - extraSize.width() - 16), titleSize.height());
    m_titleText->setTruncated(true);
    m_extraText->setGeometry(width() - extraSize.width(), 0, extraSize.width(), extraSize.height());
    int headingHeight = qMax(titleSize.height(), extraSize.height());
    for (const auto &content : {m_customTitle, m_customExtra})
        if (content)
        {
            const auto minimum = content->minimumSize();
            const auto hint = content->sizeHint();
            if (!guard || !content)
                return;
            const auto size = hint.expandedTo(minimum).expandedTo(QSize(0, 0));
            content->setGeometry(content == m_customTitle ? 0 : width() - size.width(), 0, size.width(), size.height());
            if (!guard || !content)
                return;
            content->show();
            if (!guard)
                return;
            headingHeight = qMax(headingHeight, size.height());
        }
    m_heading->setFixedHeight(headingHeight);
    m_heading->setVisible(m_customTitle || m_customExtra || !m_title.isEmpty() || !m_extra.isEmpty());
    updateGeometry();
}
void EDescriptions::rebuild()
{
    if (!m_grid)
        return;
    const auto revision = ++m_revision;
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    const QPointer<EDescriptions> guard(this);
    QList<QPointer<QWidget>> previous;
    while (auto *item = m_grid->takeAt(0))
    {
        previous.append(item->widget());
        delete item;
    }
    m_cells.clear();
    for (const auto &widget : previous)
    {
        if (widget)
            widget->setParent(nullptr);
        delete widget.data();
        if (!guard)
            return;
    }
    if (revision != m_revision)
    {
        m_rebuilding = false;
        rebuild();
        return;
    }
    for (int column = 0; column < m_previousColumns; ++column)
    {
        m_grid->setColumnMinimumWidth(column, 0);
        m_grid->setColumnStretch(column, 0);
    }
    m_previousColumns = m_columns;
    const auto tokens = EControlStyle::tokens();
    const int inset   = m_size == ESize::Small ? 8 : m_size == ESize::Large ? 16 : 12;
    m_body->setObjectName("descriptionGrid");
    m_body->update();
    m_grid->setContentsMargins(m_border ? 1 : 0, m_border ? 1 : 0, m_border ? 1 : 0, m_border ? 1 : 0);
    m_grid->setHorizontalSpacing(m_border ? 1 : 16);
    m_grid->setVerticalSpacing(m_border ? 1 : 8);
    const auto positions = measureColumns().value("positions").toList();
    for (int index = 0; index < m_model.size(); ++index)
    {
        const auto entry = m_model[index].toMap(), place = positions[index].toMap();
        auto *cell = new EContainer(m_body);
        cell->setObjectName("descriptionCell_" + QString::number(index));
        cell->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Ignored);
        cell->setStyleSheet(QString("QFrame#%1 {background:%2;}").arg(cell->objectName(), tokens.surface.name()));
        auto *layout = cell->contentLayout();
        layout->setDirection(m_direction == "vertical" ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        auto *labelHost = new EContainer(cell);
        labelHost->setObjectName("descriptionLabelHost");
        labelHost->setStyleSheet(QString("QFrame#descriptionLabelHost {background:%1;}")
                                     .arg(m_border ? tokens.surfaceHover.name() : QString("transparent")));
        auto *labelLayout = labelHost->contentLayout();
        labelLayout->setContentsMargins(inset, inset, inset, inset);
        labelLayout->setSizeConstraint(QLayout::SetNoConstraint);
        auto *valueHost = new EContainer(cell);
        valueHost->setObjectName("descriptionValueHost");
        auto *valueLayout = valueHost->contentLayout();
        valueLayout->setContentsMargins(inset, inset, inset, inset);
        valueLayout->setSizeConstraint(QLayout::SetNoConstraint);
        for (bool isLabel : {true, false})
        {
            QWidget *widget    = nullptr;
            const auto factory = isLabel ? m_labelFactory : m_valueFactory;
            if (factory)
                try
                {
                    widget = factory(entry, isLabel ? labelHost : valueHost);
                }
                catch (...)
                {
                }
            if (!guard)
                return;
            if (widget &&
                (widget == this || widget->isAncestorOf(this) || widget == cell || widget == labelHost ||
                 widget == valueHost || widget == m_heading || widget == m_titleText || widget == m_extraText ||
                 widget == m_customTitle || widget == m_customExtra || m_cells.contains(widget) ||
                 m_body->isAncestorOf(widget) && widget->parentWidget() != (isLabel ? labelHost : valueHost)))
                widget = nullptr;
            if (revision != m_revision)
            {
                if (widget && !cell->isAncestorOf(widget))
                    delete widget;
                if (!guard)
                    return;
                delete cell;
                if (guard)
                {
                    m_rebuilding = false;
                    rebuild();
                }
                return;
            }
            // Hidden default text still contributes to the QML cell's implicit height.
            auto *text = new EText(descriptionText(entry, isLabel), isLabel ? labelHost : valueHost);
            text->setObjectName("descriptionDefaultText");
            text->setWordWrap(true);
            text->setLineClamp(std::numeric_limits<int>::max());
            text->setFont(font());
            text->setColor(isLabel ? tokens.textRegular : tokens.textPrimary);
            text->setAlignment(Qt::AlignVCenter | descriptionAlignment(entry.value(isLabel ? "labelAlign" : "align",
                                                                                   entry.value("align"))));
            if (!widget)
                widget = text;
            else
                text->hide();
            widget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
            widget->setMinimumWidth(0);
            (isLabel ? labelLayout : valueLayout)
                ->addWidget(widget, 0, widget == text ? Qt::Alignment() : Qt::AlignTop);
        }
        cell->setMinimumHeight(m_size == ESize::Small ? 36 : m_size == ESize::Large ? 56 : 48);
        m_cells.append(cell);
        m_grid->addWidget(cell,
                          place.value("row").toInt(),
                          place.value("column").toInt(),
                          place.value("rowspan").toInt(),
                          place.value("span").toInt());
    }
    m_rebuilding = false;
    refreshHeading();
    if (!guard || revision != m_revision)
        return;
    updateColumns();
    if (guard)
        updateGeometry();
}
void EDescriptions::updateColumns()
{
    if (!m_grid)
        return;
    const int available = qMax(0, width() - (m_border ? 2 : 0));
    const int spacing   = m_border ? 1 : 16;
    const auto metrics  = measureColumns();
    const auto widths = metrics.value("widths").toList(), weights = metrics.value("weights").toList();
    qreal fixed = 0, weight = 0;
    for (int c = 0; c < m_columns; ++c)
    {
        fixed += widths[c].toDouble();
        if (widths[c].toDouble() <= 0)
            weight += weights[c].toDouble();
    }
    const qreal remaining = qMax(qreal(0), available - spacing * (m_columns - 1) - fixed);
    for (int c = 0; c < m_columns; ++c)
        m_grid->setColumnMinimumWidth(
            c,
            qMax(0,
                 qFloor(widths[c].toDouble() > 0 ? widths[c].toDouble()
                                                 : remaining * weights[c].toDouble() / qMax(qreal(1), weight))));
    for (int index = 0; index < m_cells.size(); ++index)
    {
        const auto cell = m_cells[index];
        if (!cell)
            continue;
        const auto entry         = m_model[index].toMap();
        const qreal logicalWidth = cellWidth(index, available, spacing);
        const int width          = qMax(0, qCeil(logicalWidth));
        cell->setFixedWidth(width);
        if (m_direction == "horizontal")
        {
            const qreal label = entry.value("labelWidth", m_labelWidth).toDouble();
            cell->findChild<QFrame *>("descriptionLabelHost")
                ->setFixedWidth(qBound(0, std::isfinite(label) ? qRound(label) : 0, width));
        }
        const int inset       = m_size == ESize::Small ? 8 : m_size == ESize::Large ? 16 : 12;
        const qreal requested = entry.value("labelWidth", m_labelWidth).toDouble();
        const qreal extent    = m_direction == "vertical" ? logicalWidth : qBound(qreal(0), requested, logicalWidth);
        cell->setProperty("descriptionLabelExtent", extent);
        cell->setProperty("descriptionWidth", logicalWidth);
        for (auto *text : cell->findChildren<EText *>())
        {
            if (text->objectName() != "descriptionDefaultText" ||
                text->parentWidget()->objectName() != "descriptionLabelHost" &&
                    text->parentWidget()->objectName() != "descriptionValueHost")
                continue;
            const bool label = text->parentWidget()->objectName() == "descriptionLabelHost";
            const qreal area =
                m_direction == "vertical" || label ? extent - inset * 2 : logicalWidth - extent - inset * 2;
            text->setFixedWidth(qMax(0, qFloor(area)));
            text->setWordWrap(area > 0);
            text->setProperty("euiTextOffsetX", m_direction == "horizontal" && !label ? extent - qRound(extent) : 0);
        }
    }
    for (const auto &cell : m_cells)
    {
        if (!cell)
            continue;
        const int inset = m_size == ESize::Small ? 8 : m_size == ESize::Large ? 16 : 12;
        int height      = 0;
        for (auto *host : cell->findChildren<EContainer *>(QString(), Qt::FindDirectChildrenOnly))
        {
            const auto *text = host->findChild<EText *>("descriptionDefaultText", Qt::FindDirectChildrenOnly);
            const int part =
                qMax(text ? text->heightForWidth(text->width()) + inset * 2 : 0, host->sizeHint().height());
            if (host->objectName() == "descriptionLabelHost")
                cell->setProperty("descriptionLabelHeight", part);
            height = m_direction == "vertical" ? height + part : qMax(height, part);
        }
        cell->setMinimumHeight(qMax(m_size == ESize::Small ? 36 : m_size == ESize::Large ? 56 : 48, height));
    }
    for (int row = 0; row < m_grid->rowCount(); ++row)
        m_grid->setRowMinimumHeight(row, 0);
    const auto positions = metrics.value("positions").toList();
    QVector<int> rowHeights;
    for (int index = 0; index < m_cells.size(); ++index)
    {
        const auto position = positions[index].toMap();
        const int row = position.value("row").toInt(), span = position.value("rowspan").toInt();
        if (rowHeights.size() < row + span)
            rowHeights.resize(row + span);
        if (span == 1 && m_cells[index])
            rowHeights[row] = qMax(rowHeights[row], m_cells[index]->minimumHeight());
    }
    for (int row = 0; row < rowHeights.size(); ++row)
        m_grid->setRowMinimumHeight(row, rowHeights[row]);
    m_grid->invalidate();
    m_body->layout()->invalidate();
    m_column->invalidate();
}
QSize EDescriptions::minimumSizeHint() const
{
    return QSize(0, 0);
}
QSize EDescriptions::sizeHint() const
{
    return QSize(600, qMax(0, m_column->sizeHint().height()));
}
void EDescriptions::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const QPointer<EDescriptions> guard(this);
    refreshHeading();
    if (guard)
        updateColumns();
}
bool EDescriptions::event(QEvent *event)
{
    const QPointer<EDescriptions> guard(this);
    const bool result = QWidget::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::FontChange)
        rebuild();
    else if (event->type() == QEvent::LayoutRequest)
        refreshHeading();
    return result;
}
void EDescriptions::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    for (const auto &cell : m_cells)
        if (cell)
            painter.fillRect(QRect(cell->mapTo(host, QPoint()), cell->size()), EControlStyle::tokens().surface);
    painter.restore();
}
}
