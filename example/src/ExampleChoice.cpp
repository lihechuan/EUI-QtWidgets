#include <QTimer>
#include <type_traits>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

namespace
{
QString choiceLiteral(QString text)
{
    text.replace('\\', "\\\\");
    text.replace('"', "\\\"");
    text.replace('\n', "\\n");
    return "QStringLiteral(\"" + text + "\")";
}

template <typename T> QList<ExampleCase> selectionExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr       = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const bool checkbox = name == "ECheckBox";
    const bool radio    = name == "ERadio";
    const bool button   = std::is_base_of<EButton, T>::value;
    const char *titles[]{"BasicUsage", "SizesAndSelection", "SemanticColors", "DisabledStates", "SelectionBinding"};
    const QStringList sizeNames{"Small", "Medium", "Large"};
    const QStringList styleNames{"Primary", "Success", "Warning"};
    QList<ExampleCase> cases;
    if (checkbox)
    {
        auto *choice = new ECheckBox(tr("ReceiveNotifications"), parent);
        choice->setTrueValue("yes");
        choice->setFalseValue("no");
        choice->setValue("no");
        choice->setBorderVisible(false);
        QString code = "#include <EUI.h>\n\nauto *choice = new EUI::ECheckBox(" + choiceLiteral(choice->text()) +
                       ", parent);\n"
                       "choice->setTrueValue(\"yes\");\nchoice->setFalseValue(\"no\");\nchoice->setValue(\"no\");\n"
                       "choice->setBorderVisible(false);\n";
        cases.append({tr("BasicUsage"), code, choice, tr("MapBooleanChecksToStringsNumbersOrObjects")});
    }
    for (int group = 0; group < 5; ++group)
    {
        auto *column = new EContainer(parent);
        column->setSpacing(16);
        column->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *space = new ESpace(column);
        space->setSize(group == 0 ? radio ? 14 : 12 : 16);
        column->addWidget(space);
        QString code = "#include <EUI.h>\n\nauto *column = new EUI::EContainer(parent);\ncolumn->setSpacing(16);\n"
                       "column->contentLayout()->setContentsMargins(0, 0, 0, 0);\n"
                       "auto *space = new EUI::ESpace(column);\n";
        code += QString("space->setSize(%1);\ncolumn->addWidget(space);\n").arg(group == 0 ? radio ? 14 : 12 : 16);
        const int count = group == 4 ? 1 : group == 3 ? 2 : group == 0 && button ? 2 : 3;
        T *bound        = nullptr;
        for (int i = 0; i < count; ++i)
        {
            auto *choice       = new T(space);
            const QString text = group == 0   ? checkbox ? tr(i == 0   ? "Unchecked"
                                                              : i == 1 ? "Checked"
                                                                       : "WithoutBorder")
                                                : radio  ? tr(i == 0   ? "Default2"
                                                              : i == 1 ? "Small2"
                                                                       : "WithoutBorder")
                                                         : tr(name == "ERadioButton" ? i == 0 ? "Beijing" : "Shanghai"
                                                              : i == 0               ? "OptionOne"
                                                                                     : "OptionTwo")
                                 : group == 3 ? tr("CannotBeChanged")
                                 : group == 4 ? tr("EnableThisOption")
                                              : tr("Option");
            choice->setText(text);
            if (radio || name == "ERadioButton")
                choice->setAutoExclusive(false);
            choice->setObjectName(QString("galleryChoice%1").arg(i));
            code += QString("auto *choice%1 = new EUI::%2(space);\nchoice%1->setText(%3);\n")
                        .arg(i)
                        .arg(name, choiceLiteral(text));
            if (radio || name == "ERadioButton")
                code += QString("choice%1->setAutoExclusive(false);\n").arg(i);
            const bool checked = group == 1 || group == 2 || group == 3 && i == 0 ||
                                 group == 0 && (radio || name == "ERadioButton" ? i == 0 : i > 0);
            choice->setChecked(checked);
            if (checked)
                code += QString("choice%1->setChecked(true);\n").arg(i);
            if (group == 1 || group == 0 && radio && i == 1)
            {
                const int size = group == 1 ? i : 0;
                choice->setSize(ESize(size));
                code += QString("choice%1->setSize(EUI::ESize::%2);\n").arg(i).arg(sizeNames[size]);
            }
            if (group == 2)
            {
                choice->setStyleType(QList<EStyle>{EStyle::Primary, EStyle::Success, EStyle::Warning}[i]);
                code += QString("choice%1->setStyleType(EUI::EStyle::%2);\n").arg(i).arg(styleNames[i]);
            }
            if (group == 3)
            {
                choice->setEnabled(false);
                code += QString("choice%1->setEnabled(false);\n").arg(i);
            }
            if constexpr (std::is_base_of<EButton, T>::value)
            {
                if (group == 0 && name == "ECheckBoxButton" && i == 1)
                {
                    choice->setRadius(8);
                    code += "choice1->setRadius(8);\n";
                }
            }
            else if (group == 0 && i == 2)
            {
                choice->setBorderVisible(false);
                code += "choice2->setBorderVisible(false);\n";
            }
            space->addWidget(choice);
            code += QString("space->addWidget(choice%1);\n").arg(i);
            bound = choice;
        }
        if (radio || name == "ERadioButton")
            for (int i = 0; i < count; ++i)
            {
                space->findChild<QAbstractButton *>(QString("galleryChoice%1").arg(i))->setAutoExclusive(true);
                code += QString("choice%1->setAutoExclusive(true);\n").arg(i);
            }
        if (group == 4)
        {
            auto *status       = new EText(tr("Unchecked"), column);
            const auto refresh = [status, bound, chinese]
            { status->setText(galleryText(bound->isChecked() ? "Checked" : "Unchecked", chinese)); };
            QObject::connect(bound, &QAbstractButton::toggled, status, refresh);
            refresh();
            column->addWidget(status);
            code += "auto *status = new EUI::EText(" + choiceLiteral(tr("Unchecked")) +
                    ", column);\n"
                    "const auto refresh = [choice0, status] { status->setText(choice0->isChecked() ? " +
                    choiceLiteral(tr("Checked")) + " : " + choiceLiteral(tr("Unchecked")) +
                    "); };\n"
                    "QObject::connect(choice0, &QAbstractButton::toggled, status, "
                    "refresh);\nrefresh();\ncolumn->addWidget(status);\n";
        }
        const char *introduction = checkbox                    ? "SizesIndicatorsBordersSemanticStylesAndColors"
                                   : radio                     ? "RadioSizesIndicatorsAndCustomColors"
                                   : name == "ECheckBoxButton" ? "ButtonCheckboxesWithRadiusBordersAndSemantic"
                                                               : "RadioButtons";
        cases.append({tr(titles[group]), code, column, group == 0 ? tr(introduction) : QString(), {}, group == 0});
    }
    {
        auto *column = new EContainer(parent);
        auto *choice = new T(column);
        choice->setText(chinese ? QStringLiteral("业务值") : QString("Business value"));
        auto *status = new EText(column);
        QString code =
            "#include <EUI.h>\n\nusing namespace EUI;\nauto *column = new EContainer(parent);\nauto *choice = new " +
            name + "(column);\nchoice->setText(" + choiceLiteral(choice->text()) +
            ");\nauto *status = new EText(column);\n";
        if constexpr (std::is_same<T, ERadio>::value || std::is_same<T, ERadioButton>::value)
        {
            choice->setValue(42);
            choice->setModelValue(42);
            QObject::connect(
                choice, &T::changed, status, [status](const QVariant &value) { status->setText(value.toString()); });
            status->setText(choice->modelValue().toString());
            code += "choice->setValue(42);\nchoice->setModelValue(42);\nQObject::connect(choice, &" + name +
                    "::changed, status, [status](const QVariant &value) { status->setText(value.toString()); "
                    "});\nstatus->setText(choice->modelValue().toString());\n";
        }
        else
        {
            choice->setTrueValue("yes");
            choice->setFalseValue("no");
            choice->setValue("yes");
            QObject::connect(choice,
                             &T::valueChanged,
                             status,
                             [status](const QVariant &value) { status->setText(value.toString()); });
            status->setText(choice->value().toString());
            code += "choice->setTrueValue(\"yes\");\nchoice->setFalseValue(\"no\");\nchoice->setValue(\"yes\");"
                    "\nQObject::connect(choice, &" +
                    name +
                    "::valueChanged, status, [status](const QVariant &value) { status->setText(value.toString()); "
                    "});\nstatus->setText(choice->value().toString());\n";
        }
        column->addWidget(choice);
        column->addWidget(status);
        code += "column->addWidget(choice);\ncolumn->addWidget(status);\n";
        cases.append({tr("TypedBusinessValues"), code, column, {}, {}, false});
    }
    if constexpr (std::is_same<T, ECheckBox>::value || std::is_same<T, ERadio>::value)
    {
        auto *choice = new T(parent);
        choice->setText(chinese ? QStringLiteral("自定义指示器") : QString("Custom indicator"));
        choice->setColor(QColor("#a855f7"));
        choice->setIndicatorSize(20);
        choice->setChecked(true);
        QString code =
            "#include <EUI.h>\n\nauto *choice = new EUI::" + name + "(parent);\nchoice->setText(" +
            choiceLiteral(choice->text()) +
            ");\nchoice->setColor(QColor(\"#a855f7\"));\nchoice->setIndicatorSize(20);\nchoice->setChecked(true);\n";
        if constexpr (std::is_same<T, ECheckBox>::value)
        {
            choice->setIndicatorRadius(0);
            code += "choice->setIndicatorRadius(0);\n";
        }
        cases.append({tr("CustomIndicators"), code, choice, {}, {}, false});
    }
    return cases;
}

QList<ExampleCase> switchExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"BasicUsage", "BasicUsage", "LabeledSizes", "MappedValues", "LoadingAndDisabled"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *column = new EContainer(parent);
        column->setSpacing(16);
        column->contentLayout()->setContentsMargins(0, 0, 0, 0);
        QString code = "#include <EUI.h>\n#include <QTimer>\n\nauto *column = new EUI::EContainer(parent);\n"
                       "column->setSpacing(16);\ncolumn->contentLayout()->setContentsMargins(0, 0, 0, 0);\n";
        if (group == 0)
        {
            auto *allow = new ECheckBox(tr("AllowChanges"), column);
            allow->setChecked(true);
            allow->setBorderVisible(false);
            column->addWidget(allow);
            auto *toggle = new ESwitch(column);
            toggle->setObjectName("galleryGuardedSwitch");
            toggle->setActiveValue("on");
            toggle->setInactiveValue("off");
            toggle->setValue("off");
            toggle->setActiveColor(QColor("#67c23a"));
            toggle->setInactiveColor(QColor("#909399"));
            toggle->setActiveIcon(int(EIcons::IconType::CHECK));
            toggle->setInactiveIcon(int(EIcons::IconType::XMARK));
            toggle->setActiveText(tr("Enabled2"));
            toggle->setInactiveText(tr("Disabled3"));
            toggle->setAsyncBeforeChange(
                [toggle, allow](std::function<void(bool)> done)
                { QTimer::singleShot(0, toggle, [allow, done] { done(allow->isChecked()); }); });
            column->addWidget(toggle);
            code += "auto *allow = new EUI::ECheckBox(" + choiceLiteral(allow->text()) +
                    ", column);\n"
                    "allow->setChecked(true);\nallow->setBorderVisible(false);\ncolumn->addWidget(allow);\n"
                    "auto *toggle = new "
                    "EUI::ESwitch(column);\ntoggle->setActiveValue(\"on\");\ntoggle->setInactiveValue(\"off\");\n"
                    "toggle->setValue(\"off\");\ntoggle->setActiveColor(QColor(\"#67c23a\"));\ntoggle->"
                    "setInactiveColor(QColor(\"#909399\"));\n"
                    "toggle->setActiveIcon(int(EUI::EIcons::IconType::CHECK));\ntoggle->setInactiveIcon(int(EUI::"
                    "EIcons::IconType::XMARK));\n"
                    "toggle->setActiveText(" +
                    choiceLiteral(tr("Enabled2")) + ");\ntoggle->setInactiveText(" + choiceLiteral(tr("Disabled3")) +
                    ");\n"
                    "toggle->setAsyncBeforeChange([toggle, allow](std::function<void(bool)> done) {\n"
                    "    QTimer::singleShot(0, toggle, [allow, done] { done(allow->isChecked()); "
                    "});\n});\ncolumn->addWidget(toggle);\n";
        }
        else
        {
            auto *space = new ESpace(column);
            space->setSize(group == 1 ? 20 : 16);
            column->addWidget(space);
            code += QString("auto *space = new EUI::ESpace(column);\nspace->setSize(%1);\ncolumn->addWidget(space);\n")
                        .arg(group == 1 ? 20 : 16);
            const int count = group == 2 ? 3 : group == 3 ? 1 : 2;
            for (int i = 0; i < count; ++i)
            {
                auto *toggle = new ESwitch(space);
                toggle->setChecked(group >= 3 || group == 1 && i == 1);
                code += QString("auto *toggle%1 = new EUI::ESwitch(space);\ntoggle%1->setChecked(%2);\n")
                            .arg(i)
                            .arg(toggle->isChecked() ? "true" : "false");
                if (group == 1)
                {
                    toggle->setText(tr(i == 0 ? "Default2" : "Enabled2"));
                    code += QString("toggle%1->setText(%2);\n").arg(i).arg(choiceLiteral(toggle->text()));
                }
                if (group == 2)
                {
                    toggle->setSize(ESize(i));
                    toggle->setActiveText(tr("On"));
                    toggle->setInactiveText(tr("Close"));
                    code += QString("toggle%1->setSize(EUI::ESize::%2);\ntoggle%1->setActiveText(%3);\ntoggle%1->"
                                    "setInactiveText(%4);\n")
                                .arg(i)
                                .arg(QStringList{"Small", "Medium", "Large"}[i],
                                     choiceLiteral(tr("On")),
                                     choiceLiteral(tr("Close")));
                }
                if (group == 3)
                {
                    toggle->setActiveValue("enabled");
                    toggle->setInactiveValue("paused");
                    auto *status = new EText(toggle->value().toString(), column);
                    QObject::connect(toggle,
                                     &ESwitch::valueChanged,
                                     status,
                                     [status](const QVariant &value) { status->setText(value.toString()); });
                    column->addWidget(status);
                    code += "toggle0->setActiveValue(\"enabled\");\ntoggle0->setInactiveValue(\"paused\");\n"
                            "auto *status = new EUI::EText(toggle0->value().toString(), column);\n"
                            "QObject::connect(toggle0, &EUI::ESwitch::valueChanged, status, [status](const QVariant "
                            "&value) { status->setText(value.toString()); });\n"
                            "column->addWidget(status);\n";
                }
                if (group == 4)
                {
                    toggle->setLoading(i == 0);
                    toggle->setEnabled(i == 0);
                    code += QString("toggle%1->setLoading(%2);\ntoggle%1->setEnabled(%2);\n")
                                .arg(i)
                                .arg(i == 0 ? "true" : "false");
                }
                space->addWidget(toggle);
                code += QString("space->addWidget(toggle%1);\n").arg(i);
            }
        }
        cases.append({tr(titles[group]),
                      code,
                      column,
                      group == 0   ? tr("SynchronousOrAsynchronousGuardsRunBeforeAChange")
                      : group == 1 ? tr("IconsOrientationSizesColorsAndAccessibleNames")
                                   : QString(),
                      {},
                      group < 2});
    }
    return cases;
}

QList<ExampleCase> themeSwitchExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"BasicUsage", "ThemeStatus", "CustomTrackColors", "InstantTransition", "DisabledToggle"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *column = new EContainer(parent);
        column->setSpacing(16);
        column->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *row = new ESpace(column);
        row->setSize(24);
        column->addWidget(row);
        QString code = "#include <EUI.h>\n\nauto *column = new EUI::EContainer(parent);\ncolumn->setSpacing(16);\n"
                       "column->contentLayout()->setContentsMargins(0, 0, 0, 0);\n"
                       "auto *row = new EUI::ESpace(column);\nrow->setSize(24);\ncolumn->addWidget(row);\n";
        for (int i = 0; i < (group == 0 ? 2 : 1); ++i)
        {
            auto *toggle = new EThemeSwitch(row);
            toggle->setObjectName(QString("galleryThemeSwitch%1").arg(i));
            const auto variable = QString("toggle%1").arg(i);
            code += QString("auto *%1 = new EUI::EThemeSwitch(row);\nrow->addWidget(%1);\n").arg(variable);
            if (group == 0 && i == 1 || group == 2)
            {
                const QStringList colors =
                    group == 2 ? QStringList{"#DCEBFF", "#409eff", "#173958", "#409eff", "#FFFFFF", "#C3DEF4"}
                               : QStringList{"#ffffff", "#141414", "#282828", "#e6a23c", "#ffffff", "#f5f7fa"};
                toggle->setDarkIconColor(QColor(colors[0]));
                toggle->setDarkThumbColor(QColor(colors[1]));
                toggle->setDarkTrackColor(QColor(colors[2]));
                toggle->setLightIconColor(QColor(colors[3]));
                toggle->setLightThumbColor(QColor(colors[4]));
                toggle->setLightTrackColor(QColor(colors[5]));
                const QStringList setters{"setDarkIconColor",
                                          "setDarkThumbColor",
                                          "setDarkTrackColor",
                                          "setLightIconColor",
                                          "setLightThumbColor",
                                          "setLightTrackColor"};
                for (int color = 0; color < colors.size(); ++color)
                    code += variable + "->" + setters[color] + "(QColor(\"" + colors[color] + "\"));\n";
                if (group == 0)
                {
                    toggle->setDarkBorderColor(QColor("#6c6e72"));
                    toggle->setLightBorderColor(QColor("#dcdfe6"));
                    code += variable + "->setDarkBorderColor(QColor(\"#6c6e72\"));\n" + variable +
                            "->setLightBorderColor(QColor(\"#dcdfe6\"));\n";
                }
            }
            if (group == 1 || group == 3)
            {
                toggle->setDuration(group == 1 ? 250 : 0);
                toggle->setTransitionDuration(group == 1 ? 300 : 0);
                code += QString("%1->setDuration(%2);\n%1->setTransitionDuration(%3);\n")
                            .arg(variable)
                            .arg(toggle->duration())
                            .arg(toggle->transitionDuration());
            }
            if (group == 4)
            {
                toggle->setEnabled(false);
                code += variable + "->setEnabled(false);\n";
            }
            row->addWidget(toggle);
        }
        if (group < 2)
        {
            auto *status       = new EText(column);
            const auto refresh = [status, group, chinese]
            {
                status->setText(
                    group == 0
                        ? galleryText("CurrentDarkMode1", chinese).arg(ETheme::instance()->dark() ? "1" : "0")
                        : galleryText(ETheme::instance()->dark() ? "DarkTheme" : "LightTheme", chinese));
            };
            QObject::connect(ETheme::instance(), &ETheme::changed, status, refresh);
            refresh();
            if (group == 0)
                status->setColor(ETheme::instance()->text());
            if (group == 0)
                row->addWidget(status);
            else
                column->addWidget(status);
            code += "auto *status = new EUI::EText(column);\nconst auto refresh = [status] { status->setText(" +
                    (group == 0 ? choiceLiteral(tr("CurrentDarkMode1")) +
                                      ".arg(EUI::ETheme::instance()->dark() ? \"1\" : \"0\")"
                                : "EUI::ETheme::instance()->dark() ? " + choiceLiteral(tr("DarkTheme")) + " : " +
                                      choiceLiteral(tr("LightTheme"))) +
                    "); };\n" + (group == 0 ? "status->setColor(EUI::ETheme::instance()->text());\n" : "") + "QObject::connect(EUI::ETheme::instance(), &EUI::ETheme::changed, status, "
                    "refresh);\nrefresh();\n" +
                    (group == 0 ? "row" : "column") + "->addWidget(status);\n";
        }
        cases.append({tr(titles[group]),
                      code,
                      column,
                      group == 0 ? tr("ThemeTransitionsSizesAndThumbTrackBorder") : QString(),
                      {},
                      group == 0});
    }
    return cases;
}
}

QList<ExampleCase> choiceExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name == "ERadio")
        return selectionExamples<ERadio>(name, chinese, parent);
    if (name == "ECheckBox")
        return selectionExamples<ECheckBox>(name, chinese, parent);
    if (name == "ERadioButton")
        return selectionExamples<ERadioButton>(name, chinese, parent);
    if (name == "ECheckBoxButton")
        return selectionExamples<ECheckBoxButton>(name, chinese, parent);
    if (name == "ESwitch")
        return switchExamples(chinese, parent);
    if (name == "EThemeSwitch")
        return themeSwitchExamples(chinese, parent);
    return {};
}
