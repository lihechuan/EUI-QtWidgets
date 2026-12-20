#include <QTimer>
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
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *allow = new ESwitch(preview);
            allow->setObjectName("webNavigationAllowLeave");
            allow->setText(text("AllowSwitching"));
            allow->setChecked(true);
            preview->addWidget(allow);
            auto *tabs = new ETabs(preview);
            tabs->setObjectName("webNavigationTabs");
            tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            tabs->setLazy(true);
            tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                            QVariantMap{{"text", text("Activity")}, {"name", "activity"}}});
            tabs->setPaneFactory(0, [text](QWidget *parent)
            {
                return new EText(text("OverviewIsCreatedOnFirstUseAndKeeps"), parent);
            });
            tabs->setPaneFactory(1, [text](QWidget *parent)
            {
                return new EText(text("TheActivityPaneHasItsOwnLifecycle"), parent);
            });
            tabs->setBeforeLeave([allow](const QVariant &, const QVariant &) { return allow->isChecked(); });
            preview->addWidget(tabs);
            cases.append(
                {tr("GuardedTabsAndLazyContent"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *allow = new ESwitch(preview);
allow->setObjectName("webNavigationAllowLeave");
allow->setText(text("AllowSwitching"));
allow->setChecked(true);
preview->addWidget(allow);
auto *tabs = new ETabs(preview);
tabs->setObjectName("webNavigationTabs");
tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
tabs->setLazy(true);
tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                QVariantMap{{"text", text("Activity")}, {"name", "activity"}}});
tabs->setPaneFactory(0, [text](QWidget *parent)
{
    return new EText(text("OverviewIsCreatedOnFirstUseAndKeeps"), parent);
});
tabs->setPaneFactory(1, [text](QWidget *parent)
{
    return new EText(text("TheActivityPaneHasItsOwnLifecycle"), parent);
});
tabs->setBeforeLeave([allow](const QVariant &, const QVariant &) { return allow->isChecked(); });
preview->addWidget(tabs);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            const QVariantList defaults = {QVariantMap{{"text", text("Overview")}},
                                           QVariantMap{{"text", text("Activity")}},
                                           QVariantMap{{"text", text("Settings")}},
                                           QVariantMap{{"text", chinese ? QStringLiteral("已禁用") : QStringLiteral("Disabled")},
                                                       {"disabled", true}}};
            auto *tabs = new ETabs(preview);
            tabs->setObjectName("galleryEditableTabs");
            tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            tabs->setAddable(true);
            tabs->setMovable(true);
            tabs->setClosable(true);
            tabs->setModel(defaults);
            tabs->setFixedHeight(tabs->sizeHint().height());
            preview->addWidget(tabs);
            auto *current = new EText(preview);
            current->setObjectName("galleryCurrentTab");
            current->setColor(ETheme::instance()->text());
            preview->addWidget(current);
            const auto update = [tabs, current, text]
            {
                const int index = tabs->currentIndex();
                current->setText(index >= 0 && tabs->isTabEnabled(index) ? text("CurrentTab") + tabs->tabText(index)
                                                                        : text("AllTabsAreClosed"));
            };
            QObject::connect(tabs, &ETabs::tabMoved, current, update);
            QObject::connect(tabs, &ETabs::tabClosed, current, update);
            QObject::connect(tabs, &ETabs::tabChanged, current, update);
            QObject::connect(tabs,
                             &ETabs::tabAddRequested,
                             tabs,
                             [tabs, text] { tabs->addTab(new QWidget, text("NewTab2") + QString::number(tabs->count() + 1)); });
            auto *restore = new EButton(text("RestoreTabs"), preview);
            restore->setObjectName("galleryRestoreTabs");
            preview->addWidget(restore);
            QObject::connect(restore,
                             &EButton::clicked,
                             tabs,
                             [tabs, defaults, update]
                             {
                                 tabs->setModel(defaults);
                                 update();
                             });
            update();
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const QVariantList defaults = {QVariantMap{{"text", text("Overview")}},
                               QVariantMap{{"text", text("Activity")}},
                               QVariantMap{{"text", text("Settings")}},
                               QVariantMap{{"text", chinese ? QStringLiteral("已禁用") : QStringLiteral("Disabled")},
                                           {"disabled", true}}};
auto *tabs = new ETabs(preview);
tabs->setObjectName("galleryEditableTabs");
tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
tabs->setAddable(true);
tabs->setMovable(true);
tabs->setClosable(true);
tabs->setModel(defaults);
tabs->setFixedHeight(tabs->sizeHint().height());
preview->addWidget(tabs);
auto *current = new EText(preview);
current->setObjectName("galleryCurrentTab");
current->setColor(ETheme::instance()->text());
preview->addWidget(current);
const auto update = [tabs, current, text]
{
    const int index = tabs->currentIndex();
    current->setText(index >= 0 && tabs->isTabEnabled(index) ? text("CurrentTab") + tabs->tabText(index)
                                                            : text("AllTabsAreClosed"));
};
QObject::connect(tabs, &ETabs::tabMoved, current, update);
QObject::connect(tabs, &ETabs::tabClosed, current, update);
QObject::connect(tabs, &ETabs::tabChanged, current, update);
QObject::connect(tabs,
                 &ETabs::tabAddRequested,
                 tabs,
                 [tabs, text] { tabs->addTab(new QWidget, text("NewTab2") + QString::number(tabs->count() + 1)); });
auto *restore = new EButton(text("RestoreTabs"), preview);
restore->setObjectName("galleryRestoreTabs");
preview->addWidget(restore);
QObject::connect(restore,
                 &EButton::clicked,
                 tabs,
                 [tabs, defaults, update]
                 {
                     tabs->setModel(defaults);
                     update();
                 });
update();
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *tabs = new ETabs(preview);
            tabs->setMaximumWidth(480);
            tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            tabs->setType("card");
            tabs->setStretch(true);
            tabs->setTabPosition("bottom");
            tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                            QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                            QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                            QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
            for (int index = 0; index < tabs->count(); ++index)
            {
                const auto label = tabs->tabText(index) + text("IndependentTabContent");
                tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
            }
            preview->addWidget(tabs);
            cases.append(
                {tr("CardTabs"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *tabs = new ETabs(preview);
tabs->setMaximumWidth(480);
tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
tabs->setType("card");
tabs->setStretch(true);
tabs->setTabPosition("bottom");
tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
for (int index = 0; index < tabs->count(); ++index)
{
    const auto label = tabs->tabText(index) + text("IndependentTabContent");
    tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
}
preview->addWidget(tabs);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *tabs = new ETabs(preview);
            tabs->setMaximumWidth(480);
            tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            tabs->setLazy(true);
            tabs->setFixedHeight(220);
            tabs->setTabPosition("left");
            tabs->setNavigationWidth(120);
            tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                            QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                            QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                            QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
            for (int index = 0; index < tabs->count(); ++index)
            {
                const auto label = tabs->tabText(index) + text("IndependentTabContent");
                tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
            }
            preview->addWidget(tabs);
            cases.append(
                {tr("VerticalLazyTabs"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *tabs = new ETabs(preview);
tabs->setMaximumWidth(480);
tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
tabs->setLazy(true);
tabs->setFixedHeight(220);
tabs->setTabPosition("left");
tabs->setNavigationWidth(120);
tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
for (int index = 0; index < tabs->count(); ++index)
{
    const auto label = tabs->tabText(index) + text("IndependentTabContent");
    tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
}
preview->addWidget(tabs);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *tabs = new ETabs(preview);
            tabs->setMaximumWidth(480);
            tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            tabs->setAddable(true);
            tabs->setMovable(true);
            tabs->setClosable(true);
            tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                            QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                            QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                            QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
            for (int index = 0; index < tabs->count(); ++index)
            {
                const auto label = tabs->tabText(index) + text("IndependentTabContent");
                tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
            }
            preview->addWidget(tabs);
            QObject::connect(tabs,
                             &ETabs::tabAddRequested,
                             tabs,
                             [tabs, text]
                             {
                                 const auto name = text("NewTab2") + QString::number(tabs->count());
                                 tabs->addTab(new EText(name + text("IndependentTabContent")), name);
                             });
            cases.append(
                {tr("EditableTabs"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *tabs = new ETabs(preview);
tabs->setMaximumWidth(480);
tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
tabs->setAddable(true);
tabs->setMovable(true);
tabs->setClosable(true);
tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
for (int index = 0; index < tabs->count(); ++index)
{
    const auto label = tabs->tabText(index) + text("IndependentTabContent");
    tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
}
preview->addWidget(tabs);
QObject::connect(tabs,
                 &ETabs::tabAddRequested,
                 tabs,
                 [tabs, text]
                 {
                     const auto name = text("NewTab2") + QString::number(tabs->count());
                     tabs->addTab(new EText(name + text("IndependentTabContent")), name);
                 });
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *tabs = new ETabs(preview);
            tabs->setMaximumWidth(480);
            tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            tabs->setLazy(true);
            tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                            QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                            QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                            QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
            for (int index = 0; index < tabs->count(); ++index)
            {
                const auto label = tabs->tabText(index) + text("IndependentTabContent");
                tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
            }
            preview->addWidget(tabs);
            auto *tag = new ETag(tabs);
            tag->setText(text("Overview"));
            tabs->setLabelWidget(0, tag);
            tabs->setAsyncBeforeLeave([tabs](const QVariant &, const QVariant &, std::function<void(bool)> done)
                                      { QTimer::singleShot(250, tabs, [done] { done(true); }); });
            auto *status = new EText(chinese ? QStringLiteral("切换前等待异步确认")
                                             : QString("Wait for asynchronous confirmation before switching"),
                                     preview);
            preview->addWidget(status);
            cases.append(
                {tr("AsyncTabsValidation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *tabs = new ETabs(preview);
tabs->setMaximumWidth(480);
tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
tabs->setLazy(true);
tabs->setModel({QVariantMap{{"text", text("Overview")}, {"name", "overview"}},
                QVariantMap{{"text", text("Activity")}, {"name", "activity"}},
                QVariantMap{{"text", text("Settings")}, {"name", "settings"}},
                QVariantMap{{"text", text("Archived")}, {"name", "locked"}, {"disabled", true}}});
for (int index = 0; index < tabs->count(); ++index)
{
    const auto label = tabs->tabText(index) + text("IndependentTabContent");
    tabs->setPaneFactory(index, [label](QWidget *parent) { return new EText(label, parent); });
}
preview->addWidget(tabs);
auto *tag = new ETag(tabs);
tag->setText(text("Overview"));
tabs->setLabelWidget(0, tag);
tabs->setAsyncBeforeLeave([tabs](const QVariant &, const QVariant &, std::function<void(bool)> done)
                          { QTimer::singleShot(250, tabs, [done] { done(true); }); });
auto *status = new EText(chinese ? QStringLiteral("切换前等待异步确认")
                                 : QString("Wait for asynchronous confirmation before switching"),
                         preview);
preview->addWidget(status);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EWizard")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *wizard = new EWizard(preview);
            wizard->setMaximumWidth(520);
            wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
            {
                auto *input = new EInput(parent);
                input->setPlaceholderText(text("DesktopNameHint"));
                input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                return input;
            });
            wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
            {
                return new EText(text("WizardSecondStep"), parent);
            });
            preview->addWidget(wizard);
            cases.append(
                {tr("WizardBasicExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *wizard = new EWizard(preview);
wizard->setMaximumWidth(520);
wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
{
    auto *input = new EInput(parent);
    input->setPlaceholderText(text("DesktopNameHint"));
    input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return input;
});
wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
{
    return new EText(text("WizardSecondStep"), parent);
});
preview->addWidget(wizard);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *wizard = new EWizard(preview);
            wizard->setMaximumWidth(520);
            wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
            {
                auto *input = new EInput(parent);
                input->setPlaceholderText(text("DesktopNameHint"));
                input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                return input;
            });
            wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
            {
                return new EText(text("WizardSecondStep"), parent);
            });
            wizard->setBeforeLeave(
                [wizard](int from, int to)
                {
                    auto *input = qobject_cast<EInput *>(wizard->currentPage());
                    return to <= from || !input || !input->text().isEmpty();
                });
            preview->addWidget(wizard);
            cases.append(
                {tr("WizardValidationExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *wizard = new EWizard(preview);
wizard->setMaximumWidth(520);
wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
{
    auto *input = new EInput(parent);
    input->setPlaceholderText(text("DesktopNameHint"));
    input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return input;
});
wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
{
    return new EText(text("WizardSecondStep"), parent);
});
wizard->setBeforeLeave(
    [wizard](int from, int to)
    {
        auto *input = qobject_cast<EInput *>(wizard->currentPage());
        return to <= from || !input || !input->text().isEmpty();
    });
preview->addWidget(wizard);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *wizard = new EWizard(preview);
            wizard->setMaximumWidth(520);
            wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
            {
                auto *input = new EInput(parent);
                input->setPlaceholderText(text("DesktopNameHint"));
                input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                return input;
            });
            wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
            {
                return new EText(text("WizardSecondStep"), parent);
            });
            wizard->setAsyncBeforeLeave([wizard](int, int, std::function<void(bool)> done)
                                        { QTimer::singleShot(400, wizard, [done] { done(true); }); });
            preview->addWidget(wizard);
            cases.append(
                {tr("WizardAsyncExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *wizard = new EWizard(preview);
wizard->setMaximumWidth(520);
wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
{
    auto *input = new EInput(parent);
    input->setPlaceholderText(text("DesktopNameHint"));
    input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return input;
});
wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
{
    return new EText(text("WizardSecondStep"), parent);
});
wizard->setAsyncBeforeLeave([wizard](int, int, std::function<void(bool)> done)
                            { QTimer::singleShot(400, wizard, [done] { done(true); }); });
preview->addWidget(wizard);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *wizard = new EWizard(preview);
            wizard->setMaximumWidth(520);
            wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
            {
                auto *input = new EInput(parent);
                input->setPlaceholderText(text("DesktopNameHint"));
                input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                return input;
            });
            wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
            {
                return new EText(text("WizardSecondStep"), parent);
            });
            wizard->setAllowJump(true);
            preview->addWidget(wizard);
            cases.append(
                {tr("WizardJumpExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *wizard = new EWizard(preview);
wizard->setMaximumWidth(520);
wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
{
    auto *input = new EInput(parent);
    input->setPlaceholderText(text("DesktopNameHint"));
    input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return input;
});
wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
{
    return new EText(text("WizardSecondStep"), parent);
});
wizard->setAllowJump(true);
preview->addWidget(wizard);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *wizard = new EWizard(preview);
            wizard->setMaximumWidth(520);
            wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
            {
                auto *input = new EInput(parent);
                input->setPlaceholderText(text("DesktopNameHint"));
                input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                return input;
            });
            wizard->addPage(text("WizardThirdStep"), new EText(text("WizardThirdStep"), wizard));
            wizard->setPageDisabled(1, true);
            wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
            {
                return new EText(text("WizardSecondStep"), parent);
            });
            preview->addWidget(wizard);
            cases.append(
                {tr("WizardDisabledExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *wizard = new EWizard(preview);
wizard->setMaximumWidth(520);
wizard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
wizard->addPageFactory(text("WizardFirstStep"), [text](QWidget *parent)
{
    auto *input = new EInput(parent);
    input->setPlaceholderText(text("DesktopNameHint"));
    input->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return input;
});
wizard->addPage(text("WizardThirdStep"), new EText(text("WizardThirdStep"), wizard));
wizard->setPageDisabled(1, true);
wizard->addPageFactory(text("WizardSecondStep"), [text](QWidget *parent)
{
    return new EText(text("WizardSecondStep"), parent);
});
preview->addWidget(wizard);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
