#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QTreeWidget>
#include <QMetaProperty>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

EDeferred *deferredPreview(QWidget *parent, int height, const std::function<void(EContainer *)> &build)
{
    auto *loader = new EDeferred(parent);
    loader->setPlaceholderHeight(height);
    loader->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    loader->setFactory(
        [loader, build]
        {
            auto *content = new EContainer(loader);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            build(content);
            if (content->hasHeightForWidth())
            {
                loader->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
                loader->addWidget(content);
            }
            return content;
        });
    return loader;
}

void configureExample(QWidget *widget, bool chinese)
{
    const QString save = chinese ? QStringLiteral("保存") : QString("Save");
    const QStringList options =
        chinese ? QStringList{QStringLiteral("北京"), QStringLiteral("上海"), QStringLiteral("杭州")}
                : QStringList{"Beijing", "Shanghai", "Hangzhou"};
    const QVariantList nodes = {
        QVariantMap{{"key", "root"},
                    {"value", "root"},
                    {"label", "EUI"},
                    {"children",
                     QVariantList{QVariantMap{{"key", "widgets"}, {"value", "widgets"}, {"label", "Qt Widgets"}},
                                  QVariantMap{{"key", "cpp"}, {"value", "cpp"}, {"label", "C++"}}}}}};
    const QVariantList menuItems = {
        QVariantMap{{"key", "new"}, {"label", chinese ? QStringLiteral("新建") : QString("New")}},
        QVariantMap{{"key", "save"}, {"label", save}},
        QVariantMap{
            {"key", "delete"}, {"label", chinese ? QStringLiteral("删除") : QString("Delete")}, {"disabled", true}}};
    if (auto *button = qobject_cast<QPushButton *>(widget))
    {
        if (button->text().isEmpty() && !qobject_cast<EBacktop *>(button))
            button->setText(save);
    }
    if (auto *label = qobject_cast<EText *>(widget))
        if (label->text().isEmpty())
            label->setText(chinese ? QStringLiteral("轻松构建桌面应用")
                                   : QString("Build desktop applications with ease"));
    if (auto *button = qobject_cast<EButton *>(widget))
    {
        if (!qobject_cast<ETextButton *>(button) && !qobject_cast<EFloatButton *>(button))
            button->setStyleType(EStyle::Primary);
    }
    if (auto *icon = qobject_cast<EIcon *>(widget))
        icon->setIconSource(int(EIcons::IconType::STAR));
    if (auto *link = qobject_cast<ELink *>(widget))
    {
        link->setText("EUI on GitHub");
        link->setUrl(QUrl("https://github.com/lihechuan/EUI"));
    }
    if (auto *text = qobject_cast<ECopyableText *>(widget))
        text->setText("EUI-QtWidgets");
    if (auto *rectangle = qobject_cast<ERectangle *>(widget))
        rectangle->setColor(QColor("#91caff"));
    if (auto *gradient = qobject_cast<EAdvancedRectangle *>(widget))
        gradient->setGradient(QColor("#91caff"), QColor("#722ed1"));
    if (auto *input = qobject_cast<EInput *>(widget))
        input->setPlaceholderText(chinese ? QStringLiteral("请输入内容") : QString("Enter text"));
    if (auto *input = qobject_cast<EAutocomplete *>(widget))
        input->setSuggestions(options);
    if (auto *input = qobject_cast<ETextArea *>(widget))
    {
        input->setRows(3);
        input->setShowWordLimit(true);
        input->setMaximumLength(200);
        input->setPlaceholderText(chinese ? QStringLiteral("输入多行内容…") : QString("Enter multiple lines…"));
    }
    if (auto *otp = qobject_cast<EInputOtp *>(widget))
        otp->setValue("123");
    if (auto *skeleton = qobject_cast<ESkeleton *>(widget))
        skeleton->setCount(2);
    if (auto *mention = qobject_cast<EMention *>(widget))
    {
        mention->setSuggestions({"Alice", "Bob", "Carol"});
        mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员") : QString("Type @ to mention someone"));
    }
    if (auto *select = qobject_cast<ESelect *>(widget))
        if (!qobject_cast<ETimeSelect *>(select))
        {
            select->addItems(options);
            select->setFilterable(true);
        }
    if (auto *list = qobject_cast<EListbox *>(widget))
    {
        list->addItems(options);
        list->setMultiple(true);
    }
    if (auto *group = qobject_cast<ECheckBoxGroup *>(widget))
        group->setOptions(options);
    if (auto *group = qobject_cast<ERadioGroup *>(widget))
    {
        group->setOptions(options);
        group->setValue(options.first());
    }
    if (auto *checkbox = qobject_cast<QCheckBox *>(widget))
        if (!qobject_cast<ESwitch *>(checkbox))
            checkbox->setText(chinese ? QStringLiteral("接收通知") : QString("Receive notifications"));
    if (auto *radio = qobject_cast<QRadioButton *>(widget))
        radio->setText(options.first());
    if (auto *slider = qobject_cast<ESlider *>(widget))
        slider->setValue(40);
    if (auto *knob = qobject_cast<EKnob *>(widget))
        knob->setValue(65);
    if (auto *spin = qobject_cast<ESpinBox *>(widget))
        spin->setValue(12.5);
    if (auto *rate = qobject_cast<ERate *>(widget))
        rate->setValue(3);
    if (auto *tags = qobject_cast<EInputTag *>(widget))
    {
        tags->setValues({"Vue", "React"});
        tags->setClearable(true);
    }
    if (auto *transfer = qobject_cast<ETransfer *>(widget))
    {
        transfer->setItems(options);
        transfer->setSelectedKeys({options.first()});
    }
    if (auto *select = qobject_cast<ETreeSelect *>(widget))
        select->setNodes(nodes);
    if (auto *label = qobject_cast<ELabel *>(widget))
        label->setText(chinese ? QStringLiteral("姓名") : QString("Name"));
    if (auto *label = qobject_cast<EFloatLabel *>(widget))
    {
        label->setLabel(chinese ? QStringLiteral("邮箱") : QString("Email"));
        label->setControl(new EInput(label));
    }
    if (auto *group = qobject_cast<EInputGroup *>(widget))
    {
        group->addWidget(new EText("https://", group));
        auto *input = new EInput(group);
        input->setText("easy-ui.cn");
        group->addWidget(input, 1);
    }
    if (auto *editor = qobject_cast<ETextEditor *>(widget))
        editor->setHtml(
            chinese
                ? QStringLiteral("<h2>EUI 富文本编辑器</h2><p>选中文字后设置<b>粗体</b>、颜色或列表。</p>")
                : QString("<h2>EUI rich text editor</h2><p>Select text to change <b>weight</b>, color, or lists.</p>"));
    if (auto *form = qobject_cast<EForm *>(widget))
    {
        auto *field = new EFormItem(form);
        field->setField("name", chinese ? QStringLiteral("姓名") : QString("Name"), new EInput(field));
        field->setRequired(true);
        form->addField(field);
        auto *submit = new EButton(save, form);
        form->addWidget(submit);
        QObject::connect(submit, &QPushButton::clicked, form, &EForm::submit);
    }
    if (auto *field = qobject_cast<EFormItem *>(widget))
    {
        field->setField("email", chinese ? QStringLiteral("邮箱") : QString("Email"), new EInput(field));
        field->setRequired(true);
    }
    if (auto *card = qobject_cast<ECard *>(widget))
    {
        card->setTitle(chinese ? QStringLiteral("项目概览") : QString("Project overview"));
        card->addWidget(new EText(chinese ? QStringLiteral("统一的组件、主题和交互。")
                                          : QString("Consistent components, themes, and interactions."),
                                  card));
    }
    if (auto *avatar = qobject_cast<EAvatar *>(widget))
        avatar->setName("Qt");
    if (auto *avatars = qobject_cast<EAvatarGroup *>(widget))
        avatars->setNames({"Qt", "EU", "C+"});
    if (auto *badge = qobject_cast<EBadge *>(widget))
    {
        badge->setContent(new EButton(chinese ? QStringLiteral("消息") : QString("Messages"), badge));
        badge->setValue(12);
    }
    if (auto *chip = qobject_cast<EChip *>(widget))
        chip->setText("Qt Widgets");
    if (auto *table = qobject_cast<ETable *>(widget))
    {
        table->setColumns({"name", "role", "age"},
                          {chinese ? QStringLiteral("姓名") : QString("Name"),
                           chinese ? QStringLiteral("角色") : QString("Role"),
                           chinese ? QStringLiteral("年龄") : QString("Age")});
        table->setRows({QVariantMap{{"name", "Alice"}, {"role", "Developer"}, {"age", 28}},
                        QVariantMap{{"name", "Bob"}, {"role", "Designer"}, {"age", 32}},
                        QVariantMap{{"name", "Carol"}, {"role", "Tester"}, {"age", 25}}});
        table->setSortingEnabled(true);
        table->setMinimumHeight(180);
    }
    if (auto *tree = qobject_cast<ETree *>(widget))
    {
        tree->setCheckable(true);
        tree->setNodes(nodes);
        tree->setMinimumHeight(180);
    }
    if (auto *list = qobject_cast<EList *>(widget))
    {
        QStringList values = options;
        if (qobject_cast<EListy *>(list))
        {
            values.clear();
            for (int i = 0; i < 10000; ++i)
                values << QString("Record %1").arg(i + 1);
        }
        list->setItems(values);
    }
    if (auto *empty = qobject_cast<EEmpty *>(widget))
        empty->setDescription(chinese ? QStringLiteral("暂无数据") : QString("No data"));
    if (auto *result = qobject_cast<EResult *>(widget))
        result->setResult(chinese ? QStringLiteral("操作成功") : QString("Completed"),
                          chinese ? QStringLiteral("项目已经保存。") : QString("The project has been saved."));
    if (auto *progress = qobject_cast<EProgress *>(widget))
        progress->setValue(65);
    if (auto *progress = qobject_cast<ECircleProgress *>(widget))
        progress->setPercentage(65);
    if (auto *statistic = qobject_cast<EStatistic *>(widget))
    {
        statistic->setTitle(chinese ? QStringLiteral("活跃用户") : QString("Active users"));
        statistic->setValue(12345);
    }
    if (auto *countdown = qobject_cast<ECountdown *>(widget))
        countdown->setDeadline(QDateTime::currentDateTime().addSecs(3600));
    if (auto *pagination = qobject_cast<EPagination *>(widget))
        pagination->setTotal(123);
    if (auto *descriptions = qobject_cast<EDescriptions *>(widget))
        descriptions->setItems({{"Project", "EUI-QtWidgets"}, {"Language", "C++17"}, {"UI", "Qt Widgets"}});
    if (auto *segmented = qobject_cast<ESegmented *>(widget))
        segmented->setOptions({"Day", "Week", "Month"});
    if (auto *collapse = qobject_cast<ECollapse *>(widget))
    {
        collapse->setModel({QVariantMap{{"name", "details"},
                                        {"title", chinese ? QStringLiteral("项目详情") : QString("Project details")},
                                        {"content", "EUI-QtWidgets"}},
                            QVariantMap{{"name", "build"},
                                        {"title", chinese ? QStringLiteral("构建方式") : QString("Build system")},
                                        {"content", "CMake / C++17"}}});
        collapse->setActiveNames({"details"});
    }
    if (auto *timeline = qobject_cast<ETimeline *>(widget))
        timeline->setModel(
            {QVariantMap{{"timestamp", "09:00"},
                         {"content", chinese ? QStringLiteral("项目已创建") : QString("Project created")}},
             QVariantMap{{"timestamp", "10:30"},
                         {"content", chinese ? QStringLiteral("组件已添加") : QString("Components added")}},
             QVariantMap{{"timestamp", "12:00"},
                         {"content", chinese ? QStringLiteral("构建通过") : QString("Build passed")}}});
    if (auto *list = qobject_cast<EOrderList *>(widget))
        list->setItems(options);
    if (auto *terminal = qobject_cast<ETerminal *>(widget))
        terminal->setWelcome("EUI command handler — help, clear, echo <text>");
    if (auto *code = qobject_cast<ECodeView *>(widget))
        code->setCode("#include <EUI.h>\nauto *button = new EUI::EButton(\"Save\", "
                      "parent);\nbutton->setStyleType(EUI::EStyle::Primary);");

    if (auto *chart = qobject_cast<EChart *>(widget))
        chart->setModel({QVariantMap{{"label", "Mon"}, {"value", 16}},
                         QVariantMap{{"label", "Tue"}, {"value", 28}},
                         QVariantMap{{"label", "Wed"}, {"value", 21}},
                         QVariantMap{{"label", "Thu"}, {"value", 35}},
                         QVariantMap{{"label", "Fri"}, {"value", 30}}});
    if (auto *meter = qobject_cast<EMeterGroup *>(widget))
        meter->setValues({QVariantMap{{"label", "CPU"}, {"value", 30}},
                          QVariantMap{{"label", "Memory"}, {"value", 45}},
                          QVariantMap{{"label", "Other"}, {"value", 25}}});
    if (auto *inplace = qobject_cast<EInplace *>(widget))
    {
        const auto text = chinese ? QStringLiteral("点击编辑") : QString("Click to edit");
        inplace->setText(text);
        inplace->setEditorFactory([text](QWidget *parent) {
            auto *input = new EInput(parent);
            input->setText(text);
            return input;
        });
    }
    if (auto *carousel = qobject_cast<ECarousel *>(widget))
        for (const auto &label : options)
        {
            auto *slide = new EText(label, carousel);
            slide->setAlignment(Qt::AlignCenter);
            slide->setMinimumHeight(120);
            carousel->addSlide(slide);
        }
    if (auto *state = qobject_cast<EStatusView *>(widget))
    {
        state->setState(EStatusView::Error);
        QObject::connect(state,
                         &EStatusView::retry,
                         state,
                         [state]
                         {
                             state->setState(EStatusView::Loading);
                             QTimer::singleShot(
                                 500, state, [state] { state->setContent(new EText("Loaded successfully", state)); });
                         });
    }
    if (auto *deferred = qobject_cast<EDeferred *>(widget))
        deferred->setFactory([] { return new EText("Created when visible"); });
    if (auto *board = qobject_cast<ETaskBoard *>(widget))
        board->setTasks({QVariantMap{{"key", "a"},
                                     {"title", chinese ? QStringLiteral("设计界面") : QString("Design interface")},
                                     {"status", "todo"}},
                         QVariantMap{{"key", "b"},
                                     {"title", chinese ? QStringLiteral("实现组件") : QString("Implement components")},
                                     {"status", "doing"}},
                         QVariantMap{{"key", "c"},
                                     {"title", chinese ? QStringLiteral("建立工程") : QString("Create project")},
                                     {"status", "done"}}});
    if (auto *scheduler = qobject_cast<EScheduler *>(widget))
    {
        const auto start = QDateTime(QDate::currentDate(), QTime(10, 0));
        scheduler->setEvents({QVariantMap{{"key", "review"},
                                          {"title", chinese ? QStringLiteral("设计评审") : QString("Design review")},
                                          {"start", start},
                                          {"end", start.addSecs(3600)}}});
    }
    if (auto *chart = qobject_cast<EECharts *>(widget))
        chart->setOption(
            {{"tooltip", QJsonObject{}},
             {"xAxis", QJsonObject{{"type", "category"}, {"data", QJsonArray{"Mon", "Tue", "Wed", "Thu", "Fri"}}}},
             {"yAxis", QJsonObject{{"type", "value"}}},
             {"series", QJsonArray{QJsonObject{{"type", "bar"}, {"data", QJsonArray{16, 28, 21, 35, 30}}}}}});
    if (auto *player = qobject_cast<EMediaPlayer *>(widget))
    {
        auto *picker = new EFilePicker(player);
        player->addWidget(picker);
        QObject::connect(picker,
                         &EFilePicker::pathChanged,
                         player,
                         [player](const QString &path) { player->setSource(QUrl::fromLocalFile(path)); });
    }
    if (auto *tabs = qobject_cast<ETabs *>(widget))
    {
        tabs->addTab(new EText("Overview"), chinese ? QStringLiteral("概览") : QString("Overview"));
        tabs->addTab(new EText("Settings"), chinese ? QStringLiteral("设置") : QString("Settings"));
        tabs->setClosable(true);
    }
    if (auto *steps = qobject_cast<ESteps *>(widget))
        steps->setSteps({"Create", "Configure", "Complete"});
    if (auto *breadcrumb = qobject_cast<EBreadcrumb *>(widget))
        breadcrumb->setItems({"Home", "Components", "Qt Widgets"});
    if (auto *header = qobject_cast<EPageHeader *>(widget))
    {
        header->setTitle("EUI-QtWidgets");
        header->setSubtitle(chinese ? QStringLiteral("桌面应用组件库") : QString("Desktop component library"));
    }
    if (auto *menu = qobject_cast<EMenu *>(widget))
        menu->setItems(menuItems);
    if (auto *menu = qobject_cast<EDropdown *>(widget))
        menu->setItems(menuItems);
    if (auto *bar = qobject_cast<EMenuBar *>(widget))
    {
        auto *menu = new EMenu(bar);
        menu->setTitle("File");
        menu->setItems(menuItems);
        bar->addMenu(menu);
    }
    if (auto *sidebar = qobject_cast<ESidebar *>(widget))
        sidebar->setItems(menuItems);
    if (auto *dock = qobject_cast<EDock *>(widget))
        dock->setItems({"⌂", "✉", "⚙"});
    if (auto *mega = qobject_cast<EMegaMenu *>(widget))
        mega->setGroups({QVariantMap{{"label", "Project"}, {"children", menuItems}},
                         QVariantMap{{"label", "Edit"}, {"children", menuItems}}});
    if (auto *wizard = qobject_cast<EWizard *>(widget))
    {
        wizard->addPage("Create", new EInput(wizard));
        wizard->addPage("Configure", new EText("Choose project settings", wizard));
        wizard->addPage("Complete", new EText("Ready", wizard));
    }
    if (auto *bar = qobject_cast<EToolBar *>(widget))
    {
        bar->addAction("New");
        bar->addAction(save);
        bar->addSeparator();
        bar->addAction("Settings");
    }
    if (auto *bar = qobject_cast<EAppBar *>(widget))
        bar->setTitle("EUI application");
    if (auto *group = qobject_cast<EFloatButtonGroup *>(widget))
    {
        group->addWidget(new EFloatButton(group));
        group->addWidget(new EFloatButton(group));
    }
    if (auto *trap = qobject_cast<EFocusTrap *>(widget))
    {
        trap->addWidget(new EInput(trap));
        trap->addWidget(new EInput(trap));
        trap->addWidget(new EButton("Tab cycles in this panel", trap));
    }
    if (auto *anchor = qobject_cast<EAnchor *>(widget))
    {
        auto *area    = new EScrollbar(anchor);
        auto *content = new EContainer;
        for (const auto &label : options)
        {
            auto *section = new EText(label, content);
            section->setMinimumHeight(180);
            content->addWidget(section);
            anchor->addAnchor(label, section, area);
        }
        area->setWidget(content);
        area->setMaximumHeight(180);
        anchor->addWidget(area);
    }
    if (auto *fieldset = qobject_cast<EFieldset *>(widget))
    {
        fieldset->setTitle("Project settings");
        fieldset->setContent(new EInput(fieldset));
        fieldset->setToggleable(true);
    }
    if (auto *splitter = qobject_cast<ESplitter *>(widget))
    {
        splitter->addWidget(new EText("Navigation", splitter));
        splitter->addWidget(new EText("Workspace", splitter));
    }
    if (auto *row = qobject_cast<ERow *>(widget))
        for (const auto &label : options)
            row->addWidget(new EButton(label, row), 8);
    if (auto *scroll = qobject_cast<EScrollbar *>(widget))
    {
        auto *content = new EContainer;
        for (int i = 0; i < 20; ++i)
            content->addWidget(new EText(QString("Row %1").arg(i + 1), content));
        scroll->setWidget(content);
        scroll->setMaximumHeight(220);
        if (auto *parallax = qobject_cast<EParallaxView *>(scroll))
            if (auto *layer = content->findChild<EText *>())
                parallax->addLayer(layer, .5);
        if (auto *infinite = qobject_cast<EInfiniteScroll *>(scroll))
        {
            QObject::connect(infinite,
                             &EInfiniteScroll::loadMore,
                             content,
                             [infinite, content]
                             {
                                 for (int i = 0; i < 10; ++i)
                                     content->addWidget(new EText("Loaded row", content));
                                 infinite->setLoading(false);
                             });
        }
    }
    if (auto *alert = qobject_cast<EAlert *>(widget))
        alert->setText(chinese ? QStringLiteral("项目已保存，可以继续编辑。")
                               : QString("Project saved. You can continue editing."));
    if (auto *container = qobject_cast<EContainer *>(widget))
        if (container->contentLayout()->count() == 0 && !qobject_cast<ETimeline *>(container))
        {
            container->addWidget(new EText("EUI-QtWidgets", container));
            container->addWidget(new EButton(save, container));
        }
    if (auto *image = qobject_cast<EImage *>(widget))
    {
        QImage picture(400, 200, QImage::Format_RGB32);
        picture.fill(QColor("#91caff"));
        image->setImage(picture);
    }
    if (auto *compare = qobject_cast<ECompare *>(widget))
    {
        QImage before(400, 200, QImage::Format_RGB32), after(400, 200, QImage::Format_RGB32);
        before.fill(QColor("#91caff"));
        after.fill(QColor("#d3adf7"));
        compare->setImages(before, after);
    }
}
