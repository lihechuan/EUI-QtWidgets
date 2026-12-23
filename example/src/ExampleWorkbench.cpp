#include <EUI.h>
#include <QFile>
#include <QStyle>
#include <QTimer>
#include <QDateTime>
#include <QFileInfo>
#include <QClipboard>
#include <QFileDialog>
#include <QApplication>
#include <QButtonGroup>
#include <QTextBrowser>
#include <QFontDatabase>

#include "ExampleCatalog.h"

using namespace EUI;

namespace
{
QWidget *makeEFormList(QWidget *parent, bool, int example)
{
    auto *list = new EFormList(parent);
    list->setMaximumWidth(520);
    if (example == 4)
    {
        list->setFields(
            {QVariantMap{{"prop", "key"}, {"label", "Key"}}, QVariantMap{{"prop", "value"}, {"label", "Value"}}});
        list->setModel(
            {QVariantMap{{"key", "HOST"}, {"value", "localhost"}}, QVariantMap{{"key", "PORT"}, {"value", "8080"}}});
    }
    else
    {
        list->setModel({QVariantMap{{"value", "Alex"}}, QVariantMap{{"value", "Sam"}}});
        if (example == 2)
            list->setLimits(1, 3);
        if (example == 3)
            list->setLimits(2, 2);
        if (example == 5)
            list->insert(0, QVariantMap{{"value", "Lee"}});
    }
    return list;
}

QWidget *makeEButtonGroup(QWidget *parent, bool chinese, int example)
{
    auto *group = new EButtonGroup(parent);
    group->setExclusive(example == 3);
    if (example == 4)
        group->setOrientation(Qt::Vertical);
    if (example == 5)
        group->setSize(ESize::Small);
    const QStringList labels{(chinese ? QStringLiteral("草稿") : QStringLiteral("Draft")),
                             (chinese ? QStringLiteral("复核") : QStringLiteral("Review")),
                             (chinese ? QStringLiteral("发布") : QStringLiteral("Publish"))};
    for (int i = 0; i < labels.size(); ++i)
    {
        auto *button = new EButton(labels[i], group);
        button->setCheckable(example == 2 || example == 3);
        button->setEnabled(example != 5 || i != 1);
        group->addButton(button, i);
        if (i == 0 && button->isCheckable())
            button->setChecked(true);
    }
    if (example == 1 || example >= 4)
        QObject::connect(group,
                         &EButtonGroup::clicked,
                         group,
                         [group](int id)
                         {
                             auto *button = group->group()->button(id);
                             if (button)
                                 button->setText(button->text().startsWith("✓ ") ? button->text().mid(2)
                                                                                 : "✓ " + button->text());
                         });
    return group;
}

QWidget *makeERangeInput(QWidget *parent, bool chinese, int example)
{
    auto *range = new ERangeInput(parent);
    range->setMaximumWidth(450);
    range->setRange(-50, 100);
    range->commit(20, 75);
    if (example == 2)
    {
        range->setUnit("°C");
        range->commit(QVariant(), 0);
    }
    else if (example == 3)
    {
        range->setUnit("kg");
        range->commit(2.5, 3.75);
    }
    else if (example == 4)
    {
        range->setAllowEmpty(false);
    }
    else if (example == 5)
    {
        auto *box = new EContainer(parent);
        box->addWidget(range);
        auto *clear = new EButton((chinese ? QStringLiteral("清空") : QStringLiteral("Clear")), box);
        box->addWidget(clear);
        QObject::connect(clear, &EButton::clicked, range, [range] { range->clear(); });
        range->commit(90, 10);
        return box;
    }
    return range;
}

QWidget *makeEHighlight(QWidget *parent, bool chinese, int example)
{
    auto *mark = new EHighlight(parent);
    mark->setWordWrap(true);
    mark->setText((chinese ? QStringLiteral("EUI 与 Qt Quick 共用同一套 Qt 运行环境。")
                           : QStringLiteral("EUI and Qt Quick share the same Qt runtime.")));
    mark->setKeywords({"Qt"});
    if (example == 2)
        mark->setKeywords({"Qt Quick", "Qt"});
    if (example == 3)
    {
        mark->setText("Qt · QT · qt · Qt Quick");
        mark->setCaseSensitive(true);
    }
    if (example == 4)
    {
        mark->setText("<EUI> & C++ [Qt]");
        mark->setKeywords({"<EUI>", "C++", "[Qt]"});
    }
    if (example == 5)
    {
        auto *box    = new EContainer(parent);
        auto *search = new EInput(box);
        search->setText("Qt");
        box->addWidget(search);
        box->addWidget(mark);
        QObject::connect(
            search, &EInput::textChanged, mark, [mark](const QString &value) { mark->setKeywords({value}); });
        return box;
    }
    return mark;
}

QWidget *makeELogViewer(QWidget *parent, bool chinese, int example)
{
    auto *log = new ELogViewer(parent);
    log->setFixedHeight(186);
    log->append((chinese ? QStringLiteral("已连接本地工作区") : QStringLiteral("Connected to the local workspace")));
    log->append((chinese ? QStringLiteral("网络响应较慢") : QStringLiteral("Network response delayed")), "warning");
    log->append((chinese ? QStringLiteral("网络连接已断开") : QStringLiteral("Network connection lost")), "error");
    if (example == 2)
        log->setLevel("error");
    if (example == 3)
        log->setFilterText(chinese ? QStringLiteral("网络") : QStringLiteral("Network"));
    if (example < 4)
        return log;
    auto *box    = new EContainer(parent);
    auto *append = new EButton((chinese ? QStringLiteral("追加日志") : QStringLiteral("Append log entry")), box);
    box->addWidget(log);
    box->addWidget(append);
    if (example == 4)
    {
        log->setFollow(false);
        auto *resume = new EButton((chinese ? QStringLiteral("跟随最新") : QStringLiteral("Follow latest")), box);
        box->addWidget(resume);
        QObject::connect(resume, &EButton::clicked, log, &ELogViewer::resume);
    }
    else
        log->setHistoryLimit(6);
    QObject::connect(
        append,
        &EButton::clicked,
        log,
        [log, chinese]
        {
            log->appendBatch(
                {QVariantMap{
                     {"text", (chinese ? QStringLiteral("网络响应较慢") : QStringLiteral("Network response delayed"))},
                     {"level", "warning"}},
                 QVariantMap{
                     {"text", (chinese ? QStringLiteral("收到新消息") : QStringLiteral("Received a new message"))},
                     {"level", "info"}}});
        });
    return box;
}

QWidget *makeEJsonViewer(QWidget *parent, bool, int example)
{
    auto *tree = new EJsonViewer(parent);
    tree->setFixedHeight(222);
    tree->setValue(QVariantMap{{"id", 7}, {"ready", true}, {"tags", QVariantList{"Qt", "EUI"}}});
    if (example == 2)
        tree->setSourceText(R"json({"name":"EUI","version":[1,5,0]})json");
    if (example == 3)
        tree->setFilterText("Qt");
    if (example == 4)
        tree->toggle("$");
    if (example == 5)
    {
        auto *box   = new EContainer(parent);
        auto *input = new EInput(box);
        box->addWidget(input);
        box->addWidget(tree);
        QObject::connect(input, &EInput::textChanged, tree, &EJsonViewer::setSourceText);
        input->setText(R"json({"status":true})json");
        return box;
    }
    return tree;
}

QWidget *makeEOverflowList(QWidget *parent, bool, int example)
{
    auto *tags = new EOverflowList(parent);

    tags->setItems({"Qt Quick", "Qt Widgets", "PySide6", "QML", "C++", "Python"});
    tags->setMaximumWidth(350);

    if (example == 2)
        tags->setMaxVisible(2);
    if (example == 3)
    {
        tags->setMaxVisible(3);
        tags->setCollapseStart(true);
    }
    if (example == 4)
        tags->setMaximumWidth(180);
    if (example == 5)
    {
        auto *box     = new EContainer(parent);
        auto *details = new EText(box);
        tags->setMaxVisible(2);
        box->addWidget(tags);
        box->addWidget(details);
        QObject::connect(tags,
                         &EOverflowList::overflowClicked,
                         details,
                         [details](const QVariantList &items)
                         {
                             QStringList more;
                             for (const auto &item : items)
                                 more.append(item.toString());
                             details->setText(more.join(" · "));
                         });
        return box;
    }
    return tags;
}

QWidget *makeETagGroup(QWidget *parent, bool chinese, int example)
{
    auto *tags = new ETagGroup(parent);

    tags->setItems({"Qt Quick", "Qt Widgets", "PySide6", "QML", "C++", "Python"});
    tags->setMaximumWidth(350);

    if (example == 2 || example == 5)
        tags->setClosable(true);
    if (example == 3)
    {
        tags->setMaxVisible(2);
        tags->setCollapseStart(true);
    }
    if (example == 4)
        tags->setStyleType(EStyle::Success);
    if (example == 5)
    {
        auto *box   = new EContainer(parent);
        auto *reset = new EButton((chinese ? QStringLiteral("重置") : QStringLiteral("Reset")), box);
        box->addWidget(tags);
        box->addWidget(reset);
        const auto items = tags->items();
        QObject::connect(reset, &EButton::clicked, tags, [tags, items] { tags->setItems(items); });
        return box;
    }
    return tags;
}

QWidget *makeEResizeBox(QWidget *parent, bool chinese, int example)
{
    auto *area = new QWidget(parent);
    area->setFixedHeight(174);
    area->setMaximumWidth(440);
    auto *frame = new EResizeBox(area);
    frame->setFrameShape(QFrame::StyledPanel);
    frame->resize(186, 94);
    auto *label = new EText((chinese ? QStringLiteral("工作区") : QStringLiteral("Workspace")), frame);
    label->move(12, 12);
    frame->setMaximumSize(400, 164);
    if (example == 2)
        frame->setEdges(Qt::RightEdge);
    if (example == 3)
        frame->setEdges(Qt::BottomEdge);
    if (example == 4)
        frame->setMinimumSize(145, 75);
    if (example == 5)
        frame->setHandleSize(12);
    return area;
}

QWidget *makeEDragMove(QWidget *parent, bool chinese, int example)
{
    auto *area = new QWidget(parent);
    area->setFixedHeight(174);
    area->setMaximumWidth(440);
    auto *frame = new EDragMove(area);
    frame->setFrameShape(QFrame::StyledPanel);
    frame->resize(186, 94);
    auto *label = new EText((chinese ? QStringLiteral("工作区") : QStringLiteral("Workspace")), frame);
    label->move(12, 12);
    if (example == 2)
        frame->setAxes(Qt::Horizontal);
    if (example == 3)
        frame->setAxes(Qt::Vertical);
    if (example == 4)
        area->setMaximumWidth(306);
    if (example == 5)
        frame->setHandle(label);
    return area;
}

QWidget *makeEKbd(QWidget *parent, bool, int example)
{
    auto *keys = new EKbd(parent);
    const QStringList sequences{"Ctrl+S", "Ctrl+Shift+P", "Alt+Return", "Ctrl++", "F11"};
    keys->setSequence(QKeySequence(sequences.at(example - 1)));
    return keys;
}

QWidget *makeEComment(QWidget *parent, bool chinese, int example)
{
    auto *comment = new EComment(parent);
    comment->setAuthor("Alex");
    comment->setTime("09:40");
    comment->setText(
        (chinese ? QStringLiteral("可以帮忙看一下新版布局吗？") : QStringLiteral("Can you review the new layout?")));
    comment->setFixedHeight(example == 1 ? 90 : 204);
    if (example == 1)
        comment->setActions({});
    if (example > 1)
    {
        QVariantMap reply{{"author", "Sam"},
                          {"time", "09:45"},
                          {"text",
                           (chinese ? QStringLiteral("紧凑模式在小屏上也能完整显示。")
                                    : QStringLiteral("The compact view fits the smaller screen."))}};
        if (example == 3)
            reply.insert(
                "replies",
                QVariantList{QVariantMap{
                    {"author", "Alex"},
                    {"text", (chinese ? QStringLiteral("谢谢确认。") : QStringLiteral("Thanks for checking."))}}});
        comment->setReplies({reply});
    }
    if (example == 4)
        comment->setIndentation(12);
    if (example == 5)
    {
        comment->setActions({(chinese ? QStringLiteral("回复") : QStringLiteral("Reply")),
                             (chinese ? QStringLiteral("标记为已解决") : QStringLiteral("Mark resolved"))});
        auto *box    = new EContainer(parent);
        auto *status = new EText(box);
        box->addWidget(comment);
        box->addWidget(status);
        QObject::connect(comment,
                         &EComment::actionTriggered,
                         status,
                         [status](const QVariantList &path, const QString &action)
                         { status->setText(action + " · " + (path.isEmpty() ? "Alex" : "Sam")); });
        return box;
    }
    return comment;
}

QWidget *makeEChatView(QWidget *parent, bool chinese, int example)
{
    auto *chat = new EChatView(parent);
    chat->setFixedHeight(218);
    QVariantMap first{
        {"sender", "Alex"},
        {"role", "user"},
        {"time", "09:40"},
        {"text",
         (chinese ? QStringLiteral("可以帮忙看一下新版布局吗？") : QStringLiteral("Can you review the new layout?"))}};
    QVariantMap second{{"sender", "Sam"},
                       {"role", "assistant"},
                       {"time", "09:45"},
                       {"text",
                        (chinese ? QStringLiteral("紧凑模式在小屏上也能完整显示。")
                                 : QStringLiteral("The compact view fits the smaller screen."))}};
    if (example == 4)
    {
        first.insert("status", (chinese ? QStringLiteral("已发送") : QStringLiteral("Sent")));
        second.insert("status", (chinese ? QStringLiteral("发送失败") : QStringLiteral("Not delivered")));
    }
    chat->append(first);
    if (example == 2)
        chat->append({{"sender", "Alex"}, {"role", "user"}, {"text", "layout.qml"}});
    chat->append(second);
    if (example == 3)
        chat->setOwnRole("assistant");
    if (example < 5)
        return chat;
    auto *box = new EContainer(parent);
    auto *load = new EButton((chinese ? QStringLiteral("加载早期消息") : QStringLiteral("Load earlier messages")), box);
    auto *append =
        new EButton((chinese ? QStringLiteral("收到新消息") : QStringLiteral("Received a new message")), box);
    box->addWidget(load);
    box->addWidget(chat);
    box->addWidget(append);
    QObject::connect(
        load,
        &EButton::clicked,
        chat,
        [chat] {
            chat->prepend({QVariantMap{{"sender", "Sam"}, {"role", "assistant"}, {"text", "v1.0"}, {"time", "09:00"}}});
        });
    QObject::connect(
        append,
        &EButton::clicked,
        chat,
        [chat, chinese]
        {
            chat->append({{"sender", "Alex"},
                          {"role", "user"},
                          {"text", (chinese ? QStringLiteral("谢谢确认。") : QStringLiteral("Thanks for checking."))}});
        });
    return box;
}

QWidget *makeEChatInput(QWidget *parent, bool chinese, int example)
{
    auto *box    = new EContainer(parent);
    auto *draft  = new EChatInput(box);
    auto *status = new EText(box);
    box->addWidget(draft);
    box->addWidget(status);
    if (example == 2)
    {
        draft->setClearOnSend(false);
        draft->setText((chinese ? QStringLiteral("谢谢确认。") : QStringLiteral("Thanks for checking.")));
    }
    if (example == 3)
    {
        draft->setSendOnEnter(false);
        draft->setText("Qt Quick\nQt Widgets");
    }
    if (example == 4)
    {
        draft->attach("report.pdf");
        draft->attach("review.txt");
    }
    if (example == 5)
        draft->setBusy(true);
    QObject::connect(draft, &EChatInput::attachmentRequested, draft, [draft] { draft->attach("layout.qml"); });
    QObject::connect(draft,
                     &EChatInput::stopped,
                     draft,
                     [draft, status, chinese]
                     {
                         draft->setBusy(false);
                         status->setText((chinese ? QStringLiteral("已停止") : QStringLiteral("Stopped")));
                     });
    QObject::connect(draft,
                     &EChatInput::submitted,
                     status,
                     [status, chinese](const QString &text, const QVariantList &files)
                     {
                         status->setText((chinese ? QStringLiteral("已发送") : QStringLiteral("Sent")) + " · " + text +
                                         " (" + QString::number(files.size()) + ")");
                     });
    return box;
}

QWidget *makeEMarquee(QWidget *parent, bool chinese, int example)
{
    auto *line = new EMarquee(parent);
    line->setMaximumWidth(example == 4 ? 148 : 250);
    line->setText(
        example == 2
            ? (chinese ? QStringLiteral("已完成") : QStringLiteral("Completed"))
            : (chinese
                   ? QStringLiteral("工作区将在更新后重新启动，请先保存已打开的文件，再继续操作。")
                   : QStringLiteral("The workspace will restart after updates. Save open files before continuing.")));
    if (example == 3)
        line->setSpeed(90);
    if (example != 5)
        return line;
    auto *box    = new EContainer(parent);
    auto *toggle = new EButton((chinese ? QStringLiteral("切换") : QStringLiteral("Toggle")), box);
    line->setPaused(true);
    box->addWidget(line);
    box->addWidget(toggle);
    QObject::connect(toggle, &EButton::clicked, line, [line] { line->setPaused(!line->paused()); });
    return box;
}

QWidget *makeERelativeTime(QWidget *parent, bool, int example)
{
    auto *time     = new ERelativeTime(parent);
    const auto now = QDateTime::currentDateTime();
    if (example == 4)
    {
        time->setText(time->display(now.addSecs(-3600), now));
    }
    else
    {
        if (example == 5)
            time->setAbsoluteDays(1);
        const QList<int> offsets{0, -180, 7200, -3600, -172800};
        time->setTimestamp(now.addSecs(offsets.at(example - 1)));
    }
    return time;
}

QWidget *makeELoadingBar(QWidget *parent, bool chinese, int example)
{
    auto *box = new EContainer(parent);
    auto *bar = new ELoadingBar(box);
    bar->setFixedHeight(example == 5 ? 8 : 5);
    auto *start  = new EButton((chinese ? QStringLiteral("开始") : QStringLiteral("Start")), box);
    auto *finish = new EButton(example == 3 ? (chinese ? QStringLiteral("失败") : QStringLiteral("Fail"))
                                            : (chinese ? QStringLiteral("完成") : QStringLiteral("Finish")),
                               box);
    auto *reset  = new EButton((chinese ? QStringLiteral("重置") : QStringLiteral("Reset")), box);
    auto *status = new EText(box);
    box->addWidget(bar);
    box->addWidget(status);
    box->addWidget(start);
    box->addWidget(finish);
    box->addWidget(reset);
    const auto showCount = [bar, status, chinese]
    {
        status->setText((chinese ? QStringLiteral("待完成请求 %1") : QStringLiteral("Pending requests: %1"))
                            .arg(bar->pendingCount()));
    };
    QObject::connect(start,
                     &EButton::clicked,
                     bar,
                     [bar, example, showCount]
                     {
                         bar->start();
                         if (example == 2)
                             bar->start();
                         if (example == 4)
                         {
                             bar->setRange(0, 100);
                             bar->setValue(60);
                         }
                         showCount();
                     });
    QObject::connect(finish,
                     &EButton::clicked,
                     bar,
                     [bar, example, showCount]
                     {
                         bar->finish(example != 3);
                         showCount();
                     });
    QObject::connect(reset,
                     &EButton::clicked,
                     bar,
                     [bar, showCount]
                     {
                         bar->reset();
                         showCount();
                     });
    start->click();
    return box;
}

QWidget *makeEImageCropper(QWidget *parent, bool chinese, int example)
{
    auto *crop = new EImageCropper(parent);
    crop->setMaximumWidth(540);
    crop->setFixedHeight(248);
    crop->load(":/example/images/gallery/lake.jpg");
    if (example == 2)
        crop->setAspectRatio(1);
    if (example == 3)
        crop->setAspectRatio(16.0 / 9);
    if (example < 4)
        return crop;
    auto *box = new EContainer(parent);
    box->addWidget(crop);
    if (example == 4)
    {
        auto *rotate = new EButton((chinese ? QStringLiteral("旋转 90°") : QStringLiteral("Rotate 90°")), box);
        auto *zoom   = new EButton((chinese ? QStringLiteral("放大") : QStringLiteral("Zoom in")), box);
        box->addWidget(rotate);
        box->addWidget(zoom);
        QObject::connect(rotate, &EButton::clicked, crop, [crop] { crop->rotate(90); });
        QObject::connect(zoom, &EButton::clicked, crop, [crop] { crop->zoom(1.25); });
    }
    else
    {
        auto *value = new EText(box);
        box->addWidget(value);
        QObject::connect(crop,
                         &EImageCropper::cropChanged,
                         value,
                         [crop, value]
                         {
                             const auto bounds = crop->sourceRect();
                             value->setText(QString("(%1, %2)  %3 × %4")
                                                .arg(bounds.x())
                                                .arg(bounds.y())
                                                .arg(bounds.width())
                                                .arg(bounds.height()));
                         });
        crop->setCrop(QRectF(.25, .25, .5, .5));
    }
    auto *reset = new EButton((chinese ? QStringLiteral("重置") : QStringLiteral("Reset")), box);
    box->addWidget(reset);
    QObject::connect(reset, &EButton::clicked, crop, &EImageCropper::reset);
    return box;
}

QWidget *makeEEquation(QWidget *parent, bool, int example)
{
    auto *math = new EEquation(parent);
    const QStringList expressions{"a_1^2+b_2^2=c^2",
                                  "\\frac{x^2+1}{\\sqrt[3]{a_1}}",
                                  "\\sum_{i=1}^{n}\\alpha_i",
                                  "\\text{Area} = \\pi \\bar{r}^2",
                                  "\\frac{1}{x+1}"};
    math->setFormula(expressions.at(example - 1));
    if (example == 3)
        math->setPixelSize(32);
    if (example == 4)
    {
        math->setPixelSize(30);
        auto colors = math->palette();
        colors.setColor(QPalette::Text, QColor("#168570"));
        math->setPalette(colors);
    }
    if (example < 5)
        return math;
    auto *box   = new EContainer(parent);
    auto *input = new EInput(box);
    input->setText(math->formula());
    box->addWidget(input);
    box->addWidget(math);
    QObject::connect(input, &EInput::textChanged, math, &EEquation::setFormula);
    return box;
}

QWidget *makeELottie(QWidget *parent, bool chinese, int example)
{
    auto *player = new ELottie(parent);
    player->setMaximumWidth(320);
    player->setFixedHeight(110);
    player->setAutoPlay(example < 4);
    if (example == 2)
        player->setLoops(1);
    if (example == 3)
    {
        player->setSpeed(.5);
        player->setAnimationData(R"json({"w":240,"h":80,"fr":30,"ip":0,"op":60,"layers":[
            {"ty":1,"parent":2,"sw":56,"sh":56,"sc":"#168570","masksProperties":[
                {"mode":"a","pt":{"k":{"c":true,"v":[[0,28],[28,0],[56,28],[28,56]]}}}
            ]},
            {"ty":3,"ind":2,"ks":{"p":{"k":[
                {"t":0,"s":[6,12]},{"t":30,"s":[178,12]},{"t":60,"s":[6,12]}
            ]}}}
        ]})json");
        return player;
    }
    player->setAnimationData(R"json({"w":240,"h":80,"fr":30,"ip":0,"op":60,"layers":[{"ty":4,"shapes":[
     {"ty":"el","s":{"k":[40,40]},"p":{"k":[{"t":0,"s":[30,40]},{"t":30,"s":[210,40]},{"t":60,"s":[30,40]}]}},
     {"ty":"fl","c":{"k":[0.1,0.52,0.81,1]}}]}]})json");
    if (example < 4)
        return player;
    auto *box = new EContainer(parent);
    box->addWidget(player);
    if (example == 4)
    {
        auto *play  = new EButton((chinese ? QStringLiteral("播放") : QStringLiteral("Play")), box);
        auto *pause = new EButton((chinese ? QStringLiteral("暂停") : QStringLiteral("Pause")), box);
        auto *stop  = new EButton((chinese ? QStringLiteral("停止") : QStringLiteral("Stop")), box);
        box->addWidget(play);
        box->addWidget(pause);
        box->addWidget(stop);
        QObject::connect(play, &EButton::clicked, player, &ELottie::play);
        QObject::connect(pause, &EButton::clicked, player, &ELottie::pause);
        QObject::connect(stop, &EButton::clicked, player, &ELottie::stop);
    }
    else
    {
        for (int percent : {0, 25, 50})
        {
            auto *seek = new EButton(QString::number(percent) + "%", box);
            box->addWidget(seek);
            QObject::connect(seek, &EButton::clicked, player, [player, percent] { player->seek(percent / 100.0); });
        }
    }
    return box;
}

QWidget *makeEFilterBuilder(QWidget *parent, bool chinese, int example)
{
    auto *query = new EFilterBuilder(parent);
    query->setFields({"price", "stock", "sku"});
    query->setFixedHeight(185);
    if (example == 2)
    {
        query->addGroup("or");
        query->addRule("price", "greater", 12, {0});
        query->addRule("stock", "less", 5, {0});
    }
    else if (example == 3)
    {
        query->addRule("sku", "contains", "QT");
        query->addGroup("or");
        query->addRule("price", "greater", 12, {1});
        query->addRule("stock", "less", 5, {1});
    }
    else
    {
        query->addRule("price", "greater", 12);
        query->addRule("stock", "less", 5);
    }
    if (example < 4)
        return query;
    auto *box    = new EContainer(parent);
    auto *result = new EText(box);
    result->setWordWrap(true);
    box->addWidget(query);
    box->addWidget(result);
    const auto update = [result, query, example, chinese]
    {
        const bool pass = query->matches({{"price", 19}, {"stock", 2}});
        result->setText(example == 4 ? QString::fromUtf8(query->toJSON())
                                     : "price: 19 · stock: 2 → " +
                                           (pass ? (chinese ? QStringLiteral("匹配") : QStringLiteral("Match"))
                                                 : (chinese ? QStringLiteral("不匹配") : QStringLiteral("No match"))));
    };
    QObject::connect(query, &EFilterBuilder::rulesEdited, result, update);
    update();
    return box;
}

QWidget *makeEMultiColumnSelect(QWidget *parent, bool chinese, int example)
{
    auto *choice = new EMultiColumnSelect(parent);
    choice->setMaximumWidth(420);
    choice->setColumns(
        {QVariantMap{{"key", "id"}, {"label", "ID"}, {"width", 60}},
         QVariantMap{{"key", "label"}, {"label", (chinese ? QStringLiteral("成员") : QStringLiteral("Member"))}},
         QVariantMap{{"key", "team"}, {"label", (chinese ? QStringLiteral("团队") : QStringLiteral("Team"))}}});
    if (example == 5)
        choice->setValueRole("team");
    choice->setRows({QVariantMap{{"id", 0}, {"label", "Alex"}, {"team", "Qt Quick"}},
                     QVariantMap{{"id", 1}, {"label", "Sam"}, {"team", "Qt Widgets"}, {"disabled", example == 5}},
                     QVariantMap{{"id", 2}, {"label", "Lee"}, {"team", "PySide6"}}});
    if (example == 2)
        choice->setValue(0);
    if (example == 3)
        choice->setMaxVisibleItems(2);
    if (example == 4)
        choice->setQuery("Qt");
    if (example == 5)
        choice->setValue("PySide6");
    return choice;
}

QWidget *makeESignature(QWidget *parent, bool chinese, int example)
{
    auto *box = new EContainer(parent);
    auto *pad = new ESignature(box);
    pad->setMaximumWidth(492);
    pad->setFixedHeight(148);
    box->addWidget(pad);
    if (example == 2)
        pad->setPenColor(QColor("#316bc3"));
    if (example == 3)
        pad->setPenWidth(6);
    if (example == 4)
    {
        auto *copy =
            new EButton(chinese ? QStringLiteral("复制透明图像") : QStringLiteral("Copy transparent image"), box);
        box->addWidget(copy);
        QObject::connect(copy, &EButton::clicked, pad, [pad] { QApplication::clipboard()->setImage(pad->image()); });
    }
    if (example == 5)
    {
        auto *draw = new EButton((chinese ? QStringLiteral("绘制示例笔迹") : QStringLiteral("Draw sample")), box);
        box->addWidget(draw);
        QObject::connect(draw,
                         &EButton::clicked,
                         pad,
                         [pad]
                         {
                             pad->beginStroke(20, 75);
                             pad->addPoint(65, 40);
                             pad->addPoint(100, 90);
                             pad->addPoint(174, 30);
                             pad->endStroke();
                         });
    }
    auto *undo  = new EButton((chinese ? QStringLiteral("撤销") : QStringLiteral("Undo")), box);
    auto *clear = new EButton((chinese ? QStringLiteral("清空") : QStringLiteral("Clear")), box);
    box->addWidget(undo);
    box->addWidget(clear);
    QObject::connect(undo, &EButton::clicked, pad, &ESignature::undo);
    QObject::connect(clear, &EButton::clicked, pad, &ESignature::clear);
    return box;
}

QWidget *makeEBarcode(QWidget *parent, bool, int example)
{
    auto *barcode = new EBarcode(parent);
    barcode->setValue(example == 2 ? "012345678901" : "4006381333931");
    if (example == 3)
    {
        barcode->setFormat("EAN-8");
        barcode->setValue("9638507");
        barcode->setQuietZone(18);
        barcode->setBarHeight(64);
    }
    if (example == 4)
    {
        barcode->setFormat("UPC-A");
        barcode->setValue("03600029145");
        barcode->setShowText(false);
        barcode->setBarHeight(55);
    }
    if (example != 5)
        return barcode;
    auto *box   = new EContainer(parent);
    auto *value = new EInput(box);
    value->setText(barcode->value());
    box->addWidget(value);
    box->addWidget(barcode);
    QObject::connect(value, &EInput::textChanged, barcode, &EBarcode::setValue);
    return box;
}

QWidget *makeEDashboardLayout(QWidget *parent, bool chinese, int example)
{
    auto *board = new EDashboardLayout(parent);
    board->setFixedHeight(example >= 4 ? 300 : 184);
    if (example == 2)
        board->setRowHeight(52);
    if (example == 3)
        board->setEditable(false);
    board->setPanels({QVariantMap{{"id", "a"},
                                  {"title", (chinese ? QStringLiteral("销售额") : QStringLiteral("Sales"))},
                                  {"value", "8650"},
                                  {"x", 0},
                                  {"y", 0},
                                  {"w", 6},
                                  {"h", 2}},
                      QVariantMap{{"id", "b"},
                                  {"title", (chinese ? QStringLiteral("订单") : QStringLiteral("Orders"))},
                                  {"value", 37},
                                  {"x", 6},
                                  {"y", 0},
                                  {"w", 6},
                                  {"h", 1}},
                      QVariantMap{{"id", "c"},
                                  {"title", (chinese ? QStringLiteral("库存") : QStringLiteral("Stock"))},
                                  {"value", 218},
                                  {"x", 6},
                                  {"y", 1},
                                  {"w", 6},
                                  {"h", 1}}});
    if (example < 4)
        return board;
    auto *box = new EContainer(parent);
    box->addWidget(board);
    if (example == 4)
    {
        auto *test =
            new EButton((chinese ? QStringLiteral("移到已占用的位置") : QStringLiteral("Move to occupied cell")), box);
        auto *status = new EText(box);
        box->addWidget(test);
        box->addWidget(status);
        QObject::connect(test,
                         &EButton::clicked,
                         board,
                         [board, status, chinese]
                         {
                             status->setText(board->movePanel("a", 6, 0)
                                                 ? (chinese ? QStringLiteral("已应用") : QStringLiteral("Applied"))
                                                 : (chinese ? QStringLiteral("不能与其他面板重叠")
                                                            : QStringLiteral("Cannot overlap another panel")));
                         });
    }
    else
    {
        auto *save    = new EButton((chinese ? QStringLiteral("保存布局") : QStringLiteral("Save layout")), box);
        auto *restore = new EButton((chinese ? QStringLiteral("恢复布局") : QStringLiteral("Restore layout")), box);
        box->addWidget(save);
        box->addWidget(restore);
        restore->setEnabled(false);
        QObject::connect(save,
                         &EButton::clicked,
                         board,
                         [board, restore]
                         {
                             restore->setProperty("layoutData", board->saveLayout());
                             restore->setEnabled(true);
                         });
        QObject::connect(restore,
                         &EButton::clicked,
                         board,
                         [board, restore] { board->restoreLayout(restore->property("layoutData").toByteArray()); });
    }
    return box;
}

QWidget *makeEPivotPanel(QWidget *parent, bool chinese, int example)
{
    auto *pivot = new EPivotPanel(parent);
    pivot->setFixedHeight(320);
    pivot->setFields({"city", "team", "qty"});
    pivot->setRows({QVariantMap{{"city", "Nanjing"}, {"team", "A"}, {"qty", 12}},
                    QVariantMap{{"city", "Nanjing"}, {"team", "A"}, {"qty", 6}},
                    QVariantMap{{"city", "Nanjing"}, {"team", "B"}, {"qty", 8}},
                    QVariantMap{{"city", "Suzhou"}, {"team", "B"}, {"qty", 16}},
                    QVariantMap{{"city", "Suzhou"}, {"team", "A"}, {"qty", 0}}});
    pivot->assign("row", "city");
    pivot->assign("column", "team");
    pivot->assign("value", "qty");
    if (example == 2)
        pivot->setMethod("avg");
    if (example == 3)
        pivot->setMethod("count");
    if (example == 4)
        pivot->filter("team", "A");
    if (example < 5)
        return pivot;
    auto *box  = new EContainer(parent);
    auto *swap = new EButton((chinese ? QStringLiteral("交换") : QStringLiteral("Swap")), box);
    box->addWidget(pivot);
    box->addWidget(swap);
    QObject::connect(swap,
                     &EButton::clicked,
                     pivot,
                     [pivot, swapped = false]() mutable
                     {
                         swapped = !swapped;
                         pivot->assign("row", swapped ? "team" : "city");
                         pivot->assign("column", swapped ? "city" : "team");
                     });
    return box;
}

QWidget *makeEGantt(QWidget *parent, bool chinese, int example)
{
    auto *chart = new EGantt(parent);
    chart->setDayCount(12);
    chart->setStartDate(QDate(2026, 6, 8));
    chart->setTasks({QVariantMap{{"id", 1},
                                 {"label", (chinese ? QStringLiteral("计划") : QStringLiteral("Plan"))},
                                 {"start", 0},
                                 {"duration", 9},
                                 {"locked", true}},
                     QVariantMap{{"id", 2},
                                 {"label", (chinese ? QStringLiteral("设计") : QStringLiteral("Design"))},
                                 {"parentId", 1},
                                 {"start", 0},
                                 {"duration", 3}},
                     QVariantMap{{"id", 3},
                                 {"label", (chinese ? QStringLiteral("开发") : QStringLiteral("Build"))},
                                 {"parentId", 1},
                                 {"start", 4},
                                 {"duration", 4},
                                 {"dependsOn", QVariantList{2}}},
                     QVariantMap{{"id", 4},
                                 {"label", (chinese ? QStringLiteral("交付") : QStringLiteral("Delivery"))},
                                 {"start", 9},
                                 {"milestone", true},
                                 {"dependsOn", QVariantList{3}}}});
    if (example == 2)
        chart->toggle(1);
    if (example == 3)
        chart->setRowHeight(28);
    if (example == 4)
        chart->setEditable(false);
    chart->setFixedHeight(example == 3 ? 166 : 228);
    if (example < 5)
        return chart;
    auto *box    = new EContainer(parent);
    auto *move   = new EButton((chinese ? QStringLiteral("调整排期") : QStringLiteral("Move task")), box);
    auto *status = new EText(box);
    box->addWidget(chart);
    box->addWidget(move);
    box->addWidget(status);
    QObject::connect(move,
                     &EButton::clicked,
                     chart,
                     [chart, status, chinese, early = true]() mutable
                     {
                         status->setText(
                             chart->schedule(3, early ? 2 : 5, 4)
                                 ? (chinese ? QStringLiteral("已应用") : QStringLiteral("Applied"))
                                 : (chinese ? QStringLiteral("排期冲突") : QStringLiteral("Schedule conflict")));
                         early = !early;
                     });
    return box;
}

QWidget *makeEDiagram(QWidget *parent, bool chinese, int example)
{
    auto *chart = new EDiagram(parent);
    chart->setFixedHeight(210);
    chart->setNodes(
        {QVariantMap{
             {"id", 1}, {"label", (chinese ? QStringLiteral("草稿") : QStringLiteral("Draft"))}, {"x", 12}, {"y", 24}},
         QVariantMap{{"id", 2},
                     {"label", (chinese ? QStringLiteral("复核") : QStringLiteral("Review"))},
                     {"x", 192},
                     {"y", 96}}});
    if (example != 4)
        chart->setEdges({QVariantMap{{"from", 1}, {"to", 2}}});
    if (example == 2)
        chart->setZoom(.75);
    if (example == 3)
        chart->setEditable(false);
    if (example < 4)
        return chart;
    auto *box    = new EContainer(parent);
    auto *change = new EButton(example == 4 ? (chinese ? QStringLiteral("连接节点") : QStringLiteral("Connect nodes"))
                                            : (chinese ? QStringLiteral("移除") : QStringLiteral("Remove")),
                               box);
    auto *undo = new EButton((chinese ? QStringLiteral("撤销") : QStringLiteral("Undo")), box);
    box->addWidget(chart);
    box->addWidget(change);
    box->addWidget(undo);
    if (example == 5)
        chart->selectRect(QRectF(185, 90, 150, 72));
    QObject::connect(change,
                     &EButton::clicked,
                     chart,
                     [chart, example]
                     {
                         if (example == 4)
                             chart->connectNodes(1, 2);
                         else
                             chart->removeSelected();
                     });
    QObject::connect(undo, &EButton::clicked, chart, &EDiagram::undo);
    return box;
}

QWidget *makeESpreadsheet(QWidget *parent, bool chinese, int example)
{
    auto *sheet = new ESpreadsheet(parent);
    sheet->setFixedHeight(280);
    sheet->setCell("A1", 14);
    sheet->setCell("A2", 28);
    sheet->setCell("B1", "=A1*2");
    sheet->setCell("B2", "=SUM(A1:A2)");
    sheet->select(0, "B2");
    if (example == 2)
    {
        sheet->addSheet("Totals");
        sheet->setCell("A1", "=Sheet1!A1+Sheet1!A2", 1);
        sheet->select(1, "A1");
    }
    if (example == 3)
    {
        sheet->setCell("A1", "=A2");
        sheet->setCell("A2", "=A1");
        sheet->setCell("B1", "=1/0");
    }
    if (example == 4)
    {
        sheet->setDimensions(10000, 12);
        sheet->setReadOnly(true);
    }
    if (example < 5)
        return sheet;
    sheet->setCell("B1", "=PRODUCT(A1:A2)");
    sheet->setCell("B2", "=ROUND(MEDIAN($A$1:A2), 1)");
    auto *box    = new EContainer(parent);
    auto *change = new EButton((chinese ? QStringLiteral("修改输入") : QStringLiteral("Change input")), box);
    box->addWidget(sheet);
    box->addWidget(change);
    QObject::connect(
        change, &EButton::clicked, sheet, [sheet] { sheet->setCell("A1", sheet->rawValue("A1").toInt() + 1); });
    return box;
}

QWidget *makeEMapView(QWidget *parent, bool chinese, int example)
{
    auto *map = new EMapView(parent);
    map->setFixedHeight(254);
    map->setView(121.47, 31.22, 11);
    map->setMarkers({QVariantMap{{"label", "A"}, {"longitude", 121.43}, {"latitude", 31.24}},
                     QVariantMap{{"label", "B"}, {"longitude", 121.52}, {"latitude", 31.2}}});
    const QVariantMap route{
        {"id", "route"},
        {"label", (chinese ? QStringLiteral("路线") : QStringLiteral("Route"))},
        {"type", "LineString"},
        {"coordinates",
         QVariantList{QVariantList{121.43, 31.24}, QVariantList{121.45, 31.21}, QVariantList{121.52, 31.2}}}};
    const QVariantList ring{QVariantList{121.41, 31.25},
                            QVariantList{121.50, 31.26},
                            QVariantList{121.54, 31.19},
                            QVariantList{121.46, 31.18},
                            QVariantList{121.41, 31.25}};
    const QVariantMap area{{"id", "area"},
                           {"label", (chinese ? QStringLiteral("区域") : QStringLiteral("Area"))},
                           {"type", "Polygon"},
                           {"coordinates", QVariantList{QVariant(ring)}}};
    if (example == 2)
        map->setLayers({route});
    if (example == 3)
        map->setLayers({area});
    if (example < 4)
        return map;
    auto *box = new EContainer(parent);
    box->addWidget(map);
    if (example == 4)
    {
        map->setLayers({area, route});
        auto *toggle = new EButton((chinese ? QStringLiteral("切换路线") : QStringLiteral("Toggle route")), box);
        auto *reset  = new EButton((chinese ? QStringLiteral("重置视图") : QStringLiteral("Reset view")), box);
        box->addWidget(toggle);
        box->addWidget(reset);
        QObject::connect(toggle,
                         &EButton::clicked,
                         map,
                         [map] { map->setLayerVisible("route", map->hiddenLayers().contains("route")); });
        QObject::connect(reset, &EButton::clicked, map, [map] { map->setView(121.47, 31.22, 11); });
    }
    else
    {
        QVariantList features{QVariantMap{{"type", "Feature"}, {"geometry", route}}};
        for (const auto &value : map->markers())
        {
            const auto marker = value.toMap();
            const QVariantList point{marker.value("longitude"), marker.value("latitude")};
            features.append(QVariantMap{{"type", "Feature"},
                                        {"properties", QVariantMap{{"name", marker.value("label")}}},
                                        {"geometry", QVariantMap{{"type", "Point"}, {"coordinates", point}}}});
        }
        map->setMarkers({});
        map->setLayers({QVariantMap{{"id", "route"}, {"type", "FeatureCollection"}, {"features", features}}});
        auto *status = new EText((chinese ? QStringLiteral("选择标记") : QStringLiteral("Select a marker")), box);
        box->addWidget(status);
        QObject::connect(map,
                         &EMapView::markerClicked,
                         status,
                         [status](const QVariantMap &marker)
                         {
                             status->setText(marker.value("label").toString() + " · " +
                                             marker.value("longitude").toString() + ", " +
                                             marker.value("latitude").toString());
                         });
    }
    return box;
}

QWidget *makeEBlockEditor(QWidget *parent, bool chinese, int example)
{
    auto *editor = new EBlockEditor(parent);
    editor->setFixedHeight(274);
    editor->insert(
        0, {{"type", "heading"}, {"text", (chinese ? QStringLiteral("快速入门") : QStringLiteral("Getting started"))}});
    if (example == 2)
        editor->insert(1, {{"type", "image"}, {"text", "qrc:/example/images/gallery/lake.jpg"}});
    else
    {
        editor->insert(1,
                       {{"type", "paragraph"},
                        {"text",
                         (chinese ? QStringLiteral("编辑段落，或继续添加内容块。")
                                  : QStringLiteral("Edit the paragraph or add another block."))}});
        editor->insert(2, {{"type", "code"}, {"text", "import EUI 1.0"}});
    }
    if (example == 3)
        editor->setReadOnly(true);
    if (example < 4)
        return editor;
    auto *box = new EContainer(parent);
    box->addWidget(editor);
    if (example == 4)
    {
        auto *insert = new EButton((chinese ? QStringLiteral("新增记录") : QStringLiteral("Add a record")), box);
        auto *move   = new EButton((chinese ? QStringLiteral("下一步") : QStringLiteral("Next")), box);
        box->addWidget(insert);
        box->addWidget(move);
        QObject::connect(insert,
                         &EButton::clicked,
                         editor,
                         [editor, chinese]
                         {
                             editor->insert(0,
                                            {{"type", "paragraph"},
                                             {"text", (chinese ? QStringLiteral("草稿") : QStringLiteral("Draft"))}});
                         });
        QObject::connect(move, &EButton::clicked, editor, [editor] { editor->move(0, editor->blocks().size() - 1); });
    }
    else
    {
        auto *reset         = new EButton((chinese ? QStringLiteral("重置") : QStringLiteral("Reset")), box);
        const auto snapshot = editor->serialize();
        box->addWidget(reset);
        QObject::connect(reset, &EButton::clicked, editor, [editor, snapshot] { editor->load(snapshot); });
    }
    return box;
}

QWidget *makeEDocumentEditor(QWidget *parent, bool chinese, int example)
{
    auto *doc = new EDocumentEditor(parent);
    doc->setFixedHeight(394);
    QString body = "<h2>" + (chinese ? QStringLiteral("周报") : QStringLiteral("Weekly report")) + "</h2><p>" +
                   (chinese ? QStringLiteral("复核已完成的订单，并检查剩余库存。")
                            : QStringLiteral("Review the completed orders and check the remaining stock.")) +
                   "</p>";
    if (example == 2)
    {
        body += "<table border='1' cellspacing='0' cellpadding='5'><tr><td colspan='2'><b>2026</b></td></tr>"
                "<tr><td>Q1</td><td>128</td></tr>"
                "<tr><td>Q2</td><td>156</td></tr></table>";
        doc->setHeader("EUI");
        doc->setFooter((chinese ? QStringLiteral("团队") : QStringLiteral("Team")));
    }
    if (example == 4)
        body += "<h2 style='page-break-before:always'>" +
                (chinese ? QStringLiteral("下一步安排") : QStringLiteral("Next steps")) + "</h2><p>" +
                (chinese ? QStringLiteral("与团队确认交付排期。")
                         : QStringLiteral("Confirm the delivery schedule with the team.")) +
                "</p>";
    doc->setHtml(body);
    doc->setReadOnly(example == 3);
    if (example != 5)
        return doc;
    auto *box  = new EContainer(parent);
    auto *open = new EButton((chinese ? QStringLiteral("打开 DOCX 文档") : QStringLiteral("Open a DOCX file")), box);
    auto *status = new EText((chinese ? QStringLiteral("选择 DOCX 文件以编辑正文。")
                                      : QStringLiteral("Choose a DOCX file to edit its text.")),
                             box);
    status->setWordWrap(true);
    box->addWidget(open);
    box->addWidget(status);
    box->addWidget(doc);
    QObject::connect(open,
                     &EButton::clicked,
                     doc,
                     [doc, status, chinese]
                     {
                         const auto path = QFileDialog::getOpenFileName(
                             doc,
                             (chinese ? QStringLiteral("打开 DOCX 文档") : QStringLiteral("Open a DOCX file")),
                             QString(),
                             "DOCX (*.docx)");
                         if (path.isEmpty())
                             return;
                         if (doc->openDocx(QUrl::fromLocalFile(path)))
                             status->setText(QFileInfo(path).fileName());
                         else
                             status->setText(chinese ? QStringLiteral("无法打开该文档")
                                                     : QStringLiteral("Could not open this document"));
                     });
    return box;
}

QWidget *makeEPropertyGrid(QWidget *parent, bool chinese, int example)
{
    auto *grid = new EPropertyGrid(parent);
    grid->setMaximumWidth(510);
    grid->setFixedHeight(240);
    grid->setFields({QVariantMap{{"name", "active"},
                                 {"type", "bool"},
                                 {"label", (chinese ? QStringLiteral("启用") : QStringLiteral("Enabled"))},
                                 {"group", (chinese ? QStringLiteral("显示") : QStringLiteral("Display"))}},
                     QVariantMap{{"name", "size"},
                                 {"type", "int"},
                                 {"min", 8},
                                 {"max", 64},
                                 {"label", (chinese ? QStringLiteral("缩放") : QStringLiteral("Zoom"))},
                                 {"group", (chinese ? QStringLiteral("显示") : QStringLiteral("Display"))}},
                     QVariantMap{{"name", "mode"},
                                 {"label", (chinese ? QStringLiteral("工具") : QStringLiteral("Tools"))},
                                 {"options", QVariantList{"Qt Quick", "Qt Widgets"}},
                                 {"group", (chinese ? QStringLiteral("详情") : QStringLiteral("Details"))}},
                     QVariantMap{{"name", "accent"},
                                 {"type", "color"},
                                 {"label", (chinese ? QStringLiteral("颜色") : QStringLiteral("Color"))},
                                 {"group", (chinese ? QStringLiteral("详情") : QStringLiteral("Details"))}}});
    grid->setObject({{"active", true}, {"size", 16}, {"mode", "Qt Quick"}, {"accent", "#397fdb"}});
    if (example == 2 && grid->topLevelItemCount() > 1)
        grid->topLevelItem(1)->setExpanded(false);
    if (example == 3)
        grid->setColumnWidth(0, 95);
    if (example == 4)
        grid->setEnabled(false);
    if (example != 5)
        return grid;
    auto *box    = new EContainer(parent);
    auto *change = new EButton("+1", box);
    auto *reset  = new EButton((chinese ? QStringLiteral("重置") : QStringLiteral("Reset")), box);
    box->addWidget(grid);
    box->addWidget(change);
    box->addWidget(reset);
    QObject::connect(
        change, &EButton::clicked, grid, [grid] { grid->setValue("size", grid->valueFor("size").toInt() + 1); });
    QObject::connect(reset, &EButton::clicked, grid, [grid] { grid->resetField("size"); });
    return box;
}

QWidget *makeEDockManager(QWidget *parent, bool chinese, int example)
{
    auto *dock = new EDockManager(parent);
    dock->setFixedHeight(310);
    dock->setCentralWidget(new EText((chinese ? QStringLiteral("工作区") : QStringLiteral("Workspace")), dock));
    dock->addPanel("tools", (chinese ? QStringLiteral("工具") : QStringLiteral("Tools")), new EText("App.qml", dock));
    dock->addPanel(
        "out",
        (chinese ? QStringLiteral("输出") : QStringLiteral("Output")),
        new EText((chinese ? QStringLiteral("已连接本地工作区") : QStringLiteral("Connected to the local workspace")),
                  dock),
        Qt::BottomDockWidgetArea);
    if (example == 2)
        dock->merge("tools", "out");
    if (example < 3)
        return dock;
    auto *box = new EContainer(parent);
    box->addWidget(dock);
    if (example == 3)
    {
        auto *floating = new EButton((chinese ? QStringLiteral("浮动") : QStringLiteral("Float")), box);
        box->addWidget(floating);
        QObject::connect(floating,
                         &EButton::clicked,
                         dock,
                         [dock] { dock->floatPanel("tools", dock->mapToGlobal(QPoint(30, 40))); });
    }
    else if (example == 4)
    {
        auto *right = new EButton((chinese ? QStringLiteral("停靠右侧") : QStringLiteral("Dock right")), box);
        box->addWidget(right);
        QObject::connect(right, &EButton::clicked, dock, [dock] { dock->dock("tools", Qt::RightDockWidgetArea); });
    }
    else
    {
        auto *restore = new EButton((chinese ? QStringLiteral("恢复布局") : QStringLiteral("Restore layout")), box);
        const auto initial = dock->saveLayout();
        box->addWidget(restore);
        QObject::connect(restore, &EButton::clicked, dock, [dock, initial] { dock->restoreLayout(initial); });
    }
    return box;
}

QWidget *makeEFileExplorer(QWidget *parent, bool chinese, int example)
{
    auto *box    = new EContainer(parent);
    auto *choose = new EButton(chinese ? QStringLiteral("选择目录") : QStringLiteral("Choose folder"), box);
    auto *files  = new EFileExplorer(box);
    auto *status = new EText((chinese ? QStringLiteral("选择文件夹后可浏览其中的内容。")
                                      : QStringLiteral("Choose a folder to browse its contents.")),
                             box);
    status->setWordWrap(true);
    files->setFixedHeight(286);
    box->addWidget(choose);
    box->addWidget(files);
    box->addWidget(status);
    QObject::connect(choose,
                     &EButton::clicked,
                     files,
                     [files, choose]
                     {
                         const auto path = QFileDialog::getExistingDirectory(files, choose->text());
                         if (!path.isEmpty())
                             files->setRootFolder(QUrl::fromLocalFile(path));
                     });
    const auto update = [files, status, example, chinese]
    {
        if (!files->errorString().isEmpty())
        {
            status->setText(files->errorString());
            return;
        }
        if (example == 2)
            status->setText(
                (chinese ? QStringLiteral("记录数 %1") : QStringLiteral("Records: %1")).arg(files->entries().size()));
        else if (example == 3)
            status->setText(files->preview().left(180));
        else if (example == 4)
            status->setText(files->selectedFile().toLocalFile());
        else
            status->setText(files->currentFolder().toLocalFile());
    };
    QObject::connect(files, &EFileExplorer::folderChanged, status, update);
    QObject::connect(files, &EFileExplorer::selectionChanged, status, update);
    if (example == 5)
    {
        auto *parentFolder = new EButton((chinese ? QStringLiteral("上一项") : QStringLiteral("Previous")), box);
        auto *refresh = new EButton((chinese ? QStringLiteral("刷新数据") : QStringLiteral("Refresh data")), box);
        box->addWidget(parentFolder);
        box->addWidget(refresh);
        QObject::connect(parentFolder, &EButton::clicked, files, &EFileExplorer::up);
        QObject::connect(refresh, &EButton::clicked, files, &EFileExplorer::refresh);
    }
    return box;
}

QWidget *makeECodeEditor(QWidget *parent, bool chinese, int example)
{
    auto *source = new ECodeEditor(parent);
    source->setFixedHeight(208);
    source->setPlainText(
        "import QtQuick 2.15\n\nRectangle {\n    width: 140\n    height: 80\n    color: \"#407bea\"\n}");
    if (example == 2)
        source->setDiagnostics({QVariantMap{
            {"line", 4},
            {"message", (chinese ? QStringLiteral("检查组件宽度。") : QStringLiteral("Check the component width."))}}});
    if (example == 3)
        source->setReadOnly(true);
    if (example == 4)
        source->setHighlight(false);
    if (example < 5)
        return source;
    auto *box     = new EContainer(parent);
    auto *query   = new EInput(box);
    auto *replace = new EInput(box);
    auto *find    = new EButton((chinese ? QStringLiteral("查找下一项") : QStringLiteral("Find next")), box);
    auto *change  = new EButton((chinese ? QStringLiteral("全部替换") : QStringLiteral("Replace all")), box);
    query->setText("140");
    replace->setText("280");
    box->addWidget(source);
    box->addWidget(query);
    box->addWidget(replace);
    box->addWidget(find);
    box->addWidget(change);
    QObject::connect(find, &EButton::clicked, source, [source, query] { source->findNext(query->text()); });
    QObject::connect(change,
                     &EButton::clicked,
                     source,
                     [source, query, replace] { source->replaceAll(query->text(), replace->text()); });
    return box;
}

QWidget *makeEDiffViewer(QWidget *parent, bool chinese, int example)
{
    auto *view = new EDiffViewer(parent);
    view->setFixedHeight(210);
    if (example == 2)
        view->compare("Qt Quick\nQt Widgets", "Qt Quick\nPySide6\nQt Widgets");
    else if (example == 3)
        view->compare("v1\nv2\nv3", "v1\nv3");
    else if (example == 4)
    {
        view->setIgnoreWhitespace(true);
        view->compare("EUI  \nQt Quick\nQt 5", "EUI\nQt Quick\nQt 6");
    }
    else
        view->compare("EText {\n    text: \"A\"\n}", "EText {\n    text: \"B\"\n    enabled: false\n}");
    if (example != 5)
        return view;
    auto *box      = new EContainer(parent);
    auto *previous = new EButton((chinese ? QStringLiteral("上一项") : QStringLiteral("Previous")), box);
    auto *next     = new EButton((chinese ? QStringLiteral("下一步") : QStringLiteral("Next")), box);
    box->addWidget(view);
    box->addWidget(previous);
    box->addWidget(next);
    QObject::connect(previous, &EButton::clicked, view, &EDiffViewer::previousChange);
    QObject::connect(next, &EButton::clicked, view, &EDiffViewer::nextChange);
    return box;
}

QWidget *makeEFontPicker(QWidget *parent, bool chinese, int example)
{
    auto *picker = new EFontPicker(parent);
    picker->setMaximumWidth(560);
    picker->setSample((chinese ? QStringLiteral("选择字体") : QStringLiteral("Choose a font")) + " · EUI");
    if (example == 2)
        picker->choose(parent->font().family(), 22, QFont::Normal);
    if (example == 3)
        picker->choose(parent->font().family(), 16, QFont::Bold, true);
    if (example == 4)
        picker->setValue(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    if (example < 5)
        return picker;
    auto *box     = new EContainer(parent);
    auto *preview = new QLabel((chinese ? QStringLiteral("复核已完成的订单，并检查剩余库存。")
                                        : QStringLiteral("Review the completed orders and check the remaining stock.")),
                               box);
    preview->setWordWrap(true);
    preview->setFont(picker->value());
    box->addWidget(picker);
    box->addWidget(preview);
    QObject::connect(picker, &EFontPicker::valueChanged, preview, &QWidget::setFont);
    return box;
}

QWidget *makeEStatusBar(QWidget *parent, bool chinese, int example)
{
    auto *status = new EStatusBar(parent);
    status->setText(
        (chinese ? QStringLiteral("已连接本地工作区") : QStringLiteral("Connected to the local workspace")));
    if (example == 2)
        status->addPermanentWidget(new EText("Ln 8 · Col 4", status));
    if (example == 3)
    {
        auto *shortcut = new EKbd(status);
        shortcut->setSequence(QKeySequence("Ctrl+S"));
        status->addPermanentWidget(shortcut);
    }
    if (example < 4)
        return status;
    auto *box  = new EContainer(parent);
    auto *show = new EButton((chinese ? QStringLiteral("发布") : QStringLiteral("Publish")), box);
    box->addWidget(status);
    box->addWidget(show);
    QObject::connect(show,
                     &EButton::clicked,
                     status,
                     [status, chinese, example]
                     {
                         status->showMessage(
                             (chinese ? QStringLiteral("工作区已保存") : QStringLiteral("Workspace saved")),
                             example == 4 ? 1600 : 0);
                     });
    if (example == 5)
    {
        auto *clear = new EButton((chinese ? QStringLiteral("清空") : QStringLiteral("Clear")), box);
        box->addWidget(clear);
        QObject::connect(clear, &EButton::clicked, status, &QStatusBar::clearMessage);
    }
    return box;
}

QWidget *makeESettingCard(QWidget *parent, bool chinese, int example)
{
    auto *card = new ESettingCard(parent);
    card->setMaximumWidth(560);
    card->setTitle((chinese ? QStringLiteral("自动保存") : QStringLiteral("Auto-save")));
    if (example == 2)
    {
        card->setTitle((chinese ? QStringLiteral("外观") : QStringLiteral("Appearance")));
        card->setEditorType("select",
                            QVariantList{(chinese ? QStringLiteral("标准") : QStringLiteral("Standard")),
                                         (chinese ? QStringLiteral("紧凑") : QStringLiteral("Compact"))});
        card->setValue((chinese ? QStringLiteral("标准") : QStringLiteral("Standard")));
    }
    else if (example == 3)
    {
        card->setTitle((chinese ? QStringLiteral("命令快捷键") : QStringLiteral("Command shortcut")));
        card->setEditorType("shortcut");
        card->setValue("Ctrl+P");
    }
    else
    {
        card->setDescription((chinese ? QStringLiteral("编辑器失去焦点时保存更改。")
                                      : QStringLiteral("Save changes when the editor loses focus.")));
        card->setValue(true);
    }
    if (example == 4)
        card->setEnabled(false);
    if (example != 5)
        return card;
    auto *box       = new EContainer(parent);
    auto *dependent = new ESettingCard(box);
    dependent->setTitle((chinese ? QStringLiteral("发送通知") : QStringLiteral("Send notification")));
    dependent->setMaximumWidth(560);
    box->addWidget(card);
    box->addWidget(dependent);
    QObject::connect(card,
                     &ESettingCard::valueChanged,
                     dependent,
                     [dependent](const QVariant &value) { dependent->setEnabled(value.toBool()); });
    return box;
}

QWidget *makeEPdfViewer(QWidget *parent, bool chinese, int example)
{
    auto *box    = new EContainer(parent);
    auto *pdf    = new EPdfViewer(box);
    auto *choose = new EButton((chinese ? QStringLiteral("打开文件") : QStringLiteral("Open file")), box);
    auto *status = new EText((chinese ? QStringLiteral("选择本地 PDF 文件，查看和搜索内容。")
                                      : QStringLiteral("Choose a local PDF to read and search.")),
                             box);
    status->setWordWrap(true);
    pdf->setFixedHeight(362);
    box->addWidget(choose);
    box->addWidget(status);
    box->addWidget(pdf);
    if (!pdf->supported())
    {
        status->setText(chinese ? QStringLiteral("此构建未包含 Qt PDF")
                                : QStringLiteral("This build does not include Qt PDF"));
        choose->setEnabled(false);
    }
    QObject::connect(choose,
                     &EButton::clicked,
                     pdf,
                     [choose, pdf, status, chinese, example]
                     {
                         const auto file = QFileDialog::getOpenFileName(pdf, choose->text(), QString(), "PDF (*.pdf)");
                         if (file.isEmpty())
                             return;
                         if (!pdf->open(QUrl::fromLocalFile(file)))
                         {
                             status->setText(chinese ? QStringLiteral("无法打开 PDF 文件")
                                                     : QStringLiteral("Could not open PDF"));
                             return;
                         }
                         if (example == 2)
                             pdf->setZoom(1.25);
                         if (example == 3)
                             pdf->setZoom(.65);
                         status->setText(QFileInfo(file).fileName() + " · " + QString::number(pdf->pageCount()));
                     });
    if (example == 4)
    {
        auto *page = new EButton((chinese ? QStringLiteral("第二页") : QStringLiteral("Second page")), box);
        box->addWidget(page);
        QObject::connect(page, &EButton::clicked, pdf, [pdf] { pdf->goToPage(2); });
    }
    if (example == 5)
    {
        auto *query = new EInput(box);
        auto *find  = new EButton((chinese ? QStringLiteral("检索") : QStringLiteral("Search")), box);
        box->addWidget(query);
        box->addWidget(find);
        QObject::connect(find,
                         &EButton::clicked,
                         pdf,
                         [pdf, query, status]
                         {
                             const auto pages = pdf->search(query->text());
                             QStringList labels;
                             for (const auto &page : pages)
                                 labels.append(page.toString());
                             status->setText(labels.isEmpty() ? "—" : labels.join(", "));
                         });
    }
    return box;
}

QWidget *makeEPrintPreview(QWidget *parent, bool chinese, int example)
{
    auto *preview = new EPrintPreview(parent);
    preview->setFixedHeight(368);
    QString body = "<h2>" + (chinese ? QStringLiteral("周报") : QStringLiteral("Weekly report")) + "</h2><p>" +
                   (chinese ? QStringLiteral("复核已完成的订单，并检查剩余库存。")
                            : QStringLiteral("Review the completed orders and check the remaining stock.")) +
                   "</p>";
    if (example == 2)
    {
        body += "<table border='1' cellspacing='0' cellpadding='5'><tr><td colspan='2'><b>2026</b></td></tr>"
                "<tr><td>Q1</td><td>128</td></tr>"
                "<tr><td>Q2</td><td>156</td></tr></table>";
        preview->setHeader((chinese ? QStringLiteral("团队") : QStringLiteral("Team")));
        preview->setFooter("EUI");
    }
    if (example == 3)
        preview->setZoom(.32);
    if (example >= 4)
        body += "<h2 style='page-break-before:always'>" +
                (chinese ? QStringLiteral("下一步安排") : QStringLiteral("Next steps")) + "</h2><p>" +
                (chinese ? QStringLiteral("与团队确认交付排期。")
                         : QStringLiteral("Confirm the delivery schedule with the team.")) +
                "</p>";
    preview->setHtml(body);
    preview->refresh();
    if (example < 4)
        return preview;
    auto *box = new EContainer(parent);
    box->addWidget(preview);
    if (example == 4)
    {
        auto *next = new EButton((chinese ? QStringLiteral("第二页") : QStringLiteral("Second page")), box);
        box->addWidget(next);
        QObject::connect(next, &EButton::clicked, preview, [preview] { preview->goToPage(2); });
    }
    else
    {
        auto *zoom    = new EButton("80%", box);
        auto *refresh = new EButton((chinese ? QStringLiteral("刷新数据") : QStringLiteral("Refresh data")), box);
        box->addWidget(zoom);
        box->addWidget(refresh);
        QObject::connect(zoom, &EButton::clicked, preview, [preview] { preview->setZoom(.8); });
        QObject::connect(refresh, &EButton::clicked, preview, &EPrintPreview::refresh);
    }
    return box;
}

QWidget *makeERibbon(QWidget *parent, bool chinese, int example)
{
    auto *box    = new EContainer(parent);
    auto *ribbon = new ERibbon(box);
    auto *result = new EText("—", box);
    box->addWidget(ribbon);
    box->addWidget(result);
    const QVariantMap draft{{"label", (chinese ? QStringLiteral("草稿") : QStringLiteral("Draft"))}, {"id", "draft"}};
    const QVariantMap review{{"label", (chinese ? QStringLiteral("复核") : QStringLiteral("Review"))},
                             {"id", "review"},
                             {"disabled", example == 3}};
    const QVariantMap publish{{"label", (chinese ? QStringLiteral("发布") : QStringLiteral("Publish"))},
                              {"id", "publish"}};
    const QVariantMap editGroup{{"label", (chinese ? QStringLiteral("编辑") : QStringLiteral("Edit"))},
                                {"actions", QVariantList{draft, review}}};
    const QVariantMap toolsGroup{{"label", (chinese ? QStringLiteral("工具") : QStringLiteral("Tools"))},
                                 {"actions", QVariantList{publish}}};
    ribbon->setPages({QVariantMap{{"label", (chinese ? QStringLiteral("首页") : QStringLiteral("Home"))},
                                  {"groups", QVariantList{editGroup}}},
                      QVariantMap{{"label",
                                   example == 5 ? (chinese ? QStringLiteral("图片") : QStringLiteral("Image"))
                                                : (chinese ? QStringLiteral("工具") : QStringLiteral("Tools"))},
                                  {"groups", QVariantList{toolsGroup}},
                                  {"context", example == 5 ? "image" : ""}}});
    if (example == 2)
        ribbon->setQuickActions({QVariantMap{
            {"id", "open"}, {"label", (chinese ? QStringLiteral("打开文件") : QStringLiteral("Open file"))}}});
    if (example == 4)
        ribbon->select(1);
    if (example == 5)
        ribbon->setContext("image");
    QObject::connect(
        ribbon, &ERibbon::triggered, result, [result](const QVariant &id) { result->setText(id.toString()); });
    return box;
}

QWidget *makeESystemTrayIcon(QWidget *parent, bool chinese, int example)
{
    auto *box  = new EContainer(parent);
    auto *tray = new ESystemTrayIcon(box);
    tray->setIcon(QIcon(":/example/eui-mark.svg"));
    tray->setToolTip((chinese ? QStringLiteral("工作区") : QStringLiteral("Workspace")));
    auto *status = new EText(tray->available()
                                 ? (chinese ? QStringLiteral("系统托盘可用") : QStringLiteral("System tray available"))
                                 : (chinese ? QStringLiteral("当前平台不支持系统托盘。")
                                            : QStringLiteral("The current platform has no system tray.")),
                             box);
    box->addWidget(status);
    if (example == 1)
        return box;
    auto *toggle = new EButton((chinese ? QStringLiteral("显示托盘图标") : QStringLiteral("Show tray icon")), box);
    toggle->setEnabled(tray->available());
    box->addWidget(toggle);
    QObject::connect(toggle,
                     &EButton::clicked,
                     tray,
                     [tray, toggle, chinese]
                     {
                         tray->setVisible(!tray->isVisible());
                         toggle->setText(
                             tray->isVisible()
                                 ? (chinese ? QStringLiteral("隐藏托盘图标") : QStringLiteral("Hide tray icon"))
                                 : (chinese ? QStringLiteral("显示托盘图标") : QStringLiteral("Show tray icon")));
                     });
    if (example == 3 || example == 4)
    {
        tray->setActions(
            {QVariantMap{{"label", (chinese ? QStringLiteral("首页") : QStringLiteral("Home"))}, {"id", "home"}},
             QVariantMap{{"label", (chinese ? QStringLiteral("归档") : QStringLiteral("Archive"))},
                         {"id", "archive"},
                         {"disabled", example == 4}}});
        auto *home = new EButton((chinese ? QStringLiteral("首页") : QStringLiteral("Home")), box);
        box->addWidget(home);
        QObject::connect(home, &EButton::clicked, tray, [tray] { tray->invoke(0); });
        QObject::connect(tray,
                         &ESystemTrayIcon::actionTriggered,
                         status,
                         [status](const QVariant &id) { status->setText(id.toString()); });
    }
    if (example == 5)
    {
        auto *notify = new EButton((chinese ? QStringLiteral("发送通知") : QStringLiteral("Send notification")), box);
        notify->setEnabled(false);
        box->addWidget(notify);
        QObject::connect(toggle,
                         &EButton::clicked,
                         notify,
                         [tray, notify] { notify->setEnabled(tray->shown() && tray->supportsMessages()); });
        QObject::connect(notify,
                         &EButton::clicked,
                         tray,
                         [tray, chinese]
                         {
                             tray->notify(
                                 (chinese ? QStringLiteral("工作区") : QStringLiteral("Workspace")),
                                 (chinese ? QStringLiteral("工作区已保存") : QStringLiteral("Workspace saved")),
                                 3000);
                         });
    }
    return box;
}

QWidget *makeEUndoView(QWidget *parent, bool chinese, int example)
{
    auto *history = new EUndoView(parent);
    history->setMaximumWidth(355);
    history->setFixedHeight(156);
    if (example == 2)
        history->setLimit(2);
    if (example == 3)
        history->setEmptyLabel((chinese ? QStringLiteral("草稿") : QStringLiteral("Draft")));
    history->reset("v1");
    history->push((chinese ? QStringLiteral("设计") : QStringLiteral("Design")), "v2");
    history->push((chinese ? QStringLiteral("开发") : QStringLiteral("Build")), "v3");
    history->push((chinese ? QStringLiteral("复核") : QStringLiteral("Review")), "v4");
    if (example < 4)
        return history;
    auto *box  = new EContainer(parent);
    auto *undo = new EButton((chinese ? QStringLiteral("撤销") : QStringLiteral("Undo")), box);
    auto *next = new EButton(example == 4 ? (chinese ? QStringLiteral("重做") : QStringLiteral("Redo"))
                                          : (chinese ? QStringLiteral("发布") : QStringLiteral("Publish")),
                             box);
    auto *status = new EText(history->currentValue().toString(), box);
    box->addWidget(history);
    box->addWidget(status);
    box->addWidget(undo);
    box->addWidget(next);
    QObject::connect(
        history, &EUndoView::valueChanged, status, [status](const QVariant &v) { status->setText(v.toString()); });
    QObject::connect(undo, &EButton::clicked, history, &EUndoView::undo);
    QObject::connect(next,
                     &EButton::clicked,
                     history,
                     [history, chinese, example]
                     {
                         if (example == 4)
                             history->redo();
                         else
                             history->push((chinese ? QStringLiteral("发布") : QStringLiteral("Publish")), "v5");
                     });
    return box;
}

QWidget *makeEMdiArea(QWidget *parent, bool chinese, int example)
{
    auto *area = new EMdiArea(parent);
    area->setFixedHeight(296);
    area->add("app", "App.qml", new EText("import EUI 1.0"));
    area->add("notes",
              "Notes.md",
              new EText((chinese ? QStringLiteral("复核已完成的订单，并检查剩余库存。")
                                 : QStringLiteral("Review the completed orders and check the remaining stock."))));
    area->setDocumentGeometry("app", QRect(10, 10, 212, 130));
    area->setDocumentGeometry("notes", QRect(84, 68, 258, 164));
    if (example == 2)
        area->activate("app");
    if (example < 3)
        return area;
    auto *box = new EContainer(parent);
    box->addWidget(area);
    if (example == 3)
    {
        auto *cascade = new EButton((chinese ? QStringLiteral("层叠") : QStringLiteral("Cascade")), box);
        auto *tile    = new EButton((chinese ? QStringLiteral("平铺") : QStringLiteral("Tile")), box);
        box->addWidget(cascade);
        box->addWidget(tile);
        QObject::connect(cascade, &EButton::clicked, area, [area] { area->arrange("cascade"); });
        QObject::connect(tile, &EButton::clicked, area, [area] { area->arrange("tile"); });
    }
    else if (example == 4)
    {
        auto *arrange = new EButton((chinese ? QStringLiteral("水平") : QStringLiteral("Horizontal")), box);
        box->addWidget(arrange);
        QObject::connect(arrange, &EButton::clicked, area, [area] { area->arrange("horizontal"); });
    }
    else
    {
        auto *add   = new EButton((chinese ? QStringLiteral("新增记录") : QStringLiteral("Add a record")), box);
        auto *close = new EButton((chinese ? QStringLiteral("关闭") : QStringLiteral("Close")), box);
        box->addWidget(add);
        box->addWidget(close);
        QObject::connect(add,
                         &EButton::clicked,
                         area,
                         [area, chinese]
                         {
                             if (!area->document("review"))
                                 area->add("review",
                                           "Review.txt",
                                           new EText((chinese ? QStringLiteral("复核") : QStringLiteral("Review"))));
                             else
                                 area->activate("review");
                         });
        QObject::connect(close, &EButton::clicked, area, [area] { area->closeDocument(area->activeId()); });
    }
    return box;
}

QWidget *makeECascaderPanel(QWidget *parent, bool chinese, int example)
{
    auto *panel = new ECascaderPanel(parent);
    panel->setMaximumWidth(500);
    panel->setFixedHeight(212);
    const QVariantList toolkit{QVariantMap{{"value", "quick"}, {"label", "Qt Quick"}},
                               QVariantMap{{"value", "widgets"}, {"label", "Qt Widgets"}}};
    const QVariantList languages{QVariantMap{{"value", "cpp"}, {"label", "C++"}},
                                 QVariantMap{{"value", "py"}, {"label", "Python"}}};
    panel->setOptions({QVariantMap{{"value", "qt"}, {"label", "Qt"}, {"children", toolkit}},
                       QVariantMap{{"value", "lang"},
                                   {"label", (chinese ? QStringLiteral("开发") : QStringLiteral("Development"))},
                                   {"children", languages}}});
    if (example == 2)
        panel->commitPath({"qt", "quick"});
    if (example == 3)
    {
        panel->setMultiple(true);
        panel->checkPath({"qt", "widgets"}, true);
    }
    if (example == 4)
    {
        panel->controller()->setCheckStrictly(true);
        panel->commitPath({"qt"});
    }
    if (example != 5)
        return panel;
    auto *box   = new EContainer(parent);
    auto *clear = new EButton((chinese ? QStringLiteral("清空") : QStringLiteral("Clear")), box);
    auto *path  = new EText("—", box);
    box->addWidget(panel);
    box->addWidget(path);
    box->addWidget(clear);
    QObject::connect(panel,
                     &ECascaderPanel::valueChanged,
                     path,
                     [path](const QVariant &value) { path->setText(value.toStringList().join(" / ")); });
    QObject::connect(clear, &EButton::clicked, panel, &ECascaderPanel::clearSelection);
    return box;
}

QWidget *makeESchemaForm(QWidget *parent, bool chinese, int example)
{
    auto *form = new ESchemaForm(parent);
    form->setMaximumWidth(485);
    const QVariantMap sku{{"prop", "sku"}, {"label", "SKU"}, {"required", true}};
    const QVariantMap qty{
        {"prop", "qty"}, {"type", "number"}, {"label", (chinese ? QStringLiteral("库存") : QStringLiteral("Stock"))}};
    const QVariantMap active{{"prop", "active"},
                             {"type", "switch"},
                             {"label", (chinese ? QStringLiteral("启用") : QStringLiteral("Enabled"))}};
    form->setModel({{"active", true}, {"qty", 24}, {"sku", example == 5 ? "" : "QT-001"}, {"view", "Qt Quick"}});
    if (example == 1)
        form->setSchema({sku, qty});
    if (example == 2)
    {
        form->setSchema({active, sku});
        form->setVisibleWhen("sku", [](const QVariantMap &values) { return values.value("active").toBool(); });
    }
    if (example == 3)
    {
        form->setSchema({active, qty});
        form->setLinkFields(
            [](const QString &key, const QVariant &value) {
                return key == "active" ? QVariantMap{{"qty", value.toBool() ? 24 : 0}} : QVariantMap();
            });
    }
    if (example == 4)
        form->setSchema({QVariantMap{{"prop", "view"},
                                     {"type", "select"},
                                     {"label", (chinese ? QStringLiteral("显示") : QStringLiteral("Display"))},
                                     {"options", QVariantList{"Qt Quick", "Qt Widgets"}}}});
    if (example != 5)
        return form;
    auto *box      = new EContainer(parent);
    auto *validate = new EButton((chinese ? QStringLiteral("校验") : QStringLiteral("Validate")), box);
    form->setSchema({sku});
    box->addWidget(form);
    box->addWidget(validate);
    QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
    return box;
}

QWidget *makeEMarkdown(QWidget *parent, bool chinese, int example)
{
    auto *reader = new EMarkdown(parent);
    reader->setFixedHeight(174);
    reader->setText("## " + (chinese ? QStringLiteral("周报") : QStringLiteral("Weekly report")) + "\n\n" +
                    (chinese ? QStringLiteral("复核已完成的订单，并检查剩余库存。")
                             : QStringLiteral("Review the completed orders and check the remaining stock.")));
    if (example == 2 || example == 3)
        reader->setText("**QML**\n\n~~~qml\nEButton {\n    text: \"EUI\"\n}\n~~~");
    if (example == 1 || example == 3)
        return reader;
    auto *box = new EContainer(parent);
    box->addWidget(reader);
    if (example == 2)
    {
        auto *copy = new EButton(chinese ? QStringLiteral("复制代码") : QStringLiteral("Copy code"), box);
        box->addWidget(copy);
        QObject::connect(copy, &EButton::clicked, reader, [reader] { reader->copyCode(0); });
    }
    if (example == 4)
    {
        reader->setText("[EUI](https://github.com/lihechuan/EUI)");
        auto *link = new EText("—", box);
        box->addWidget(link);
        QObject::connect(
            reader, &QTextBrowser::anchorClicked, link, [link](const QUrl &url) { link->setText(url.toString()); });
    }
    if (example == 5)
    {
        reader->setFollow(true);
        auto *append = new EButton((chinese ? QStringLiteral("新增记录") : QStringLiteral("Add a record")), box);
        box->addWidget(append);
        QObject::connect(append,
                         &EButton::clicked,
                         reader,
                         [reader, chinese]
                         {
                             reader->append("\n\n- " +
                                            (chinese ? QStringLiteral("与团队确认交付排期。")
                                                     : QStringLiteral("Confirm the delivery schedule with the team.")));
                         });
    }
    return box;
}

QWidget *makeETrigger(QWidget *parent, bool chinese, int example)
{
    auto *target = new EButton((chinese ? QStringLiteral("详情") : QStringLiteral("Details")), parent);
    target->setMaximumWidth(156);
    auto *popup = new ETrigger(target);
    popup->setTarget(target);
    if (example == 5)
    {
        auto *close = new EButton((chinese ? QStringLiteral("关闭") : QStringLiteral("Close")), popup);
        popup->setContent(close);
        QObject::connect(close, &EButton::clicked, popup, &QWidget::hide);
    }
    else
    {
        auto *label =
            new EText((chinese ? QStringLiteral("复核已完成的订单，并检查剩余库存。")
                               : QStringLiteral("Review the completed orders and check the remaining stock.")),
                      popup);
        label->setWordWrap(true);
        label->setMaximumWidth(example == 3 ? 156 : 270);
        popup->setContent(label);
    }
    if (example == 2)
        target->setText(chinese ? QStringLiteral("按 ↓ 打开") : QStringLiteral("Press ↓ to open"));
    if (example == 4)
        QObject::connect(
            target, &EButton::clicked, popup, [popup] { QTimer::singleShot(2000, popup, &QWidget::hide); });
    return target;
}

QWidget *makeEBottomNavigation(QWidget *parent, bool chinese, int example)
{
    auto *nav = new EBottomNavigation(parent);
    nav->setMaximumWidth(448);
    const auto icon = [nav](QStyle::StandardPixmap key) { return nav->style()->standardIcon(key); };
    QVariantMap messages{{"label", (chinese ? QStringLiteral("消息") : QStringLiteral("Messages"))},
                         {"icon", icon(QStyle::SP_MessageBoxInformation)}};
    if (example == 2)
        messages.insert("badge", 8);
    if (example == 3)
        messages.insert("badge", "●");
    if (example == 4)
        messages.insert("disabled", true);
    nav->setItems({QVariantMap{{"label", (chinese ? QStringLiteral("首页") : QStringLiteral("Home"))},
                               {"icon", icon(QStyle::SP_DirHomeIcon)}},
                   messages,
                   QVariantMap{{"label", (chinese ? QStringLiteral("账户") : QStringLiteral("Account"))},
                               {"icon", icon(QStyle::SP_ComputerIcon)}}});
    if (example == 3)
        nav->select(2);
    if (example < 5)
        return nav;
    auto *box  = new EContainer(parent);
    auto *next = new EButton((chinese ? QStringLiteral("下一步") : QStringLiteral("Next")), box);
    box->addWidget(nav);
    box->addWidget(next);
    QObject::connect(next, &EButton::clicked, nav, [nav] { nav->step(1); });
    return box;
}

QWidget *makeEWheelPicker(QWidget *parent, bool, int example)
{
    auto *wheel = new EWheelPicker(parent);
    wheel->setMaximumWidth(360);
    wheel->setFixedHeight(example == 4 ? 110 : 184);
    if (example == 2)
    {
        wheel->setColumns({QVariantList{"Qt", "Python"}, QVariantList{}});
        wheel->setColumnSource(1,
                               [](const QVariantList &selected) {
                                   return selected.value(0) == "Qt" ? QVariantList{"Qt Quick", "Qt Widgets"}
                                                                    : QVariantList{"PySide6", "QML"};
                               });
    }
    else if (example == 3)
    {
        wheel->setColumns(
            {QVariant(QVariantList{0, QVariantMap{{"label", "1"}, {"value", 1}, {"disabled", true}}, 2, 3})});
    }
    else
    {
        wheel->setColumns({QVariantList{8, 9, 10, 11, 12}, QVariantList{"00", "15", "30", "45"}});
        wheel->setValue({10, "30"});
    }
    if (example != 5)
        return wheel;
    auto *box  = new EContainer(parent);
    auto *step = new EButton("+15", box);
    auto *time = new EText("10:30", box);
    box->addWidget(wheel);
    box->addWidget(step);
    box->addWidget(time);
    QObject::connect(step, &EButton::clicked, wheel, [wheel] { wheel->step(1, 1); });
    QObject::connect(wheel,
                     &EWheelPicker::valueChanged,
                     time,
                     [time](const QVariantList &v)
                     { time->setText(v.value(0).toString() + ":" + v.value(1).toString()); });
    return box;
}

QWidget *makeEColorPicker(QWidget *parent, bool chinese, int)
{
    auto *box    = new EContainer(parent);
    auto *colors = new EColorPicker(box);
    colors->setGradientEnabled(true);
    colors->setGradient({QVariantMap{{"position", 0}, {"color", "#286bd4"}},
                         QVariantMap{{"position", .5}, {"color", "#17adad"}},
                         QVariantMap{{"position", 1}, {"color", "#df9c22"}}},
                        30);
    box->addWidget(colors);
    box->addWidget(new EText((chinese ? QStringLiteral("选中色标后可调整颜色和位置。")
                                      : QStringLiteral("Select a stop and change its color or position.")),
                             box));
    auto *edit = new EButton((chinese ? QStringLiteral("编辑渐变") : QStringLiteral("Edit gradient")), box);
    box->addWidget(edit);
    QObject::connect(edit, &EButton::clicked, colors, [colors] { colors->open(); });
    return box;
}

QWidget *makeEStatistic(QWidget *parent, bool chinese, int)
{
    auto *box   = new EContainer(parent);
    auto *value = new EStatistic(box);
    value->setTitle((chinese ? QStringLiteral("已完成订单") : QStringLiteral("Orders fulfilled")));
    value->setStartValue(680);
    value->setDuration(1100);
    value->setAnimated(true);
    value->setValue(1260);
    auto *trigger = new EButton("+100", box);
    box->addWidget(value);
    box->addWidget(trigger);
    QObject::connect(trigger, &EButton::clicked, value, [value] { value->setValue(value->value().toInt() + 100); });
    return box;
}

QWidget *makeEText(QWidget *parent, bool chinese, int)
{
    auto *label = new EText((chinese ? QStringLiteral("用 EUI 设计界面") : QStringLiteral("Design with EUI")), parent);
    auto font = label->font();
    font.setBold(true);
    font.setPixelSize(34);
    label->setFont(font);
    label->setGradientColors({"#375ac7", "#13a498", "#b76a18"});
    label->setGradientAngle(15);
    return label;
}

QWidget *makeEFloatButtonGroup(QWidget *parent, bool, int)
{
    auto *stage = new QWidget(parent);
    stage->setFixedHeight(168);
    auto *actions = new EFloatButtonGroup(stage);
    actions->setGeometry(118, 114, 48, 48);
    actions->setTrigger("click");
    actions->setArc(true);
    actions->setArcRadius(84);
    actions->setStartAngle(-180);
    actions->setSpanAngle(180);
    for (const auto icon : {EIcons::IconType::PENCIL, EIcons::IconType::CHECK, EIcons::IconType::BELL})
    {
        auto *button = new EFloatButton(actions);
        button->setIconSource(int(icon));
        actions->addWidget(button);
    }
    actions->setOpen(true);
    return stage;
}

struct ExampleBuilder
{
    int count;
    const char *name;
    QWidget *(*create)(QWidget *, bool, int);
};

const ExampleBuilder Builders[] = {
    {5, "EKbd", makeEKbd},
    {1, "EText", makeEText},
    {5, "EGantt", makeEGantt},
    {5, "ELottie", makeELottie},
    {5, "ERibbon", makeERibbon},
    {5, "EBarcode", makeEBarcode},
    {5, "EComment", makeEComment},
    {5, "EDiagram", makeEDiagram},
    {5, "EMapView", makeEMapView},
    {5, "EMarquee", makeEMarquee},
    {5, "EMdiArea", makeEMdiArea},
    {5, "ETrigger", makeETrigger},
    {5, "EChatView", makeEChatView},
    {5, "EDragMove", makeEDragMove},
    {5, "EEquation", makeEEquation},
    {5, "EFormList", makeEFormList},
    {5, "EMarkdown", makeEMarkdown},
    {5, "ETagGroup", makeETagGroup},
    {5, "EUndoView", makeEUndoView},
    {5, "EChatInput", makeEChatInput},
    {5, "EHighlight", makeEHighlight},
    {5, "ELogViewer", makeELogViewer},
    {5, "EPdfViewer", makeEPdfViewer},
    {5, "EResizeBox", makeEResizeBox},
    {5, "ESignature", makeESignature},
    {1, "EStatistic", makeEStatistic},
    {5, "EStatusBar", makeEStatusBar},
    {5, "ECodeEditor", makeECodeEditor},
    {5, "EDiffViewer", makeEDiffViewer},
    {5, "EFontPicker", makeEFontPicker},
    {5, "EJsonViewer", makeEJsonViewer},
    {5, "ELoadingBar", makeELoadingBar},
    {5, "EPivotPanel", makeEPivotPanel},
    {5, "ERangeInput", makeERangeInput},
    {5, "ESchemaForm", makeESchemaForm},
    {5, "EBlockEditor", makeEBlockEditor},
    {5, "EButtonGroup", makeEButtonGroup},
    {1, "EColorPicker", makeEColorPicker},
    {5, "EDockManager", makeEDockManager},
    {5, "ESettingCard", makeESettingCard},
    {5, "ESpreadsheet", makeESpreadsheet},
    {5, "EWheelPicker", makeEWheelPicker},
    {5, "EFileExplorer", makeEFileExplorer},
    {5, "EImageCropper", makeEImageCropper},
    {5, "EOverflowList", makeEOverflowList},
    {5, "EPrintPreview", makeEPrintPreview},
    {5, "EPropertyGrid", makeEPropertyGrid},
    {5, "ERelativeTime", makeERelativeTime},
    {5, "ECascaderPanel", makeECascaderPanel},
    {5, "EFilterBuilder", makeEFilterBuilder},
    {5, "EDocumentEditor", makeEDocumentEditor},
    {5, "ESystemTrayIcon", makeESystemTrayIcon},
    {5, "EDashboardLayout", makeEDashboardLayout},
    {5, "EBottomNavigation", makeEBottomNavigation},
    {1, "EFloatButtonGroup", makeEFloatButtonGroup},
    {5, "EMultiColumnSelect", makeEMultiColumnSelect},
};

QString exampleCode(const QString &name, int index, bool chinese)
{
    static const QString source = []
    {
        QFile file(":/example/ExampleWorkbench.cpp");
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            return QString();
        return QString::fromUtf8(file.readAll());
    }();
    const auto signature = "QWidget *make" + name + "(";
    const auto start     = source.indexOf(signature);
    const auto end       = source.indexOf("\n}", start);
    if (start < 0 || end < 0)
        return {};
    return source.left(source.indexOf("\n\n")) + "\n\nusing namespace EUI;\n\n" + source.mid(start, end - start + 2) +
           "\n\nauto *preview = make" + name + "(parent, " + (chinese ? "true" : "false") + ", " +
           QString::number(index) + ");";
}
}

QList<ExampleCase> workbenchExamples(const QString &name, bool chinese, QWidget *parent)
{
    QList<ExampleCase> result;
    for (const auto &builder : Builders)
    {
        if (name != QLatin1String(builder.name))
            continue;
        for (int i = 1; i <= builder.count; ++i)
        {
            const auto title = "Demo" + name.mid(1) + "Scene" + QString::number(i);
            result.append(
                {galleryText(title, chinese), exampleCode(name, i, chinese), builder.create(parent, chinese, i)});
        }
        break;
    }
    return result;
}
