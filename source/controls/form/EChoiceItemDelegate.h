#pragma once

#include <QStyledItemDelegate>

namespace EUI
{
class EChoiceItemDelegate : public QStyledItemDelegate
{
public:
    explicit EChoiceItemDelegate(QObject *parent = nullptr);

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};
}
