#pragma once

#include <QPointer>

class QString;
class QWidget;

namespace EUI
{
class EEmpty;

void updateItemViewEmpty(QPointer<EEmpty> &empty, QWidget *viewport, bool visible, const QString &description);
}
