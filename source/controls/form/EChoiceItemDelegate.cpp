#include <QStyle>
#include <QPainter>
#include <QApplication>

#include "../../EIcons.h"
#include "EChoiceItemDelegate.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EChoiceItemDelegate::EChoiceItemDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}
void EChoiceItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QStyleOptionViewItem item(option);
    initStyleOption(&item, index);
    if (!(item.features & QStyleOptionViewItem::HasCheckIndicator))
    {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }
    const auto *style  = item.widget ? item.widget->style() : QApplication::style();
    const QRect native = style->subElementRect(QStyle::SE_ItemViewItemCheckIndicator, &item, item.widget);
    const auto state   = item.checkState;
    item.features &= ~QStyleOptionViewItem::HasCheckIndicator;
    style->drawPrimitive(QStyle::PE_PanelItemViewItem, &item, painter, item.widget);
    if (item.direction == Qt::RightToLeft)
        item.rect.setRight(native.left() - 4);
    else
        item.rect.setLeft(native.right() + 5);
    style->drawControl(QStyle::CE_ItemViewItem, &item, painter, item.widget);
    const bool enabled  = item.state & QStyle::State_Enabled;
    const bool checked  = state != Qt::Unchecked;
    const auto tokens   = EControlStyle::tokens();
    const QColor border = enabled ? (checked ? EControlStyle::seed(1) : tokens.border) : tokens.borderDisabled;
    const QColor fill   = checked ? border : (enabled ? tokens.surface : tokens.surfaceDisabled);
    const QRectF indicator(native.center().x() - 7, option.rect.center().y() - 7, 14, 14);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    EControlStyle::drawSurface(*painter, indicator, 3, fill, border);
    if (checked)
        EControlStyle::drawIcon(*painter,
                                indicator,
                                int(state == Qt::Checked ? EIcons::IconType::CHECK : EIcons::IconType::MINUS),
                                enabled ? QColor(Qt::white) : tokens.textDisabled,
                                14);
    painter->restore();
}
}
