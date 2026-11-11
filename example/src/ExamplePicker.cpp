#include <QLabel>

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
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePicker(preview);
            preview->addWidget(picker);
            picker->setType("daterange");
            picker->setMinimumDate(QDate(2026, 1, 1));
            picker->setMaximumDate(QDate(2026, 12, 31));
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; });
            picker->setValue(QVariantList{"2026-10-12", "2026-10-20"});
            auto *types = new ESelect(preview);
            types->setOptions({"date",
                               "week",
                               "month",
                               "year",
                               "dates",
                               "months",
                               "years",
                               "daterange",
                               "monthrange",
                               "yearrange",
                               "quarter",
                               "quarters",
                               "quarterrange"});
            types->setValue("daterange");
            QObject::connect(types,
                             &ESelect::changed,
                             picker,
                             [picker](const QVariant &type)
                             {
                                 picker->setValue(QVariant());
                                 picker->setType(type.toString());
                             });
            preview->addWidget(types);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDatePicker(preview);\npreview->addWidget(picker);\npicker->setType(\"daterange\");\npicker->"
                     "setMinimumDate(QDate(2026,1,1));\npicker->setMaximumDate(QDate(2026,12,31));\npicker->"
                     "setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; "
                     "});\npicker->setValue(QVariantList{\"2026-10-12\", \"2026-10-20\"});\nauto *types = new "
                     "ESelect(preview);\ntypes->setOptions({\"date\",\"week\",\"month\",\"year\",\"dates\",\"months\","
                     "\"years\",\"daterange\",\"monthrange\",\"yearrange\",\"quarter\",\"quarters\",\"quarterrange\"});"
                     "\ntypes->setValue(\"daterange\");\nQObject::connect(types,&ESelect::changed,picker,[picker]("
                     "const QVariant &type) { picker->setValue(QVariant()); picker->setType(type.toString()); "
                     "});\npreview->addWidget(types);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePicker(preview);
            preview->addWidget(picker);
            picker->setType("daterange");
            picker->setReadOnly(false);
            picker->setFormat("DD/MM/YYYY");
            picker->setValueFormat("YYYY-MM-DD");
            picker->setDefaultValue(QDate(2026, 10, 11));
            picker->setValue(QVariantList{"2026-10-11", "2026-10-20"});
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; });
            auto *status = new EText(preview);
            QObject::connect(
                picker,
                &EDatePicker::valueChanged,
                status,
                [status](const QVariant &value)
                { status->setText(value.toList().value(0).toString() + " / " + value.toList().value(1).toString()); });
            preview->addWidget(status);
            cases.append(
                {tr("FormattedInputAndTwoPanelRanges"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDatePicker(preview);\npreview->addWidget(picker);\npicker->setType(\"daterange\");\npicker->"
                     "setReadOnly(false);\npicker->setFormat(\"DD/MM/"
                     "YYYY\");\npicker->setValueFormat(\"YYYY-MM-DD\");\npicker->setDefaultValue(QDate(2026,10,11));"
                     "\npicker->setValue(QVariantList{\"2026-10-11\",\"2026-10-20\"});\npicker->setDisabledDate([]("
                     "const QDate &date) { return date.dayOfWeek() == 7; });\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EDatePicker::valueChanged,status,[status](const "
                     "QVariant &value) { status->setText(value.toList().value(0).toString() + \" / \" + "
                     "value.toList().value(1).toString()); });\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePicker(preview);
            preview->addWidget(picker);
            picker->setMinimumDate(QDate(2026, 1, 1));
            picker->setMaximumDate(QDate(2026, 12, 31));
            picker->setValue("2026-10-10");
            cases.append({tr("DateSelection"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "EDatePicker(preview);\npreview->addWidget(picker);\npicker->setMinimumDate(QDate(2026,1,"
                              "1));\npicker->setMaximumDate(QDate(2026,12,31));\npicker->setValue(\"2026-10-10\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *month = new EDatePicker(preview);
            preview->addWidget(month);
            month->setType("month");
            month->setValue("2026-10");
            auto *year = new EDatePicker(preview);
            preview->addWidget(year);
            year->setType("year");
            year->setValue("2026");
            cases.append(
                {tr("MonthAndYear"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *month = new "
                                   "EDatePicker(preview);\npreview->addWidget(month);\nmonth->setType(\"month\");"
                                   "\nmonth->setValue(\"2026-10\");\nauto *year = new "
                                   "EDatePicker(preview);\npreview->addWidget(year);\nyear->setType(\"year\");\nyear->"
                                   "setValue(\"2026\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePicker(preview);
            preview->addWidget(picker);
            picker->setMinimumDate(QDate(2026, 1, 1));
            picker->setMaximumDate(QDate(2026, 12, 31));
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
            picker->setValue("2026-10-12");
            cases.append({tr("DateConstraints"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "EDatePicker(preview);\npreview->addWidget(picker);\npicker->setMinimumDate(QDate(2026,1,"
                              "1));\npicker->setMaximumDate(QDate(2026,12,31));\npicker->setDisabledDate([](const "
                              "QDate &date) { return date.dayOfWeek() > 5; });\npicker->setValue(\"2026-10-12\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePicker(preview);
            preview->addWidget(picker);
            picker->setShowFooter(true);
            picker->setShowConfirm(true);
            picker->setShowWeekNumber(true);
            cases.append(
                {tr("WeekNumbersAndConfirmation"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "EDatePicker(preview);\npreview->addWidget(picker);\npicker->setShowFooter(true);"
                                   "\npicker->setShowConfirm(true);\npicker->setShowWeekNumber(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EDatePickerPanel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePickerPanel(preview);
            preview->addWidget(picker);
            picker->setType("daterange");
            picker->setMinimumDate(QDate(2026, 1, 1));
            picker->setMaximumDate(QDate(2026, 12, 31));
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; });
            picker->setValue(QVariantList{"2026-10-12", "2026-10-20"});
            auto *types = new ESelect(preview);
            types->setOptions({"date",
                               "week",
                               "month",
                               "year",
                               "dates",
                               "months",
                               "years",
                               "daterange",
                               "monthrange",
                               "yearrange",
                               "quarter",
                               "quarters",
                               "quarterrange"});
            types->setValue("daterange");
            QObject::connect(types,
                             &ESelect::changed,
                             picker,
                             [picker](const QVariant &type)
                             {
                                 picker->setValue(QVariant());
                                 picker->setType(type.toString());
                             });
            preview->addWidget(types);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDatePickerPanel(preview);\npreview->addWidget(picker);\npicker->setType(\"daterange\");\npicker-"
                     ">setMinimumDate(QDate(2026,1,1));\npicker->setMaximumDate(QDate(2026,12,31));\npicker->"
                     "setDisabledDate([](const QDate &date) { return date.dayOfWeek() == 7; "
                     "});\npicker->setValue(QVariantList{\"2026-10-12\", \"2026-10-20\"});\nauto *types = new "
                     "ESelect(preview);\ntypes->setOptions({\"date\",\"week\",\"month\",\"year\",\"dates\",\"months\","
                     "\"years\",\"daterange\",\"monthrange\",\"yearrange\",\"quarter\",\"quarters\",\"quarterrange\"});"
                     "\ntypes->setValue(\"daterange\");\nQObject::connect(types,&ESelect::changed,picker,[picker]("
                     "const QVariant &type) { picker->setValue(QVariant()); picker->setType(type.toString()); "
                     "});\npreview->addWidget(types);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePickerPanel(preview);
            preview->addWidget(picker);
            picker->setType("daterange");
            picker->setView(QDate(2026, 10, 1));
            picker->setCellDelegate(
                [](const QDate &date, bool selected, bool enabled, QWidget *owner) -> QWidget *
                {
                    auto *label = new QLabel(
                        QString::number(date.day()) + (date.day() == 15 ? QStringLiteral(" •") : QString()), owner);
                    label->setAlignment(Qt::AlignCenter);
                    label->setStyleSheet(selected   ? "background:#409eff;color:white;border-radius:4px"
                                         : !enabled ? "background:#d9ecff;color:#337ecc"
                                                    : "color:#909399");
                    return label;
                });
            auto *focus = new EButton(chinese ? QStringLiteral("聚焦日历，使用方向键选择")
                                              : QString("Focus calendar and use arrow keys"),
                                      preview);
            QObject::connect(focus, &EButton::clicked, picker, &EDatePickerPanel::focusCalendar);
            preview->addWidget(focus);
            cases.append({tr("KeyboardNavigationRangePreviewAndCustomCells"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "EDatePickerPanel(preview);\npreview->addWidget(picker);\npicker->setType(\"daterange\");"
                              "\npicker->setView(QDate(2026,10,1));\npicker->setCellDelegate([](const QDate &date, "
                              "bool selected, bool enabled, QWidget *owner) -> QWidget * {\n    auto *label = new "
                              "QLabel(QString::number(date.day()) + (date.day() == 15 ? QStringLiteral(\" •\") : "
                              "QString()),owner);\n    label->setAlignment(Qt::AlignCenter);\n    "
                              "label->setStyleSheet(selected ? \"background:#409eff;color:white;border-radius:4px\" : "
                              "!enabled ? \"background:#d9ecff;color:#337ecc\" : \"color:#909399\");\n    return "
                              "label;\n});\nauto *focus = new EButton(chinese ? "
                              "QStringLiteral(\"聚焦日历，使用方向键选择\") : QString(\"Focus calendar and use arrow "
                              "keys\"),preview);\nQObject::connect(focus,&EButton::clicked,picker,&EDatePickerPanel::"
                              "focusCalendar);\npreview->addWidget(focus);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePickerPanel(preview);
            preview->addWidget(picker);
            picker->setValue("2026-10-10");
            cases.append(
                {tr("StandalonePanel"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDatePickerPanel(preview);\npreview->addWidget(picker);\npicker->setValue(\"2026-10-10\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *month = new EDatePickerPanel(preview);
            preview->addWidget(month);
            month->setType("month");
            month->setValue("2026-10");
            auto *year = new EDatePickerPanel(preview);
            preview->addWidget(year);
            year->setType("year");
            year->setValue("2026");
            cases.append(
                {tr("MonthAndYear"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *month = new "
                                   "EDatePickerPanel(preview);\npreview->addWidget(month);\nmonth->setType(\"month\");"
                                   "\nmonth->setValue(\"2026-10\");\nauto *year = new "
                                   "EDatePickerPanel(preview);\npreview->addWidget(year);\nyear->setType(\"year\");"
                                   "\nyear->setValue(\"2026\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePickerPanel(preview);
            preview->addWidget(picker);
            picker->setMinimumDate(QDate(2026, 1, 1));
            picker->setMaximumDate(QDate(2026, 12, 31));
            picker->setDisabledDate([](const QDate &date) { return date.dayOfWeek() > 5; });
            picker->setValue("2026-10-12");
            cases.append(
                {tr("DateConstraints"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDatePickerPanel(preview);\npreview->addWidget(picker);\npicker->setMinimumDate(QDate(2026,1,1));"
                     "\npicker->setMaximumDate(QDate(2026,12,31));\npicker->setDisabledDate([](const QDate &date) { "
                     "return date.dayOfWeek() > 5; });\npicker->setValue(\"2026-10-12\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDatePickerPanel(preview);
            preview->addWidget(picker);
            picker->setShowFooter(true);
            picker->setShowConfirm(true);
            picker->setShowWeekNumber(true);
            cases.append(
                {tr("WeekNumbersAndConfirmation"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "EDatePickerPanel(preview);\npreview->addWidget(picker);\npicker->setShowFooter("
                                   "true);\npicker->setShowConfirm(true);\npicker->setShowWeekNumber(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ETimePicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimePicker(preview);
            preview->addWidget(picker);
            picker->setIsRange(true);
            picker->setMinimumTime(QTime(8, 0));
            picker->setMaximumTime(QTime(20, 0));
            picker->setValue(QVariantList{"09:00:00", "18:00:00"});
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimePicker(preview);\npreview->addWidget(picker);\npicker->setIsRange(true);"
                                   "\npicker->setMinimumTime(QTime(8,0));\npicker->setMaximumTime(QTime(20,0));"
                                   "\npicker->setValue(QVariantList{\"09:00:00\",\"18:00:00\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimePicker(preview);
            preview->addWidget(picker);
            picker->setIsRange(true);
            picker->setReadOnly(false);
            picker->setArrowControl(false);
            picker->setValue(QVariantList{"09:00:00", "18:00:00"});
            picker->setDisabledHours(
                [](const QString &role, const QVariant &) {
                    return role == "start" ? QList<int>{0, 1, 2, 3, 4, 5, 6, 7, 12, 13}
                                           : QList<int>{0, 1, 2, 3, 4, 5, 6, 7, 8};
                });
            picker->setDisabledMinutes(
                [](int hour, const QString &, const QVariant &) {
                    return hour == 9 ? QList<int>{15, 45} : QList<int>();
                });
            picker->setDisabledSeconds(
                [](int, int minute, const QString &, const QVariant &) {
                    return minute == 30 ? QList<int>{0, 1, 2} : QList<int>();
                });
            cases.append(
                {tr("DisabledTimeChoicesAndRangeRoles"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "ETimePicker(preview);\npreview->addWidget(picker);\npicker->setIsRange(true);\npicker->"
                     "setReadOnly(false);\npicker->setArrowControl(false);\npicker->setValue(QVariantList{\"09:00:00\","
                     "\"18:00:00\"});\npicker->setDisabledHours([](const QString &role,const QVariant &) { return role "
                     "== \"start\" ? QList<int>{0,1,2,3,4,5,6,7,12,13} : QList<int>{0,1,2,3,4,5,6,7,8}; "
                     "});\npicker->setDisabledMinutes([](int hour,const QString &,const QVariant &) { return hour == 9 "
                     "? QList<int>{15,45} : QList<int>(); });\npicker->setDisabledSeconds([](int,int minute,const "
                     "QString &,const QVariant &) { return minute == 30 ? QList<int>{0,1,2} : QList<int>(); });")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimePicker(preview);
            preview->addWidget(picker);
            picker->setValue("09:30:00");
            cases.append({tr("TimeSelection"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "ETimePicker(preview);\npreview->addWidget(picker);\npicker->setValue(\"09:30:00\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimePicker(preview);
            preview->addWidget(picker);
            picker->setIsRange(true);
            picker->setRangePlaceholders(chinese ? QStringLiteral("开始时间") : QString("Start time"),
                                         chinese ? QStringLiteral("结束时间") : QString("End time"));
            picker->setValue(QVariantList{"09:00:00", "18:00:00"});
            cases.append(
                {tr("TimeRanges"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimePicker(preview);\npreview->addWidget(picker);\npicker->setIsRange(true);"
                                   "\npicker->setRangePlaceholders(chinese ? QStringLiteral(\"开始时间\") : "
                                   "QString(\"Start time\"),chinese ? QStringLiteral(\"结束时间\") : QString(\"End "
                                   "time\"));\npicker->setValue(QVariantList{\"09:00:00\",\"18:00:00\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimePicker(preview);
            preview->addWidget(picker);
            picker->setDisabledHours(
                [](const QString &, const QVariant &) {
                    return QList<int>{0, 1, 2, 3, 4, 5, 23};
                });
            picker->setDisabledMinutes(
                [](int hour, const QString &, const QVariant &) {
                    return hour == 6 ? QList<int>{0, 15, 30} : QList<int>();
                });
            picker->setValue("06:20:00");
            cases.append({tr("DisabledTimes"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "ETimePicker(preview);\npreview->addWidget(picker);\npicker->setDisabledHours([](const "
                              "QString &,const QVariant &) { return QList<int>{0,1,2,3,4,5,23}; "
                              "});\npicker->setDisabledMinutes([](int hour,const QString &,const QVariant &) { return "
                              "hour == 6 ? QList<int>{0,15,30} : QList<int>(); });\npicker->setValue(\"06:20:00\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimePicker(preview);
            preview->addWidget(picker);
            picker->setFormat("HH:mm");
            picker->setShowSeconds(false);
            picker->setArrowControl(true);
            cases.append(
                {tr("ArrowControlsAndFormats"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimePicker(preview);\npreview->addWidget(picker);\npicker->setFormat(\"HH:mm\");"
                                   "\npicker->setShowSeconds(false);\npicker->setArrowControl(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EDateTimePicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDateTimePicker(preview);
            preview->addWidget(picker);
            picker->setIsRange(true);
            picker->setMinimumTime(QTime(8, 0));
            picker->setMaximumTime(QTime(20, 0));
            picker->setValue(QVariantList{"2026-10-10 09:00:00", "2026-10-11 18:00:00"});
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "EDateTimePicker(preview);\npreview->addWidget(picker);\npicker->setIsRange(true);"
                                   "\npicker->setMinimumTime(QTime(8,0));\npicker->setMaximumTime(QTime(20,0));"
                                   "\npicker->setValue(QVariantList{\"2026-10-10 09:00:00\",\"2026-10-11 18:00:00\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDateTimePicker(preview);
            preview->addWidget(picker);
            picker->setIsRange(true);
            picker->setReadOnly(false);
            picker->setFormat("DD/MM/YYYY HH:mm");
            picker->setDateFormat("DD/MM/YYYY");
            picker->setTimeFormat("hh:mm A");
            picker->setDefaultValue(QVariantList{QDate(2026, 10, 11), QDate(2026, 11, 11)});
            picker->setDefaultTime(QVariantList{QTime(9, 30), QTime(18, 45)});
            cases.append(
                {tr("DefaultTimesAndDateTimeRanges"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "EDateTimePicker(preview);\npreview->addWidget(picker);\npicker->setIsRange(true);"
                                   "\npicker->setReadOnly(false);\npicker->setFormat(\"DD/MM/YYYY "
                                   "HH:mm\");\npicker->setDateFormat(\"DD/MM/YYYY\");\npicker->setTimeFormat(\"hh:mm "
                                   "A\");\npicker->setDefaultValue(QVariantList{QDate(2026,10,11),QDate(2026,11,11)});"
                                   "\npicker->setDefaultTime(QVariantList{QTime(9,30),QTime(18,45)});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDateTimePicker(preview);
            preview->addWidget(picker);
            picker->setValue("2026-10-10 09:30:00");
            cases.append(
                {tr("DateAndTime"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "EDateTimePicker(preview);\npreview->addWidget(picker);\npicker->setValue(\"2026-10-"
                                   "10 09:30:00\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDateTimePicker(preview);
            preview->addWidget(picker);
            picker->setIsRange(true);
            picker->setRangePlaceholders(chinese ? QStringLiteral("开始时间") : QString("Start time"),
                                         chinese ? QStringLiteral("结束时间") : QString("End time"));
            picker->setValue(QVariantList{"2026-10-10 09:00:00", "2026-10-11 18:00:00"});
            cases.append(
                {tr("TimeRanges"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDateTimePicker(preview);\npreview->addWidget(picker);\npicker->setIsRange(true);\npicker->"
                     "setRangePlaceholders(chinese ? QStringLiteral(\"开始时间\") : QString(\"Start time\"),chinese ? "
                     "QStringLiteral(\"结束时间\") : QString(\"End "
                     "time\"));\npicker->setValue(QVariantList{\"2026-10-10 09:00:00\",\"2026-10-11 18:00:00\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDateTimePicker(preview);
            preview->addWidget(picker);
            picker->setDisabledHours(
                [](const QString &, const QVariant &) {
                    return QList<int>{0, 1, 2, 3, 4, 5, 23};
                });
            picker->setDisabledMinutes(
                [](int hour, const QString &, const QVariant &) {
                    return hour == 6 ? QList<int>{0, 15, 30} : QList<int>();
                });
            picker->setValue("2026-10-10 06:20:00");
            cases.append(
                {tr("DisabledTimes"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EDateTimePicker(preview);\npreview->addWidget(picker);\npicker->setDisabledHours([](const "
                     "QString &,const QVariant &) { return QList<int>{0,1,2,3,4,5,23}; "
                     "});\npicker->setDisabledMinutes([](int hour,const QString &,const QVariant &) { return hour == 6 "
                     "? QList<int>{0,15,30} : QList<int>(); });\npicker->setValue(\"2026-10-10 06:20:00\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EDateTimePicker(preview);
            preview->addWidget(picker);
            picker->setDateFormat("yyyy/MM/dd");
            picker->setTimeFormat("HH:mm");
            picker->setArrowControl(true);
            cases.append({tr("ArrowControlsAndFormats"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "EDateTimePicker(preview);\npreview->addWidget(picker);\npicker->setDateFormat(\"yyyy/MM/"
                              "dd\");\npicker->setTimeFormat(\"HH:mm\");\npicker->setArrowControl(true);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "ETimeSelect")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimeSelect(preview);
            preview->addWidget(picker);
            picker->setRange(QTime(9, 0), QTime(18, 10), 45);
            picker->setIncludeEndTime(true);
            picker->setFormat("h:mm A");
            picker->setEditable(true);
            picker->setValue("09:45");
            cases.append(
                {tr("FixedStepsDisplayFormatAndEndTime"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimeSelect(preview);\npreview->addWidget(picker);\npicker->setRange(QTime(9,0),"
                                   "QTime(18,10),45);\npicker->setIncludeEndTime(true);\npicker->setFormat(\"h:mm "
                                   "A\");\npicker->setEditable(true);\npicker->setValue(\"09:45\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimeSelect(preview);
            preview->addWidget(picker);
            picker->setRange(QTime(8, 30), QTime(18, 30), 30);
            picker->setValue("09:30");
            cases.append(
                {tr("ThirtyMinuteTimeSlots"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimeSelect(preview);\npreview->addWidget(picker);\npicker->setRange(QTime(8,30),"
                                   "QTime(18,30),30);\npicker->setValue(\"09:30\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimeSelect(preview);
            preview->addWidget(picker);
            picker->setRange(QTime(9, 0), QTime(18, 0), 60);
            picker->setValue("10:00");
            cases.append(
                {tr("WorkingHours"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimeSelect(preview);\npreview->addWidget(picker);\npicker->setRange(QTime(9,0),"
                                   "QTime(18,0),60);\npicker->setValue(\"10:00\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimeSelect(preview);
            preview->addWidget(picker);
            picker->setRange(QTime(8, 0), QTime(20, 0), 30);
            picker->setMinimumTime(QTime(9, 0));
            picker->setMaximumTime(QTime(18, 0));
            cases.append({tr("TimeBounds"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                              "ETimeSelect(preview);\npreview->addWidget(picker);\npicker->setRange(QTime(8,0),QTime("
                              "20,0),30);\npicker->setMinimumTime(QTime(9,0));\npicker->setMaximumTime(QTime(18,0));")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new ETimeSelect(preview);
            preview->addWidget(picker);
            picker->setFormat("h:mm A");
            picker->setValue("10:00");
            picker->setEnabled(false);
            cases.append(
                {tr("DisabledFormat"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QLabel>\n\nusing namespace EUI;\nconst bool chinese = "
                                   "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                                   "QLocale(QLocale::Chinese,QLocale::China) : "
                                   "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                                   "ETimeSelect(preview);\npreview->addWidget(picker);\npicker->setFormat(\"h:mm "
                                   "A\");\npicker->setValue(\"10:00\");\npicker->setEnabled(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
