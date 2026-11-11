#include <QtMath>
#include <QLayout>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

namespace
{
class ButtonFlow : public QLayout
{
public:
    ~ButtonFlow() override;
    explicit ButtonFlow(QWidget *parent);

    int count() const override;
    QSize sizeHint() const override;
    QSize minimumSize() const override;
    QLayoutItem *takeAt(int index) override;
    bool hasHeightForWidth() const override;
    void addItem(QLayoutItem *item) override;
    int heightForWidth(int width) const override;
    void setGeometry(const QRect &rect) override;
    QLayoutItem *itemAt(int index) const override;

private:
    int arrange(const QRect &rect, bool apply) const;

    QList<QLayoutItem *> m_items;
};

ButtonFlow::ButtonFlow(QWidget *parent) : QLayout(parent)
{
    setSpacing(12);
    setContentsMargins(0, 0, 0, 0);
    parent->setProperty("galleryButtonFlow", true);
}
ButtonFlow::~ButtonFlow()
{
    while (auto *item = takeAt(0))
        delete item;
}
int ButtonFlow::count() const
{
    return m_items.size();
}
QSize ButtonFlow::sizeHint() const
{
    int width  = 0;
    int height = 0;
    for (auto *item : m_items)
    {
        width += item->sizeHint().width() + spacing();
        height = qMax(height, item->sizeHint().height());
    }
    return QSize(qMax(0, width - spacing()), height);
}
QSize ButtonFlow::minimumSize() const
{
    QSize size;
    for (auto *item : m_items)
        size = size.expandedTo(item->minimumSize());
    return size;
}
QLayoutItem *ButtonFlow::itemAt(int index) const
{
    return m_items.value(index);
}
QLayoutItem *ButtonFlow::takeAt(int index)
{
    return index >= 0 && index < count() ? m_items.takeAt(index) : nullptr;
}
bool ButtonFlow::hasHeightForWidth() const
{
    return true;
}
void ButtonFlow::addItem(QLayoutItem *item)
{
    if (item)
        m_items.append(item);
}
int ButtonFlow::heightForWidth(int width) const
{
    return arrange(QRect(0, 0, width, 0), false);
}
void ButtonFlow::setGeometry(const QRect &rect)
{
    QLayout::setGeometry(rect);
    arrange(rect, true);
}
int ButtonFlow::arrange(const QRect &rect, bool apply) const
{
    qreal x       = 0;
    int y         = 0;
    int rowHeight = 0;
    for (auto *item : m_items)
    {
        const auto hint          = item->sizeHint();
        auto *widget             = item->widget();
        const qreal naturalWidth = widget && widget->property("galleryNaturalWidth").isValid()
                                       ? widget->property("galleryNaturalWidth").toDouble()
                                       : hint.width();
        if (x > 0 && x + naturalWidth > rect.width())
        {
            x = 0;
            y += rowHeight + spacing();
            rowHeight = 0;
        }
        if (apply)
        {
            item->setGeometry(QRect(rect.x() + qRound(x), rect.y() + y, hint.width(), hint.height()));
            if (widget && widget->property("galleryNaturalWidth").isValid())
                widget->setProperty("euiTextOffsetX", qFloor(x) - qRound(x));
        }
        x += naturalWidth + spacing();
        rowHeight = qMax(rowHeight, hint.height());
    }
    return y + rowHeight;
}
}

QList<ExampleCase> linkExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name != "ELink")
        return {};
    const auto tr   = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const auto flow = [parent](int spacing)
    {
        auto *row = new QWidget(parent);
        row->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        auto *layout = new ButtonFlow(row);
        layout->setSpacing(spacing);
        return row;
    };
    const auto link = [](const QString &text, QWidget *row, EStyle style = EStyle::Default)
    {
        auto *control = new ELink(row);
        control->setText(text);
        control->setStyleType(style);
        row->layout()->addWidget(control);
        return control;
    };
    QList<ExampleCase> cases;
    auto *basic = flow(20);
    link("EUI " + tr("Home"), basic)->setUrl(QUrl("https://easy-ui.cn/"));
    link(tr("DisabledLink"), basic)->setEnabled(false);
    cases.append(
        {tr("BasicUsage"),
         QStringLiteral("auto *link = new ELink(parent);\nlink->setText(QObject::tr(\"EUI Home\"));\n"
                        "link->setUrl(QUrl(\"https://easy-ui.cn/\"));\n\n"
                        "auto *disabled = new ELink(parent);\ndisabled->setText(QObject::tr(\"Disabled link\"));\n"
                        "disabled->setEnabled(false);"),
         basic});
    auto *semantic = flow(16);
    for (auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
        link(tr("ViewDocumentation"), semantic, style);
    cases.append(
        {tr("SemanticLinks"),
         QStringLiteral("for (auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})\n"
                        "{\n    auto *link = new ELink(parent);\n    link->setStyleType(style);\n"
                        "    link->setText(QObject::tr(\"View documentation\"));\n}"),
         semantic});
    auto *disabled = flow(16);
    link(tr("ProjectDetails"), disabled)->setUnderline(true);
    auto *inactive = link(tr("ProjectDetails"), disabled);
    inactive->setEnabled(false);
    inactive->setUnderline(true);
    cases.append({tr("DisabledLinks"),
                  QStringLiteral("auto *link = new ELink(parent);\nlink->setText(QObject::tr(\"Project details\"));\n"
                                 "link->setUnderline(true);\nlink->setEnabled(false);"),
                  disabled});
    auto *icons = flow(16);
    auto *icon  = link(tr("OpenSettings"), icons, EStyle::Primary);
    icon->setLeftIcon(true);
    icon->setIconSource(int(EIcons::IconType::PENCIL));
    cases.append({tr("IconLink"),
                  QStringLiteral("auto *link = new ELink(parent);\nlink->setText(QObject::tr(\"Open settings\"));\n"
                                 "link->setLeftIcon(true);\nlink->setIconSource(int(EIcons::IconType::PENCIL));\n"
                                 "link->setStyleType(EStyle::Primary);"),
                  icons});
    auto *feedback = new EContainer(parent);
    feedback->contentLayout()->setContentsMargins(0, 0, 0, 0);
    feedback->setSpacing(16);
    feedback->contentLayout()->setAlignment(Qt::AlignLeft);
    auto *action = new ELink(feedback);
    action->setText(tr("ViewTheLatestVersion"));
    action->setObjectName("galleryLinkAction");
    feedback->addWidget(action);
    auto *result = new EText(tr("ClickTheLinkToViewInformation"), feedback);
    result->setObjectName("galleryLinkResult");
    feedback->addWidget(result);
    QObject::connect(
        action, &ELink::clicked, result, [result, text = tr("CurrentVersion10")] { result->setText(text); });
    cases.append(
        {tr("ClickFeedback"),
         QStringLiteral("auto *link = new ELink(parent);\nlink->setText(QObject::tr(\"View the latest version\"));\n"
                        "auto *result = new EText(QObject::tr(\"Click the link to view information\"), parent);\n"
                        "QObject::connect(link, &ELink::clicked, result, [result]\n"
                        "{\n    result->setText(QObject::tr(\"Current version: 1.0\"));\n});"),
         feedback});
    for (int i = 1; i < cases.size(); ++i)
        cases[i].fixedHeader = false;
    return cases;
}

QList<ExampleCase> buttonExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name != "EButton")
        return {};
    const auto tr     = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const auto column = [parent]
    {
        auto *host = new EContainer(parent);
        host->contentLayout()->setContentsMargins(0, 0, 0, 0);
        host->setSpacing(16);
        host->contentLayout()->setAlignment(Qt::AlignTop);
        return host;
    };
    const auto flow = [](QWidget *host, int spacing = 12)
    {
        auto *row = new QWidget(host);
        row->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        auto *layout = new ButtonFlow(row);
        layout->setSpacing(spacing);
        return row;
    };
    const auto button = [&tr](const char *key, QWidget *row, EStyle style = EStyle::Default)
    {
        auto *control = new EButton(key ? tr(key) : QString(), row);
        control->setStyleType(style);
        row->layout()->addWidget(control);
        return control;
    };
    QList<ExampleCase> cases;
    auto *states = flow(parent);
    button("Primary", states, EStyle::Primary);
    button("Plain", states, EStyle::Success)->setPlain(true);
    button("DemoDashedButton", states)->setDashed(true);
    auto *background = button("DemoBackgroundButton", states);
    background->setBg(true);
    background->setTextButton(true);
    button("DemoLinkButton", states, EStyle::Primary)->setLink(true);
    auto *save = button("Save", states);
    save->setAutoInsertSpace(true);
    save->setLeftIcon(true);
    auto *check = new EIcon(save);
    check->setIconSize(16);
    check->setIconSource(int(EIcons::IconType::CHECK));
    save->setIconContent(check);
    cases.append({tr("ButtonStatesAndCustomContent"),
                  QStringLiteral(R"cpp(auto *primary = new EButton(QObject::tr("Primary"), parent);
primary->setStyleType(EStyle::Primary);
auto *plain = new EButton(QObject::tr("Plain"), parent);
plain->setStyleType(EStyle::Success);
plain->setPlain(true);
auto *dashed = new EButton(QObject::tr("Dashed"), parent);
dashed->setDashed(true);
auto *background = new EButton(QObject::tr("Background"), parent);
background->setTextButton(true);
background->setBg(true);
auto *link = new EButton(QObject::tr("Link"), parent);
link->setStyleType(EStyle::Primary);
link->setLink(true);
auto *save = new EButton(QObject::tr("Save"), parent);
save->setAutoInsertSpace(true);
save->setLeftIcon(true);
auto *check = new EIcon(save);
check->setIconSize(16);
check->setIconSource(int(EIcons::IconType::CHECK));
save->setIconContent(check);)cpp"),
                  states});

    auto *basic   = column();
    auto *actions = flow(basic);
    basic->addWidget(actions);
    auto *status = new EText(tr("WaitingForAnAction"), basic);
    status->setObjectName("galleryButtonStatus");
    status->setProperty("galleryRegular", true);
    basic->addWidget(status);
    const QList<EButton *> controls = {button("Default", actions),
                                       button("Primary", actions, EStyle::Primary),
                                       button("Plain", actions, EStyle::Primary),
                                       button("Round", actions, EStyle::Success)};
    controls[2]->setPlain(true);
    controls[3]->setRound(true);
    controls[0]->setObjectName("galleryButtonAction");
    for (auto *control : controls)
        QObject::connect(control, &EButton::clicked, status, [control, status] { status->setText(control->text()); });
    cases.append({tr("BasicUsage"),
                  QStringLiteral(R"cpp(auto *button = new EButton(QObject::tr("Default"), parent);
auto *status = new EText(QObject::tr("Waiting for an action"), parent);
QObject::connect(button, &EButton::clicked, status,
                 [button, status] { status->setText(button->text()); });
auto *primary = new EButton(QObject::tr("Primary"), parent);
primary->setStyleType(EStyle::Primary);
auto *plain = new EButton(QObject::tr("Plain"), parent);
plain->setStyleType(EStyle::Primary);
plain->setPlain(true);
auto *round = new EButton(QObject::tr("Round"), parent);
round->setStyleType(EStyle::Success);
round->setRound(true);)cpp"),
                  basic,
                  tr("ButtonsForCommonActions"),
                  {},
                  false});

    auto *disabled      = column();
    auto *disableSwitch = new ESwitch(disabled);
    disableSwitch->setObjectName("galleryDisableButtons");
    disableSwitch->setText(tr("Disabled"));
    disabled->addWidget(disableSwitch);
    auto *disabledRow = flow(disabled);
    disabledRow->setObjectName("galleryDisabledButtons");
    disabled->addWidget(disabledRow);
    button("Default", disabledRow);
    button("Primary", disabledRow, EStyle::Primary);
    QObject::connect(disableSwitch, &ESwitch::toggled, disabledRow, &QWidget::setDisabled);
    cases.append({tr("DisabledState"),
                  QStringLiteral(R"cpp(auto *disabled = new ESwitch(parent);
disabled->setText(QObject::tr("Disabled"));
auto *button = new EButton(QObject::tr("Default"), parent);
auto *primary = new EButton(QObject::tr("Primary"), parent);
primary->setStyleType(EStyle::Primary);
QObject::connect(disabled, &ESwitch::toggled, button, &QWidget::setDisabled);
QObject::connect(disabled, &ESwitch::toggled, primary, &QWidget::setDisabled);)cpp"),
                  disabled,
                  {},
                  {},
                  false});

    auto *icons = flow(parent);
    for (auto icon : {EIcons::IconType::PENCIL, EIcons::IconType::ARROW_UP_RIGHT_FROM_SQUARE, EIcons::IconType::DELETE})
        button(nullptr, icons, EStyle::Primary)->setIconSource(int(icon));
    button("Search", icons, EStyle::Primary)->setIconSource(int(EIcons::IconType::MAGNIFIER));
    auto *upload = button("Upload", icons, EStyle::Primary);
    upload->setLeftIcon(true);
    upload->setIconSource(int(EIcons::IconType::ARROW_UP_FROM_LINE));
    cases.append({tr("IconButtons"),
                  QStringLiteral(R"cpp(for (auto icon : {EIcons::IconType::PENCIL,
                  EIcons::IconType::ARROW_UP_RIGHT_FROM_SQUARE, EIcons::IconType::DELETE})
{
    auto *button = new EButton(parent);
    button->setStyleType(EStyle::Primary);
    button->setIconSource(int(icon));
}
auto *search = new EButton(QObject::tr("Search"), parent);
search->setStyleType(EStyle::Primary);
search->setIconSource(int(EIcons::IconType::MAGNIFIER));
auto *upload = new EButton(QObject::tr("Upload"), parent);
upload->setStyleType(EStyle::Primary);
upload->setIconSource(int(EIcons::IconType::ARROW_UP_FROM_LINE));
upload->setLeftIcon(true);)cpp"),
                  icons,
                  {},
                  tr("UseIconsourceToAddAnIconCombine"),
                  false});

    auto *loading       = column();
    auto *loadingSwitch = new ESwitch(loading);
    loadingSwitch->setObjectName("galleryLoadingButtons");
    loadingSwitch->setText(tr("Loading"));
    loading->addWidget(loadingSwitch);
    auto *loadingRow = flow(loading);
    loading->addWidget(loadingRow);
    auto *spinner = button("DefaultSpinner", loadingRow, EStyle::Primary);
    auto *arrow   = button("RotatingArrow", loadingRow, EStyle::Primary);
    spinner->setObjectName("galleryDefaultSpinner");
    arrow->setObjectName("galleryRotatingArrow");
    arrow->setLoadingIconSource(int(EIcons::IconType::ARROW_ROTATE_RIGHT));
    QObject::connect(loadingSwitch, &ESwitch::toggled, spinner, &EButton::setLoading);
    QObject::connect(loadingSwitch, &ESwitch::toggled, arrow, &EButton::setLoading);
    cases.append({tr("LoadingButtons"),
                  QStringLiteral(R"cpp(auto *loading = new ESwitch(parent);
loading->setText(QObject::tr("Loading"));
auto *spinner = new EButton(QObject::tr("Default spinner"), parent);
spinner->setStyleType(EStyle::Primary);
auto *arrow = new EButton(QObject::tr("Rotating arrow"), parent);
arrow->setStyleType(EStyle::Primary);
arrow->setLoadingIconSource(int(EIcons::IconType::ARROW_ROTATE_RIGHT));
QObject::connect(loading, &ESwitch::toggled, spinner, &EButton::setLoading);
QObject::connect(loading, &ESwitch::toggled, arrow, &EButton::setLoading);)cpp"),
                  loading,
                  {},
                  {},
                  false});

    auto *sizes = flow(parent);
    button("Large", sizes, EStyle::Primary)->setSize(ESize::Large);
    button("Default", sizes, EStyle::Primary)->setSize(ESize::Medium);
    button("Small", sizes, EStyle::Primary)->setSize(ESize::Small);
    cases.append({tr("ThreeSizes"),
                  QStringLiteral(R"cpp(auto *large = new EButton(QObject::tr("Large"), parent);
large->setStyleType(EStyle::Primary);
large->setSize(ESize::Large);
auto *medium = new EButton(QObject::tr("Default"), parent);
medium->setStyleType(EStyle::Primary);
medium->setSize(ESize::Medium);
auto *small = new EButton(QObject::tr("Small"), parent);
small->setStyleType(EStyle::Primary);
small->setSize(ESize::Small);)cpp"),
                  sizes,
                  {},
                  {},
                  false});

    auto *colors                   = flow(parent);
    const QList<EButton *> colored = {button("Default", colors),
                                      button("Plain", colors),
                                      button("Disabled", colors),
                                      button("DisabledPlain", colors)};
    for (auto *control : colored)
        control->setColor(ETheme::instance()->primary());
    colored[1]->setPlain(true);
    colored[2]->setEnabled(false);
    colored[3]->setPlain(true);
    colored[3]->setEnabled(false);
    cases.append({tr("CustomColor"),
                  QStringLiteral(R"cpp(auto *button = new EButton(QObject::tr("Default"), parent);
button->setColor(ETheme::instance()->primary());
auto *plain = new EButton(QObject::tr("Plain"), parent);
plain->setColor(ETheme::instance()->primary());
plain->setPlain(true);
auto *disabled = new EButton(QObject::tr("Disabled"), parent);
disabled->setColor(ETheme::instance()->primary());
disabled->setEnabled(false);
auto *disabledPlain = new EButton(QObject::tr("Disabled plain"), parent);
disabledPlain->setColor(ETheme::instance()->primary());
disabledPlain->setPlain(true);
disabledPlain->setEnabled(false);)cpp"),
                  colors,
                  {},
                  tr("SetColorToCustomizeAButtonHover"),
                  false});

    auto *progress = column();
    auto *task     = new EButton(tr("StartProgress"), progress);
    task->setObjectName("galleryProgressButton");
    task->setStyleType(EStyle::Primary);
    progress->addWidget(task);
    auto *timer = new QTimer(task);
    timer->setInterval(120);
    QObject::connect(task,
                     &EButton::clicked,
                     timer,
                     [task, timer]
                     {
                         task->setProgress(0);
                         task->setEnabled(false);
                         timer->start();
                     });
    QObject::connect(timer,
                     &QTimer::timeout,
                     task,
                     [task, timer]
                     {
                         task->setProgress(qMin(qreal(1), task->progress() + .1));
                         if (task->progress() >= 1)
                         {
                             timer->stop();
                             task->setEnabled(true);
                         }
                     });
    cases.append({tr("ProgressButton"),
                  QStringLiteral(R"cpp(auto *button = new EButton(QObject::tr("Start task"), parent);
button->setStyleType(EStyle::Primary);
auto *timer = new QTimer(button);
timer->setInterval(120);
QObject::connect(button, &EButton::clicked, timer, [button, timer]
{
    button->setProgress(0);
    button->setEnabled(false);
    timer->start();
});
QObject::connect(timer, &QTimer::timeout, button, [button, timer]
{
    button->setProgress(qMin(qreal(1), button->progress() + .1));
    if (button->progress() >= 1)
    {
        timer->stop();
        button->setEnabled(true);
    }
});)cpp"),
                  progress,
                  {},
                  {},
                  false});

    auto *semantic = flow(parent, 16);
    for (auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
        button("Action", semantic, style)->setPlain(true);
    cases.append(
        {tr("SemanticActions"),
         QStringLiteral(R"cpp(for (auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
{
    auto *button = new EButton(QObject::tr("Action"), parent);
    button->setStyleType(style);
    button->setPlain(true);
})cpp"),
         semantic,
         {},
         {},
         false});

    auto *limits = column();
    auto *submit = new EButton(tr("SubmitCount").arg(0).arg(3), limits);
    submit->setObjectName("galleryLimitedSubmit");
    submit->setStyleType(EStyle::Primary);
    submit->setProperty("count", 0);
    limits->addWidget(submit);
    auto *reset = new EButton(tr("Reset"), limits);
    reset->setObjectName("gallerySubmitReset");
    limits->addWidget(reset);
    const auto updateCount = [submit, format = tr("SubmitCount")](int value)
    {
        submit->setProperty("count", value);
        submit->setText(format.arg(value).arg(3));
        submit->setEnabled(value < 3);
    };
    QObject::connect(submit,
                     &EButton::clicked,
                     submit,
                     [submit, updateCount] { updateCount(submit->property("count").toInt() + 1); });
    QObject::connect(reset, &EButton::clicked, submit, [updateCount] { updateCount(0); });
    cases.append({tr("ActionLimitsAndReset"),
                  QStringLiteral(R"cpp(auto *submit = new EButton(parent);
submit->setStyleType(EStyle::Primary);
const auto updateCount = [submit](int count)
{
    submit->setProperty("count", count);
    submit->setText(QObject::tr("Submit (%1/%2)").arg(count).arg(3));
    submit->setEnabled(count < 3);
};
updateCount(0);
QObject::connect(submit, &EButton::clicked, submit,
                 [submit, updateCount] { updateCount(submit->property("count").toInt() + 1); });
auto *reset = new EButton(QObject::tr("Reset"), parent);
QObject::connect(reset, &EButton::clicked, submit, [updateCount] { updateCount(0); });)cpp"),
                  limits,
                  {},
                  {},
                  false});
    return cases;
}
