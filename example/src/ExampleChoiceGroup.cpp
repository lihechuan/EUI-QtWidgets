#include <QJsonDocument>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> choiceGroupExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ERadioGroup")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ERadioGroup(preview);
            group->setButtonStyle(true);
            group->setProps({{"value", "id"}, {"label", "name"}});
            group->setModel({QVariantMap{{"id", "desktop"}, {"name", tr("Desktop")}},
                             QVariantMap{{"id", "web"}, {"name", tr("Web")}}});
            group->setSelectedValue("desktop");
            preview->addWidget(group);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setButtonStyle(true);
group->setProps({{"value", "id"}, {"label", "name"}});
group->setModel({QVariantMap{{"id", "desktop"}, {"name", QStringLiteral("桌面端")}},
                 QVariantMap{{"id", "web"}, {"name", QStringLiteral("网页端")}}});
group->setSelectedValue("desktop");
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setButtonStyle(true);
group->setProps({{"value", "id"}, {"label", "name"}});
group->setModel({QVariantMap{{"id", "desktop"}, {"name", QStringLiteral("Desktop")}},
                 QVariantMap{{"id", "web"}, {"name", QStringLiteral("Web")}}});
group->setSelectedValue("desktop");
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ERadioGroup(preview);
            group->setOptions({tr("Qml"), tr("Qt"), QStringLiteral("C++")});
            group->setSelectedValue(tr("Qml"));
            preview->addWidget(group);
            cases.append({tr("SingleSelection"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setOptions({QStringLiteral("QML"), QStringLiteral("Qt"), QStringLiteral("C++")});
group->setSelectedValue(QStringLiteral("QML"));
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setOptions({QStringLiteral("QML"), QStringLiteral("Qt"), QStringLiteral("C++")});
group->setSelectedValue(QStringLiteral("QML"));
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
            {
                auto *group = new ERadioGroup(preview);
                group->setButtonStyle(true);
                group->setSize(size);
                group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
                preview->addWidget(group);
            }
            cases.append({tr("ButtonGroupSizes"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *group = new ERadioGroup(preview);
    group->setButtonStyle(true);
    group->setSize(size);
    group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
    preview->addWidget(group);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *group = new ERadioGroup(preview);
    group->setButtonStyle(true);
    group->setSize(size);
    group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
    preview->addWidget(group);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ERadioGroup(preview);
            group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                             QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                             QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            preview->addWidget(group);
            auto *status       = new EText(preview);
            const auto refresh = [group, status, missing = tr("NotSelected")]
            {
                const auto value = group->selectedValue();
                const auto json  = QJsonDocument::fromVariant(QVariantList{value}).toJson(QJsonDocument::Compact);
                status->setText(value.isValid() ? QString::fromUtf8(json.mid(1, json.size() - 2)) : missing);
            };
            QObject::connect(group, &ERadioGroup::valueChanged, status, refresh);
            refresh();
            preview->addWidget(status);
            cases.append({tr("ValuesAndDisabledOptions"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);
auto *status = new EText(preview);
const auto refresh = [group, status, missing = QStringLiteral("未选择")]
{
    const auto value = group->selectedValue();
    const auto json = QJsonDocument::fromVariant(QVariantList{value}).toJson(QJsonDocument::Compact);
    status->setText(value.isValid() ? QString::fromUtf8(json.mid(1, json.size() - 2)) : missing);
};
QObject::connect(group, &ERadioGroup::valueChanged, status, refresh);
refresh();
preview->addWidget(status);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);
auto *status = new EText(preview);
const auto refresh = [group, status, missing = QStringLiteral("Not selected")]
{
    const auto value = group->selectedValue();
    const auto json = QJsonDocument::fromVariant(QVariantList{value}).toJson(QJsonDocument::Compact);
    status->setText(value.isValid() ? QString::fromUtf8(json.mid(1, json.size() - 2)) : missing);
};
QObject::connect(group, &ERadioGroup::valueChanged, status, refresh);
refresh();
preview->addWidget(status);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ERadioGroup(preview);
            group->setButtonStyle(true);
            group->setEnabled(false);
            group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                             QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                             QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            preview->addWidget(group);
            cases.append({tr("DisabledGroup"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setButtonStyle(true);
group->setEnabled(false);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ERadioGroup(preview);
group->setButtonStyle(true);
group->setEnabled(false);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ECheckBoxGroup")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ECheckBoxGroup(preview);
            group->setButtonStyle(true);
            group->setProps({{"value", "id"}, {"label", "name"}, {"disabled", "locked"}});
            group->setMinimum(1);
            group->setMaximum(2);
            group->setModel({QVariantMap{{"id", 1}, {"name", tr("Desktop")}},
                             QVariantMap{{"id", 2}, {"name", tr("Web")}},
                             QVariantMap{{"id", 3}, {"name", tr("Mobile")}, {"locked", true}}});
            group->setSelectedValues({1});
            preview->addWidget(group);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setButtonStyle(true);
group->setProps({{"value", "id"}, {"label", "name"}, {"disabled", "locked"}});
group->setMinimum(1);
group->setMaximum(2);
group->setModel({QVariantMap{{"id", 1}, {"name", QStringLiteral("桌面端")}},
                 QVariantMap{{"id", 2}, {"name", QStringLiteral("网页端")}},
                 QVariantMap{{"id", 3}, {"name", QStringLiteral("移动端")}, {"locked", true}}});
group->setSelectedValues({1});
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setButtonStyle(true);
group->setProps({{"value", "id"}, {"label", "name"}, {"disabled", "locked"}});
group->setMinimum(1);
group->setMaximum(2);
group->setModel({QVariantMap{{"id", 1}, {"name", QStringLiteral("Desktop")}},
                 QVariantMap{{"id", 2}, {"name", QStringLiteral("Web")}},
                 QVariantMap{{"id", 3}, {"name", QStringLiteral("Mobile")}, {"locked", true}}});
group->setSelectedValues({1});
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ECheckBoxGroup(preview);
            group->setOptions({tr("Qml"), tr("Qt"), QStringLiteral("C++")});
            group->setMaximum(2);
            group->setSelectedValues({tr("Qml")});
            preview->addWidget(group);
            cases.append({tr("SelectUpToTwo"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setOptions({QStringLiteral("QML"), QStringLiteral("Qt"), QStringLiteral("C++")});
group->setMaximum(2);
group->setSelectedValues({QStringLiteral("QML")});
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setOptions({QStringLiteral("QML"), QStringLiteral("Qt"), QStringLiteral("C++")});
group->setMaximum(2);
group->setSelectedValues({QStringLiteral("QML")});
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
            {
                auto *group = new ECheckBoxGroup(preview);
                group->setButtonStyle(true);
                group->setSize(size);
                group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
                preview->addWidget(group);
            }
            cases.append({tr("ButtonGroupSizes"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *group = new ECheckBoxGroup(preview);
    group->setButtonStyle(true);
    group->setSize(size);
    group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
    preview->addWidget(group);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *group = new ECheckBoxGroup(preview);
    group->setButtonStyle(true);
    group->setSize(size);
    group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
    preview->addWidget(group);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ECheckBoxGroup(preview);
            group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                             QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                             QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            preview->addWidget(group);
            auto *status       = new EText(preview);
            const auto refresh = [group, status]
            {
                status->setText(QString::fromUtf8(
                    QJsonDocument::fromVariant(group->selectedValues()).toJson(QJsonDocument::Compact)));
            };
            QObject::connect(group, &ECheckBoxGroup::valueChanged, status, refresh);
            refresh();
            preview->addWidget(status);
            cases.append({tr("ValuesAndDisabledOptions"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);
auto *status = new EText(preview);
const auto refresh = [group, status]
{
    status->setText(QString::fromUtf8(QJsonDocument::fromVariant(group->selectedValues()).toJson(QJsonDocument::Compact)));
};
QObject::connect(group, &ECheckBoxGroup::valueChanged, status, refresh);
refresh();
preview->addWidget(status);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);
auto *status = new EText(preview);
const auto refresh = [group, status]
{
    status->setText(QString::fromUtf8(QJsonDocument::fromVariant(group->selectedValues()).toJson(QJsonDocument::Compact)));
};
QObject::connect(group, &ECheckBoxGroup::valueChanged, status, refresh);
refresh();
preview->addWidget(status);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new ECheckBoxGroup(preview);
            group->setButtonStyle(true);
            group->setEnabled(false);
            group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                             QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                             QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            preview->addWidget(group);
            cases.append({tr("DisabledGroup"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setButtonStyle(true);
group->setEnabled(false);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QJsonDocument>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new ECheckBoxGroup(preview);
group->setButtonStyle(true);
group->setEnabled(false);
group->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(group);)CPP"),
                          preview});
        }
        return cases;
    }
    return {};
}
