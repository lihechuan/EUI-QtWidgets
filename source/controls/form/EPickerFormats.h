#pragma once

#include <QLocale>
#include <QVariant>
#include <QDateTime>

class QWidget;

namespace EUI
{
namespace EPickerFormats
{
QVariantList list(const QVariant &value);
QString text(const QLocale &locale, const char *source);
QString text(const QWidget *control, const char *source);
QString format(const QDateTime &date, const QString &pattern, const QLocale &locale);
QDateTime parse(const QVariant &input, const QString &pattern, const QLocale &locale);
void position(QWidget *control, QWidget *popup, const QString &placement, const QStringList &fallbacks);
}
}
