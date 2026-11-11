#include <QScrollBar>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> navigationFlowExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ETabs")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *tabs = new ETabs(preview);
            tabs->setFixedSize(620, 240);
            tabs->setLazy(true);
            tabs->setModel(
                {QVariantMap{{"text", chinese ? QStringLiteral("概览") : QString("Overview")}, {"name", "overview"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("动态") : QString("Activity")}, {"name", "activity"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("设置") : QString("Settings")}, {"name", "settings"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("已归档") : QString("Archived")},
                             {"name", "archived"},
                             {"disabled", true}}});
            for (int index = 0; index < 3; ++index)
                tabs->setPaneFactory(index,
                                     [index, chinese](QWidget *parent)
                                     {
                                         return new EText((chinese ? QStringLiteral("独立页签内容 ")
                                                                   : QString("Independent tab content ")) +
                                                              QString::number(index + 1),
                                                          parent);
                                     });
            preview->addWidget(tabs);
            auto *allow = new ESwitch(preview);
            allow->setText(chinese ? QStringLiteral("允许切换") : QString("Allow switching"));
            allow->setChecked(true);
            preview->addWidget(allow);
            tabs->setBeforeLeave([allow](const QVariant &, const QVariant &) { return allow->isChecked(); });
            cases.append(
                {tr("GuardedTabsAndLazyContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*tabs=new "
                     "ETabs(preview);tabs->setFixedSize(620,240);tabs->setLazy(true);tabs->setModel({QVariantMap{{"
                     "\"text\",chinese ? QStringLiteral(\"概览\") : "
                     "QString(\"Overview\")},{\"name\",\"overview\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"动态\") : "
                     "QString(\"Activity\")},{\"name\",\"activity\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"设置\") : "
                     "QString(\"Settings\")},{\"name\",\"settings\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"name\",\"archived\"},{\"disabled\",true}}});for(int "
                     "index=0;index<3;++index)tabs->setPaneFactory(index,[index,chinese](QWidget *parent){return new "
                     "EText((chinese ? QStringLiteral(\"独立页签内容 \") : QString(\"Independent tab content "
                     "\"))+QString::number(index+1),parent);});preview->addWidget(tabs);\nauto *allow=new "
                     "ESwitch(preview);allow->setText(chinese ? QStringLiteral(\"允许切换\") : QString(\"Allow "
                     "switching\"));allow->setChecked(true);preview->addWidget(allow);tabs->setBeforeLeave([allow]("
                     "const QVariant &,const QVariant &){return allow->isChecked();});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *tabs = new ETabs(preview);
            tabs->setFixedSize(620, 240);
            tabs->setLazy(true);
            tabs->setModel(
                {QVariantMap{{"text", chinese ? QStringLiteral("概览") : QString("Overview")}, {"name", "overview"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("动态") : QString("Activity")}, {"name", "activity"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("设置") : QString("Settings")}, {"name", "settings"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("已归档") : QString("Archived")},
                             {"name", "archived"},
                             {"disabled", true}}});
            for (int index = 0; index < 3; ++index)
                tabs->setPaneFactory(index,
                                     [index, chinese](QWidget *parent)
                                     {
                                         return new EText((chinese ? QStringLiteral("独立页签内容 ")
                                                                   : QString("Independent tab content ")) +
                                                              QString::number(index + 1),
                                                          parent);
                                     });
            preview->addWidget(tabs);
            tabs->setLazy(false);
            tabs->setAddable(true);
            tabs->setMovable(true);
            tabs->setClosable(true);
            QObject::connect(tabs,
                             &ETabs::tabAddRequested,
                             tabs,
                             [tabs]
                             { tabs->addTab(new EText("New content"), QString("Tab %1").arg(tabs->count() + 1)); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*tabs=new "
                     "ETabs(preview);tabs->setFixedSize(620,240);tabs->setLazy(true);tabs->setModel({QVariantMap{{"
                     "\"text\",chinese ? QStringLiteral(\"概览\") : "
                     "QString(\"Overview\")},{\"name\",\"overview\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"动态\") : "
                     "QString(\"Activity\")},{\"name\",\"activity\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"设置\") : "
                     "QString(\"Settings\")},{\"name\",\"settings\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"name\",\"archived\"},{\"disabled\",true}}});for(int "
                     "index=0;index<3;++index)tabs->setPaneFactory(index,[index,chinese](QWidget *parent){return new "
                     "EText((chinese ? QStringLiteral(\"独立页签内容 \") : QString(\"Independent tab content "
                     "\"))+QString::number(index+1),parent);});preview->addWidget(tabs);\ntabs->setLazy(false);tabs->"
                     "setAddable(true);tabs->setMovable(true);tabs->setClosable(true);QObject::connect(tabs,&ETabs::"
                     "tabAddRequested,tabs,[tabs]{tabs->addTab(new EText(\"New content\"),QString(\"Tab "
                     "%1\").arg(tabs->count()+1));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *tabs = new ETabs(preview);
            tabs->setFixedSize(620, 240);
            tabs->setLazy(true);
            tabs->setModel(
                {QVariantMap{{"text", chinese ? QStringLiteral("概览") : QString("Overview")}, {"name", "overview"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("动态") : QString("Activity")}, {"name", "activity"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("设置") : QString("Settings")}, {"name", "settings"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("已归档") : QString("Archived")},
                             {"name", "archived"},
                             {"disabled", true}}});
            for (int index = 0; index < 3; ++index)
                tabs->setPaneFactory(index,
                                     [index, chinese](QWidget *parent)
                                     {
                                         return new EText((chinese ? QStringLiteral("独立页签内容 ")
                                                                   : QString("Independent tab content ")) +
                                                              QString::number(index + 1),
                                                          parent);
                                     });
            preview->addWidget(tabs);
            tabs->setType("card");
            tabs->setStretch(true);
            tabs->setTabPosition("bottom");
            tabs->setLazy(false);
            cases.append(
                {tr("CardTabs"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*tabs=new "
                     "ETabs(preview);tabs->setFixedSize(620,240);tabs->setLazy(true);tabs->setModel({QVariantMap{{"
                     "\"text\",chinese ? QStringLiteral(\"概览\") : "
                     "QString(\"Overview\")},{\"name\",\"overview\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"动态\") : "
                     "QString(\"Activity\")},{\"name\",\"activity\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"设置\") : "
                     "QString(\"Settings\")},{\"name\",\"settings\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"name\",\"archived\"},{\"disabled\",true}}});for(int "
                     "index=0;index<3;++index)tabs->setPaneFactory(index,[index,chinese](QWidget *parent){return new "
                     "EText((chinese ? QStringLiteral(\"独立页签内容 \") : QString(\"Independent tab content "
                     "\"))+QString::number(index+1),parent);});preview->addWidget(tabs);\ntabs->setType(\"card\");tabs-"
                     ">setStretch(true);tabs->setTabPosition(\"bottom\");tabs->setLazy(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *tabs = new ETabs(preview);
            tabs->setFixedSize(620, 240);
            tabs->setLazy(true);
            tabs->setModel(
                {QVariantMap{{"text", chinese ? QStringLiteral("概览") : QString("Overview")}, {"name", "overview"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("动态") : QString("Activity")}, {"name", "activity"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("设置") : QString("Settings")}, {"name", "settings"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("已归档") : QString("Archived")},
                             {"name", "archived"},
                             {"disabled", true}}});
            for (int index = 0; index < 3; ++index)
                tabs->setPaneFactory(index,
                                     [index, chinese](QWidget *parent)
                                     {
                                         return new EText((chinese ? QStringLiteral("独立页签内容 ")
                                                                   : QString("Independent tab content ")) +
                                                              QString::number(index + 1),
                                                          parent);
                                     });
            preview->addWidget(tabs);
            tabs->setTabPosition("left");
            tabs->setNavigationWidth(120);
            cases.append(
                {tr("VerticalLazyTabs"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*tabs=new "
                     "ETabs(preview);tabs->setFixedSize(620,240);tabs->setLazy(true);tabs->setModel({QVariantMap{{"
                     "\"text\",chinese ? QStringLiteral(\"概览\") : "
                     "QString(\"Overview\")},{\"name\",\"overview\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"动态\") : "
                     "QString(\"Activity\")},{\"name\",\"activity\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"设置\") : "
                     "QString(\"Settings\")},{\"name\",\"settings\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"name\",\"archived\"},{\"disabled\",true}}});for(int "
                     "index=0;index<3;++index)tabs->setPaneFactory(index,[index,chinese](QWidget *parent){return new "
                     "EText((chinese ? QStringLiteral(\"独立页签内容 \") : QString(\"Independent tab content "
                     "\"))+QString::number(index+1),parent);});preview->addWidget(tabs);\ntabs->setTabPosition("
                     "\"left\");tabs->setNavigationWidth(120);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *tabs = new ETabs(preview);
            tabs->setFixedSize(620, 240);
            tabs->setLazy(true);
            tabs->setModel(
                {QVariantMap{{"text", chinese ? QStringLiteral("概览") : QString("Overview")}, {"name", "overview"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("动态") : QString("Activity")}, {"name", "activity"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("设置") : QString("Settings")}, {"name", "settings"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("已归档") : QString("Archived")},
                             {"name", "archived"},
                             {"disabled", true}}});
            for (int index = 0; index < 3; ++index)
                tabs->setPaneFactory(index,
                                     [index, chinese](QWidget *parent)
                                     {
                                         return new EText((chinese ? QStringLiteral("独立页签内容 ")
                                                                   : QString("Independent tab content ")) +
                                                              QString::number(index + 1),
                                                          parent);
                                     });
            preview->addWidget(tabs);
            tabs->setEditable(true);
            tabs->setMovable(true);
            QObject::connect(tabs,
                             &ETabs::tabAddRequested,
                             tabs,
                             [tabs] { tabs->addTab(new EInput, QString("Tab %1").arg(tabs->count() + 1)); });
            auto *tag = new ETag(tabs);
            tag->setText("Home");
            tabs->setLabelWidget(0, tag);
            cases.append(
                {tr("EditableTabs"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*tabs=new "
                     "ETabs(preview);tabs->setFixedSize(620,240);tabs->setLazy(true);tabs->setModel({QVariantMap{{"
                     "\"text\",chinese ? QStringLiteral(\"概览\") : "
                     "QString(\"Overview\")},{\"name\",\"overview\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"动态\") : "
                     "QString(\"Activity\")},{\"name\",\"activity\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"设置\") : "
                     "QString(\"Settings\")},{\"name\",\"settings\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"name\",\"archived\"},{\"disabled\",true}}});for(int "
                     "index=0;index<3;++index)tabs->setPaneFactory(index,[index,chinese](QWidget *parent){return new "
                     "EText((chinese ? QStringLiteral(\"独立页签内容 \") : QString(\"Independent tab content "
                     "\"))+QString::number(index+1),parent);});preview->addWidget(tabs);\ntabs->setEditable(true);tabs-"
                     ">setMovable(true);QObject::connect(tabs,&ETabs::tabAddRequested,tabs,[tabs]{tabs->addTab(new "
                     "EInput,QString(\"Tab %1\").arg(tabs->count()+1));});auto *tag=new "
                     "ETag(tabs);tag->setText(\"Home\");tabs->setLabelWidget(0,tag);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *tabs = new ETabs(preview);
            tabs->setFixedSize(620, 240);
            tabs->setLazy(true);
            tabs->setModel(
                {QVariantMap{{"text", chinese ? QStringLiteral("概览") : QString("Overview")}, {"name", "overview"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("动态") : QString("Activity")}, {"name", "activity"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("设置") : QString("Settings")}, {"name", "settings"}},
                 QVariantMap{{"text", chinese ? QStringLiteral("已归档") : QString("Archived")},
                             {"name", "archived"},
                             {"disabled", true}}});
            for (int index = 0; index < 3; ++index)
                tabs->setPaneFactory(index,
                                     [index, chinese](QWidget *parent)
                                     {
                                         return new EText((chinese ? QStringLiteral("独立页签内容 ")
                                                                   : QString("Independent tab content ")) +
                                                              QString::number(index + 1),
                                                          parent);
                                     });
            preview->addWidget(tabs);
            tabs->setAsyncBeforeLeave([tabs](const QVariant &, const QVariant &, std::function<void(bool)> done)
                                      { QTimer::singleShot(250, tabs, [done] { done(true); }); });
            auto *status = new EText(chinese ? QStringLiteral("切换前等待异步确认")
                                             : QString("Wait for asynchronous confirmation before switching"),
                                     preview);
            preview->addWidget(status);
            cases.append(
                {tr("AsyncTabsValidation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*tabs=new "
                     "ETabs(preview);tabs->setFixedSize(620,240);tabs->setLazy(true);tabs->setModel({QVariantMap{{"
                     "\"text\",chinese ? QStringLiteral(\"概览\") : "
                     "QString(\"Overview\")},{\"name\",\"overview\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"动态\") : "
                     "QString(\"Activity\")},{\"name\",\"activity\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"设置\") : "
                     "QString(\"Settings\")},{\"name\",\"settings\"}},QVariantMap{{\"text\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"name\",\"archived\"},{\"disabled\",true}}});for(int "
                     "index=0;index<3;++index)tabs->setPaneFactory(index,[index,chinese](QWidget *parent){return new "
                     "EText((chinese ? QStringLiteral(\"独立页签内容 \") : QString(\"Independent tab content "
                     "\"))+QString::number(index+1),parent);});preview->addWidget(tabs);\ntabs->setAsyncBeforeLeave(["
                     "tabs](const QVariant &,const QVariant &,std::function<void(bool)> "
                     "done){QTimer::singleShot(250,tabs,[done]{done(true);});});auto *status=new EText(chinese ? "
                     "QStringLiteral(\"切换前等待异步确认\") : QString(\"Wait for asynchronous confirmation before "
                     "switching\"),preview);preview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EWizard")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *wizard = new EWizard(preview);
            wizard->setFixedWidth(620);
            wizard->setNextText(chinese ? QStringLiteral("下一步") : QString("Next"));
            wizard->setPreviousText(chinese ? QStringLiteral("上一步") : QString("Previous"));
            wizard->setFinishText(chinese ? QStringLiteral("完成") : QString("Finish"));
            wizard->addPageFactory(chinese ? QStringLiteral("填写信息") : QString("Details"),
                                   [chinese](QWidget *parent)
                                   {
                                       auto *input = new EInput(parent);
                                       input->setPlaceholderText(chinese ? QStringLiteral("输入名称")
                                                                         : QString("Enter a name"));
                                       return input;
                                   });
            wizard->addPageFactory(chinese ? QStringLiteral("确认") : QString("Review"),
                                   [chinese](QWidget *parent)
                                   {
                                       return new EText(chinese ? QStringLiteral("确认填写的信息后完成。")
                                                                : QString("Review the information before finishing."),
                                                        parent);
                                   });
            preview->addWidget(wizard);
            cases.append(
                {tr("WizardBasicExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*wizard=new EWizard(preview);wizard->setFixedWidth(620);wizard->setNextText(chinese ? "
                     "QStringLiteral(\"下一步\") : QString(\"Next\"));wizard->setPreviousText(chinese ? "
                     "QStringLiteral(\"上一步\") : QString(\"Previous\"));wizard->setFinishText(chinese ? "
                     "QStringLiteral(\"完成\") : QString(\"Finish\"));wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"填写信息\") : QString(\"Details\"),[chinese](QWidget *parent){auto *input=new "
                     "EInput(parent);input->setPlaceholderText(chinese ? QStringLiteral(\"输入名称\") : "
                     "QString(\"Enter a name\"));return input;});wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"确认\") : QString(\"Review\"),[chinese](QWidget *parent){return new "
                     "EText(chinese ? QStringLiteral(\"确认填写的信息后完成。\") : QString(\"Review the information "
                     "before finishing.\"),parent);});preview->addWidget(wizard);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *wizard = new EWizard(preview);
            wizard->setFixedWidth(620);
            wizard->setNextText(chinese ? QStringLiteral("下一步") : QString("Next"));
            wizard->setPreviousText(chinese ? QStringLiteral("上一步") : QString("Previous"));
            wizard->setFinishText(chinese ? QStringLiteral("完成") : QString("Finish"));
            wizard->addPageFactory(chinese ? QStringLiteral("填写信息") : QString("Details"),
                                   [chinese](QWidget *parent)
                                   {
                                       auto *input = new EInput(parent);
                                       input->setPlaceholderText(chinese ? QStringLiteral("输入名称")
                                                                         : QString("Enter a name"));
                                       return input;
                                   });
            wizard->addPageFactory(chinese ? QStringLiteral("确认") : QString("Review"),
                                   [chinese](QWidget *parent)
                                   {
                                       return new EText(chinese ? QStringLiteral("确认填写的信息后完成。")
                                                                : QString("Review the information before finishing."),
                                                        parent);
                                   });
            preview->addWidget(wizard);
            wizard->setBeforeLeave(
                [wizard](int from, int to)
                {
                    auto *input = qobject_cast<EInput *>(wizard->currentPage());
                    return to <= from || !input || !input->text().isEmpty();
                });
            cases.append(
                {tr("WizardValidationExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*wizard=new EWizard(preview);wizard->setFixedWidth(620);wizard->setNextText(chinese ? "
                     "QStringLiteral(\"下一步\") : QString(\"Next\"));wizard->setPreviousText(chinese ? "
                     "QStringLiteral(\"上一步\") : QString(\"Previous\"));wizard->setFinishText(chinese ? "
                     "QStringLiteral(\"完成\") : QString(\"Finish\"));wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"填写信息\") : QString(\"Details\"),[chinese](QWidget *parent){auto *input=new "
                     "EInput(parent);input->setPlaceholderText(chinese ? QStringLiteral(\"输入名称\") : "
                     "QString(\"Enter a name\"));return input;});wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"确认\") : QString(\"Review\"),[chinese](QWidget *parent){return new "
                     "EText(chinese ? QStringLiteral(\"确认填写的信息后完成。\") : QString(\"Review the information "
                     "before finishing.\"),parent);});preview->addWidget(wizard);\nwizard->setBeforeLeave([wizard](int "
                     "from,int to){auto *input=qobject_cast<EInput *>(wizard->currentPage());return to<=from || !input "
                     "|| !input->text().isEmpty();});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *wizard = new EWizard(preview);
            wizard->setFixedWidth(620);
            wizard->setNextText(chinese ? QStringLiteral("下一步") : QString("Next"));
            wizard->setPreviousText(chinese ? QStringLiteral("上一步") : QString("Previous"));
            wizard->setFinishText(chinese ? QStringLiteral("完成") : QString("Finish"));
            wizard->addPageFactory(chinese ? QStringLiteral("填写信息") : QString("Details"),
                                   [chinese](QWidget *parent)
                                   {
                                       auto *input = new EInput(parent);
                                       input->setPlaceholderText(chinese ? QStringLiteral("输入名称")
                                                                         : QString("Enter a name"));
                                       return input;
                                   });
            wizard->addPageFactory(chinese ? QStringLiteral("确认") : QString("Review"),
                                   [chinese](QWidget *parent)
                                   {
                                       return new EText(chinese ? QStringLiteral("确认填写的信息后完成。")
                                                                : QString("Review the information before finishing."),
                                                        parent);
                                   });
            preview->addWidget(wizard);
            wizard->setAsyncBeforeLeave([wizard](int, int, std::function<void(bool)> done)
                                        { QTimer::singleShot(400, wizard, [done] { done(true); }); });
            cases.append(
                {tr("WizardAsyncExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*wizard=new EWizard(preview);wizard->setFixedWidth(620);wizard->setNextText(chinese ? "
                     "QStringLiteral(\"下一步\") : QString(\"Next\"));wizard->setPreviousText(chinese ? "
                     "QStringLiteral(\"上一步\") : QString(\"Previous\"));wizard->setFinishText(chinese ? "
                     "QStringLiteral(\"完成\") : QString(\"Finish\"));wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"填写信息\") : QString(\"Details\"),[chinese](QWidget *parent){auto *input=new "
                     "EInput(parent);input->setPlaceholderText(chinese ? QStringLiteral(\"输入名称\") : "
                     "QString(\"Enter a name\"));return input;});wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"确认\") : QString(\"Review\"),[chinese](QWidget *parent){return new "
                     "EText(chinese ? QStringLiteral(\"确认填写的信息后完成。\") : QString(\"Review the information "
                     "before "
                     "finishing.\"),parent);});preview->addWidget(wizard);\nwizard->setAsyncBeforeLeave([wizard](int,"
                     "int,std::function<void(bool)> done){QTimer::singleShot(400,wizard,[done]{done(true);});});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *wizard = new EWizard(preview);
            wizard->setFixedWidth(620);
            wizard->setNextText(chinese ? QStringLiteral("下一步") : QString("Next"));
            wizard->setPreviousText(chinese ? QStringLiteral("上一步") : QString("Previous"));
            wizard->setFinishText(chinese ? QStringLiteral("完成") : QString("Finish"));
            wizard->addPageFactory(chinese ? QStringLiteral("填写信息") : QString("Details"),
                                   [chinese](QWidget *parent)
                                   {
                                       auto *input = new EInput(parent);
                                       input->setPlaceholderText(chinese ? QStringLiteral("输入名称")
                                                                         : QString("Enter a name"));
                                       return input;
                                   });
            wizard->addPageFactory(chinese ? QStringLiteral("确认") : QString("Review"),
                                   [chinese](QWidget *parent)
                                   {
                                       return new EText(chinese ? QStringLiteral("确认填写的信息后完成。")
                                                                : QString("Review the information before finishing."),
                                                        parent);
                                   });
            preview->addWidget(wizard);
            wizard->setAllowJump(true);
            cases.append(
                {tr("WizardJumpExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*wizard=new EWizard(preview);wizard->setFixedWidth(620);wizard->setNextText(chinese ? "
                     "QStringLiteral(\"下一步\") : QString(\"Next\"));wizard->setPreviousText(chinese ? "
                     "QStringLiteral(\"上一步\") : QString(\"Previous\"));wizard->setFinishText(chinese ? "
                     "QStringLiteral(\"完成\") : QString(\"Finish\"));wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"填写信息\") : QString(\"Details\"),[chinese](QWidget *parent){auto *input=new "
                     "EInput(parent);input->setPlaceholderText(chinese ? QStringLiteral(\"输入名称\") : "
                     "QString(\"Enter a name\"));return input;});wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"确认\") : QString(\"Review\"),[chinese](QWidget *parent){return new "
                     "EText(chinese ? QStringLiteral(\"确认填写的信息后完成。\") : QString(\"Review the information "
                     "before finishing.\"),parent);});preview->addWidget(wizard);\nwizard->setAllowJump(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *wizard = new EWizard(preview);
            wizard->setFixedWidth(620);
            wizard->setNextText(chinese ? QStringLiteral("下一步") : QString("Next"));
            wizard->setPreviousText(chinese ? QStringLiteral("上一步") : QString("Previous"));
            wizard->setFinishText(chinese ? QStringLiteral("完成") : QString("Finish"));
            wizard->addPageFactory(chinese ? QStringLiteral("填写信息") : QString("Details"),
                                   [chinese](QWidget *parent)
                                   {
                                       auto *input = new EInput(parent);
                                       input->setPlaceholderText(chinese ? QStringLiteral("输入名称")
                                                                         : QString("Enter a name"));
                                       return input;
                                   });
            wizard->addPageFactory(chinese ? QStringLiteral("确认") : QString("Review"),
                                   [chinese](QWidget *parent)
                                   {
                                       return new EText(chinese ? QStringLiteral("确认填写的信息后完成。")
                                                                : QString("Review the information before finishing."),
                                                        parent);
                                   });
            preview->addWidget(wizard);
            wizard->addPage("Finish", new EText("Ready", wizard));
            wizard->setPageDisabled(1, true);
            cases.append(
                {tr("WizardDisabledExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*wizard=new EWizard(preview);wizard->setFixedWidth(620);wizard->setNextText(chinese ? "
                     "QStringLiteral(\"下一步\") : QString(\"Next\"));wizard->setPreviousText(chinese ? "
                     "QStringLiteral(\"上一步\") : QString(\"Previous\"));wizard->setFinishText(chinese ? "
                     "QStringLiteral(\"完成\") : QString(\"Finish\"));wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"填写信息\") : QString(\"Details\"),[chinese](QWidget *parent){auto *input=new "
                     "EInput(parent);input->setPlaceholderText(chinese ? QStringLiteral(\"输入名称\") : "
                     "QString(\"Enter a name\"));return input;});wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"确认\") : QString(\"Review\"),[chinese](QWidget *parent){return new "
                     "EText(chinese ? QStringLiteral(\"确认填写的信息后完成。\") : QString(\"Review the information "
                     "before finishing.\"),parent);});preview->addWidget(wizard);\nwizard->addPage(\"Finish\",new "
                     "EText(\"Ready\",wizard));wizard->setPageDisabled(1,true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *wizard = new EWizard(preview);
            wizard->setFixedWidth(620);
            wizard->setNextText(chinese ? QStringLiteral("下一步") : QString("Next"));
            wizard->setPreviousText(chinese ? QStringLiteral("上一步") : QString("Previous"));
            wizard->setFinishText(chinese ? QStringLiteral("完成") : QString("Finish"));
            wizard->addPageFactory(chinese ? QStringLiteral("填写信息") : QString("Details"),
                                   [chinese](QWidget *parent)
                                   {
                                       auto *input = new EInput(parent);
                                       input->setPlaceholderText(chinese ? QStringLiteral("输入名称")
                                                                         : QString("Enter a name"));
                                       return input;
                                   });
            wizard->addPageFactory(chinese ? QStringLiteral("确认") : QString("Review"),
                                   [chinese](QWidget *parent)
                                   {
                                       return new EText(chinese ? QStringLiteral("确认填写的信息后完成。")
                                                                : QString("Review the information before finishing."),
                                                        parent);
                                   });
            preview->addWidget(wizard);
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(wizard, &EWizard::completed, status, [status] { status->setText("Completed"); });
            QObject::connect(wizard, &EWizard::canceled, status, [status] { status->setText("Canceled"); });
            auto *reset = new EButton(chinese ? QStringLiteral("重置") : QString("Reset"), preview);
            preview->addWidget(reset);
            QObject::connect(reset, &EButton::clicked, wizard, &EWizard::reset);
            cases.append(
                {tr("WizardLifecycle"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*wizard=new EWizard(preview);wizard->setFixedWidth(620);wizard->setNextText(chinese ? "
                     "QStringLiteral(\"下一步\") : QString(\"Next\"));wizard->setPreviousText(chinese ? "
                     "QStringLiteral(\"上一步\") : QString(\"Previous\"));wizard->setFinishText(chinese ? "
                     "QStringLiteral(\"完成\") : QString(\"Finish\"));wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"填写信息\") : QString(\"Details\"),[chinese](QWidget *parent){auto *input=new "
                     "EInput(parent);input->setPlaceholderText(chinese ? QStringLiteral(\"输入名称\") : "
                     "QString(\"Enter a name\"));return input;});wizard->addPageFactory(chinese ? "
                     "QStringLiteral(\"确认\") : QString(\"Review\"),[chinese](QWidget *parent){return new "
                     "EText(chinese ? QStringLiteral(\"确认填写的信息后完成。\") : QString(\"Review the information "
                     "before finishing.\"),parent);});preview->addWidget(wizard);\nauto *status=new "
                     "EText(preview);preview->addWidget(status);QObject::connect(wizard,&EWizard::completed,status,["
                     "status]{status->setText(\"Completed\");});QObject::connect(wizard,&EWizard::canceled,status,["
                     "status]{status->setText(\"Canceled\");});auto *reset=new EButton(chinese ? "
                     "QStringLiteral(\"重置\") : "
                     "QString(\"Reset\"),preview);preview->addWidget(reset);QObject::connect(reset,&EButton::clicked,"
                     "wizard,&EWizard::reset);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
