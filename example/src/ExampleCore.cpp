#include <QAction>
#include <QPixmap>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QGraphicsOpacityEffect>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

namespace
{
QString coreLiteral(QString text)
{
    text.replace('\\', "\\\\");
    text.replace('"', "\\\"");
    text.replace('\n', "\\n");
    return "QStringLiteral(\"" + text + "\")";
}

QList<ExampleCase> floatButtonExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"CoreFloatButtonBasic",
                         "CoreFloatButtonSquare",
                         "CoreFloatButtonBadge",
                         "CoreFloatButtonStatus",
                         "CoreFloatButtonDisabled"};
    const QStringList icons{"PLUS", "CHECK", "BELL", "CHECK", "PLUS"};
    const QList<int> glyphs{int(EIcons::IconType::PLUS),
                            int(EIcons::IconType::CHECK),
                            int(EIcons::IconType::BELL),
                            int(EIcons::IconType::CHECK),
                            int(EIcons::IconType::PLUS)};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *content = new QWidget(parent);
        content->setFixedHeight(96);
        auto *layout = new QVBoxLayout(content);
        auto *button = new EFloatButton(content);
        button->setObjectName("galleryFloatButton");
        button->setIconSource(glyphs[group]);
        button->setLeftIcon(group != 1);
        layout->addWidget(button, 0, Qt::AlignCenter);
        QString code = "#include <EUI.h>\n#include <QVBoxLayout>\n\nauto *content = new QWidget(parent);\n"
                       "content->setFixedHeight(96);\nauto *layout = new QVBoxLayout(content);\n"
                       "auto *button = new EUI::EFloatButton(content);\nbutton->setLeftIcon(%1);\n";
        code = code.arg(group != 1 ? "true" : "false");
        code += "button->setIconSource(int(EUI::EIcons::IconType::" + icons[group] + "));\n";
        if (group == 0 || group == 2)
        {
            const auto tooltip = tr(group == 0 ? "CoreSampleDetails" : "CoreSampleNotify");
            button->setToolTip(tooltip);
            code += "button->setToolTip(" + coreLiteral(tooltip) + ");\n";
        }
        if (group == 1)
        {
            button->setShape("square");
            button->setText(tr("CoreSampleSave"));
            code += "button->setShape(\"square\");\nbutton->setText(" + coreLiteral(button->text()) + ");\n";
        }
        if (group == 2)
        {
            button->setBadge(QVariantMap{{"value", 12}});
            code += "button->setBadge(QVariantMap{{\"value\", 12}});\n";
        }
        if (group == 3)
        {
            button->setStyleType(EStyle::Success);
            code += "button->setStyleType(EUI::EStyle::Success);\n";
        }
        if (group == 4)
        {
            button->setEnabled(false);
            code += "button->setEnabled(false);\n";
        }
        code += "layout->addWidget(button, 0, Qt::AlignCenter);\n";
        cases.append(
            {tr(titles[group]), code, content, {}, tr((QString(titles[group]) + "Description").toLatin1()), false});
    }
    return cases;
}

QList<ExampleCase> fieldsetExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *fieldset = new EFieldset(parent);
        fieldset->setObjectName("galleryFieldset");
        fieldset->setFixedWidth(360);
        fieldset->setTitle(tr("DemoAccount"));
        auto *column = new EContainer(fieldset);
        column->contentLayout()->setContentsMargins(0, 0, 0, 0);
        column->setSpacing(12);
        QString code = "#include <EUI.h>\n\nauto *fieldset = new EUI::EFieldset(parent);\n"
                       "fieldset->setFixedWidth(360);\nfieldset->setTitle(" +
                       coreLiteral(tr("DemoAccount")) +
                       ");\n"
                       "auto *column = new EUI::EContainer(fieldset);\n"
                       "column->contentLayout()->setContentsMargins(0, 0, 0, 0);\ncolumn->setSpacing(12);\n";
        const QStringList placeholders{tr("Name2"), tr("Email")};
        for (int i = 0; i < 2; ++i)
        {
            auto *input = new EInput(column);
            input->setPlaceholderText(placeholders[i]);
            column->addWidget(input);
            code += QString("auto *input%1 = new EUI::EInput(column);\ninput%1->setPlaceholderText(%2);\n"
                            "column->addWidget(input%1);\n")
                        .arg(i)
                        .arg(coreLiteral(placeholders[i]));
        }
        fieldset->setContent(column);
        code += "fieldset->setContent(column);\n";
        if (group == 1 || group == 2)
        {
            fieldset->setToggleable(true);
            code += "fieldset->setToggleable(true);\n";
        }
        if (group == 2)
        {
            fieldset->setCollapsed(true);
            code += "fieldset->setCollapsed(true);\n";
        }
        if (group == 3)
        {
            fieldset->layout()->setContentsMargins(10, 28, 10, 10);
            code += "fieldset->layout()->setContentsMargins(10, 28, 10, 10);\n";
        }
        if (group == 4)
        {
            fieldset->setEnabled(false);
            code += "fieldset->setEnabled(false);\n";
        }
        cases.append({tr(QString("PrimeFieldsetCase%1").arg(group + 1).toLatin1()), code, fieldset, {}, {}, false});
    }
    return cases;
}

QList<ExampleCase> focusTrapExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *column = new EContainer(parent);
        column->setFixedWidth(420);
        column->setSpacing(16);
        column->contentLayout()->setContentsMargins(0, 0, 0, 0);
        QString code      = "#include <EUI.h>\n\nauto *column = new EUI::EContainer(parent);\n"
                            "column->setFixedWidth(420);\ncolumn->setSpacing(16);\n"
                            "column->contentLayout()->setContentsMargins(0, 0, 0, 0);\n";
        const int regions = group == 4 ? 2 : 1;
        for (int i = 0; i < regions; ++i)
        {
            auto *trap = new EFocusTrap(column);
            trap->setObjectName(QString("galleryFocusRegion%1").arg(i));
            trap->setFixedHeight(group == 4 ? 50 : 110);
            trap->contentLayout()->setAlignment(Qt::AlignTop);
            trap->contentLayout()->setContentsMargins(0, 0, 0, 0);
            trap->setSpacing(10);
            column->addWidget(trap);
            const auto variable = QString("trap%1").arg(i);
            code += QString("auto *%1 = new EUI::EFocusTrap(column);\n%1->setFixedHeight(%2);\n"
                            "%1->setSpacing(10);\n%1->contentLayout()->setContentsMargins(0, 0, 0, 0);\n%1->contentLayout()->setAlignment(Qt::AlignTop);\n"
                            "column->addWidget(%1);\n")
                        .arg(variable)
                        .arg(group == 4 ? 50 : 110);
            if (group == 2)
            {
                trap->setActive(false);
                code += variable + "->setActive(false);\n";
            }
            if (group == 3)
            {
                trap->setEnabled(false);
                code += variable + "->setEnabled(false);\n";
            }
            if (group < 4)
            {
                const auto label =
                    group == 1 ? QStringLiteral("Shift+Tab: move backwards") : QStringLiteral("Tab / Shift+Tab");
                trap->addWidget(new EText(label, trap));
                code += variable + "->addWidget(new EUI::EText(" + coreLiteral(label) + ", " + variable + "));\n";
            }
            auto *row = new ESpace(trap);
            row->contentLayout()->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            row->setWrap(false);
            row->setSize(group == 4 ? 12 : 10);
            auto *input = new EInput(row);
            input->setFixedWidth(180);
            input->setPlaceholderText(group == 4 ? i == 0 ? "First region" : "Second region" : tr("DemoFocusHere"));
            row->addWidget(input);
            const auto rowName   = QString("row%1").arg(i);
            const auto inputName = QString("input%1").arg(i);
            code += QString("auto *%1 = new EUI::ESpace(%2);\n%1->contentLayout()->setAlignment(Qt::AlignLeft | Qt::AlignTop);\n%1->setWrap(false);\n%1->setSize(%3);\n"
                            "auto *%4 = new EUI::EInput(%1);\n%4->setFixedWidth(180);\n"
                            "%4->setPlaceholderText(%5);\n%1->addWidget(%4);\n")
                        .arg(rowName, variable)
                        .arg(group == 4 ? 12 : 10)
                        .arg(inputName, coreLiteral(input->placeholderText()));
            const QStringList labels =
                group == 4 ? QStringList{i == 0 ? "First region action" : "Second region action"}
                           : QStringList{group == 1 ? QStringLiteral("Previous") : tr("Next"), tr("DemoLast")};
            for (const auto &label : labels)
            {
                row->addWidget(new EButton(label, row));
                code += rowName + "->addWidget(new EUI::EButton(" + coreLiteral(label) + ", " + rowName + "));\n";
            }
            trap->addWidget(row);
            code += variable + "->addWidget(" + rowName + ");\n";
        }
        cases.append({tr(QString("PrimeFocusTrapCase%1").arg(group + 1).toLatin1()), code, column, {}, {}, false});
    }
    return cases;
}

QList<ExampleCase> flexExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"CoreFlexBasic", "CoreFlexJustify", "CoreFlexWrap", "CoreFlexVertical", "CoreFlexElastic"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *flex = new EFlex(parent);
        flex->setObjectName("galleryFlex");
        flex->setFixedHeight(200);
        const QSize gap = group == 2 ? QSize(12, 16) : group == 0 ? QSize(16, 16) : QSize(12, 12);
        flex->setGap(gap);
        flex->setAlign(group == 4 ? "stretch" : group > 1 ? "start" : "center");
        QString code = "#include <EUI.h>\n#include <QGraphicsOpacityEffect>\n\nauto *flex = new EUI::EFlex(parent);\n"
                       "flex->setFixedHeight(200);\n";
        code += QString("flex->setGap(QSize(%1, %2));\nflex->setAlign(\"%3\");\n")
                    .arg(gap.width())
                    .arg(gap.height())
                    .arg(flex->align());
        if (group == 1 || group == 3)
        {
            flex->setJustify("space-between");
            code += "flex->setJustify(\"space-between\");\n";
        }
        if (group == 2)
        {
            flex->setWrap(true);
            code += "flex->setWrap(true);\n";
        }
        if (group == 3)
        {
            flex->setReverse(true);
            flex->setOrientation(Qt::Vertical);
            code += "flex->setReverse(true);\nflex->setOrientation(Qt::Vertical);\n";
        }
        const int count = group == 4 ? 2 : group == 2 ? 6 : 3;
        for (int i = 0; i < count; ++i)
        {
            EFlexItem *item = nullptr;
            if (group == 4)
            {
                item = new EFlexItem(flex);
                item->setGrow(i + 1);
                item->setBasis(80);
                if (i == 0)
                    item->setMinSize(40);
                else
                    item->setMaxSize(340);
                flex->addWidget(item);
                code += QString("auto *item%1 = new EUI::EFlexItem(flex);\nitem%1->setGrow(%2);\n"
                                "item%1->setBasis(80);\nitem%1->%3;\nflex->addWidget(item%1);\n")
                            .arg(i)
                            .arg(i + 1)
                            .arg(i == 0 ? "setMinSize(40)" : "setMaxSize(340)");
            }
            auto *rectangle = new ERectangle(item ? static_cast<QWidget *>(item) : flex);
            rectangle->setRadius(6);
            const auto refresh = [rectangle] { rectangle->setColor(EControlStyle::seed(int(EStyle::Primary))); };
            QObject::connect(ETheme::instance(), &ETheme::changed, rectangle, refresh);
            refresh();
            const qreal opacity      = group == 4 ? i == 0 ? 1 : .65 : QList<qreal>{1, .75, .5}[i % 3];
            const auto rectangleName = QString("rectangle%1").arg(i);
            code +=
                QString("auto *%1 = new EUI::ERectangle(%2);\n%1->setRadius(6);\n%1->setColor(QColor(\"#409eff\"));\n")
                    .arg(rectangleName, group == 4 ? QString("item%1").arg(i) : "flex");
            if (opacity < 1)
            {
                auto *effect = new QGraphicsOpacityEffect(rectangle);
                effect->setOpacity(opacity);
                rectangle->setGraphicsEffect(effect);
                code += QString("auto *opacity%1 = new QGraphicsOpacityEffect(%2);\nopacity%1->setOpacity(%3);\n"
                                "%2->setGraphicsEffect(opacity%1);\n")
                            .arg(i)
                            .arg(rectangleName)
                            .arg(opacity);
            }
            if (item)
            {
                item->addWidget(rectangle);
                code += QString("item%1->addWidget(%2);\n").arg(i).arg(rectangleName);
            }
            else
            {
                rectangle->setFixedSize(92, QList<int>{32, 48, 64}[i % 3]);
                flex->addWidget(rectangle);
                code += QString("%1->setFixedSize(92, %2);\nflex->addWidget(%1);\n")
                            .arg(rectangleName)
                            .arg(rectangle->height());
            }
        }
        cases.append(
            {tr(titles[group]), code, flex, {}, tr((QString(titles[group]) + "Description").toLatin1()), false});
    }
    return cases;
}

QList<ExampleCase> toolbarExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"ToolbarActionsExample", "ToolbarOverflowExample", "ToolbarCheckedExample", "ToolbarIconsExample", "ToolbarNativeExample"};
    const QStringList texts{tr("DesktopOpen"), tr("DesktopSave"), tr("DesktopCopy")};
    const QStringList glyphNames{"FOLDER", "COPY", "COPY"};
    const QList<int> glyphs{int(EIcons::IconType::FOLDER), int(EIcons::IconType::COPY), int(EIcons::IconType::COPY)};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *toolbar = new EToolBar(parent);
        toolbar->setObjectName("galleryToolbar");
        toolbar->setFixedWidth(group == 1 ? 150 : 420);
        toolbar->setShowText(group != 3);
        QVariantList model;
        QString code = "#include <EUI.h>\n#include <QAction>\n\nauto *toolbar = new EUI::EToolBar(parent);\n";
        code += QString("toolbar->setFixedWidth(%1);\ntoolbar->setShowText(%2);\nQVariantList model;\n")
                    .arg(group == 1 ? 150 : 420).arg(group != 3 ? "true" : "false");
        if (group == 4)
        {
            auto *action = new QAction(tr("DesktopSave"), toolbar);
            action->setObjectName("galleryToolbarAction0");
            action->setCheckable(true);
            model.append(QVariantMap{{"action", QVariant::fromValue<QObject *>(action)}});
            code += "auto *action = new QAction(" + coreLiteral(tr("DesktopSave")) + ", toolbar);\n"
                    "action->setCheckable(true);\nmodel.append(QVariantMap{{\"action\", QVariant::fromValue<QObject *>(action)}});\n";
        }
        else if (group == 2)
        {
            model.append(QVariantMap{{"text", tr("DesktopBold")}, {"checkable", true}});
            code += "model.append(QVariantMap{{\"text\", " + coreLiteral(tr("DesktopBold")) + "}, {\"checkable\", true}});\n";
        }
        else
            for (int i = 0; i < texts.size(); ++i)
            {
                model.append(QVariantMap{{"text", texts[i]}, {"command", QStringList{"open", "save", "copy"}[i]}, {"iconSource", glyphs[i]}});
                code += "model.append(QVariantMap{{\"text\", " + coreLiteral(texts[i]) + "}, {\"command\", \""
                        + QStringList{"open", "save", "copy"}[i] + "\"}, {\"iconSource\", int(EUI::EIcons::IconType::" + glyphNames[i] + ")}});\n";
            }
        toolbar->setModel(model);
        code += "toolbar->setModel(model);\n";
        cases.append({tr(titles[group]), code, toolbar, {}, {}, false});
    }
    return cases;
}

QList<ExampleCase> appExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"CoreAppMessage", "CoreAppNotification", "CoreAppModal", "CoreAppConfig", "CoreAppDisabled"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *app = new EApp(parent);
        app->setFixedHeight(120);
        auto *button = new EButton(tr(group == 1   ? "CoreSampleNotify"
                                      : group == 2 ? "CoreSampleDetails"
                                                   : "CoreSampleSave"),
                                   app);
        app->contentLayout()->addWidget(button, 0, Qt::AlignCenter);
        QString code = "#include <EUI.h>\n\nauto *app = new EUI::EApp(parent);\napp->setFixedHeight(120);\n"
                       "auto *button = new EUI::EButton(" +
                       coreLiteral(button->text()) +
                       ", app);\n"
                       "app->contentLayout()->addWidget(button, 0, Qt::AlignCenter);\n";
        if (group == 3)
        {
            app->setControlSize(ESize::Small);
            app->setMessageConfig({{"duration", 1200}, {"max", 2}});
            code += "app->setControlSize(EUI::ESize::Small);\napp->setMessageConfig({{\"duration\", 1200}, {\"max\", "
                    "2}});\n";
        }
        if (group == 4)
        {
            app->setDisabled(true);
            code += "app->setDisabled(true);\n";
        }
        else
        {
            const auto message = tr(group == 2 ? "CoreSampleDescription" : "CoreSampleSaved");
            const auto title   = tr("CoreSampleAlpha");
            QObject::connect(button,
                             &QPushButton::clicked,
                             app,
                             [app, group, message, title]
                             {
                                 if (group == 1)
                                     app->notify(title, message);
                                 else if (group == 2)
                                     app->alert(title, message);
                                 else
                                     app->showMessage(message);
                             });
            const auto action = group == 1 ? "notify" : group == 2 ? "alert" : "showMessage";
            code += "QObject::connect(button, &QPushButton::clicked, app, [app] { app->" + QString(action) + "(" +
                    (group == 1 || group == 2 ? coreLiteral(title) + ", " : QString()) + coreLiteral(message) +
                    "); });\n";
        }
        cases.append(
            {tr(titles[group]), code, app, {}, tr((QString(titles[group]) + "Description").toLatin1()), false});
    }
    auto *app = new EApp(parent);
    app->setFixedSize(420, 60);
    auto *open = new EButton("Open from app", app);
    app->contentLayout()->addWidget(open, 0, Qt::AlignLeft | Qt::AlignTop);
    QObject::connect(open,
                     &QPushButton::clicked,
                     app,
                     [app]
                     {
                         auto *content = new EText("Application context");
                         content->setFixedHeight(80);
                         app->dialogService()->open(app, "Dialog", content);
                     });
    cases.append({tr("PrimeAppCase1"),
                  "#include <EUI.h>\n\nauto *app = new EUI::EApp(parent);\napp->setFixedSize(420, 60);\n"
                  "auto *open = new EUI::EButton(\"Open from app\", app);\n"
                  "app->contentLayout()->addWidget(open, 0, Qt::AlignLeft | Qt::AlignTop);\n"
                  "QObject::connect(open, &QPushButton::clicked, app, [app] {\n"
                  "    auto *content = new EUI::EText(\"Application context\");\ncontent->setFixedHeight(80);\n"
                  "    app->dialogService()->open(app, \"Dialog\", content);\n});\n",
                  app,
                  {},
                  {},
                  false});
    return cases;
}

QList<ExampleCase> configurationExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"BasicUsage",
                         "BasicUsage",
                         "InheritedSizeAndDisabledState",
                         "LocalComponentDefaults",
                         "LocalLanguage"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *provider = new EConfigProvider(parent);
        provider->setObjectName("galleryConfigProvider");
        provider->contentLayout()->setContentsMargins(0, 0, 0, 0);
        provider->setSpacing(group == 2 ? 12 : 16);
        QString code = "#include <EUI.h>\n\nauto *provider = new EUI::EConfigProvider(parent);\n"
                       "provider->contentLayout()->setContentsMargins(0, 0, 0, 0);\n";
        code += QString("provider->setSpacing(%1);\n").arg(group == 2 ? 12 : 16);
        if (group == 0 || group == 4)
        {
            const auto text     = group == 4 ? QStringLiteral("No projects yet") : tr("DemoNoDataOverride");
            const auto language = group == 4 || !chinese ? QStringLiteral("en") : QStringLiteral("zh");
            provider->setLocale(QVariantMap{{"name", language}, {"texts", QVariantMap{{"NoData", text}}}});
            code += "provider->setLocale(QVariantMap{{\"name\", " + coreLiteral(language) +
                    "}, {\"texts\", QVariantMap{{\"NoData\", " + coreLiteral(text) + "}}}});\n";
            provider->addWidget(new EEmpty(provider));
            code += "provider->addWidget(new EUI::EEmpty(provider));\n";
        }
        if (group == 0 || group == 3)
        {
            provider->setButtonDefaults({{"plain", true}, {"round", true}, {"type", "primary"}});
            auto *button = new EButton(tr(group == 0 ? "DemoLocalButtonDefaults" : "LocalButtonDefaults"), provider);
            provider->addWidget(button);
            code += "provider->setButtonDefaults({{\"plain\", true}, {\"round\", true}, {\"type\", \"primary\"}});\n"
                    "provider->addWidget(new EUI::EButton(" +
                    coreLiteral(button->text()) + ", provider));\n";
            if (group == 3)
            {
                provider->setCardDefaults({{"shadow", "never"}});
                auto *card = new ECard(provider);
                card->setMaximumWidth(480);
                card->setHeader(tr("LocalCard"));
                auto *description = new EText(tr("TheConfigurationAppliesOnlyToThisSubtree"), card);
                description->setWordWrap(true);
                card->addWidget(description);
                provider->addWidget(card);
                code += "provider->setCardDefaults({{\"shadow\", \"never\"}});\n"
                        "auto *card = new EUI::ECard(provider);\ncard->setMaximumWidth(480);\ncard->setHeader(" +
                        coreLiteral(tr("LocalCard")) +
                        ");\n"
                        "auto *description = new EUI::EText(" +
                        coreLiteral(description->text()) +
                        ", card);\n"
                        "description->setWordWrap(true);\ncard->addWidget(description);\nprovider->addWidget(card);\n";
            }
        }
        if (group == 1)
        {
            provider->setFixedHeight(90);
            provider->setControlSize(ESize::Small);
            auto *size = new ESwitch(provider);
            size->setText(tr("LargeControls"));
            size->setObjectName("galleryConfigSizeSwitch");
            provider->addWidget(size);
            auto *row = new ESpace(provider);
            row->addWidget(new EButton(tr("SharedSize"), row));
            auto *input = new EInput(row);
            input->setPlaceholderText(tr("EnterContent"));
            row->addWidget(input);
            provider->addWidget(row);
            QObject::connect(size,
                             &QCheckBox::toggled,
                             provider,
                             [provider](bool large) { provider->setControlSize(large ? ESize::Large : ESize::Small); });
            code += "provider->setFixedHeight(90);\nprovider->setControlSize(EUI::ESize::Small);\n"
                    "auto *size = new EUI::ESwitch(provider);\nsize->setText(" +
                    coreLiteral(size->text()) +
                    ");\n"
                    "provider->addWidget(size);\nauto *row = new EUI::ESpace(provider);\n"
                    "row->addWidget(new EUI::EButton(" +
                    coreLiteral(tr("SharedSize")) +
                    ", row));\n"
                    "auto *input = new EUI::EInput(row);\ninput->setPlaceholderText(" +
                    coreLiteral(input->placeholderText()) +
                    ");\n"
                    "row->addWidget(input);\nprovider->addWidget(row);\n"
                    "QObject::connect(size, &QCheckBox::toggled, provider, [provider](bool large) {\n"
                    "    provider->setControlSize(large ? EUI::ESize::Large : EUI::ESize::Small);\n});\n";
        }
        if (group == 2)
        {
            provider->setControlSize(ESize::Small);
            provider->setDisabled(true);
            provider->addWidget(new EButton(tr("ProjectActions"), provider));
            auto *input = new EInput(provider);
            input->setMaximumWidth(480);
            input->setText(tr("InheritTheDisabledState"));
            provider->addWidget(input);
            auto *select = new ESelect(provider);
            select->setMaximumWidth(480);
            select->addItems({"C++", "Qt"});
            provider->addWidget(select);
            code += "provider->setControlSize(EUI::ESize::Small);\nprovider->setDisabled(true);\n"
                    "provider->addWidget(new EUI::EButton(" +
                    coreLiteral(tr("ProjectActions")) +
                    ", provider));\n"
                    "auto *input = new EUI::EInput(provider);\ninput->setMaximumWidth(480);\ninput->setText(" +
                    coreLiteral(input->text()) +
                    ");\n"
                    "provider->addWidget(input);\nauto *select = new "
                    "EUI::ESelect(provider);\nselect->setMaximumWidth(480);\n"
                    "select->addItems({\"C++\", \"Qt\"});\nprovider->addWidget(select);\n";
        }
        cases.append({tr(titles[group]), code, provider, {}, {}, group < 2});
    }
    {
        using namespace EUI;
        auto *preview = new EConfigProvider(parent);
        preview->setValueOnClear("reset");
        preview->setEmptyValues({QVariant(), QString(), "reset"});
        auto *select = new ESelect(preview);
        select->setOptions(
            {QVariantMap{{"label", "Alpha"}, {"value", "a"}}, QVariantMap{{"label", "Beta"}, {"value", "b"}}});
        select->setValue("a");
        select->setClearable(true);
        auto *button = new EButton((chinese ? QStringLiteral("清空") : QString("Clear")), preview);
        preview->addWidget(select);
        preview->addWidget(button);
        QObject::connect(button, &QPushButton::clicked, select, &ESelect::clearValue);
        cases.append({chinese ? QStringLiteral("清空值与显式覆盖") : QString("Clear values and explicit overrides"),
                      QString::fromUtf8(
                          "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nauto *preview = new "
                          "EConfigProvider(parent);\npreview->setValueOnClear(\"reset\");\npreview->setEmptyValues({"
                          "QVariant(), QString(), \"reset\"});\nauto *select = new "
                          "ESelect(preview);\nselect->setOptions({QVariantMap{{\"label\", \"Alpha\"}, {\"value\", "
                          "\"a\"}}, QVariantMap{{\"label\", \"Beta\"}, {\"value\", "
                          "\"b\"}}});\nselect->setValue(\"a\");\nselect->setClearable(true);\nauto *button = new "
                          "EButton((chinese ? QStringLiteral(\"清空\") : QString(\"Clear\")), "
                          "preview);\npreview->addWidget(select);\npreview->addWidget(button);\nQObject::connect("
                          "button, &QPushButton::clicked, select, &ESelect::clearValue);")
                          .replace("const bool chinese = true",
                                   chinese ? "const bool chinese = true" : "const bool chinese = false"),
                      preview,
                      {},
                      {},
                      false});
    }
    {
        using namespace EUI;
        auto *preview = new EConfigProvider(parent);
        preview->setLinkDefaults({{"type", "primary"}, {"underline", "always"}});
        preview->setTableDefaults({{"showOverflowTooltip", true},
                                   {"tooltipEffect", "light"},
                                   {"tooltipOptions", QVariantMap{{"showAfter", 150}, {"placement", "bottom"}}}});
        auto *link = new ELink(preview);
        link->setText((chinese ? QStringLiteral("局部配置链接") : QString("Configured link")));
        auto *table = new ETable(preview);
        table->setFixedSize(320, 150);
        table->horizontalHeader()->setStretchLastSection(false);
        table->setColumnDefinitions({QVariantMap{
            {"prop", "name"}, {"label", (chinese ? QStringLiteral("名称") : QString("Name"))}, {"width", 150}}});
        table->setRows(
            {QVariantMap{{"name",
                          (chinese ? QStringLiteral("将鼠标移到这段较长的文字上查看完整内容")
                                   : QString("Hover over this long overflowing text to see the tooltip"))}}});
        table->setTooltipFormatter(
            [chinese](const QVariantMap &context)
            {
                return (chinese ? QStringLiteral("值：") : QString("Value: ")) + context.value("cellValue").toString();
            });
        preview->addWidget(link);
        preview->addWidget(table);
        cases.append(
            {chinese ? QStringLiteral("链接与表格局部配置") : QString("Local link and table defaults"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QHeaderView>\n\nusing namespace EUI;\nconst bool chinese = true;\n"
                 "auto *preview = new "
                 "EConfigProvider(parent);\npreview->setLinkDefaults({{\"type\", \"primary\"}, {\"underline\", "
                 "\"always\"}});\npreview->setTableDefaults({{\"showOverflowTooltip\", true}, {\"tooltipEffect\", "
                 "\"light\"}, {\"tooltipOptions\", QVariantMap{{\"showAfter\", 150}, {\"placement\", "
                 "\"bottom\"}}}});\nauto *link = new ELink(preview);\nlink->setText((chinese ? "
                 "QStringLiteral(\"局部配置链接\") : QString(\"Configured link\")));\nauto *table = new "
                 "ETable(preview);\ntable->setFixedSize(320, "
                 "150);\ntable->horizontalHeader()->setStretchLastSection(false);\n"
                 "table->setColumnDefinitions({QVariantMap{{\"prop\", \"name\"}, {\"label\", (chinese ? "
                 "QStringLiteral(\"名称\") : QString(\"Name\"))}, {\"width\", "
                 "150}}});\ntable->setRows({QVariantMap{{\"name\", (chinese ? "
                 "QStringLiteral(\"将鼠标移到这段较长的文字上查看完整内容\") : QString(\"Hover over this long "
                 "overflowing text to see the tooltip\"))}}});\ntable->setTooltipFormatter([chinese](const QVariantMap "
                 "&context) { return (chinese ? QStringLiteral(\"值：\") : QString(\"Value: \")) + "
                 "context.value(\"cellValue\").toString(); });\npreview->addWidget(link);\npreview->addWidget(table);")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview,
             {},
             {},
             false});
    }
    {
        using namespace EUI;
        auto *preview = new EApp(parent);
        preview->setMessageConfig({{"duration", 1500}, {"grouping", true}, {"max", 3}});
        preview->setDialogConfig({{"draggable", true}, {"alignCenter", true}});
        auto *message = new EButton((chinese ? QStringLiteral("消息") : QString("Message")), preview);
        auto *modal   = new EButton((chinese ? QStringLiteral("对话框") : QString("Dialog")), preview);
        preview->addWidget(message);
        preview->addWidget(modal);
        QObject::connect(
            message,
            &QPushButton::clicked,
            preview,
            [preview, chinese]
            { preview->useApp()->message()->open((chinese ? QStringLiteral("已保存") : QString("Saved"))); });
        QObject::connect(
            modal,
            &QPushButton::clicked,
            preview,
            [preview, chinese]
            {
                preview->useApp()->modal()->confirm(
                    (chinese ? QStringLiteral("复用应用中的服务？") : QString("Reuse the application services?")),
                    (chinese ? QStringLiteral("应用") : QString("Application")));
            });
        cases.append(
            {chinese ? QStringLiteral("应用上下文与服务复用") : QString("Application context and persistent services"),
             QString::fromUtf8(
                 "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nauto *preview = new "
                 "EApp(parent);\npreview->setMessageConfig({{\"duration\", 1500}, {\"grouping\", true}, {\"max\", "
                 "3}});\npreview->setDialogConfig({{\"draggable\", true}, {\"alignCenter\", true}});\nauto *message = "
                 "new EButton((chinese ? QStringLiteral(\"消息\") : QString(\"Message\")), preview);\nauto *modal = "
                 "new EButton((chinese ? QStringLiteral(\"对话框\") : QString(\"Dialog\")), "
                 "preview);\npreview->addWidget(message);\npreview->addWidget(modal);\nQObject::connect(message, "
                 "&QPushButton::clicked, preview, [preview, chinese] { preview->useApp()->message()->open((chinese ? "
                 "QStringLiteral(\"已保存\") : QString(\"Saved\"))); });\nQObject::connect(modal, "
                 "&QPushButton::clicked, preview, [preview, chinese] { preview->useApp()->modal()->confirm((chinese ? "
                 "QStringLiteral(\"复用应用中的服务？\") : QString(\"Reuse the application services?\")), (chinese ? "
                 "QStringLiteral(\"应用\") : QString(\"Application\"))); });")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview,
             {},
             {},
             false});
    }
    return cases;
}

QList<ExampleCase> flexItemExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{
        "CoreFlexItemGrow", "CoreFlexItemShrink", "CoreFlexItemBounds", "CoreFlexItemOrder", "CoreFlexItemAlign"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *flex = new EFlex(parent);
        flex->setFixedHeight(140);
        flex->setGap(12);
        QString code = "#include <EUI.h>\n#include <QVBoxLayout>\n#include <QGraphicsOpacityEffect>\n\n"
                       "auto *flex = new EUI::EFlex(parent);\nflex->setFixedHeight(140);\nflex->setGap(12);\n";
        for (int i = 0; i < 2; ++i)
        {
            auto *item = new EFlexItem(flex);
            item->setBasis(group == 1 ? 300 : 80);
            item->setGrow(group == 1 ? 0 : group == 0 ? i + 1 : 1);
            item->setShrink(group == 1 ? i + 1 : 1);
            flex->addWidget(item);
            code += QString("auto *item%1 = new EUI::EFlexItem(flex);\nitem%1->setBasis(%2);\nitem%1->setGrow(%3);\n"
                            "item%1->setShrink(%4);\nflex->addWidget(item%1);\n")
                        .arg(i)
                        .arg(item->basis())
                        .arg(item->grow())
                        .arg(item->shrink());
            if (group == 2)
            {
                item->setMinSize(60);
                code += QString("item%1->setMinSize(60);\n").arg(i);
                if (i == 0)
                {
                    item->setMaxSize(140);
                    code += "item0->setMaxSize(140);\n";
                }
            }
            if (group == 3)
            {
                item->setOrder(i == 0 ? 2 : 1);
                code += QString("item%1->setOrder(%2);\n").arg(i).arg(item->order());
            }
            if (group == 4)
            {
                item->setFixedHeight(i == 0 ? 40 : 60);
                item->setAlignSelf(i == 0 ? "center" : "end");
                code += QString("item%1->setFixedHeight(%2);\nitem%1->setAlignSelf(\"%3\");\n")
                            .arg(i)
                            .arg(item->height())
                            .arg(item->alignSelf());
            }
            auto *rectangle = new ERectangle(item);
            rectangle->setRadius(6);
            const auto refresh = [rectangle] { rectangle->setColor(ETheme::instance()->primary()); };
            QObject::connect(ETheme::instance(), &ETheme::changed, rectangle, refresh);
            refresh();
            if (i == 1)
            {
                auto *opacity = new QGraphicsOpacityEffect(rectangle);
                opacity->setOpacity(.65);
                rectangle->setGraphicsEffect(opacity);
            }
            auto *layout = new QVBoxLayout(rectangle);
            layout->setContentsMargins(0, 0, 0, 0);
            auto *text = new EText(i == 0 ? "A" : "B", rectangle);
            text->setColor(Qt::white);
            layout->addWidget(text, 0, Qt::AlignCenter);
            item->addWidget(rectangle);
            code += QString("auto *rectangle%1 = new EUI::ERectangle(item%1);\nrectangle%1->setRadius(6);\n"
                            "const auto refresh%1 = [rectangle%1] { "
                            "rectangle%1->setColor(EUI::ETheme::instance()->primary()); };\n"
                            "QObject::connect(EUI::ETheme::instance(), &EUI::ETheme::changed, rectangle%1, "
                            "refresh%1);\nrefresh%1();\n")
                        .arg(i);
            if (i == 1)
                code += "auto *opacity = new "
                        "QGraphicsOpacityEffect(rectangle1);\nopacity->setOpacity(.65);\nrectangle1->setGraphicsEffect("
                        "opacity);\n";
            code +=
                QString("auto *layout%1 = new QVBoxLayout(rectangle%1);\nlayout%1->setContentsMargins(0, 0, 0, 0);\n"
                        "auto *text%1 = new EUI::EText(\"%2\", rectangle%1);\ntext%1->setColor(Qt::white);\n"
                        "layout%1->addWidget(text%1, 0, Qt::AlignCenter);\nitem%1->addWidget("
                        "rectangle%1);\n")
                    .arg(i)
                    .arg(i == 0 ? "A" : "B");
        }
        cases.append(
            {tr(titles[group]), code, flex, {}, tr((QString(titles[group]) + "Description").toLatin1()), false});
    }
    return cases;
}

QList<ExampleCase> floatButtonGroupExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"CoreFloatButtonGroupBasic",
                         "CoreFloatButtonGroupClick",
                         "CoreFloatButtonGroupHover",
                         "CoreFloatButtonGroupDirection",
                         "CoreFloatButtonGroupControlled"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *content = new QWidget(parent);
        content->setFixedHeight(200);
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(0, 0, 24, 8);
        layout->addStretch();
        auto *buttons = new EFloatButtonGroup(content);
        buttons->setObjectName("galleryFloatButtonGroup");
        buttons->setTrigger(group == 0 ? "" : group == 2 ? "hover" : "click");
        buttons->setPlacement(group == 0 ? "right" : group == 3 ? "left" : "top");
        if (group == 4)
        {
            buttons->setShape("square");
            buttons->setOpen(true);
        }
        QString code = "#include <EUI.h>\n#include <QVBoxLayout>\n\nauto *content = new QWidget(parent);\n"
                       "content->setFixedHeight(200);\nauto *layout = new QVBoxLayout(content);\n"
                       "layout->setContentsMargins(0, 0, 24, 8);\nlayout->addStretch();\n"
                       "auto *buttons = new EUI::EFloatButtonGroup(content);\n";
        code += "buttons->setTrigger(" + coreLiteral(buttons->trigger()) + ");\nbuttons->setPlacement(" +
                coreLiteral(buttons->placement()) + ");\n";
        if (group == 4)
            code += "buttons->setShape(\"square\");\nbuttons->setOpen(true);\n";
        for (int i = 0; i < 2; ++i)
        {
            auto *button = new EFloatButton(buttons);
            button->setIconSource(int(i == 0 ? EIcons::IconType::CHECK : EIcons::IconType::BELL));
            button->setToolTip(tr(i == 0 ? "CoreSampleSave" : "CoreSampleNotify"));
            if (i == 1)
                button->setBadge(QVariantMap{{"isDot", true}});
            buttons->addWidget(button);
            code += QString("auto *button%1 = new "
                            "EUI::EFloatButton(buttons);\nbutton%1->setIconSource(int(EUI::EIcons::IconType::%2));\n"
                            "button%1->setToolTip(%3);\n")
                        .arg(i)
                        .arg(i == 0 ? "CHECK" : "BELL", coreLiteral(button->toolTip()));
            if (i == 1)
                code += "button1->setBadge(QVariantMap{{\"isDot\", true}});\n";
            code += QString("buttons->addWidget(button%1);\n").arg(i);
        }
        layout->addWidget(buttons, 0, Qt::AlignRight | Qt::AlignBottom);
        code += "layout->addWidget(buttons, 0, Qt::AlignRight | Qt::AlignBottom);\n";
        cases.append(
            {tr(titles[group]), code, content, {}, tr((QString(titles[group]) + "Description").toLatin1()), false});
    }
    return cases;
}
}

QList<ExampleCase> coreExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name == "EFlex")
        return flexExamples(chinese, parent);
    if (name == "EFlexItem")
        return flexItemExamples(chinese, parent);
    if (name == "EApp")
        return appExamples(chinese, parent);
    if (name == "EToolBar")
        return toolbarExamples(chinese, parent);
    if (name == "EFieldset")
        return fieldsetExamples(chinese, parent);
    if (name == "EFocusTrap")
        return focusTrapExamples(chinese, parent);
    if (name == "EFloatButton")
        return floatButtonExamples(chinese, parent);
    if (name == "EFloatButtonGroup")
        return floatButtonGroupExamples(chinese, parent);
    if (name == "EConfigProvider")
        return configurationExamples(chinese, parent);
    return {};
}
