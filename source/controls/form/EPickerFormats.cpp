#include <limits>
#include <QScreen>
#include <QWidget>
#include <QGuiApplication>
#include <QRegularExpression>

#include "EPickerFormats.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
QStringList tokens(const QString &pattern)
{
    static const QRegularExpression expression("\\[[^\\]]*\\]|'[^']*'|YYYY|yyyy|MMMM|dddd|MMM|ddd|SSS|YY|yy|MM|DD|dd|"
                                               "HH|hh|mm|ss|ZZ|AP|ap|WW|ww|M|D|d|H|h|m|s|A|a|Q|Z|X|x|W|w|.");
    QStringList result;
    auto matches = expression.globalMatch(pattern);
    while (matches.hasNext())
        result.append(matches.next().captured());
    return result;
}
QString padded(int value, int length = 2)
{
    return QString::number(value).rightJustified(length, '0');
}
}
QVariantList EPickerFormats::list(const QVariant &value)
{
    return value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList ? value.toList()
                                                                                                     : QVariantList();
}
QString EPickerFormats::text(const QLocale &locale, const char *source)
{
    if (locale.language() == QLocale::Chinese)
    {
        static const QMap<QString, QString> labels{{"Now", QStringLiteral("此刻")},
                                                   {"Hour", QStringLiteral("时")},
                                                   {"Today", QStringLiteral("今天")},
                                                   {"Cancel", QStringLiteral("取消")},
                                                   {"Minute", QStringLiteral("分")},
                                                   {"Second", QStringLiteral("秒")},
                                                   {"Confirm", QStringLiteral("确定")},
                                                   {"Select a date", QStringLiteral("请选择日期")},
                                                   {"Select a time", QStringLiteral("请选择时间")},
                                                   {"Select a time slot", QStringLiteral("请选择时间段")}};
        return labels.value(QLatin1String(source), QLatin1String(source));
    }
    return QLatin1String(source);
}
QString EPickerFormats::text(const QWidget *control, const char *source)
{
    const QMap<QString, QString> keys{{"Now", "Now"},
                                      {"Hour", "Hours"},
                                      {"Today", "Today"},
                                      {"Clear", "Clear"},
                                      {"Cancel", "Cancel"},
                                      {"Minute", "Minutes"},
                                      {"Second", "Seconds"},
                                      {"Confirm", "Confirm"},
                                      {"Select a date", "SelectADate"},
                                      {"Select a time", "SelectATime"},
                                      {"Select a time slot", "SelectATimeSlot"}};
    const auto key = keys.value(QLatin1String(source));
    return key.isEmpty() ? text(control->locale(), source) : EConfigProvider::textFor(control, key);
}
QString EPickerFormats::format(const QDateTime &date, const QString &pattern, const QLocale &locale)
{
    if (!date.isValid())
        return {};
    const auto day       = date.date();
    const auto clock     = date.time();
    const bool qt        = pattern.contains("yyyy") || pattern.contains("yy");
    const int zone       = date.offsetFromUtc() / 60;
    const QString offset = (zone < 0 ? "-" : "+") + padded(qAbs(zone) / 60) + ":" + padded(qAbs(zone) % 60);
    const QMap<QString, QString> values{
        {"YYYY", QString::number(day.year())},
        {"yyyy", QString::number(day.year())},
        {"YY", padded(day.year() % 100)},
        {"yy", padded(day.year() % 100)},
        {"M", QString::number(day.month())},
        {"MM", padded(day.month())},
        {"D", QString::number(day.day())},
        {"DD", padded(day.day())},
        {"d", QString::number(qt ? day.day() : day.dayOfWeek() % 7)},
        {"dd", qt ? padded(day.day()) : locale.dayName(day.dayOfWeek(), QLocale::ShortFormat).left(2)},
        {"ddd", locale.dayName(day.dayOfWeek(), QLocale::ShortFormat)},
        {"dddd", locale.dayName(day.dayOfWeek(), QLocale::LongFormat)},
        {"MMM", locale.monthName(day.month(), QLocale::ShortFormat)},
        {"MMMM", locale.monthName(day.month(), QLocale::LongFormat)},
        {"H", QString::number(clock.hour())},
        {"HH", padded(clock.hour())},
        {"h", QString::number(clock.hour() % 12 ? clock.hour() % 12 : 12)},
        {"hh", padded(clock.hour() % 12 ? clock.hour() % 12 : 12)},
        {"m", QString::number(clock.minute())},
        {"mm", padded(clock.minute())},
        {"s", QString::number(clock.second())},
        {"ss", padded(clock.second())},
        {"SSS", padded(clock.msec(), 3)},
        {"A", clock.hour() < 12 ? "AM" : "PM"},
        {"a", clock.hour() < 12 ? "am" : "pm"},
        {"AP", clock.hour() < 12 ? "AM" : "PM"},
        {"ap", clock.hour() < 12 ? "am" : "pm"},
        {"Q", QString::number((day.month() - 1) / 3 + 1)},
        {"W", QString::number(day.weekNumber())},
        {"WW", padded(day.weekNumber())},
        {"w", QString::number(day.weekNumber())},
        {"ww", padded(day.weekNumber())},
        {"Z", offset},
        {"ZZ", QString(offset).remove(':')},
        {"X", QString::number(date.toSecsSinceEpoch())},
        {"x", QString::number(date.toMSecsSinceEpoch())}};
    QString result;
    for (const auto &token : tokens(pattern))
        result += token.startsWith('[') || token.startsWith('\'') ? token.mid(1, token.size() - 2)
                                                                  : values.value(token, token);
    return result;
}
QDateTime EPickerFormats::parse(const QVariant &input, const QString &pattern, const QLocale &locale)
{
    if (input.userType() == QMetaType::QDateTime)
        return input.toDateTime();
    if (input.userType() == QMetaType::QDate)
        return QDateTime(input.toDate(), QTime(0, 0));
    if (input.userType() == QMetaType::QTime)
        return input.toTime().isValid() ? QDateTime(QDate(2000, 1, 1), input.toTime()) : QDateTime();
    if (input.userType() == QMetaType::Double || input.userType() == QMetaType::LongLong ||
        input.userType() == QMetaType::Int)
        return QDateTime::fromMSecsSinceEpoch(input.toLongLong());
    const auto text = input.toString();
    if (text.isEmpty())
        return {};
    const bool qt      = pattern.contains("yyyy") || pattern.contains("yy");
    QString expression = "^";
    QStringList captures;
    for (const auto &token : tokens(pattern))
    {
        if (token.startsWith('[') || token.startsWith('\''))
            expression += QRegularExpression::escape(token.mid(1, token.size() - 2));
        else if (QStringList{"YYYY", "yyyy", "YY", "yy", "M",   "MM", "D", "DD", "H", "HH", "h", "hh",
                             "m",    "mm",   "s",  "ss", "SSS", "Q",  "W", "WW", "w", "ww", "X", "x"}
                     .contains(token) ||
                 qt && (token == "d" || token == "dd"))
        {
            captures.append(token);
            expression += token == "YYYY" || token == "yyyy" ? "(\\d{4})"
                          : token == "X" || token == "x"     ? "(-?\\d+)"
                          : token == "SSS"                   ? "(\\d{3})"
                          : token.size() == 2                ? "(\\d{2})"
                                                             : "(\\d{1,2})";
        }
        else if (QStringList{"MMM", "MMMM", "ddd", "dddd", "A", "a", "AP", "ap", "Z", "ZZ"}.contains(token))
        {
            captures.append(token);
            expression += token == "Z" ? "([+-]\\d{2}:\\d{2}|Z)" : token == "ZZ" ? "([+-]\\d{4}|Z)" : "(.+?)";
        }
        else
            expression += QRegularExpression::escape(token);
    }
    const auto match = QRegularExpression(expression + "$", QRegularExpression::CaseInsensitiveOption).match(text);
    if (!match.hasMatch())
        return {};
    int year = 2000, month = 1, day = 1, hour = 0, minute = 0, second = 0, milliseconds = 0, week = -1;
    bool twelve = false;
    QString meridiem, zone;
    for (int index = 0; index < captures.size(); ++index)
    {
        const auto key   = captures.at(index);
        const auto raw   = match.captured(index + 1);
        const int number = raw.toInt();
        if (key == "X" || key == "x")
        {
            bool ok                = false;
            const qint64 timestamp = raw.toLongLong(&ok);
            if (!ok || (key == "X" && (timestamp > std::numeric_limits<qint64>::max() / 1000 ||
                                       timestamp < std::numeric_limits<qint64>::min() / 1000)))
                return {};
            return QDateTime::fromMSecsSinceEpoch(key == "X" ? timestamp * 1000 : timestamp);
        }
        if (key == "YYYY" || key == "yyyy")
            year = number;
        else if (key == "YY" || key == "yy")
            year = number + (number > 68 ? 1900 : 2000);
        else if (key == "M" || key == "MM")
            month = number;
        else if (key == "MMM" || key == "MMMM")
        {
            month = 0;
            for (int candidate = 1; candidate <= 12; ++candidate)
                if (locale.monthName(candidate, key == "MMM" ? QLocale::ShortFormat : QLocale::LongFormat)
                        .compare(raw, Qt::CaseInsensitive) == 0)
                    month = candidate;
        }
        else if (key == "Q")
        {
            if (number < 1 || number > 4)
                return {};
            month = (number - 1) * 3 + 1;
        }
        else if (key == "W" || key == "WW" || key == "w" || key == "ww")
            week = number;
        else if (key == "D" || key == "DD" || qt && (key == "d" || key == "dd"))
            day = number;
        else if (key == "H" || key == "HH" || key == "h" || key == "hh")
        {
            hour   = number;
            twelve = key == "h" || key == "hh";
        }
        else if (key == "m" || key == "mm")
            minute = number;
        else if (key == "s" || key == "ss")
            second = number;
        else if (key == "SSS")
            milliseconds = number;
        else if (key == "A" || key == "a" || key == "AP" || key == "ap")
            meridiem = raw.toUpper();
        else if (key == "Z" || key == "ZZ")
            zone = raw;
    }
    if (twelve && (hour < 1 || hour > 12) || !meridiem.isEmpty() && meridiem != "AM" && meridiem != "PM")
        return {};
    if (twelve && !meridiem.isEmpty())
        hour = hour % 12 + (meridiem == "PM" ? 12 : 0);
    QDate date(year, month, day);
    if (week != -1)
    {
        const QDate fourth(year, 1, 4);
        date = fourth.addDays(1 - fourth.dayOfWeek() + (week - 1) * 7);
        if (week < 1 || week > 53 || date.weekNumber() != week)
            return {};
    }
    const QTime time(hour, minute, second, milliseconds);
    if (year < 100 || !date.isValid() || !time.isValid())
        return {};
    if (zone.isEmpty())
        return QDateTime(date, time);
    int offset = 0;
    if (zone != "Z")
    {
        const auto part = QRegularExpression("^([+-])(\\d{2}):?(\\d{2})$").match(zone);
        if (!part.hasMatch() || part.captured(2).toInt() > 23 || part.captured(3).toInt() > 59)
            return {};
        offset = (part.captured(2).toInt() * 60 + part.captured(3).toInt()) * 60 * (part.captured(1) == "-" ? -1 : 1);
    }
    return QDateTime(date, time, Qt::OffsetFromUTC, offset).toLocalTime();
}
void EPickerFormats::position(QWidget *control, QWidget *popup, const QString &placement, const QStringList &fallbacks)
{
    const auto *screen = QGuiApplication::screenAt(control->mapToGlobal(control->rect().center()));
    const auto bounds  = screen ? screen->availableGeometry().adjusted(8, 8, -8, -8) : QRect(0, 0, 1920, 1080);
    const auto origin  = control->mapToGlobal(QPoint());
    QPoint candidate;
    for (const auto &name : QStringList{placement} + fallbacks)
    {
        const auto side     = name.section('-', 0, 0);
        const bool vertical = side == "top" || side == "bottom";
        const bool end      = name.endsWith("end");
        const bool start    = name.endsWith("start");
        candidate           = origin + QPoint(vertical         ? end     ? control->width() - popup->width()
                                                                 : start ? 0
                                                                         : (control->width() - popup->width()) / 2
                                    : side == "left" ? -popup->width() - 6
                                                     : control->width() + 6,
                                    vertical ? side == "top" ? -popup->height() - 6 : control->height() + 6
                                              : end    ? control->height() - popup->height()
                                              : start  ? 0
                                                       : (control->height() - popup->height()) / 2);
        if (bounds.contains(QRect(candidate, popup->size())))
            break;
    }
    candidate.setX(qBound(bounds.left(), candidate.x(), qMax(bounds.left(), bounds.right() - popup->width() + 1)));
    candidate.setY(qBound(bounds.top(), candidate.y(), qMax(bounds.top(), bounds.bottom() - popup->height() + 1)));
    popup->move(candidate);
}
}
