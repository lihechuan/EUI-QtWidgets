#include <QTimer>
#include <QJsonDocument>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> feedbackExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EAlert")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *success = new EAlert(preview);
            success->setTitle(tr("SavedSuccessfully"));
            success->setDescription(tr("YourChangesHaveBeenSavedToThe"));
            success->setStyleType(EStyle::Success);
            preview->addWidget(success);
            auto *warning = new EAlert(preview);
            warning->setTitle(tr("ReviewTheSettingsBeforeContinuing"));
            warning->setStyleType(EStyle::Warning);
            warning->setClosable(false);
            preview->addWidget(warning);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *success = new EAlert(preview);
success->setTitle(QStringLiteral("保存成功"));
success->setDescription(QStringLiteral("修改已保存到当前项目。"));
success->setStyleType(EStyle::Success);
preview->addWidget(success);
auto *warning = new EAlert(preview);
warning->setTitle(QStringLiteral("请确认配置后继续"));
warning->setStyleType(EStyle::Warning);
warning->setClosable(false);
preview->addWidget(warning);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *success = new EAlert(preview);
success->setTitle(QStringLiteral("Saved successfully"));
success->setDescription(QStringLiteral("Your changes have been saved to the current project."));
success->setStyleType(EStyle::Success);
preview->addWidget(success);
auto *warning = new EAlert(preview);
warning->setTitle(QStringLiteral("Review the settings before continuing"));
warning->setStyleType(EStyle::Warning);
warning->setClosable(false);
preview->addWidget(warning);)CPP"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = preview;
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);

            for (const auto value : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
            {
                auto *alert = new EAlert(row);
                alert->setFixedWidth(360);
                alert->setTitle(tr("ProjectStatus"));
                alert->setDescription(tr("ThisExampleShowsFeedbackMessagesInDifferentSemantic"));
                alert->setStyleType(value);
                row->addWidget(alert);
            }
            cases.append({tr("SemanticFeedback"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new ESpace(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = preview;
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);

for (const auto value : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
{
    auto *alert = new EAlert(row);
    alert->setFixedWidth(360);
    alert->setTitle(QStringLiteral("项目状态"));
    alert->setDescription(QStringLiteral("此示例展示不同语义颜色下的反馈信息。"));
    alert->setStyleType(value);
    row->addWidget(alert);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new ESpace(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = preview;
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);

for (const auto value : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
{
    auto *alert = new EAlert(row);
    alert->setFixedWidth(360);
    alert->setTitle(QStringLiteral("Project status"));
    alert->setDescription(QStringLiteral("This example shows feedback messages in different semantic colors."));
    alert->setStyleType(value);
    row->addWidget(alert);
})CPP"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = preview;
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);

            for (const auto value : {QString("light"), QString("dark"), QString("plain")})
            {
                auto *alert = new EAlert(row);
                alert->setFixedWidth(360);
                alert->setTitle(tr("ProjectStatus"));
                alert->setDescription(tr("ThisExampleShowsFeedbackMessagesInDifferentSemantic"));
                alert->setEffect(value);
                row->addWidget(alert);
            }
            cases.append({tr("Effects"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new ESpace(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = preview;
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);

for (const auto value : {QString("light"), QString("dark"), QString("plain")})
{
    auto *alert = new EAlert(row);
    alert->setFixedWidth(360);
    alert->setTitle(QStringLiteral("项目状态"));
    alert->setDescription(QStringLiteral("此示例展示不同语义颜色下的反馈信息。"));
    alert->setEffect(value);
    row->addWidget(alert);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new ESpace(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = preview;
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);

for (const auto value : {QString("light"), QString("dark"), QString("plain")})
{
    auto *alert = new EAlert(row);
    alert->setFixedWidth(360);
    alert->setTitle(QStringLiteral("Project status"));
    alert->setDescription(QStringLiteral("This example shows feedback messages in different semantic colors."));
    alert->setEffect(value);
    row->addWidget(alert);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *alert = new EAlert(preview);
            alert->setFixedWidth(480);
            alert->setCenter(true);
            alert->setCloseText(tr("GotIt"));
            alert->setTitle(tr("UpdateReady"));
            alert->setDescription(tr("ClickTheTextOnTheRightToDismiss"));
            preview->addWidget(alert);
            cases.append({tr("CenteredCloseAction"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *alert = new EAlert(preview);
alert->setFixedWidth(480);
alert->setCenter(true);
alert->setCloseText(QStringLiteral("知道了"));
alert->setTitle(QStringLiteral("更新已就绪"));
alert->setDescription(QStringLiteral("点击右侧文字关闭本条信息。"));
preview->addWidget(alert);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *alert = new EAlert(preview);
alert->setFixedWidth(480);
alert->setCenter(true);
alert->setCloseText(QStringLiteral("Got it"));
alert->setTitle(QStringLiteral("Update ready"));
alert->setDescription(QStringLiteral("Click the text on the right to dismiss this message."));
preview->addWidget(alert);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *alert = new EAlert(preview);
            alert->setFixedWidth(480);
            alert->setClosable(false);
            alert->setStyleType(EStyle::Info);
            alert->setTitle(tr("ReadOnlyAnnouncement"));
            alert->setDescription(tr("ImportantInformationCanRemainVisible"));
            preview->addWidget(alert);
            cases.append({tr("PersistentAnnouncement"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *alert = new EAlert(preview);
alert->setFixedWidth(480);
alert->setClosable(false);
alert->setStyleType(EStyle::Info);
alert->setTitle(QStringLiteral("只读公告"));
alert->setDescription(QStringLiteral("重要信息可以持续展示。"));
preview->addWidget(alert);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *alert = new EAlert(preview);
alert->setFixedWidth(480);
alert->setClosable(false);
alert->setStyleType(EStyle::Info);
alert->setTitle(QStringLiteral("Read-only announcement"));
alert->setDescription(QStringLiteral("Important information can remain visible."));
preview->addWidget(alert);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EDrawer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDrawer"), preview);
            preview->addWidget(button);
            auto *panel = new EDrawer(preview);
            panel->setTitle(tr("ConfirmBeforeClosing"));
            panel->setDestroyOnClose(true);
            panel->setShowFooter(false);
            panel->setResizable(true);
            panel->setContentFactory(
                [text = tr("ContentIsDestroyedAfterClosingAndRecreatedWhen")](QWidget *owner)
                {
                    auto *textWidget = new EText(text, owner);
                    textWidget->setWordWrap(true);
                    return textWidget;
                });
            auto *confirmation = new EDialog(preview);
            confirmation->setTitle(tr("ConfirmClose"));
            confirmation->setText(tr("CloseTheCurrentPanel"));
            auto pending = QSharedPointer<std::function<void(bool)>>::create();
            panel->setAsyncBeforeClose(
                [confirmation, pending](std::function<void(bool)> done)
                {
                    *pending = std::move(done);
                    confirmation->open();
                });
            QObject::connect(confirmation,
                             &QDialog::accepted,
                             confirmation,
                             [pending]
                             {
                                 auto done = std::move(*pending);
                                 *pending  = {};
                                 if (done)
                                     done(true);
                             });
            QObject::connect(confirmation,
                             &QDialog::rejected,
                             confirmation,
                             [pending]
                             {
                                 auto done = std::move(*pending);
                                 *pending  = {};
                                 if (done)
                                     done(false);
                             });
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            cases.append({tr("CloseGuardsAndResizing"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开抽屉"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setTitle(QStringLiteral("关闭前确认"));
panel->setDestroyOnClose(true);
panel->setShowFooter(false);
panel->setResizable(true);
panel->setContentFactory([text = QStringLiteral("内容在关闭后销毁，再次打开时重新创建。")](QWidget *owner) {
    auto *textWidget = new EText(text, owner);
    textWidget->setWordWrap(true);
    return textWidget;
});
auto *confirmation = new EDialog(preview);
confirmation->setTitle(QStringLiteral("确认关闭"));
confirmation->setText(QStringLiteral("确定关闭当前面板？"));
auto pending = QSharedPointer<std::function<void(bool)>>::create();
panel->setAsyncBeforeClose([confirmation, pending](std::function<void(bool)> done) {
    *pending = std::move(done);
    confirmation->open();
});
QObject::connect(confirmation, &QDialog::accepted, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(true);
});
QObject::connect(confirmation, &QDialog::rejected, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(false);
});
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open drawer"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setTitle(QStringLiteral("Confirm before closing"));
panel->setDestroyOnClose(true);
panel->setShowFooter(false);
panel->setResizable(true);
panel->setContentFactory([text = QStringLiteral("Content is destroyed after closing and recreated when opened again.")](QWidget *owner) {
    auto *textWidget = new EText(text, owner);
    textWidget->setWordWrap(true);
    return textWidget;
});
auto *confirmation = new EDialog(preview);
confirmation->setTitle(QStringLiteral("Confirm close"));
confirmation->setText(QStringLiteral("Close the current panel?"));
auto pending = QSharedPointer<std::function<void(bool)>>::create();
panel->setAsyncBeforeClose([confirmation, pending](std::function<void(bool)> done) {
    *pending = std::move(done);
    confirmation->open();
});
QObject::connect(confirmation, &QDialog::accepted, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(true);
});
QObject::connect(confirmation, &QDialog::rejected, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(false);
});
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDrawer"), preview);
            preview->addWidget(button);
            auto *panel = new EDrawer(preview);
            panel->setShowFooter(false);
            panel->setTitle(tr("ProjectDetails"));

            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            auto *content = new EContainer(panel);
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *text = new EText(tr("ViewTheProjectStatusOrChangeSettings"), content);
            text->setWordWrap(true);
            text->setProperty("galleryRegular", true);
            content->addWidget(text);
            auto *input = new EInput(content);
            input->setPlaceholderText(tr("EnterAProjectName"));
            content->addWidget(input);
            auto *done = new EButton(tr("Done"), content);
            done->setStyleType(EStyle::Primary);
            content->addWidget(done);
            panel->setContent(content);
            QObject::connect(done, &EButton::clicked, panel, &EDialog::close);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开抽屉"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("项目详情"));

QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
auto *content = new EContainer(panel);
content->setSpacing(20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("在此查看项目状态或进行设置。抽屉保留当前页面的上下文。"), content);
text->setWordWrap(true);
text->setProperty("galleryRegular", true);
content->addWidget(text);
auto *input = new EInput(content);
input->setPlaceholderText(QStringLiteral("输入项目名称"));
content->addWidget(input);
auto *done = new EButton(QStringLiteral("完成"), content);
done->setStyleType(EStyle::Primary);
content->addWidget(done);
panel->setContent(content);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open drawer"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("Project details"));

QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
auto *content = new EContainer(panel);
content->setSpacing(20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("View the project status or change settings here. The drawer preserves the context of the current page."), content);
text->setWordWrap(true);
text->setProperty("galleryRegular", true);
content->addWidget(text);
auto *input = new EInput(content);
input->setPlaceholderText(QStringLiteral("Enter a project name"));
content->addWidget(input);
auto *done = new EButton(QStringLiteral("Done"), content);
done->setStyleType(EStyle::Primary);
content->addWidget(done);
panel->setContent(content);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDrawer"), preview);
            preview->addWidget(button);
            auto *panel = new EDrawer(preview);
            panel->setShowFooter(false);
            panel->setTitle(tr("ProjectDetails"));
            panel->setEdge(Qt::LeftEdge);
            panel->setDrawerSize(360);
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            auto *content = new EContainer(panel);
            content->setSpacing(16);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *text = new EText(tr("WorkWithProjectContentInTheDrawer"), content);
            text->setWordWrap(true);

            content->addWidget(text);
            auto *input = new EInput(content);
            input->setPlaceholderText(tr("ProjectName"));
            content->addWidget(input);
            auto *done = new EButton(tr("Done"), content);
            done->setStyleType(EStyle::Primary);
            content->addWidget(done);
            panel->setContent(content);
            QObject::connect(done, &EButton::clicked, panel, &EDialog::close);
            cases.append({tr("LeftDrawer"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开抽屉"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("项目详情"));
panel->setEdge(Qt::LeftEdge);
panel->setDrawerSize(360);
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
auto *content = new EContainer(panel);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("在抽屉中处理项目内容。"), content);
text->setWordWrap(true);

content->addWidget(text);
auto *input = new EInput(content);
input->setPlaceholderText(QStringLiteral("项目名称"));
content->addWidget(input);
auto *done = new EButton(QStringLiteral("完成"), content);
done->setStyleType(EStyle::Primary);
content->addWidget(done);
panel->setContent(content);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open drawer"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("Project details"));
panel->setEdge(Qt::LeftEdge);
panel->setDrawerSize(360);
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
auto *content = new EContainer(panel);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("Work with project content in the drawer."), content);
text->setWordWrap(true);

content->addWidget(text);
auto *input = new EInput(content);
input->setPlaceholderText(QStringLiteral("Project name"));
content->addWidget(input);
auto *done = new EButton(QStringLiteral("Done"), content);
done->setStyleType(EStyle::Primary);
content->addWidget(done);
panel->setContent(content);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDrawer"), preview);
            preview->addWidget(button);
            auto *panel = new EDrawer(preview);
            panel->setShowFooter(false);
            panel->setTitle(tr("ProjectDetails"));
            panel->setEdge(Qt::BottomEdge);
            panel->setDrawerSize("45%");
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            auto *content = new EContainer(panel);
            content->setSpacing(16);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *text = new EText(tr("WorkWithProjectContentInTheDrawer"), content);
            text->setWordWrap(true);

            content->addWidget(text);
            auto *input = new EInput(content);
            input->setPlaceholderText(tr("ProjectName"));
            content->addWidget(input);
            auto *done = new EButton(tr("Done"), content);
            done->setStyleType(EStyle::Primary);
            content->addWidget(done);
            panel->setContent(content);
            QObject::connect(done, &EButton::clicked, panel, &EDialog::close);
            cases.append({tr("BottomDrawer"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开抽屉"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("项目详情"));
panel->setEdge(Qt::BottomEdge);
panel->setDrawerSize("45%");
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
auto *content = new EContainer(panel);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("在抽屉中处理项目内容。"), content);
text->setWordWrap(true);

content->addWidget(text);
auto *input = new EInput(content);
input->setPlaceholderText(QStringLiteral("项目名称"));
content->addWidget(input);
auto *done = new EButton(QStringLiteral("完成"), content);
done->setStyleType(EStyle::Primary);
content->addWidget(done);
panel->setContent(content);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open drawer"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("Project details"));
panel->setEdge(Qt::BottomEdge);
panel->setDrawerSize("45%");
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
auto *content = new EContainer(panel);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("Work with project content in the drawer."), content);
text->setWordWrap(true);

content->addWidget(text);
auto *input = new EInput(content);
input->setPlaceholderText(QStringLiteral("Project name"));
content->addWidget(input);
auto *done = new EButton(QStringLiteral("Done"), content);
done->setStyleType(EStyle::Primary);
content->addWidget(done);
panel->setContent(content);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenResizableDrawer"), preview);
            preview->addWidget(button);
            auto *panel = new EDrawer(preview);
            panel->setShowFooter(false);
            panel->setTitle(tr("ProjectDetails2"));
            panel->setResizable(true);
            panel->setMinimumSize(240);
            panel->setDrawerSize("40%");
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            panel->setText(tr("DragTheDrawerEdgeToResizeIt"));
            auto *done = new EButton(tr("Done"), panel);
            panel->setFooterWidget(done);
            QObject::connect(done, &EButton::clicked, panel, &EDialog::close);
            cases.append({tr("ResizableDrawerFooter"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开可调整抽屉"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("项目资料"));
panel->setResizable(true);
panel->setMinimumSize(240);
panel->setDrawerSize("40%");
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
panel->setText(QStringLiteral("拖动抽屉边缘调整尺寸。"));
auto *done = new EButton(QStringLiteral("完成"), panel);
panel->setFooterWidget(done);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open resizable drawer"), preview);
preview->addWidget(button);
auto *panel = new EDrawer(preview);
panel->setShowFooter(false);
panel->setTitle(QStringLiteral("Project details"));
panel->setResizable(true);
panel->setMinimumSize(240);
panel->setDrawerSize("40%");
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
panel->setText(QStringLiteral("Drag the drawer edge to resize it."));
auto *done = new EButton(QStringLiteral("Done"), panel);
panel->setFooterWidget(done);
QObject::connect(done, &EButton::clicked, panel, &EDialog::close);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EDialog")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDialog"), preview);
            preview->addWidget(button);
            auto *panel = new EDialog(preview);
            panel->setTitle(tr("ConfirmBeforeClosing"));
            panel->setDestroyOnClose(true);
            panel->setShowFooter(false);
            panel->setDraggable(true);
            panel->setContentFactory(
                [text = tr("ContentIsDestroyedAfterClosingAndRecreatedWhen")](QWidget *owner)
                {
                    auto *textWidget = new EText(text, owner);
                    textWidget->setWordWrap(true);
                    return textWidget;
                });
            auto *confirmation = new EDialog(preview);
            confirmation->setTitle(tr("ConfirmClose"));
            confirmation->setText(tr("CloseTheCurrentPanel"));
            auto pending = QSharedPointer<std::function<void(bool)>>::create();
            panel->setAsyncBeforeClose(
                [confirmation, pending](std::function<void(bool)> done)
                {
                    *pending = std::move(done);
                    confirmation->open();
                });
            QObject::connect(confirmation,
                             &QDialog::accepted,
                             confirmation,
                             [pending]
                             {
                                 auto done = std::move(*pending);
                                 *pending  = {};
                                 if (done)
                                     done(true);
                             });
            QObject::connect(confirmation,
                             &QDialog::rejected,
                             confirmation,
                             [pending]
                             {
                                 auto done = std::move(*pending);
                                 *pending  = {};
                                 if (done)
                                     done(false);
                             });
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            cases.append({tr("CloseGuardsAndDragging"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开对话框"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("关闭前确认"));
panel->setDestroyOnClose(true);
panel->setShowFooter(false);
panel->setDraggable(true);
panel->setContentFactory([text = QStringLiteral("内容在关闭后销毁，再次打开时重新创建。")](QWidget *owner) {
    auto *textWidget = new EText(text, owner);
    textWidget->setWordWrap(true);
    return textWidget;
});
auto *confirmation = new EDialog(preview);
confirmation->setTitle(QStringLiteral("确认关闭"));
confirmation->setText(QStringLiteral("确定关闭当前面板？"));
auto pending = QSharedPointer<std::function<void(bool)>>::create();
panel->setAsyncBeforeClose([confirmation, pending](std::function<void(bool)> done) {
    *pending = std::move(done);
    confirmation->open();
});
QObject::connect(confirmation, &QDialog::accepted, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(true);
});
QObject::connect(confirmation, &QDialog::rejected, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(false);
});
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open dialog"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("Confirm before closing"));
panel->setDestroyOnClose(true);
panel->setShowFooter(false);
panel->setDraggable(true);
panel->setContentFactory([text = QStringLiteral("Content is destroyed after closing and recreated when opened again.")](QWidget *owner) {
    auto *textWidget = new EText(text, owner);
    textWidget->setWordWrap(true);
    return textWidget;
});
auto *confirmation = new EDialog(preview);
confirmation->setTitle(QStringLiteral("Confirm close"));
confirmation->setText(QStringLiteral("Close the current panel?"));
auto pending = QSharedPointer<std::function<void(bool)>>::create();
panel->setAsyncBeforeClose([confirmation, pending](std::function<void(bool)> done) {
    *pending = std::move(done);
    confirmation->open();
});
QObject::connect(confirmation, &QDialog::accepted, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(true);
});
QObject::connect(confirmation, &QDialog::rejected, confirmation, [pending] {
    auto done = std::move(*pending);
    *pending = {};
    if (done)
        done(false);
});
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *button = new EButton(tr("OpenDialog"), preview);
            preview->addWidget(button);
            auto *result = new EText(tr("WaitingForAnAction"), preview);
            result->setProperty("galleryRegular", true);
            preview->addWidget(result);
            auto *panel = new EDialog(preview);
            panel->setTitle(tr("SaveChanges2"));
            panel->setText(tr("SaveYourCurrentChangesYouCanContinue"));
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            QObject::connect(
                panel, &QDialog::accepted, result, [result, text = tr("SaveConfirmed")] { result->setText(text); });
            QObject::connect(
                panel, &QDialog::rejected, result, [result, text = tr("Canceled")] { result->setText(text); });
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *button = new EButton(QStringLiteral("打开对话框"), preview);
preview->addWidget(button);
auto *result = new EText(QStringLiteral("等待操作"), preview);
result->setProperty("galleryRegular", true);
preview->addWidget(result);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("保存修改"));
panel->setText(QStringLiteral("是否保存当前修改？确认后可以继续编辑。"));
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
QObject::connect(panel, &QDialog::accepted, result, [result, text = QStringLiteral("已确认保存")] { result->setText(text); });
QObject::connect(panel, &QDialog::rejected, result, [result, text = QStringLiteral("已取消")] { result->setText(text); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *button = new EButton(QStringLiteral("Open dialog"), preview);
preview->addWidget(button);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
result->setProperty("galleryRegular", true);
preview->addWidget(result);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("Save changes"));
panel->setText(QStringLiteral("Save your current changes? You can continue editing after confirmation."));
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
QObject::connect(panel, &QDialog::accepted, result, [result, text = QStringLiteral("Save confirmed")] { result->setText(text); });
QObject::connect(panel, &QDialog::rejected, result, [result, text = QStringLiteral("Canceled")] { result->setText(text); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDialog"), preview);
            preview->addWidget(button);
            auto *panel = new EDialog(preview);
            panel->setTitle(tr("ProjectSettings"));
            panel->setText(tr("AdjustTheProjectSettingsBeforeContinuing"));
            panel->setCenter(true);
            panel->setCancelText(tr("Back"));
            panel->setConfirmText(tr("CoreSampleSave"));
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            cases.append({tr("DialogActions"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开对话框"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("项目设置"));
panel->setText(QStringLiteral("调整项目设置后继续操作。"));
panel->setCenter(true);
panel->setCancelText(QStringLiteral("返回"));
panel->setConfirmText(QStringLiteral("保存"));
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open dialog"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("Project settings"));
panel->setText(QStringLiteral("Adjust the project settings before continuing."));
panel->setCenter(true);
panel->setCancelText(QStringLiteral("Back"));
panel->setConfirmText(QStringLiteral("Save"));
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenDialog"), preview);
            preview->addWidget(button);
            auto *panel = new EDialog(preview);
            panel->setTitle(tr("ProjectSettings"));
            panel->setText(tr("AdjustTheProjectSettingsBeforeContinuing"));
            panel->setModal(false);
            panel->setDraggable(true);
            panel->setShowFooter(false);
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            cases.append({tr("ModelessDialog"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开对话框"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("项目设置"));
panel->setText(QStringLiteral("调整项目设置后继续操作。"));
panel->setModal(false);
panel->setDraggable(true);
panel->setShowFooter(false);
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open dialog"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("Project settings"));
panel->setText(QStringLiteral("Adjust the project settings before continuing."));
panel->setModal(false);
panel->setDraggable(true);
panel->setShowFooter(false);
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("OpenFullscreenDialog"), preview);
            preview->addWidget(button);
            auto *panel = new EDialog(preview);
            panel->setTitle(tr("FullscreenWorkspace"));
            panel->setText(tr("AnEditingPanelSuitableForLargerAmountsOf"));
            panel->setFullscreen(true);
            QObject::connect(button, &EButton::clicked, panel, &EDialog::open);
            cases.append({tr("FullscreenDialog"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("打开全屏对话框"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("全屏工作区"));
panel->setText(QStringLiteral("适合展示较多内容的编辑面板。"));
panel->setFullscreen(true);
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("Open fullscreen dialog"), preview);
preview->addWidget(button);
auto *panel = new EDialog(preview);
panel->setTitle(QStringLiteral("Fullscreen workspace"));
panel->setText(QStringLiteral("An editing panel suitable for larger amounts of content."));
panel->setFullscreen(true);
QObject::connect(button, &EButton::clicked, panel, &EDialog::open);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(QStringLiteral("Open dialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent,
                                                                          const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *service = new EDialogService(host);
            QObject::connect(button,
                             &EButton::clicked,
                             service,
                             [service,
                              host,
                              factory,
                              callback,
                              greeting = QStringLiteral("Dynamic content"),
                              title    = QStringLiteral("Service dialog")]
                             { service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback); });
            cases.append({tr("PrimeDialogCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Dynamic content"), title = QStringLiteral("Service dialog")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Dynamic content"), title = QStringLiteral("Service dialog")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ELoading")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *target = new ERectangle(preview);
            target->setFixedHeight(140);
            target->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            target->setRadius(8);
            target->setColor(ETheme::instance()->surface());
            QObject::connect(ETheme::instance(),
                             &ETheme::changed,
                             target,
                             [target] { target->setColor(ETheme::instance()->surface()); });
            auto *center = new QVBoxLayout(target);
            center->setContentsMargins(0, 0, 0, 0);
            center->setAlignment(Qt::AlignCenter);
            auto *start = new EButton(tr("StartTask"), target);
            center->addWidget(start, 0, Qt::AlignCenter);
            preview->addWidget(target);
            auto *loading = new ELoading(preview);
            loading->setFixedSize(0, 0);
            loading->setTarget(target);
            loading->setText(tr("Working"));
            loading->setRunning(false);
            auto *timer = new QTimer(loading);
            timer->setSingleShot(true);
            timer->setInterval(1800);
            QObject::connect(start,
                             &EButton::clicked,
                             loading,
                             [loading, timer]
                             {
                                 loading->setRunning(true);
                                 timer->start();
                             });
            QObject::connect(timer, &QTimer::timeout, loading, [loading] { loading->setRunning(false); });
            auto updateColor = [loading]
            {
                loading->setBackgroundColor(ETheme::instance()->dark() ? QColor::fromRgbF(0.1f, 0.12f, 0.16f, 0.85f)
                                                                       : QColor::fromRgbF(1, 1, 1, 0.85f));
            };
            QObject::connect(ETheme::instance(), &ETheme::changed, loading, updateColor);
            updateColor();
            cases.append({tr("LoadingOverATarget"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *target = new ERectangle(preview);
target->setFixedHeight(140);
target->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
target->setRadius(8);
target->setColor(ETheme::instance()->surface());
QObject::connect(ETheme::instance(), &ETheme::changed, target, [target] { target->setColor(ETheme::instance()->surface()); });
auto *center = new QVBoxLayout(target);
center->setContentsMargins(0, 0, 0, 0);
center->setAlignment(Qt::AlignCenter);
auto *start = new EButton(QStringLiteral("开始任务"), target);
center->addWidget(start, 0, Qt::AlignCenter);
preview->addWidget(target);
auto *loading = new ELoading(preview);
loading->setFixedSize(0, 0);
loading->setTarget(target);
loading->setText(QStringLiteral("正在处理…"));
loading->setRunning(false);
auto *timer = new QTimer(loading);
timer->setSingleShot(true);
timer->setInterval(1800);
QObject::connect(start, &EButton::clicked, loading, [loading, timer] { loading->setRunning(true); timer->start(); });
QObject::connect(timer, &QTimer::timeout, loading, [loading] { loading->setRunning(false); });
auto updateColor = [loading] { loading->setBackgroundColor(ETheme::instance()->dark() ? QColor::fromRgbF(0.1f, 0.12f, 0.16f, 0.85f) : QColor::fromRgbF(1, 1, 1, 0.85f)); };
QObject::connect(ETheme::instance(), &ETheme::changed, loading, updateColor);
updateColor();)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *target = new ERectangle(preview);
target->setFixedHeight(140);
target->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
target->setRadius(8);
target->setColor(ETheme::instance()->surface());
QObject::connect(ETheme::instance(), &ETheme::changed, target, [target] { target->setColor(ETheme::instance()->surface()); });
auto *center = new QVBoxLayout(target);
center->setContentsMargins(0, 0, 0, 0);
center->setAlignment(Qt::AlignCenter);
auto *start = new EButton(QStringLiteral("Start task"), target);
center->addWidget(start, 0, Qt::AlignCenter);
preview->addWidget(target);
auto *loading = new ELoading(preview);
loading->setFixedSize(0, 0);
loading->setTarget(target);
loading->setText(QStringLiteral("Working…"));
loading->setRunning(false);
auto *timer = new QTimer(loading);
timer->setSingleShot(true);
timer->setInterval(1800);
QObject::connect(start, &EButton::clicked, loading, [loading, timer] { loading->setRunning(true); timer->start(); });
QObject::connect(timer, &QTimer::timeout, loading, [loading] { loading->setRunning(false); });
auto updateColor = [loading] { loading->setBackgroundColor(ETheme::instance()->dark() ? QColor::fromRgbF(0.1f, 0.12f, 0.16f, 0.85f) : QColor::fromRgbF(1, 1, 1, 0.85f)); };
QObject::connect(ETheme::instance(), &ETheme::changed, loading, updateColor);
updateColor();)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(28);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int index = 0; index < 3; ++index)
            {
                auto *column = new EContainer(row);
                column->setFixedWidth(112);
                column->contentLayout()->setContentsMargins(0, 0, 0, 0);
                column->setSpacing(12);
                auto *host = new QWidget(column);
                host->setFixedSize(112, 64);
                auto *center = new QVBoxLayout(host);
                center->setContentsMargins(0, 0, 0, 0);
                center->setAlignment(Qt::AlignCenter);
                auto *spinner = new ELoading(host);
                spinner->setFixedSize(index == 0 ? 46 : index == 1 ? 52 : 64, index == 0 ? 46 : index == 1 ? 52 : 64);
                if (index > 0)
                {
                    spinner->setMaterial(true);
                    spinner->setShowBackground(false);
                    spinner->setColor(QColor(index == 1 ? "#67c23a" : "#e6a23c"));
                }
                if (index == 2)
                {
                    spinner->setDuration(800);
                    spinner->setStrokeWidth(7);
                    spinner->setSweepAngle(230);
                    spinner->setClockwise(false);
                    spinner->setStyleType(EStyle::Warning);
                }
                center->addWidget(spinner, 0, Qt::AlignCenter);
                column->addWidget(host);
                auto *label = new EText(index == 0   ? tr("Default2")
                                        : index == 1 ? QStringLiteral("Material")
                                                     : tr("Counterclockwise"),
                                        column);
                auto font = label->font();
                font.setPixelSize(13);
                label->setFont(font);
                label->setAlignment(Qt::AlignHCenter);
                label->setProperty("galleryRegular", true);
                column->addWidget(label);
                row->addWidget(column);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(28);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int index = 0; index < 3; ++index)
{
    auto *column = new EContainer(row);
    column->setFixedWidth(112);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(12);
    auto *host = new QWidget(column);
    host->setFixedSize(112, 64);
    auto *center = new QVBoxLayout(host);
    center->setContentsMargins(0, 0, 0, 0);
    center->setAlignment(Qt::AlignCenter);
    auto *spinner = new ELoading(host);
    spinner->setFixedSize(index == 0 ? 46 : index == 1 ? 52 : 64, index == 0 ? 46 : index == 1 ? 52 : 64);
    if (index > 0)
    {
        spinner->setMaterial(true);
        spinner->setShowBackground(false);
        spinner->setColor(QColor(index == 1 ? "#67c23a" : "#e6a23c"));
    }
    if (index == 2)
    {
        spinner->setDuration(800);
        spinner->setStrokeWidth(7);
        spinner->setSweepAngle(230);
        spinner->setClockwise(false);
        spinner->setStyleType(EStyle::Warning);
    }
    center->addWidget(spinner, 0, Qt::AlignCenter);
    column->addWidget(host);
    auto *label = new EText(index == 0 ? QStringLiteral("默认") : index == 1 ? QStringLiteral("Material") : QStringLiteral("逆时针"), column);
    auto font = label->font();
    font.setPixelSize(13);
    label->setFont(font);
    label->setAlignment(Qt::AlignHCenter);
    label->setProperty("galleryRegular", true);
    column->addWidget(label);
    row->addWidget(column);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(28);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int index = 0; index < 3; ++index)
{
    auto *column = new EContainer(row);
    column->setFixedWidth(112);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(12);
    auto *host = new QWidget(column);
    host->setFixedSize(112, 64);
    auto *center = new QVBoxLayout(host);
    center->setContentsMargins(0, 0, 0, 0);
    center->setAlignment(Qt::AlignCenter);
    auto *spinner = new ELoading(host);
    spinner->setFixedSize(index == 0 ? 46 : index == 1 ? 52 : 64, index == 0 ? 46 : index == 1 ? 52 : 64);
    if (index > 0)
    {
        spinner->setMaterial(true);
        spinner->setShowBackground(false);
        spinner->setColor(QColor(index == 1 ? "#67c23a" : "#e6a23c"));
    }
    if (index == 2)
    {
        spinner->setDuration(800);
        spinner->setStrokeWidth(7);
        spinner->setSweepAngle(230);
        spinner->setClockwise(false);
        spinner->setStyleType(EStyle::Warning);
    }
    center->addWidget(spinner, 0, Qt::AlignCenter);
    column->addWidget(host);
    auto *label = new EText(index == 0 ? QStringLiteral("Default") : index == 1 ? QStringLiteral("Material") : QStringLiteral("Counterclockwise"), column);
    auto font = label->font();
    font.setPixelSize(13);
    label->setFont(font);
    label->setAlignment(Qt::AlignHCenter);
    label->setProperty("galleryRegular", true);
    column->addWidget(label);
    row->addWidget(column);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int stroke : {2, 4, 6})
            {
                auto *spinner = new ELoading(row);
                spinner->setFixedSize(40, 40);
                spinner->setStrokeWidth(stroke);
                spinner->setSweepAngle(100);
                spinner->setColor(QColor("#67c23a"));
                row->addWidget(spinner);
            }
            cases.append({tr("SpinnerStrokes"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int stroke : {2, 4, 6})
{
    auto *spinner = new ELoading(row);
    spinner->setFixedSize(40, 40);
    spinner->setStrokeWidth(stroke);
    spinner->setSweepAngle(100);
    spinner->setColor(QColor("#67c23a"));
    row->addWidget(spinner);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int stroke : {2, 4, 6})
{
    auto *spinner = new ELoading(row);
    spinner->setFixedSize(40, 40);
    spinner->setStrokeWidth(stroke);
    spinner->setSweepAngle(100);
    spinner->setColor(QColor("#67c23a"));
    row->addWidget(spinner);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *active = new ESwitch(preview);
            active->setText(tr("Loading"));
            preview->addWidget(active);
            auto *target = new ERectangle(preview);
            target->setFixedSize(480, 140);
            target->setRadius(12);
            target->setColor(QColor("#173958"));
            auto *center = new QVBoxLayout(target);
            center->setContentsMargins(0, 0, 0, 0);
            center->setAlignment(Qt::AlignCenter);
            auto *text = new EText(tr("ProjectContent"), target);
            text->setColor(QColor("#e7f0ff"));
            center->addWidget(text, 0, Qt::AlignCenter);
            preview->addWidget(target);
            auto *loading = new ELoading(preview);
            loading->setFixedSize(0, 0);
            loading->setTarget(target);
            loading->setMaterial(true);
            loading->setText(tr("Working"));
            loading->setRunning(false);
            QObject::connect(active, &QAbstractButton::toggled, loading, &ELoading::setRunning);
            cases.append({tr("TargetLoadingOverlay"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *active = new ESwitch(preview);
active->setText(QStringLiteral("加载中"));
preview->addWidget(active);
auto *target = new ERectangle(preview);
target->setFixedSize(480, 140);
target->setRadius(12);
target->setColor(QColor("#173958"));
auto *center = new QVBoxLayout(target);
center->setContentsMargins(0, 0, 0, 0);
center->setAlignment(Qt::AlignCenter);
auto *text = new EText(QStringLiteral("项目内容"), target);
text->setColor(QColor("#e7f0ff"));
center->addWidget(text, 0, Qt::AlignCenter);
preview->addWidget(target);
auto *loading = new ELoading(preview);
loading->setFixedSize(0, 0);
loading->setTarget(target);
loading->setMaterial(true);
loading->setText(QStringLiteral("正在处理…"));
loading->setRunning(false);
QObject::connect(active, &QAbstractButton::toggled, loading, &ELoading::setRunning);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *active = new ESwitch(preview);
active->setText(QStringLiteral("Loading"));
preview->addWidget(active);
auto *target = new ERectangle(preview);
target->setFixedSize(480, 140);
target->setRadius(12);
target->setColor(QColor("#173958"));
auto *center = new QVBoxLayout(target);
center->setContentsMargins(0, 0, 0, 0);
center->setAlignment(Qt::AlignCenter);
auto *text = new EText(QStringLiteral("Project content"), target);
text->setColor(QColor("#e7f0ff"));
center->addWidget(text, 0, Qt::AlignCenter);
preview->addWidget(target);
auto *loading = new ELoading(preview);
loading->setFixedSize(0, 0);
loading->setTarget(target);
loading->setMaterial(true);
loading->setText(QStringLiteral("Working…"));
loading->setRunning(false);
QObject::connect(active, &QAbstractButton::toggled, loading, &ELoading::setRunning);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new QWidget(preview);
            host->setFixedSize(480, 120);
            auto *center = new QVBoxLayout(host);
            center->setContentsMargins(0, 0, 0, 0);
            center->setAlignment(Qt::AlignCenter);
            auto *spinner = new ELoading(host);
            spinner->setFixedSize(40, 40);
            spinner->setMaterial(true);
            spinner->setStyleType(EStyle::Success);
            spinner->setText(tr("Loading4"));
            center->addWidget(spinner, 0, Qt::AlignCenter);
            preview->addWidget(host);
            cases.append({tr("MaterialSpinner"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new QWidget(preview);
host->setFixedSize(480, 120);
auto *center = new QVBoxLayout(host);
center->setContentsMargins(0, 0, 0, 0);
center->setAlignment(Qt::AlignCenter);
auto *spinner = new ELoading(host);
spinner->setFixedSize(40, 40);
spinner->setMaterial(true);
spinner->setStyleType(EStyle::Success);
spinner->setText(QStringLiteral("正在加载"));
center->addWidget(spinner, 0, Qt::AlignCenter);
preview->addWidget(host);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new QWidget(preview);
host->setFixedSize(480, 120);
auto *center = new QVBoxLayout(host);
center->setContentsMargins(0, 0, 0, 0);
center->setAlignment(Qt::AlignCenter);
auto *spinner = new ELoading(host);
spinner->setFixedSize(40, 40);
spinner->setMaterial(true);
spinner->setStyleType(EStyle::Success);
spinner->setText(QStringLiteral("Loading"));
center->addWidget(spinner, 0, Qt::AlignCenter);
preview->addWidget(host);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EPopover")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *button = new EButton(tr("ViewDetails"), preview);
            preview->addWidget(button);
            auto *panel = new EPopover(button);
            panel->setTitle(tr("ComponentDetails"));
            panel->setText(tr("SupportsPlainTextAndCustomContentWith"));
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("查看说明"), preview);
preview->addWidget(button);
auto *panel = new EPopover(button);
panel->setTitle(QStringLiteral("组件说明"));
panel->setText(QStringLiteral("支持普通正文和自定义内容，并可选择弹出方向。"));)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *button = new EButton(QStringLiteral("View details"), preview);
preview->addWidget(button);
auto *panel = new EPopover(button);
panel->setTitle(QStringLiteral("Component details"));
panel->setText(QStringLiteral("Supports plain text and custom content, with configurable placement."));)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopover(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setPlacement("right");
            cases.append(
                {tr("PopupPlacement"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopover(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project actions\")));panel->setPlacement(\"right\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopover(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setTrigger("hover");
            panel->setShowAfter(300);
            panel->setHideAfter(200);
            cases.append(
                {tr("HoverDelays"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopover(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project "
                     "actions\")));panel->setTrigger(\"hover\");panel->setShowAfter(300);panel->setHideAfter(200);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopover(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setEffect("dark");
            panel->setShowArrow(false);
            cases.append(
                {tr("ArrowAndEffect"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopover(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project "
                     "actions\")));panel->setEffect(\"dark\");panel->setShowArrow(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopover(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setTrigger("manual");
            QObject::connect(button, &EButton::clicked, panel, &EPopover::open);
            cases.append(
                {tr("ManualPopup"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopover(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project "
                     "actions\")));panel->setTrigger(\"manual\");QObject::connect(button,&EButton::clicked,panel,&"
                     "EPopover::open);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EToolTip")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(16);
            row->setWrap(true);
            preview->addWidget(row);
            for (int i = 0; i < 2; ++i)
            {
                auto *button = new EButton(i == 0 ? tr("TopTooltip") : tr("LeftTooltip"), row);
                row->addWidget(button);
                auto *tip = new EToolTip(button);
                tip->setText(i == 0 ? tr("Top") : tr("Left"));
                tip->setPlacement(i == 0 ? "top" : "left");
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
preview->addWidget(row);
for (int i = 0; i < 2; ++i)
{
    auto *button = new EButton(i == 0 ? QStringLiteral("上方提示") : QStringLiteral("左侧提示"), row);
    row->addWidget(button);
    auto *tip = new EToolTip(button);
    tip->setText(i == 0 ? QStringLiteral("顶部") : QStringLiteral("左侧"));
    tip->setPlacement(i == 0 ? "top" : "left");
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
preview->addWidget(row);
for (int i = 0; i < 2; ++i)
{
    auto *button = new EButton(i == 0 ? QStringLiteral("Top tooltip") : QStringLiteral("Left tooltip"), row);
    row->addWidget(button);
    auto *tip = new EToolTip(button);
    tip->setText(i == 0 ? QStringLiteral("Top") : QStringLiteral("Left"));
    tip->setPlacement(i == 0 ? "top" : "left");
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EToolTip(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setPlacement("right");
            cases.append(
                {tr("PopupPlacement"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EToolTip(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setPlacement(\"right\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EToolTip(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTrigger("hover");
            panel->setShowAfter(300);
            panel->setHideAfter(200);
            cases.append(
                {tr("HoverDelays"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EToolTip(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current "
                     "project.\")));panel->setTrigger(\"hover\");panel->setShowAfter(300);panel->setHideAfter(200);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EToolTip(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setEffect("dark");
            panel->setShowArrow(false);
            cases.append(
                {tr("ArrowAndEffect"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EToolTip(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current "
                     "project.\")));panel->setEffect(\"dark\");panel->setShowArrow(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EToolTip(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTrigger("manual");
            QObject::connect(button, &EButton::clicked, panel, &EPopover::open);
            cases.append(
                {tr("ManualPopup"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EToolTip(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current "
                     "project.\")));panel->setTrigger(\"manual\");QObject::connect(button,&EButton::clicked,panel,&"
                     "EPopover::open);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EPopconfirm")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *button = new EButton(tr("DeleteProject"), preview);
            button->setStyleType(EStyle::Danger);
            preview->addWidget(button);
            auto *result = new EText(tr("WaitingForConfirmation"), preview);
            result->setColor(ETheme::instance()->text());
            preview->addWidget(result);
            auto *panel = new EPopconfirm(button);
            panel->setConfirmStyleType(EStyle::Danger);
            panel->setText(tr("DeleteThisProject"));
            QObject::connect(panel,
                             &EPopconfirm::canceled,
                             result,
                             [result, text = tr("DeletionCanceled")] { result->setText(text); });
            QObject::connect(panel,
                             &EPopconfirm::confirmed,
                             result,
                             [result, text = tr("DeletionConfirmed")] { result->setText(text); });
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *button = new EButton(QStringLiteral("删除项目"), preview);
button->setStyleType(EStyle::Danger);
preview->addWidget(button);
auto *result = new EText(QStringLiteral("等待确认"), preview);
result->setColor(ETheme::instance()->text());
preview->addWidget(result);
auto *panel = new EPopconfirm(button);
panel->setConfirmStyleType(EStyle::Danger);
panel->setText(QStringLiteral("确定删除这个项目？"));
QObject::connect(panel, &EPopconfirm::canceled, result, [result, text = QStringLiteral("已取消删除")] { result->setText(text); });
QObject::connect(panel, &EPopconfirm::confirmed, result, [result, text = QStringLiteral("已确认删除")] { result->setText(text); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *button = new EButton(QStringLiteral("Delete project"), preview);
button->setStyleType(EStyle::Danger);
preview->addWidget(button);
auto *result = new EText(QStringLiteral("Waiting for confirmation"), preview);
result->setColor(ETheme::instance()->text());
preview->addWidget(result);
auto *panel = new EPopconfirm(button);
panel->setConfirmStyleType(EStyle::Danger);
panel->setText(QStringLiteral("Delete this project?"));
QObject::connect(panel, &EPopconfirm::canceled, result, [result, text = QStringLiteral("Deletion canceled")] { result->setText(text); });
QObject::connect(panel, &EPopconfirm::confirmed, result, [result, text = QStringLiteral("Deletion confirmed")] { result->setText(text); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopconfirm(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setPlacement("right");
            cases.append(
                {tr("PopupPlacement"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopconfirm(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project actions\")));panel->setPlacement(\"right\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopconfirm(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setTrigger("hover");
            panel->setShowAfter(300);
            panel->setHideAfter(200);
            cases.append(
                {tr("HoverDelays"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopconfirm(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project "
                     "actions\")));panel->setTrigger(\"hover\");panel->setShowAfter(300);panel->setHideAfter(200);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopconfirm(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setEffect("dark");
            panel->setShowArrow(false);
            cases.append(
                {tr("ArrowAndEffect"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopconfirm(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project "
                     "actions\")));panel->setEffect(\"dark\");panel->setShowArrow(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("显示提示") : QString("Show hint")), preview);
            preview->addWidget(button);
            auto *panel = new EPopconfirm(button);
            panel->setText((chinese ? QStringLiteral("此操作应用于当前项目。")
                                    : QString("This action applies to the current project.")));
            panel->setTitle((chinese ? QStringLiteral("项目操作") : QString("Project actions")));
            panel->setTrigger("manual");
            QObject::connect(button, &EButton::clicked, panel, &EPopover::open);
            cases.append(
                {tr("ManualPopup"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"显示提示\") : QString(\"Show "
                     "hint\")),preview);preview->addWidget(button);\nauto *panel=new "
                     "EPopconfirm(button);panel->setText((chinese ? QStringLiteral(\"此操作应用于当前项目。\") : "
                     "QString(\"This action applies to the current project.\")));panel->setTitle((chinese ? "
                     "QStringLiteral(\"项目操作\") : QString(\"Project "
                     "actions\")));panel->setTrigger(\"manual\");QObject::connect(button,&EButton::clicked,panel,&"
                     "EPopover::open);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EMessage")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(10);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *messages = new EMessage(preview);
            messages->setDuration(2600);
            messages->setShowClose(true);
            for (int index = 0; index < 5; ++index)
            {
                auto *button = new EButton(index == 0   ? tr("DefaultMessage")
                                           : index == 1 ? tr("SuccessMessage")
                                           : index == 2 ? tr("GroupAtBottomRight")
                                           : index == 3 ? tr("CloseSelectedMessage")
                                                        : tr("ClearMessages"),
                                           row);
                button->setStyleType(index == 1   ? EStyle::Success
                                     : index == 2 ? EStyle::Warning
                                     : index == 4 ? EStyle::Danger
                                                  : EStyle::Default);
                row->addWidget(button);
                QObject::connect(button,
                                 &EButton::clicked,
                                 messages,
                                 [messages,
                                  index,
                                  normal   = tr("ThisIsADefaultMessage"),
                                  saved    = tr("SavedSuccessfully"),
                                  key      = tr("SaveSuccess"),
                                  repeated = tr("RepeatedMessagesAreGrouped")]
                                 {
                                     if (index == 0)
                                         messages->open(normal);
                                     else if (index == 1)
                                         messages->open(
                                             QVariantMap{{"message", saved},
                                                         {"key", key},
                                                         {"duration", 3200},
                                                         {"showClose", true},
                                                         {"closeOnClick", true},
                                                         {"center", true},
                                                         {"plain", true},
                                                         {"type", int(EStyle::Success)},
                                                         {"styleType", int(EStyle::Success)},
                                                         {"textColor", QColor("#67c23a")},
                                                         {"backgroundColor", ETheme::instance()->surface()}});
                                     else if (index == 2)
                                     {
                                         messages->setPlacement("bottom-right");
                                         messages->setGrouping(true);
                                         messages->open(repeated);
                                     }
                                     else if (index == 3)
                                         messages->close(key);
                                     else
                                         messages->clear();
                                 });
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(10);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *messages = new EMessage(preview);
messages->setDuration(2600);
messages->setShowClose(true);
for (int index = 0; index < 5; ++index)
{
    auto *button = new EButton(index == 0 ? QStringLiteral("默认消息") : index == 1 ? QStringLiteral("成功消息") : index == 2 ? QStringLiteral("左下角分组") : index == 3 ? QStringLiteral("关闭指定消息") : QStringLiteral("清空消息"), row);
    button->setStyleType(index == 1 ? EStyle::Success : index == 2 ? EStyle::Warning : index == 4 ? EStyle::Danger : EStyle::Default);
    row->addWidget(button);
    QObject::connect(button, &EButton::clicked, messages, [messages, index, normal = QStringLiteral("这是一条默认消息"), saved = QStringLiteral("保存成功"), key = QStringLiteral("save-success"), repeated = QStringLiteral("重复内容会被分组")] {
        if (index == 0)
            messages->open(normal);
        else if (index == 1)
            messages->open(QVariantMap{{"message", saved}, {"key", key}, {"duration", 3200}, {"showClose", true}, {"closeOnClick", true}, {"center", true}, {"plain", true}, {"type", int(EStyle::Success)}, {"styleType", int(EStyle::Success)}, {"textColor", QColor("#67c23a")}, {"backgroundColor", ETheme::instance()->surface()}});
        else if (index == 2)
        {
            messages->setPlacement("bottom-right");
            messages->setGrouping(true);
            messages->open(repeated);
        }
        else if (index == 3)
            messages->close(key);
        else
            messages->clear();
    });
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(10);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *messages = new EMessage(preview);
messages->setDuration(2600);
messages->setShowClose(true);
for (int index = 0; index < 5; ++index)
{
    auto *button = new EButton(index == 0 ? QStringLiteral("Default message") : index == 1 ? QStringLiteral("Success message") : index == 2 ? QStringLiteral("Group at bottom right") : index == 3 ? QStringLiteral("Close selected message") : QStringLiteral("Clear messages"), row);
    button->setStyleType(index == 1 ? EStyle::Success : index == 2 ? EStyle::Warning : index == 4 ? EStyle::Danger : EStyle::Default);
    row->addWidget(button);
    QObject::connect(button, &EButton::clicked, messages, [messages, index, normal = QStringLiteral("This is a default message"), saved = QStringLiteral("Saved successfully"), key = QStringLiteral("save-success"), repeated = QStringLiteral("Repeated messages are grouped")] {
        if (index == 0)
            messages->open(normal);
        else if (index == 1)
            messages->open(QVariantMap{{"message", saved}, {"key", key}, {"duration", 3200}, {"showClose", true}, {"closeOnClick", true}, {"center", true}, {"plain", true}, {"type", int(EStyle::Success)}, {"styleType", int(EStyle::Success)}, {"textColor", QColor("#67c23a")}, {"backgroundColor", ETheme::instance()->surface()}});
        else if (index == 2)
        {
            messages->setPlacement("bottom-right");
            messages->setGrouping(true);
            messages->open(repeated);
        }
        else if (index == 3)
            messages->close(key);
        else
            messages->clear();
    });
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new EMessage(preview);
            auto *show     = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Success)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("SemanticNotification"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Success)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Success)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new EMessage(preview);
            messages->setDuration(1500);
            messages->setPlacement("bottom-right");
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Warning)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("PlacementAndDuration"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
messages->setDuration(1500);
messages->setPlacement("bottom-right");
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Warning)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
messages->setDuration(1500);
messages->setPlacement("bottom-right");
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Warning)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new EMessage(preview);
            messages->setGrouping(true);
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Info)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("GroupedNotifications"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
messages->setGrouping(true);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Info)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
messages->setGrouping(true);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Info)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new EMessage(preview);
            messages->setDuration(0);
            messages->setShowClose(true);
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Primary)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("PersistentNotifications"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
messages->setDuration(0);
messages->setShowClose(true);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Primary)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new EMessage(preview);
messages->setDuration(0);
messages->setShowClose(true);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Primary)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ENotification")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *messages = new ENotification(preview);
            messages->setGrouping(true);
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearAll"), row);
            row->addWidget(clear);
            QObject::connect(
                show,
                &EButton::clicked,
                messages,
                [messages, title = tr("Saved"), message = tr("YourProjectHasBeenSavedYouCan")]
                {
                    messages->open(QVariantMap{{"title", title}, {"message", message}, {"type", int(EStyle::Success)}});
                });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->clear(); });
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *messages = new ENotification(preview);
messages->setGrouping(true);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清除全部"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("保存完成"), message = QStringLiteral("项目已保存，您可以继续工作。")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"type", int(EStyle::Success)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->clear(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *messages = new ENotification(preview);
messages->setGrouping(true);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear all"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Saved"), message = QStringLiteral("Your project has been saved. You can continue working.")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"type", int(EStyle::Success)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->clear(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new ENotification(preview);
            auto *show     = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Success)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("SemanticNotification"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Success)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Success)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new ENotification(preview);
            messages->setDuration(1500);
            messages->setPlacement("bottom-right");
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Warning)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("PlacementAndDuration"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
messages->setDuration(1500);
messages->setPlacement("bottom-right");
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Warning)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
messages->setDuration(1500);
messages->setPlacement("bottom-right");
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Warning)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new ENotification(preview);
            messages->setGrouping(true);
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Info)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("GroupedNotifications"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
messages->setGrouping(true);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Info)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
messages->setGrouping(true);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Info)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *row = new ESpace(column);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            column->addWidget(row);
            auto *messages = new ENotification(preview);
            messages->setDuration(0);
            messages->setShowClose(true);
            auto *show = new EButton(tr("ShowNotification"), row);
            row->addWidget(show);
            auto *clear = new EButton(tr("ClearNotifications"), row);
            row->addWidget(clear);
            QObject::connect(show,
                             &EButton::clicked,
                             messages,
                             [messages, title = tr("ProjectNotification"), message = tr("TheProjectHasBeenUpdated2")]
                             {
                                 messages->open(QVariantMap{
                                     {"title", title}, {"message", message}, {"styleType", int(EStyle::Primary)}});
                             });
            QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });
            cases.append({tr("PersistentNotifications"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
messages->setDuration(0);
messages->setShowClose(true);
auto *show = new EButton(QStringLiteral("显示通知"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("清空通知"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("项目通知"), message = QStringLiteral("项目已经更新")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Primary)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *row = new ESpace(column);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
column->addWidget(row);
auto *messages = new ENotification(preview);
messages->setDuration(0);
messages->setShowClose(true);
auto *show = new EButton(QStringLiteral("Show notification"), row);
row->addWidget(show);
auto *clear = new EButton(QStringLiteral("Clear notifications"), row);
row->addWidget(clear);
QObject::connect(show, &EButton::clicked, messages, [messages, title = QStringLiteral("Project notification"), message = QStringLiteral("The project has been updated")] { messages->open(QVariantMap{{"title", title}, {"message", message}, {"styleType", int(EStyle::Primary)}}); });
QObject::connect(clear, &EButton::clicked, messages, [messages] { messages->closeAll(); });)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EMessageBox")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *row = new ESpace(preview);
            row->setSize(12);
            preview->addWidget(row);
            auto *confirm = new EButton(tr("ConfirmAction"), row);
            auto *prompt  = new EButton(tr("EnterAName"), row);
            row->addWidget(confirm);
            row->addWidget(prompt);
            auto *result = new EText(tr("WaitingForAnAction"), preview);
            result->setColor(ETheme::instance()->text());
            preview->addWidget(result);
            auto *panel = new EMessageBox(preview);
            panel->setInputPlaceholder(tr("ProjectName"));
            panel->setInputValidator([error = tr("TheNameMustContainAtLeastThree")](const QString &value) -> QVariant
                                     { return value.trimmed().size() >= 3 ? QVariant(true) : QVariant(error); });
            QObject::connect(confirm,
                             &EButton::clicked,
                             panel,
                             [panel, message = tr("SaveTheCurrentChanges"), title = tr("SaveChanges")]
                             { panel->confirm(message, title); });
            QObject::connect(prompt,
                             &EButton::clicked,
                             panel,
                             [panel, message = tr("EnterANameWithAtLeastThree"), title = tr("NewProject")]
                             { panel->prompt(message, title); });
            QObject::connect(
                panel, &EMessageBox::canceled, result, [result, text = tr("Canceled")] { result->setText(text); });
            QObject::connect(
                panel,
                &EMessageBox::confirmed,
                result,
                [panel, result, prefix = tr("ProjectName2"), done = tr("SaveConfirmed")](const QString &value)
                { result->setText(panel->showInput() ? prefix + value : done); });
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *row = new ESpace(preview);
row->setSize(12);
preview->addWidget(row);
auto *confirm = new EButton(QStringLiteral("确认操作"), row);
auto *prompt = new EButton(QStringLiteral("输入名称"), row);
row->addWidget(confirm);
row->addWidget(prompt);
auto *result = new EText(QStringLiteral("等待操作"), preview);
result->setColor(ETheme::instance()->text());
preview->addWidget(result);
auto *panel = new EMessageBox(preview);
panel->setInputPlaceholder(QStringLiteral("项目名称"));
panel->setInputValidator([error = QStringLiteral("名称至少需要三个字符")](const QString &value) -> QVariant { return value.trimmed().size() >= 3 ? QVariant(true) : QVariant(error); });
QObject::connect(confirm, &EButton::clicked, panel, [panel, message = QStringLiteral("是否保存当前更改？"), title = QStringLiteral("保存更改")] { panel->confirm(message, title); });
QObject::connect(prompt, &EButton::clicked, panel, [panel, message = QStringLiteral("请输入至少三个字符的名称。"), title = QStringLiteral("新建项目")] { panel->prompt(message, title); });
QObject::connect(panel, &EMessageBox::canceled, result, [result, text = QStringLiteral("已取消")] { result->setText(text); });
QObject::connect(panel, &EMessageBox::confirmed, result, [panel, result, prefix = QStringLiteral("项目名称："), done = QStringLiteral("已确认保存")](const QString &value) { result->setText(panel->showInput() ? prefix + value : done); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *row = new ESpace(preview);
row->setSize(12);
preview->addWidget(row);
auto *confirm = new EButton(QStringLiteral("Confirm action"), row);
auto *prompt = new EButton(QStringLiteral("Enter a name"), row);
row->addWidget(confirm);
row->addWidget(prompt);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
result->setColor(ETheme::instance()->text());
preview->addWidget(result);
auto *panel = new EMessageBox(preview);
panel->setInputPlaceholder(QStringLiteral("Project name"));
panel->setInputValidator([error = QStringLiteral("The name must contain at least three characters")](const QString &value) -> QVariant { return value.trimmed().size() >= 3 ? QVariant(true) : QVariant(error); });
QObject::connect(confirm, &EButton::clicked, panel, [panel, message = QStringLiteral("Save the current changes?"), title = QStringLiteral("Save changes")] { panel->confirm(message, title); });
QObject::connect(prompt, &EButton::clicked, panel, [panel, message = QStringLiteral("Enter a name with at least three characters."), title = QStringLiteral("New project")] { panel->prompt(message, title); });
QObject::connect(panel, &EMessageBox::canceled, result, [result, text = QStringLiteral("Canceled")] { result->setText(text); });
QObject::connect(panel, &EMessageBox::confirmed, result, [panel, result, prefix = QStringLiteral("Project name: "), done = QStringLiteral("Save confirmed")](const QString &value) { result->setText(panel->showInput() ? prefix + value : done); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("打开消息框") : QString("Open message box")), preview);
            preview->addWidget(button);
            auto *panel = new EMessageBox(preview);
            auto *result =
                new EText((chinese ? QStringLiteral("等待操作") : QString("Waiting for an action")), preview);
            preview->addWidget(result);
            QObject::connect(panel,
                             &EMessageBox::completed,
                             result,
                             [result](const QString &action, const QString &value)
                             { result->setText(action + (value.isEmpty() ? QString() : ": " + value)); });
            QObject::connect(
                button,
                &EButton::clicked,
                panel,
                [panel, chinese]
                {
                    panel->alert((chinese ? QStringLiteral("项目已保存。") : QString("The project has been saved.")),
                                 (chinese ? QStringLiteral("完成") : QString("Done")));
                });
            cases.append(
                {tr("AlertMessage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"打开消息框\") : QString(\"Open message "
                     "box\")),preview);preview->addWidget(button);\nauto *panel=new EMessageBox(preview);auto "
                     "*result=new EText((chinese ? QStringLiteral(\"等待操作\") : QString(\"Waiting for an "
                     "action\")),preview);preview->addWidget(result);QObject::connect(panel,&EMessageBox::completed,"
                     "result,[result](const QString &action,const QString "
                     "&value){result->setText(action+(value.isEmpty()?QString():\": "
                     "\"+value));});QObject::connect(button,&EButton::clicked,panel,[panel,chinese]{panel->alert(("
                     "chinese ? QStringLiteral(\"项目已保存。\") : QString(\"The project has been saved.\")),(chinese "
                     "? QStringLiteral(\"完成\") : QString(\"Done\")));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("打开消息框") : QString("Open message box")), preview);
            preview->addWidget(button);
            auto *panel = new EMessageBox(preview);
            auto *result =
                new EText((chinese ? QStringLiteral("等待操作") : QString("Waiting for an action")), preview);
            preview->addWidget(result);
            QObject::connect(panel,
                             &EMessageBox::completed,
                             result,
                             [result](const QString &action, const QString &value)
                             { result->setText(action + (value.isEmpty() ? QString() : ": " + value)); });
            QObject::connect(button,
                             &EButton::clicked,
                             panel,
                             [panel, chinese]
                             {
                                 panel->confirm((chinese ? QStringLiteral("继续当前操作？")
                                                         : QString("Continue the current action?")),
                                                (chinese ? QStringLiteral("确认") : QString("Confirm")));
                             });
            cases.append(
                {tr("ConfirmationResult"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"打开消息框\") : QString(\"Open message "
                     "box\")),preview);preview->addWidget(button);\nauto *panel=new EMessageBox(preview);auto "
                     "*result=new EText((chinese ? QStringLiteral(\"等待操作\") : QString(\"Waiting for an "
                     "action\")),preview);preview->addWidget(result);QObject::connect(panel,&EMessageBox::completed,"
                     "result,[result](const QString &action,const QString "
                     "&value){result->setText(action+(value.isEmpty()?QString():\": "
                     "\"+value));});QObject::connect(button,&EButton::clicked,panel,[panel,chinese]{panel->confirm(("
                     "chinese ? QStringLiteral(\"继续当前操作？\") : QString(\"Continue the current "
                     "action?\")),(chinese ? QStringLiteral(\"确认\") : QString(\"Confirm\")));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("打开消息框") : QString("Open message box")), preview);
            preview->addWidget(button);
            auto *panel = new EMessageBox(preview);
            auto *result =
                new EText((chinese ? QStringLiteral("等待操作") : QString("Waiting for an action")), preview);
            preview->addWidget(result);
            QObject::connect(panel,
                             &EMessageBox::completed,
                             result,
                             [result](const QString &action, const QString &value)
                             { result->setText(action + (value.isEmpty() ? QString() : ": " + value)); });
            panel->setInputPattern(QRegularExpression("^.{3,20}$"));
            panel->setInputErrorMessage(
                (chinese ? QStringLiteral("请输入 3 到 20 个字符") : QString("Enter 3 to 20 characters")));
            QObject::connect(button,
                             &EButton::clicked,
                             panel,
                             [panel, chinese]
                             {
                                 panel->prompt(
                                     (chinese ? QStringLiteral("输入项目名称") : QString("Enter a project name")),
                                     (chinese ? QStringLiteral("新项目") : QString("New project")),
                                     "EUI");
                             });
            cases.append(
                {tr("PromptValidation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"打开消息框\") : QString(\"Open message "
                     "box\")),preview);preview->addWidget(button);\nauto *panel=new EMessageBox(preview);auto "
                     "*result=new EText((chinese ? QStringLiteral(\"等待操作\") : QString(\"Waiting for an "
                     "action\")),preview);preview->addWidget(result);QObject::connect(panel,&EMessageBox::completed,"
                     "result,[result](const QString &action,const QString "
                     "&value){result->setText(action+(value.isEmpty()?QString():\": "
                     "\"+value));});panel->setInputPattern(QRegularExpression(\"^.{3,20}$\"));panel->"
                     "setInputErrorMessage((chinese ? QStringLiteral(\"请输入 3 到 20 个字符\") : QString(\"Enter 3 to "
                     "20 "
                     "characters\")));QObject::connect(button,&EButton::clicked,panel,[panel,chinese]{panel->prompt(("
                     "chinese ? QStringLiteral(\"输入项目名称\") : QString(\"Enter a project name\")),(chinese ? "
                     "QStringLiteral(\"新项目\") : QString(\"New project\")),\"EUI\");});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("打开消息框") : QString("Open message box")), preview);
            preview->addWidget(button);
            auto *panel = new EMessageBox(preview);
            auto *result =
                new EText((chinese ? QStringLiteral("等待操作") : QString("Waiting for an action")), preview);
            preview->addWidget(result);
            QObject::connect(panel,
                             &EMessageBox::completed,
                             result,
                             [result](const QString &action, const QString &value)
                             { result->setText(action + (value.isEmpty() ? QString() : ": " + value)); });
            panel->setRoundButton(true);
            panel->setStyleType(EStyle::Success);
            panel->setConfirmStyleType(EStyle::Success);
            QObject::connect(button,
                             &EButton::clicked,
                             panel,
                             [panel, chinese]
                             {
                                 panel->confirm((chinese ? QStringLiteral("继续当前操作？")
                                                         : QString("Continue the current action?")),
                                                (chinese ? QStringLiteral("确认") : QString("Confirm")));
                             });
            cases.append(
                {tr("StyledConfirmation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview=new EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"打开消息框\") : QString(\"Open message "
                     "box\")),preview);preview->addWidget(button);\nauto *panel=new EMessageBox(preview);auto "
                     "*result=new EText((chinese ? QStringLiteral(\"等待操作\") : QString(\"Waiting for an "
                     "action\")),preview);preview->addWidget(result);QObject::connect(panel,&EMessageBox::completed,"
                     "result,[result](const QString &action,const QString "
                     "&value){result->setText(action+(value.isEmpty()?QString():\": "
                     "\"+value));});panel->setRoundButton(true);panel->setStyleType(EStyle::Success);panel->"
                     "setConfirmStyleType(EStyle::Success);QObject::connect(button,&EButton::clicked,panel,[panel,"
                     "chinese]{panel->confirm((chinese ? QStringLiteral(\"继续当前操作？\") : QString(\"Continue the "
                     "current action?\")),(chinese ? QStringLiteral(\"确认\") : QString(\"Confirm\")));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EDialogService")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *service = new EDialogService(host);
            QObject::connect(button,
                             &EButton::clicked,
                             service,
                             [service,
                              host,
                              factory,
                              callback,
                              greeting = tr("PrimeDialogServiceCase1"),
                              title    = tr("DemoServiceDialog")]
                             { service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback); });
            cases.append({tr("PrimeDynamicDialogCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("动态创建内容"), title = QStringLiteral("服务弹窗")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Dynamic content"), title = QStringLiteral("Service dialog")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *service = new EDialogService(host);
            QObject::connect(button,
                             &EButton::clicked,
                             service,
                             [service,
                              host,
                              factory,
                              callback,
                              greeting = QStringLiteral("Parameters: EUI"),
                              title    = tr("DemoServiceDialog")]
                             { service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback); });
            cases.append({tr("PrimeDynamicDialogCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Parameters: EUI"), title = QStringLiteral("服务弹窗")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Parameters: EUI"), title = QStringLiteral("Service dialog")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}, {"name", "EUI"}, {"count", 3}});
                                 });
                return content;
            };
            auto *service = new EDialogService(host);
            QObject::connect(button,
                             &EButton::clicked,
                             service,
                             [service,
                              host,
                              factory,
                              callback,
                              greeting = tr("PrimeDialogServiceCase1"),
                              title    = tr("DemoServiceDialog")]
                             { service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback); });
            cases.append({tr("PrimeDynamicDialogCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}, {"name", "EUI"}, {"count", 3}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("动态创建内容"), title = QStringLiteral("服务弹窗")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}, {"name", "EUI"}, {"count", 3}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Dynamic content"), title = QStringLiteral("Service dialog")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = QStringLiteral("Cancel dialog")](QWidget *parent,
                                                                          const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->reject();
                                 });
                return content;
            };
            auto *service = new EDialogService(host);
            QObject::connect(button,
                             &EButton::clicked,
                             service,
                             [service,
                              host,
                              factory,
                              callback,
                              greeting = tr("PrimeDialogServiceCase1"),
                              title    = tr("DemoServiceDialog")]
                             { service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback); });
            cases.append({tr("PrimeDynamicDialogCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Cancel dialog")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->reject();
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("动态创建内容"), title = QStringLiteral("服务弹窗")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Cancel dialog")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->reject();
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Dynamic content"), title = QStringLiteral("Service dialog")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}}, callback);
});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(520, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *service = new EDialogService(host);
            QObject::connect(
                button,
                &EButton::clicked,
                service,
                [service,
                 host,
                 factory,
                 callback,
                 greeting = tr("PrimeDialogServiceCase1"),
                 title    = QStringLiteral("Multiple dialogs")]
                {
                    service->open(
                        host, factory, {{"greeting", greeting}}, {{"title", title}, {"width", 360}}, callback);
                });
            cases.append({tr("PrimeDynamicDialogCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(520, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("动态创建内容"), title = QStringLiteral("Multiple dialogs")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}, {"width", 360}}, callback);
});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(520, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *service = new EDialogService(host);
QObject::connect(button, &EButton::clicked, service, [service, host, factory, callback, greeting = QStringLiteral("Dynamic content"), title = QStringLiteral("Multiple dialogs")] {
    service->open(host, factory, {{"greeting", greeting}}, {{"title", title}, {"width", 360}}, callback);
});)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EDynamicDialog")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *dialog = new EDynamicDialog(host);
            dialog->setTitle(tr("DemoDynamicDialog"));
            dialog->setCallback(callback);
            QObject::connect(button,
                             &EButton::clicked,
                             dialog,
                             [dialog, factory, greeting = tr("PrimeDialogServiceCase1")]
                             { dialog->openComponent(factory, {{"greeting", greeting}}); });
            cases.append({tr("PrimeDynamicDialogCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("动态弹窗"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("动态创建内容")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("Dynamic dialog"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("Dynamic content")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *dialog = new EDynamicDialog(host);
            dialog->setTitle(tr("DemoDynamicDialog"));
            dialog->setCallback(callback);
            QObject::connect(button,
                             &EButton::clicked,
                             dialog,
                             [dialog, factory, greeting = QStringLiteral("Parameters: EUI")]
                             { dialog->openComponent(factory, {{"greeting", greeting}}); });
            cases.append({tr("PrimeDynamicDialogCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("动态弹窗"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("Parameters: EUI")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("Dynamic dialog"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("Parameters: EUI")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}, {"name", "EUI"}, {"count", 3}});
                                 });
                return content;
            };
            auto *dialog = new EDynamicDialog(host);
            dialog->setTitle(tr("DemoDynamicDialog"));
            dialog->setCallback(callback);
            QObject::connect(button,
                             &EButton::clicked,
                             dialog,
                             [dialog, factory, greeting = tr("PrimeDialogServiceCase1")]
                             { dialog->openComponent(factory, {{"greeting", greeting}}); });
            cases.append({tr("PrimeDynamicDialogCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}, {"name", "EUI"}, {"count", 3}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("动态弹窗"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("动态创建内容")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}, {"name", "EUI"}, {"count", 3}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("Dynamic dialog"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("Dynamic content")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = QStringLiteral("Cancel dialog")](QWidget *parent,
                                                                          const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->reject();
                                 });
                return content;
            };
            auto *dialog = new EDynamicDialog(host);
            dialog->setTitle(tr("DemoDynamicDialog"));
            dialog->setCallback(callback);
            QObject::connect(button,
                             &EButton::clicked,
                             dialog,
                             [dialog, factory, greeting = tr("PrimeDialogServiceCase1")]
                             { dialog->openComponent(factory, {{"greeting", greeting}}); });
            cases.append({tr("PrimeDynamicDialogCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Cancel dialog")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->reject();
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("动态弹窗"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("动态创建内容")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Cancel dialog")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->reject();
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("Dynamic dialog"));
dialog->setCallback(callback);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("Dynamic content")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 50);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(tr("OpenDialog"), host);
            host->addWidget(button);
            auto *feedback = new EMessage(host);
            feedback->setType(EStyle::Info);
            auto callback = [feedback, canceled = tr("DemoCancelled")](const QVariant &value, bool accepted)
            {
                feedback->open(accepted
                                   ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact))
                                   : canceled);
            };
            auto factory = [returnText = tr("DemoReturnResult")](QWidget *parent,
                                                                 const QVariantMap &parameters) -> QWidget *
            {
                auto *content = new EContainer(parent);
                content->setSpacing(12);
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->addWidget(new EText(parameters.value("greeting").toString(), content));
                auto *done = new EButton(returnText, content);
                content->addWidget(done);
                QObject::connect(done,
                                 &EButton::clicked,
                                 content,
                                 [content]
                                 {
                                     auto *dialog = qobject_cast<EDynamicDialog *>(
                                         content->property("dialogRef").value<QObject *>());
                                     if (dialog)
                                         dialog->resolve(QVariantMap{{"saved", true}});
                                 });
                return content;
            };
            auto *dialog = new EDynamicDialog(host);
            dialog->setTitle(tr("DemoDynamicDialog"));
            dialog->setCallback(callback);
            dialog->setDestroyOnClose(false);
            QObject::connect(button,
                             &EButton::clicked,
                             dialog,
                             [dialog, factory, greeting = tr("PrimeDialogServiceCase1")]
                             { dialog->openComponent(factory, {{"greeting", greeting}}); });
            cases.append({tr("PrimeDynamicDialogCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("打开对话框"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("已取消")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("返回结果")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("动态弹窗"));
dialog->setCallback(callback);
dialog->setDestroyOnClose(false);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("动态创建内容")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 50);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open dialog"), host);
host->addWidget(button);
auto *feedback = new EMessage(host);
feedback->setType(EStyle::Info);
auto callback = [feedback, canceled = QStringLiteral("Cancelled")](const QVariant &value, bool accepted) {
    feedback->open(accepted ? QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact)) : canceled);
};
auto factory = [returnText = QStringLiteral("Return result")](QWidget *parent, const QVariantMap &parameters) -> QWidget * {
    auto *content = new EContainer(parent);
    content->setSpacing(12);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->addWidget(new EText(parameters.value("greeting").toString(), content));
    auto *done = new EButton(returnText, content);
    content->addWidget(done);
    QObject::connect(done, &EButton::clicked, content, [content] {
        auto *dialog = qobject_cast<EDynamicDialog *>(content->property("dialogRef").value<QObject *>());
        if (dialog)
            dialog->resolve(QVariantMap{{"saved", true}});
    });
    return content;
};
auto *dialog = new EDynamicDialog(host);
dialog->setTitle(QStringLiteral("Dynamic dialog"));
dialog->setCallback(callback);
dialog->setDestroyOnClose(false);
QObject::connect(button, &EButton::clicked, dialog, [dialog, factory, greeting = QStringLiteral("Dynamic content")] { dialog->openComponent(factory, {{"greeting", greeting}}); });)CPP"),
                          preview});
        }
        return cases;
    }
    return {};
}
