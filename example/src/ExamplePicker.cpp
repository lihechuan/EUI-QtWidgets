#include <QJsonArray>
#include <QJsonDocument>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> pickerExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EDatePicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *types = new ESelect(preview);
            types->setObjectName("webFormDateType");
            types->setMaximumWidth(240);
            types->setOptions({"date", "week", "month", "year", "dates", "months", "years", "daterange", "monthrange",
                               "yearrange", "quarter", "quarters", "quarterrange"});
            types->setValue("date");
            preview->addWidget(types);
            auto *picker = new EDatePicker(preview);
            picker->setMaximumWidth(480);
            picker->setObjectName("webFormDatePicker");
            preview->addWidget(picker);
            const auto selectMode = [picker](const QVariant &mode)
            {
                picker->clearValue();
                picker->setType(mode.toString());
                const auto today = picker->panel()->valueFor(QDate::currentDate());
                QVariant value   = today;
                if (picker->isRange())
                    value = QVariantList{today, today};
                else if (picker->type().endsWith('s'))
                    value = QVariantList{today};
                picker->setShortcuts({QVariantMap{{"text", EConfigProvider::textFor(picker, "Today")}, {"value", value}}});
            };
            QObject::connect(types, &ESelect::valueChanged, picker, selectMode);
            selectMode(types->value());
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *types = new ESelect(preview);
types->setObjectName("webFormDateType");
types->setMaximumWidth(240);
types->setOptions({"date", "week", "month", "year", "dates", "months", "years", "daterange", "monthrange",
                   "yearrange", "quarter", "quarters", "quarterrange"});
types->setValue("date");
preview->addWidget(types);
auto *picker = new EDatePicker(preview);
picker->setMaximumWidth(480);
picker->setObjectName("webFormDatePicker");
preview->addWidget(picker);
const auto selectMode = [picker](const QVariant &mode)
{
    picker->clearValue();
    picker->setType(mode.toString());
    const auto today = picker->panel()->valueFor(QDate::currentDate());
    QVariant value   = today;
    if (picker->isRange())
        value = QVariantList{today, today};
    else if (picker->type().endsWith('s'))
        value = QVariantList{today};
    picker->setShortcuts({QVariantMap{{"text", EConfigProvider::textFor(picker, "Today")}, {"value", value}}});
};
QObject::connect(types, &ESelect::valueChanged, picker, selectMode);
selectMode(types->value());
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EDatePicker(preview);
            picker->setMaximumWidth(380);
            picker->setObjectName("webDatesRange");
            picker->setType("daterange");
            picker->setReadOnly(false);
            picker->setFormat("DD/MM/YYYY");
            picker->setValueFormat("YYYY-MM-DD");
            picker->setDefaultValue(QDate(2026, 10, 11));
            picker->setValue(QVariantList{"2026-10-11", "2026-10-20"});
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; });
            preview->addWidget(picker);
            auto *status = new EText(preview);
            const auto update = [status](const QVariant &value)
            {
                const auto display = value.toList().isEmpty() ? QStringLiteral("\"\"")
                                                                 : QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(value.toList()))
                                                                                         .toJson(QJsonDocument::Compact));
                status->setText(EConfigProvider::textFor(status, "BoundValue") + display);
            };
            QObject::connect(picker, &EDatePicker::valueChanged, status, update);
            update(picker->value());
            preview->addWidget(status);
            cases.append(
                {tr("FormattedInputAndTwoPanelRanges"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonArray>
#include <QJsonDocument>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePicker(preview);
picker->setMaximumWidth(380);
picker->setObjectName("webDatesRange");
picker->setType("daterange");
picker->setReadOnly(false);
picker->setFormat("DD/MM/YYYY");
picker->setValueFormat("YYYY-MM-DD");
picker->setDefaultValue(QDate(2026, 10, 11));
picker->setValue(QVariantList{"2026-10-11", "2026-10-20"});
picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; });
preview->addWidget(picker);
auto *status = new EText(preview);
const auto update = [status](const QVariant &value)
{
    const auto display = value.toList().isEmpty() ? QStringLiteral("\"\"")
                                                     : QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(value.toList()))
                                                                             .toJson(QJsonDocument::Compact));
    status->setText(EConfigProvider::textFor(status, "BoundValue") + display);
};
QObject::connect(picker, &EDatePicker::valueChanged, status, update);
update(picker->value());
preview->addWidget(status);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDatePicker(preview);
                picker->setMaximumWidth(220);
                picker->setMinimumDate(QDate(2026, 1, 1));
                picker->setMaximumDate(QDate(2026, 12, 31));
                picker->setValue("2026-10-10");
                preview->addWidget(picker);
            });
            cases.append(
                {tr("DateSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePicker(preview);
picker->setMaximumWidth(220);
picker->setMinimumDate(QDate(2026, 1, 1));
picker->setMaximumDate(QDate(2026, 12, 31));
picker->setValue("2026-10-10");
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 80, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                for (const auto &type : {"month", "year"})
                {
                    auto *picker = new EDatePicker(preview);
                    picker->setMaximumWidth(480);
                    picker->setType(type);
                    preview->addWidget(picker);
                }
            });
            cases.append(
                {tr("MonthAndYear"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
for (const auto &type : {"month", "year"})
{
    auto *picker = new EDatePicker(preview);
    picker->setMaximumWidth(480);
    picker->setType(type);
    preview->addWidget(picker);
}
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDatePicker(preview);
                picker->setMaximumWidth(480);
                picker->setMinimumDate(QDate(2026, 1, 1));
                picker->setMaximumDate(QDate(2026, 12, 31));
                picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
                preview->addWidget(picker);
            });
            cases.append(
                {tr("DateConstraints"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePicker(preview);
picker->setMaximumWidth(480);
picker->setMinimumDate(QDate(2026, 1, 1));
picker->setMaximumDate(QDate(2026, 12, 31));
picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDatePicker(preview);
                picker->setMaximumWidth(480);
                picker->setShowFooter(true);
                picker->setShowConfirm(true);
                picker->setShowWeekNumber(true);
                preview->addWidget(picker);
            });
            cases.append(
                {tr("WeekNumbersAndConfirmation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePicker(preview);
picker->setMaximumWidth(480);
picker->setShowFooter(true);
picker->setShowConfirm(true);
picker->setShowWeekNumber(true);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EDatePickerPanel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EDatePickerPanel(preview);
            picker->setMaximumWidth(360);
            picker->setObjectName("webFormDatePanel");
            picker->setType("daterange");
            preview->addWidget(picker);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePickerPanel(preview);
picker->setMaximumWidth(360);
picker->setObjectName("webFormDatePanel");
picker->setType("daterange");
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EDatePickerPanel(preview);
            picker->setMaximumWidth(330);
            picker->setObjectName("webDatesPanel");
            picker->setType("daterange");
            picker->setView(QDate(2026, 10, 1));
            picker->setShowWeekNumber(true);
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
            picker->setCellDelegate(
                [](const QDate &date, bool selected, bool, QWidget *owner)
                {
                    auto *label = new EText(QString::number(date.day()), owner);
                    auto font   = label->font();
                    font.setBold(selected);
                    label->setFont(font);
                    label->setAlignment(Qt::AlignCenter);
                    return label;
                });
            preview->addWidget(picker);
            auto *clear = new ETextButton(EConfigProvider::textFor(preview, "ClearRange"), preview);
            preview->contentLayout()->addWidget(clear, 0, Qt::AlignLeft);
            QObject::connect(clear, &EButton::clicked, picker, [picker] { picker->setValue(QVariantList{}); });
            cases.append(
                {tr("KeyboardNavigationRangePreviewAndCustomCells"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePickerPanel(preview);
picker->setMaximumWidth(330);
picker->setObjectName("webDatesPanel");
picker->setType("daterange");
picker->setView(QDate(2026, 10, 1));
picker->setShowWeekNumber(true);
picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
picker->setCellDelegate(
    [](const QDate &date, bool selected, bool, QWidget *owner)
    {
        auto *label = new EText(QString::number(date.day()), owner);
        auto font   = label->font();
        font.setBold(selected);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);
        return label;
    });
preview->addWidget(picker);
auto *clear = new ETextButton(EConfigProvider::textFor(preview, "ClearRange"), preview);
preview->contentLayout()->addWidget(clear, 0, Qt::AlignLeft);
QObject::connect(clear, &EButton::clicked, picker, [picker] { picker->setValue(QVariantList{}); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 328, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDatePickerPanel(preview);
                picker->setMaximumWidth(300);
                picker->setValue("2026-10-10");
                preview->addWidget(picker);
            });
            cases.append(
                {tr("StandalonePanel"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePickerPanel(preview);
picker->setMaximumWidth(300);
picker->setValue("2026-10-10");
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 584, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                for (const auto &type : {"month", "year"})
                {
                    auto *picker = new EDatePickerPanel(preview);
                    picker->setMaximumWidth(480);
                    picker->setType(type);
                    preview->addWidget(picker);
                }
            });
            cases.append(
                {tr("MonthAndYear"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
for (const auto &type : {"month", "year"})
{
    auto *picker = new EDatePickerPanel(preview);
    picker->setMaximumWidth(480);
    picker->setType(type);
    preview->addWidget(picker);
}
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 328, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDatePickerPanel(preview);
                picker->setMaximumWidth(480);
                picker->setMinimumDate(QDate(2026, 1, 1));
                picker->setMaximumDate(QDate(2026, 12, 31));
                picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
                preview->addWidget(picker);
            });
            cases.append(
                {tr("DateConstraints"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePickerPanel(preview);
picker->setMaximumWidth(480);
picker->setMinimumDate(QDate(2026, 1, 1));
picker->setMaximumDate(QDate(2026, 12, 31));
picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 328, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDatePickerPanel(preview);
                picker->setMaximumWidth(480);
                picker->setShowFooter(true);
                picker->setShowConfirm(true);
                picker->setShowWeekNumber(true);
                preview->addWidget(picker);
            });
            cases.append(
                {tr("WeekNumbersAndConfirmation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDatePickerPanel(preview);
picker->setMaximumWidth(480);
picker->setShowFooter(true);
picker->setShowConfirm(true);
picker->setShowWeekNumber(true);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "ETimePicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimePicker(preview);
            picker->setMaximumWidth(440);
            picker->setObjectName("webFormTimePicker");
            picker->setIsRange(true);
            picker->setMinimumTime(QTime(8, 0));
            picker->setMaximumTime(QTime(20, 0));
            picker->setDisabledHours([](const QString &, const QVariant &) { return QList<int>{12, 13}; });
            picker->setDisabledMinutes([](int hour, const QString &, const QVariant &)
                                       { return hour == 9 ? QList<int>{15, 45} : QList<int>(); });
            picker->setValue(QVariantList{"09:00:00", "18:00:00"});
            preview->addWidget(picker);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimePicker(preview);
picker->setMaximumWidth(440);
picker->setObjectName("webFormTimePicker");
picker->setIsRange(true);
picker->setMinimumTime(QTime(8, 0));
picker->setMaximumTime(QTime(20, 0));
picker->setDisabledHours([](const QString &, const QVariant &) { return QList<int>{12, 13}; });
picker->setDisabledMinutes([](int hour, const QString &, const QVariant &)
                           { return hour == 9 ? QList<int>{15, 45} : QList<int>(); });
picker->setValue(QVariantList{"09:00:00", "18:00:00"});
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimePicker(preview);
            picker->setMaximumWidth(380);
            picker->setObjectName("webDatesTime");
            picker->setIsRange(true);
            picker->setReadOnly(false);
            picker->setArrowControl(false);
            picker->setFormat("hh:mm A");
            picker->setMinimumTime(QTime(8, 0));
            picker->setMaximumTime(QTime(20, 0));
            picker->setDisabledHours([](const QString &role, const QVariant &)
                                     { return role == "end" ? QList<int>{12, 13} : QList<int>(); });
            picker->setDisabledMinutes([](int hour, const QString &, const QVariant &)
                                       { return hour == 9 ? QList<int>{15, 45} : QList<int>(); });
            picker->setValue(QVariantList{"09:00:00", "18:00:00"});
            preview->addWidget(picker);
            auto *status = new EText(preview);
            const auto update = [status](const QVariant &value)
            {
                const auto display = value.toList().isEmpty() ? QStringLiteral("\"\"")
                                                                 : QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(value.toList()))
                                                                                         .toJson(QJsonDocument::Compact));
                status->setText(EConfigProvider::textFor(status, "TimeRange") + display);
            };
            QObject::connect(picker, &ETimePicker::valueChanged, status, update);
            update(picker->value());
            preview->addWidget(status);
            cases.append(
                {tr("DisabledTimeChoicesAndRangeRoles"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonArray>
#include <QJsonDocument>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimePicker(preview);
picker->setMaximumWidth(380);
picker->setObjectName("webDatesTime");
picker->setIsRange(true);
picker->setReadOnly(false);
picker->setArrowControl(false);
picker->setFormat("hh:mm A");
picker->setMinimumTime(QTime(8, 0));
picker->setMaximumTime(QTime(20, 0));
picker->setDisabledHours([](const QString &role, const QVariant &)
                         { return role == "end" ? QList<int>{12, 13} : QList<int>(); });
picker->setDisabledMinutes([](int hour, const QString &, const QVariant &)
                           { return hour == 9 ? QList<int>{15, 45} : QList<int>(); });
picker->setValue(QVariantList{"09:00:00", "18:00:00"});
preview->addWidget(picker);
auto *status = new EText(preview);
const auto update = [status](const QVariant &value)
{
    const auto display = value.toList().isEmpty() ? QStringLiteral("\"\"")
                                                     : QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(value.toList()))
                                                                             .toJson(QJsonDocument::Compact));
    status->setText(EConfigProvider::textFor(status, "TimeRange") + display);
};
QObject::connect(picker, &ETimePicker::valueChanged, status, update);
update(picker->value());
preview->addWidget(status);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new ETimePicker(preview);
                picker->setMaximumWidth(220);
                picker->setValue("09:30:00");
                preview->addWidget(picker);
            });
            cases.append(
                {tr("TimeSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimePicker(preview);
picker->setMaximumWidth(220);
picker->setValue("09:30:00");
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new ETimePicker(preview);
                picker->setMaximumWidth(480);
                picker->setIsRange(true);
                picker->setRangePlaceholders(chinese ? QStringLiteral("开始时间") : QString("Start time"),
                                             chinese ? QStringLiteral("结束时间") : QString("End time"));
                preview->addWidget(picker);
            });
            cases.append(
                {tr("TimeRanges"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimePicker(preview);
picker->setMaximumWidth(480);
picker->setIsRange(true);
picker->setRangePlaceholders(chinese ? QStringLiteral("开始时间") : QString("Start time"),
                             chinese ? QStringLiteral("结束时间") : QString("End time"));
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new ETimePicker(preview);
                picker->setMaximumWidth(480);
                picker->setDisabledHours(
                    [](const QString &, const QVariant &) {
                        return QList<int>{0, 1, 2, 3, 4, 5, 23};
                    });
                picker->setDisabledMinutes(
                    [](int hour, const QString &, const QVariant &) {
                        return hour == 6 ? QList<int>{0, 15, 30} : QList<int>();
                    });
                preview->addWidget(picker);
            });
            cases.append(
                {tr("DisabledTimes"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimePicker(preview);
picker->setMaximumWidth(480);
picker->setDisabledHours(
    [](const QString &, const QVariant &) {
        return QList<int>{0, 1, 2, 3, 4, 5, 23};
    });
picker->setDisabledMinutes(
    [](int hour, const QString &, const QVariant &) {
        return hour == 6 ? QList<int>{0, 15, 30} : QList<int>();
    });
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new ETimePicker(preview);
                picker->setMaximumWidth(480);
                picker->setFormat("HH:mm");
                picker->setShowSeconds(false);
                picker->setArrowControl(true);
                preview->addWidget(picker);
            });
            cases.append(
                {tr("ArrowControlsAndFormats"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimePicker(preview);
picker->setMaximumWidth(480);
picker->setFormat("HH:mm");
picker->setShowSeconds(false);
picker->setArrowControl(true);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EDateTimePicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EDateTimePicker(preview);
            picker->setMaximumWidth(520);
            picker->setObjectName("webFormDateTimePicker");
            picker->setIsRange(true);
            picker->setMinimumDate(QDate(2026, 1, 1));
            picker->setMaximumDate(QDate(2026, 12, 31));
            picker->setValue(QVariantList{"2026-10-10 09:00:00", "2026-10-11 18:00:00"});
            preview->addWidget(picker);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDateTimePicker(preview);
picker->setMaximumWidth(520);
picker->setObjectName("webFormDateTimePicker");
picker->setIsRange(true);
picker->setMinimumDate(QDate(2026, 1, 1));
picker->setMaximumDate(QDate(2026, 12, 31));
picker->setValue(QVariantList{"2026-10-10 09:00:00", "2026-10-11 18:00:00"});
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EDateTimePicker(preview);
            picker->setMaximumWidth(460);
            picker->setObjectName("webDatesDateTime");
            picker->setIsRange(true);
            picker->setReadOnly(false);
            picker->setFormat("DD/MM/YYYY HH:mm");
            picker->setDateFormat("DD/MM/YYYY");
            picker->setTimeFormat("hh:mm A");
            picker->setDefaultValue(QVariantList{QDate(2026, 10, 11), QDate(2026, 11, 11)});
            picker->setDefaultTime(QVariantList{QTime(9, 30), QTime(18, 45)});
            preview->addWidget(picker);
            auto *status = new EText(preview);
            const auto update = [status](const QVariant &value)
            {
                const auto display = value.toList().isEmpty() ? QStringLiteral("\"\"")
                                                                 : QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(value.toList()))
                                                                                         .toJson(QJsonDocument::Compact));
                status->setText(EConfigProvider::textFor(status, "DateAndTime2") + display);
            };
            QObject::connect(picker, &EDateTimePicker::valueChanged, status, update);
            update(picker->value());
            preview->addWidget(status);
            cases.append(
                {tr("DefaultTimesAndDateTimeRanges"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonArray>
#include <QJsonDocument>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDateTimePicker(preview);
picker->setMaximumWidth(460);
picker->setObjectName("webDatesDateTime");
picker->setIsRange(true);
picker->setReadOnly(false);
picker->setFormat("DD/MM/YYYY HH:mm");
picker->setDateFormat("DD/MM/YYYY");
picker->setTimeFormat("hh:mm A");
picker->setDefaultValue(QVariantList{QDate(2026, 10, 11), QDate(2026, 11, 11)});
picker->setDefaultTime(QVariantList{QTime(9, 30), QTime(18, 45)});
preview->addWidget(picker);
auto *status = new EText(preview);
const auto update = [status](const QVariant &value)
{
    const auto display = value.toList().isEmpty() ? QStringLiteral("\"\"")
                                                     : QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(value.toList()))
                                                                             .toJson(QJsonDocument::Compact));
    status->setText(EConfigProvider::textFor(status, "DateAndTime2") + display);
};
QObject::connect(picker, &EDateTimePicker::valueChanged, status, update);
update(picker->value());
preview->addWidget(status);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDateTimePicker(preview);
                picker->setMaximumWidth(280);
                picker->setValue("2026-10-10 09:30:00");
                preview->addWidget(picker);
            });
            cases.append(
                {tr("DateAndTime"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDateTimePicker(preview);
picker->setMaximumWidth(280);
picker->setValue("2026-10-10 09:30:00");
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDateTimePicker(preview);
                picker->setMaximumWidth(480);
                picker->setIsRange(true);
                picker->setRangePlaceholders(chinese ? QStringLiteral("开始时间") : QString("Start time"),
                                             chinese ? QStringLiteral("结束时间") : QString("End time"));
                preview->addWidget(picker);
            });
            cases.append(
                {tr("TimeRanges"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDateTimePicker(preview);
picker->setMaximumWidth(480);
picker->setIsRange(true);
picker->setRangePlaceholders(chinese ? QStringLiteral("开始时间") : QString("Start time"),
                             chinese ? QStringLiteral("结束时间") : QString("End time"));
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDateTimePicker(preview);
                picker->setMaximumWidth(480);
                picker->setDisabledHours(
                    [](const QString &, const QVariant &) {
                        return QList<int>{0, 1, 2, 3, 4, 5, 23};
                    });
                picker->setDisabledMinutes(
                    [](int hour, const QString &, const QVariant &) {
                        return hour == 6 ? QList<int>{0, 15, 30} : QList<int>();
                    });
                preview->addWidget(picker);
            });
            cases.append(
                {tr("DisabledTimes"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDateTimePicker(preview);
picker->setMaximumWidth(480);
picker->setDisabledHours(
    [](const QString &, const QVariant &) {
        return QList<int>{0, 1, 2, 3, 4, 5, 23};
    });
picker->setDisabledMinutes(
    [](int hour, const QString &, const QVariant &) {
        return hour == 6 ? QList<int>{0, 15, 30} : QList<int>();
    });
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 32, [chinese](EContainer *preview)
            {
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(16);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                auto *picker = new EDateTimePicker(preview);
                picker->setMaximumWidth(480);
                picker->setDateFormat("yyyy/MM/dd");
                picker->setTimeFormat("HH:mm");
                picker->setArrowControl(true);
                preview->addWidget(picker);
            });
            cases.append(
                {tr("ArrowControlsAndFormats"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EDateTimePicker(preview);
picker->setMaximumWidth(480);
picker->setDateFormat("yyyy/MM/dd");
picker->setTimeFormat("HH:mm");
picker->setArrowControl(true);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "ETimeSelect")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimeSelect(preview);
            picker->setMaximumWidth(260);
            picker->setObjectName("webDatesTimeSelect");
            picker->setRange(QTime(9, 0), QTime(18, 10), 30);
            picker->setIncludeEndTime(true);
            picker->setFormat("hh:mm A");
            picker->setEditable(true);
            preview->addWidget(picker);
            auto *status = new EText(preview);
            status->setObjectName("gallerySelectedTime");
            const auto update = [status](const QVariant &value)
            {
                const auto display = value.toString();
                status->setText(EConfigProvider::textFor(status, "SelectedTime") + display);
            };
            QObject::connect(picker, &ETimeSelect::valueChanged, status, update);
            update(picker->value());
            preview->addWidget(status);
            cases.append(
                {tr("FixedStepsDisplayFormatAndEndTime"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimeSelect(preview);
picker->setMaximumWidth(260);
picker->setObjectName("webDatesTimeSelect");
picker->setRange(QTime(9, 0), QTime(18, 10), 30);
picker->setIncludeEndTime(true);
picker->setFormat("hh:mm A");
picker->setEditable(true);
preview->addWidget(picker);
auto *status = new EText(preview);
status->setObjectName("gallerySelectedTime");
const auto update = [status](const QVariant &value)
{
    const auto display = value.toString();
    status->setText(EConfigProvider::textFor(status, "SelectedTime") + display);
};
QObject::connect(picker, &ETimeSelect::valueChanged, status, update);
update(picker->value());
preview->addWidget(status);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimeSelect(preview);
            picker->setMaximumWidth(200);
            picker->setRange(QTime(9, 0), QTime(18, 0), 30);
            preview->addWidget(picker);
            cases.append(
                {tr("ThirtyMinuteTimeSlots"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimeSelect(preview);
picker->setMaximumWidth(200);
picker->setRange(QTime(9, 0), QTime(18, 0), 30);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimeSelect(preview);
            picker->setMaximumWidth(480);
            picker->setRange(QTime(9, 0), QTime(18, 0), 30);
            preview->addWidget(picker);
            cases.append(
                {tr("WorkingHours"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimeSelect(preview);
picker->setMaximumWidth(480);
picker->setRange(QTime(9, 0), QTime(18, 0), 30);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimeSelect(preview);
            picker->setMaximumWidth(480);
            picker->setRange(QTime(8, 0), QTime(12, 0), 15);
            picker->setIncludeEndTime(true);
            picker->setMinimumTime(QTime(9, 0));
            picker->setMaximumTime(QTime(11, 30));
            preview->addWidget(picker);
            cases.append(
                {tr("TimeBounds"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimeSelect(preview);
picker->setMaximumWidth(480);
picker->setRange(QTime(8, 0), QTime(12, 0), 15);
picker->setIncludeEndTime(true);
picker->setMinimumTime(QTime(9, 0));
picker->setMaximumTime(QTime(11, 30));
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new ETimeSelect(preview);
            picker->setMaximumWidth(480);
            picker->setRange(QTime(9, 0), QTime(17, 0));
            picker->setFormat("hh:mm AP");
            picker->setEnabled(false);
            preview->addWidget(picker);
            cases.append(
                {tr("DisabledFormat"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new ETimeSelect(preview);
picker->setMaximumWidth(480);
picker->setRange(QTime(9, 0), QTime(17, 0));
picker->setFormat("hh:mm AP");
picker->setEnabled(false);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    return {};
}
