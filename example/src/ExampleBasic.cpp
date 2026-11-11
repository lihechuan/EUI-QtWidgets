#include <QVBoxLayout>
#include <QGraphicsOpacityEffect>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

namespace
{
QList<ExampleCase> rectangleExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr       = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const bool advanced = name == "EAdvancedRectangle";
    const char *basicTitles[]{"BasicUsage", "CornerShapes", "OutlineWeights", "GradientSurface", "ContentSurface"};
    const char *advancedTitles[]{
        "BasicUsage", "IndependentCorners", "BorderPatterns", "CustomDashPattern", "AsymmetricSurface"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *space = new ESpace(parent);
        space->setSize(group == 0 ? 18 : 16);
        QString code    = "#include <EUI.h>\n\nauto *space = new EUI::ESpace(parent);\n";
        const int count = group < 3 ? 3 : 1;
        for (int i = 0; i < count; ++i)
        {
            auto *shape      = advanced ? new EAdvancedRectangle(space) : new ERectangle(space);
            const int width  = group == 0   ? advanced ? i == 2 ? 170 : 140
                                              : i == 2 ? 150
                                                       : 120
                               : group < 3  ? 100
                               : group == 4 ? 240
                               : advanced   ? 280
                                            : 420;
            const int height = group == 0 ? advanced ? 78 : 64 : group < 3 ? 72 : group == 4 ? 96 : advanced ? 80 : 100;
            shape->setFixedSize(width, height);
            const auto color = group == 4                             ? QColor("#173958")
                               : group == 2 || advanced && group == 3 ? QColor(Qt::transparent)
                               : group == 0 && i == 1 && !advanced    ? QColor(Qt::transparent)
                               : group == 0 && i == 1                 ? QColor("#67c23a")
                               : group == 0 && i == 2                 ? QColor("#e6a23c")
                                                                      : QColor("#409eff");
            shape->setColor(color);
            if (!advanced && group == 0 && i == 2)
            {
                auto *opacity = new QGraphicsOpacityEffect(shape);
                opacity->setOpacity(.86);
                shape->setGraphicsEffect(opacity);
            }
            const int radius = group == 0                 ? i == 0   ? 8
                                                            : i == 1 ? 20
                                                                     : 12
                               : group == 1               ? QList<int>{0, 12, 36}[i]
                               : group == 4 || group == 3 ? 16
                                                          : 12;
            shape->setRadius(radius);
            code += QString("\nauto *shape%1 = new EUI::%2(space);\nshape%1->setFixedSize(%3, %4);\n"
                            "shape%1->setRadius(%5);\nshape%1->setColor(QColor(\"%6\"));\n")
                        .arg(i)
                        .arg(name)
                        .arg(width)
                        .arg(height)
                        .arg(radius)
                        .arg(color.alpha() == 0 ? "transparent" : color.name());
            if (!advanced && group == 0 && i == 2)
                code +=
                    "auto *opacity = new "
                    "QGraphicsOpacityEffect(shape2);\nopacity->setOpacity(.86);\nshape2->setGraphicsEffect(opacity);\n";
            if (group == 2 || group == 0 && i > 0 || advanced && group == 3)
            {
                const int borderWidth = group == 2 ? advanced ? 2 : QList<int>{1, 2, 4}[i] : group == 3 ? 3 : i + 1;
                const auto border     = group == 3 || group == 0 && i == 2 ? QColor("#e6a23c") : QColor("#67c23a");
                shape->setBorderWidth(borderWidth);
                shape->setBorderColor(border);
                code += QString("shape%1->setBorderWidth(%2);\nshape%1->setBorderColor(QColor(\"%3\"));\n")
                            .arg(i)
                            .arg(borderWidth)
                            .arg(border.name());
            }
            if (group == 3 && !advanced)
            {
                shape->setGradient(QColor("#409eff"), QColor("#67c23a"));
                code += "shape0->setGradient(QColor(\"#409eff\"), QColor(\"#67c23a\"));\n";
            }
            if (advanced)
            {
                auto *rectangle = static_cast<EAdvancedRectangle *>(shape);
                const QList<QList<int>> radii =
                    group == 0   ? QList<QList<int>>{{28, 4, 28, 4}, {6, 28, 6, 28}, {30, 8, 30, 8}}
                    : group == 1 ? QList<QList<int>>{{0, 24, 0, 24}, {24, 0, 24, 0}, {24, 24, 4, 4}}
                    : group == 4 ? QList<QList<int>>{{28, 6, 28, 6}}
                                 : QList<QList<int>>{{radius, radius, radius, radius}};
                const auto corners = radii[qMin(i, radii.size() - 1)];
                rectangle->setRadius(corners);
                code += QString("shape%1->setRadius(QList<int>{%2, %3, %4, %5});\n")
                            .arg(i)
                            .arg(corners[0])
                            .arg(corners[1])
                            .arg(corners[2])
                            .arg(corners[3]);
                if (group == 2)
                {
                    const auto style = QList<Qt::PenStyle>{Qt::SolidLine, Qt::DashLine, Qt::DotLine}[i];
                    rectangle->setBorderStyle(style);
                    code += QString("shape%1->setBorderStyle(Qt::%2);\n")
                                .arg(i)
                                .arg(i == 0   ? "SolidLine"
                                     : i == 1 ? "DashLine"
                                              : "DotLine");
                }
                if (group == 3 || group == 0 && i == 2)
                {
                    rectangle->setBorderStyle(group == 3 ? Qt::CustomDashLine : Qt::DashLine);
                    rectangle->setDashPattern(group == 3 ? QVector<qreal>{6, 2, 1, 2} : QVector<qreal>{4, 2});
                    code += QString("shape%1->setBorderStyle(Qt::%2);\nshape%1->setDashPattern(QVector<qreal>{%3});\n")
                                .arg(i)
                                .arg(group == 3 ? "CustomDashLine" : "DashLine", group == 3 ? "6, 2, 1, 2" : "4, 2");
                }
            }
            if (group == 4)
            {
                auto *layout = new QVBoxLayout(shape);
                auto *label  = new EText(tr(advanced ? "PanelLabel" : "WorkspaceLabel"), shape);
                label->setColor(QColor("#e7f0ff"));
                label->setAlignment(Qt::AlignCenter);
                layout->addWidget(label);
                code += QString("auto *layout = new QVBoxLayout(shape0);\nauto *label = new "
                                "EUI::EText(QStringLiteral(\"%1\"), shape0);\n"
                                "label->setColor(QColor(\"#e7f0ff\"));\nlabel->setAlignment(Qt::AlignCenter);\nlayout->"
                                "addWidget(label);\n")
                            .arg(label->text());
                code = "#include <QVBoxLayout>\n" + code;
            }
            space->addWidget(shape);
            code += QString("space->addWidget(shape%1);\n").arg(i);
        }
        if (!advanced && group == 0)
            code = "#include <QGraphicsOpacityEffect>\n" + code;
        cases.append(
            {tr(advanced ? advancedTitles[group] : basicTitles[group]),
             code,
             space,
             group == 0 ? tr(advanced ? "SetEachCornerRadiusSolidOrDashed" : "ThemeAwareRectanglesWithRadiusBorderAnd")
                        : QString(),
             {},
             group == 0});
    }
    return cases;
}

QList<ExampleCase> textButtonExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"BasicUsage", "Sizes", "IconActions", "DisabledAndHighlighted", "RoundedActions"};
    const QStringList styleNames{"Default", "Primary", "Success", "Info", "Warning", "Danger"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *content = new EContainer(parent);
        content->setSpacing(18);
        content->contentLayout()->setContentsMargins(0, 0, 0, 0);
        QString code   = "#include <EUI.h>\n\nauto *content = new EUI::EContainer(parent);\n"
                         "content->contentLayout()->setContentsMargins(0, 0, 0, 0);\ncontent->setSpacing(18);\n";
        const int rows = group == 0 ? 3 : 1;
        for (int rowIndex = 0; rowIndex < rows; ++rowIndex)
        {
            if (group == 0)
            {
                const auto title = tr(rowIndex == 0   ? "BasicTextButton"
                                      : rowIndex == 1 ? "BackgroundColorAlwaysOn"
                                                      : "DisabledTextButton");
                auto *heading    = new EText(title, content);
                heading->setProperty("galleryRegular", true);
                content->addWidget(heading);
                code += QString("auto *heading%1 = new EUI::EText(QStringLiteral(\"%2\"), content);\n"
                                "heading%1->setColor(EUI::ETheme::instance()->text());\n"
                                "content->addWidget(heading%1);\n")
                            .arg(rowIndex)
                            .arg(title);
            }
            auto *row = new ESpace(content);
            row->setSize(group == 0 ? 12 : 16);
            content->addWidget(row);
            code +=
                QString("auto *row%1 = new EUI::ESpace(content);\nrow%1->setSize(%2);\ncontent->addWidget(row%1);\n")
                    .arg(rowIndex)
                    .arg(group == 0 ? 12 : 16);
            const int count = group == 0 ? 6 : group == 3 ? 2 : 3;
            for (int i = 0; i < count; ++i)
            {
                const int style = group == 0                 ? i
                                  : group == 1 || group == 3 ? 1
                                  : group == 4               ? QList<int>{2, 4, 5}[i]
                                                             : 0;
                const auto text = group == 0 ? tr(styleNames[i].toLatin1().constData())
                                             : tr(group == 1   ? "CoreSampleDetails"
                                                  : group == 2 ? "Action"
                                                  : group == 3 ? "ProjectActions"
                                                               : "Status");
                auto *button    = new ETextButton(text, row);
                button->setStyleType(EStyle(style));
                button->setBg(rowIndex == 1 || group >= 3);
                if (group == 0 && rowIndex == 2)
                    button->setEnabled(false);
                button->setRound(group == 4);
                if (group == 1)
                    button->setSize(ESize(i));
                if (group == 2)
                {
                    button->setLeftIcon(true);
                    button->setIconSource(QList<int>{
                        int(EIcons::IconType::PENCIL), int(EIcons::IconType::CHECK), int(EIcons::IconType::DELETE)}[i]);
                }
                if (group == 3)
                    button->setEnabled(i == 0);
                row->addWidget(button);
                const auto variable = QString("button%1%2").arg(rowIndex).arg(i);
                code += QString("auto *%1 = new EUI::ETextButton(QStringLiteral(\"%2\"), row%3);\n"
                                "%1->setStyleType(EUI::EStyle::%4);\n")
                            .arg(variable, text)
                            .arg(rowIndex)
                            .arg(styleNames[style]);
                if (rowIndex == 1 || group >= 3)
                    code += variable + "->setBg(true);\n";
                if (group == 1)
                    code += variable + "->setSize(EUI::ESize::" + QStringList{"Small", "Medium", "Large"}[i] + ");\n";
                if (group == 2)
                    code +=
                        variable + "->setLeftIcon(true);\n" + variable +
                        "->setIconSource(int(EUI::EIcons::IconType::" + QStringList{"PENCIL", "CHECK", "DELETE"}[i] +
                        "));\n";
                if (group == 3 && i == 1 || group == 0 && rowIndex == 2)
                    code += variable + "->setEnabled(false);\n";
                if (group == 4)
                    code += variable + "->setRound(true);\n";
                code += QString("row%1->addWidget(%2);\n").arg(rowIndex).arg(variable);
            }
        }
        cases.append({tr(titles[group]),
                      code,
                      content,
                      group == 0 ? tr("TextButtonsWithoutBordersOrBackgrounds") : QString(),
                      {},
                      group == 0});
    }
    return cases;
}
}

QList<ExampleCase> basicExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name == "ETextButton")
        return textButtonExamples(chinese, parent);
    if (name == "ERectangle" || name == "EAdvancedRectangle")
        return rectangleExamples(name, chinese, parent);
    return {};
}
