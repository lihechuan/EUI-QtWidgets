#include <QDir>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> fileExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EFilePicker" || name == "EFolderPicker")
    {
        QList<ExampleCase> cases;
        const auto add = [&](const char *title, EFilePicker *picker, const QString &setup = QString())
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->setSpacing(16);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            picker->setMaximumWidth(420);
            picker->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            preview->addWidget(picker);
            auto *status = new EText(preview);
            status->setWordWrap(true);
            status->hide();
            const auto showStatus = [status](const QString &text)
            {
                status->setText(text);
                status->setVisible(!text.isEmpty());
            };
            QObject::connect(picker, &EFilePicker::selectionRejected, status, showStatus);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [showStatus](const QVariant &value)
                             {
                                 const auto paths = value.toStringList();
                                 showStatus(paths.isEmpty() ? value.toString() : paths.join("; "));
                             });
            preview->addWidget(status);
            const auto source = QString::fromUtf8(R"CPP(#include <QDir>
#include <EUI.h>

using namespace EUI;

auto *picker = new %1(parent);
picker->setMaximumWidth(420);
%2)CPP")
                                    .arg(name, setup);
            cases.append({tr(title), source, preview});
        };
        if (name == "EFilePicker")
        {
            add("PickerOpenExample", new EFilePicker(parent));
            auto *save = new EFilePicker(parent);
            save->setMode("save");
            add("PickerSaveFile", save, "picker->setMode(\"save\");");
            auto *many = new EFilePicker(parent);
            many->setMultiple(true);
            add("PickerMultipleExample", many, "picker->setMultiple(true);");
            auto *filtered = new EFilePicker(parent);
            filtered->setNameFilters({"Images (*.png *.jpg *.svg)", "Text (*.txt *.md)", "All files (*)"});
            add("PickerFiltersExample",
                filtered,
                R"CPP(picker->setNameFilters({"Images (*.png *.jpg *.svg)", "Text (*.txt *.md)", "All files (*)"});)CPP");
            auto *disabled = new EFilePicker(parent);
            disabled->setEnabled(false);
            add("PickerDisabledExample", disabled, "picker->setEnabled(false);");
        }
        else
        {
            add("PickerFolderExample", new EFolderPicker(parent));
            auto *home = new EFolderPicker(parent);
            home->setFolder(QUrl::fromLocalFile(QDir::homePath()));
            add("PickerInitialFolderExample", home, "picker->setFolder(QUrl::fromLocalFile(QDir::homePath()));");
            auto *disabled = new EFolderPicker(parent);
            disabled->setEnabled(false);
            add("PickerDisabledExample", disabled, "picker->setEnabled(false);");
            auto *browse = new EFolderPicker(parent);
            const auto title = tr("PickerProjectFolder");
            browse->setClearable(false);
            browse->setDialogTitle(title);
            add("PickerCustomFolderExample", browse,
                QStringLiteral("picker->setClearable(false);\npicker->setDialogTitle(QStringLiteral(\"%1\"));").arg(title));
            auto *current = new EFolderPicker(parent);
            current->setSize(ESize::Small);
            current->setFolder(QUrl::fromLocalFile(QDir::currentPath()));
            add("PickerCompactFolderExample", current,
                "picker->setSize(ESize::Small);\npicker->setFolder(QUrl::fromLocalFile(QDir::currentPath()));");
        }
        return cases;
    }
    if (name == "EMention")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *mention = new EMention(preview);
            mention->setMaximumWidth(520);
            mention->setFixedHeight(32);
            mention->setObjectName("webFormMention");
            mention->setPrefixes({"@", "#"});
            mention->setWhole(true);
            mention->setPlaceholderText(text("TypeOrToChooseAMember"));
            mention->setSuggestions({"Alice", "Bob", "Carol"});
            preview->addWidget(mention);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *mention = new EMention(preview);
mention->setMaximumWidth(520);
mention->setFixedHeight(32);
mention->setObjectName("webFormMention");
mention->setPrefixes({"@", "#"});
mention->setWhole(true);
mention->setPlaceholderText(text("TypeOrToChooseAMember"));
mention->setSuggestions({"Alice", "Bob", "Carol"});
preview->addWidget(mention);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *mention = new EMention(preview);
            mention->setMaximumWidth(520);
            mention->setType("textarea");
            mention->setAdaptiveHeight(false);
            mention->setFixedHeight(80);
            mention->setObjectName("webUploadMention");
            mention->setPrefixes({"@", "#"});
            mention->setWhole(true);
            mention->setPlaceholderText(text("TypeOrToMentionAMemberBackspaceRemoves"));
            mention->setHeaderWidget(new EText(text("TeamMembers"), mention));
            mention->setFooterWidget(new EText(text("DisplayTheLabelAndInsertTheValue"), mention));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            class MemberDelegate : public QStyledItemDelegate
            {
            public:
                using QStyledItemDelegate::QStyledItemDelegate;
                void initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const override
                {
                    QStyledItemDelegate::initStyleOption(option, index);
                    const auto member = index.data(Qt::UserRole).toMap();
                    option->text = member.value("label").toString() + " (@" + member.value("value").toString() + ")";
                }
            };
            mention->setOptionDelegate(new MemberDelegate(mention));
            preview->addWidget(mention);
            auto *actual = new EText(text("ActualText"), preview);
            actual->setObjectName("galleryMentionText");
            actual->setWordWrap(true);
            preview->addWidget(actual);
            QObject::connect(mention, &QTextEdit::textChanged, actual, [actual, text, mention]
            {
                actual->setText(text("ActualText") + mention->text());
            });
            cases.append(
                {tr("MultilineMentionsValuesAndCustomLabels"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QStyledItemDelegate>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *mention = new EMention(preview);
mention->setMaximumWidth(520);
mention->setType("textarea");
mention->setAdaptiveHeight(false);
mention->setFixedHeight(80);
mention->setObjectName("webUploadMention");
mention->setPrefixes({"@", "#"});
mention->setWhole(true);
mention->setPlaceholderText(text("TypeOrToMentionAMemberBackspaceRemoves"));
mention->setHeaderWidget(new EText(text("TeamMembers"), mention));
mention->setFooterWidget(new EText(text("DisplayTheLabelAndInsertTheValue"), mention));
mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                     QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                     QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
class MemberDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    void initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const override
    {
        QStyledItemDelegate::initStyleOption(option, index);
        const auto member = index.data(Qt::UserRole).toMap();
        option->text = member.value("label").toString() + " (@" + member.value("value").toString() + ")";
    }
};
mention->setOptionDelegate(new MemberDelegate(mention));
preview->addWidget(mention);
auto *actual = new EText(text("ActualText"), preview);
actual->setObjectName("galleryMentionText");
actual->setWordWrap(true);
preview->addWidget(actual);
QObject::connect(mention, &QTextEdit::textChanged, actual, [actual, text, mention]
{
    actual->setText(text("ActualText") + mention->text());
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
            auto *mention = new EMention(preview);
            mention->setMaximumWidth(360);
            mention->setFixedHeight(32);
            mention->setPlaceholderText(EConfigProvider::textFor(preview, "TypeAliceOrBob"));
            mention->setSuggestions({"Alice", "Bob", "Charlie", "David"});
            preview->addWidget(mention);
            cases.append(
                {tr("MentionAMember"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *mention = new EMention(preview);
mention->setMaximumWidth(360);
mention->setFixedHeight(32);
mention->setPlaceholderText(EConfigProvider::textFor(preview, "TypeAliceOrBob"));
mention->setSuggestions({"Alice", "Bob", "Charlie", "David"});
preview->addWidget(mention);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *mention = new EMention(preview);
            mention->setMaximumWidth(480);
            mention->setFixedHeight(32);
            mention->setPrefixes({"@", "#"});
            mention->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            mention->setPlaceholderText(text("TypeOrToChooseATechnology"));
            preview->addWidget(mention);
            cases.append(
                {tr("MultiplePrefixes"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *mention = new EMention(preview);
mention->setMaximumWidth(480);
mention->setFixedHeight(32);
mention->setPrefixes({"@", "#"});
mention->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
mention->setPlaceholderText(text("TypeOrToChooseATechnology"));
preview->addWidget(mention);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *mention = new EMention(preview);
            mention->setMaximumWidth(480);
            mention->setType("textarea");
            mention->setAdaptiveHeight(false);
            mention->setFixedHeight(120);
            mention->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            mention->setPlaceholderText(text("TypeInTheMultilineDescription"));
            preview->addWidget(mention);
            cases.append(
                {tr("MultilineMentions"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *mention = new EMention(preview);
mention->setMaximumWidth(480);
mention->setType("textarea");
mention->setAdaptiveHeight(false);
mention->setFixedHeight(120);
mention->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
mention->setPlaceholderText(text("TypeInTheMultilineDescription"));
preview->addWidget(mention);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *mention = new EMention(preview);
            mention->setMaximumWidth(480);
            mention->setFixedHeight(32);
            mention->setWhole(true);
            mention->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                 QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                 QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            mention->setSplit(" ");
            mention->setShowArrow(true);
            preview->addWidget(mention);
            cases.append(
                {tr("WholeMentions"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *mention = new EMention(preview);
mention->setMaximumWidth(480);
mention->setFixedHeight(32);
mention->setWhole(true);
mention->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                     QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                     QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
mention->setSplit(" ");
mention->setShowArrow(true);
preview->addWidget(mention);
)CPP"),
                 preview});
        }
        return cases;
    }
    return {};
}
