#include <QDir>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> fileExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EFilePicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFilePicker(preview);
            preview->addWidget(picker);

            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerOpenExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFilePicker(preview);\npreview->addWidget(picker);\n\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFilePicker(preview);
            preview->addWidget(picker);
            picker->setMode("save");
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerSaveFile"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFilePicker(preview);\npreview->addWidget(picker);\npicker->setMode(\"save\");\nauto *status = "
                     "new EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFilePicker(preview);
            preview->addWidget(picker);
            picker->setMultiple(true);
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerMultipleExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFilePicker(preview);\npreview->addWidget(picker);\npicker->setMultiple(true);\nauto *status = "
                     "new EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFilePicker(preview);
            preview->addWidget(picker);
            picker->setNameFilters({"Images (*.png *.jpg *.svg)", "Text (*.txt *.md)", "All files (*)"});
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerFiltersExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFilePicker(preview);\npreview->addWidget(picker);\npicker->setNameFilters({\"Images (*.png "
                     "*.jpg *.svg)\",\"Text (*.txt *.md)\",\"All files (*)\"});\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFilePicker(preview);
            preview->addWidget(picker);
            picker->setEnabled(false);
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerDisabledExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFilePicker(preview);\npreview->addWidget(picker);\npicker->setEnabled(false);\nauto *status = "
                     "new EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EFolderPicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFolderPicker(preview);
            preview->addWidget(picker);

            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerFolderExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFolderPicker(preview);\npreview->addWidget(picker);\n\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFolderPicker(preview);
            preview->addWidget(picker);
            picker->setFolder(QUrl::fromLocalFile(QDir::homePath()));
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerInitialFolderExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFolderPicker(preview);\npreview->addWidget(picker);\npicker->setFolder(QUrl::fromLocalFile(QDir:"
                     ":homePath()));\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFolderPicker(preview);
            preview->addWidget(picker);
            picker->setEnabled(false);
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerDisabledExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFolderPicker(preview);\npreview->addWidget(picker);\npicker->setEnabled(false);\nauto *status = "
                     "new EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFolderPicker(preview);
            preview->addWidget(picker);
            picker->setDialogTitle(chinese ? QStringLiteral("选择项目目录") : QString("Select a project folder"));
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerBrowse"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFolderPicker(preview);\npreview->addWidget(picker);\npicker->setDialogTitle(chinese ? "
                     "QStringLiteral(\"选择项目目录\") : QString(\"Select a project folder\"));\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EFolderPicker(preview);
            preview->addWidget(picker);
            picker->setFolder(QUrl::fromLocalFile(QDir::currentPath()));
            auto *status = new EText(preview);
            QObject::connect(picker,
                             &EFilePicker::picked,
                             status,
                             [status](const QVariant &value) {
                                 status->setText(value.toStringList().isEmpty() ? value.toString()
                                                                                : value.toStringList().join("; "));
                             });
            QObject::connect(picker,
                             &EFilePicker::selectionRejected,
                             status,
                             [status](const QString &error) { status->setText(error); });
            preview->addWidget(status);
            cases.append(
                {tr("PickerOpenExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EFolderPicker(preview);\npreview->addWidget(picker);\npicker->setFolder(QUrl::fromLocalFile(QDir:"
                     ":currentPath()));\nauto *status = new "
                     "EText(preview);\nQObject::connect(picker,&EFilePicker::picked,status,[status](const QVariant "
                     "&value) {status->setText(value.toStringList().isEmpty() ? value.toString() : "
                     "value.toStringList().join(\"; "
                     "\"));});\nQObject::connect(picker,&EFilePicker::selectionRejected,status,[status](const QString "
                     "&error) {status->setText(error);});\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EMention")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *mention = new EMention(preview);
            mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员，或 # 提及主题")
                                                : QString("Type @ for a member or # for a topic"));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            preview->addWidget(mention);
            mention->setPrefixes({"@", "#"});
            mention->setWhole(true);
            mention->setShowArrow(true);
            mention->setHeaderWidget(
                new EText(chinese ? QStringLiteral("团队成员") : QString("Team members"), mention));
            mention->setFooterWidget(new EText(chinese ? QStringLiteral("↑ ↓ 选择，Enter 插入，Esc 关闭")
                                                       : QString("↑ ↓ choose, Enter inserts, Esc closes"),
                                               mention));
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *mention = new "
                     "EMention(preview);\nmention->setPlaceholderText(chinese ? QStringLiteral(\"输入 @ 提及成员，或 # "
                     "提及主题\") : QString(\"Type @ for a member or # for a "
                     "topic\"));\nmention->setOptions({QVariantMap{{\"label\",\"Alice "
                     "Chen\"},{\"value\",\"alice\"}},QVariantMap{{\"label\",\"Bob "
                     "Wang\"},{\"value\",\"bob\"}},QVariantMap{{\"label\",\"Carol\"},{\"value\",\"carol\"},{"
                     "\"disabled\",true}}});\npreview->addWidget(mention);\nmention->setPrefixes({\"@\",\"#\"});"
                     "\nmention->setWhole(true);\nmention->setShowArrow(true);\nmention->setHeaderWidget(new "
                     "EText(chinese ? QStringLiteral(\"团队成员\") : QString(\"Team "
                     "members\"),mention));\nmention->setFooterWidget(new EText(chinese ? QStringLiteral(\"↑ ↓ "
                     "选择，Enter 插入，Esc 关闭\") : QString(\"↑ ↓ choose, Enter inserts, Esc closes\"),mention));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *mention = new EMention(preview);
            mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员，或 # 提及主题")
                                                : QString("Type @ for a member or # for a topic"));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            preview->addWidget(mention);
            mention->setType("textarea");
            mention->setPrefixes({"@", "#"});
            mention->setWhole(true);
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
            cases.append(
                {tr("MultilineMentionsValuesAndCustomLabels"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *mention = new "
                     "EMention(preview);\nmention->setPlaceholderText(chinese ? QStringLiteral(\"输入 @ 提及成员，或 # "
                     "提及主题\") : QString(\"Type @ for a member or # for a "
                     "topic\"));\nmention->setOptions({QVariantMap{{\"label\",\"Alice "
                     "Chen\"},{\"value\",\"alice\"}},QVariantMap{{\"label\",\"Bob "
                     "Wang\"},{\"value\",\"bob\"}},QVariantMap{{\"label\",\"Carol\"},{\"value\",\"carol\"},{"
                     "\"disabled\",true}}});\npreview->addWidget(mention);\nmention->setType(\"textarea\");\nmention->"
                     "setPrefixes({\"@\",\"#\"});\nmention->setWhole(true);\nclass MemberDelegate : public "
                     "QStyledItemDelegate\n{\npublic:\n    using QStyledItemDelegate::QStyledItemDelegate;\n    void "
                     "initStyleOption(QStyleOptionViewItem *option,const QModelIndex &index) const override\n    {\n   "
                     "     QStyledItemDelegate::initStyleOption(option,index);\n        const auto "
                     "member=index.data(Qt::UserRole).toMap();\n        "
                     "option->text=member.value(\"label\").toString()+\" "
                     "(@\"+member.value(\"value\").toString()+\")\";\n    }\n};\nmention->setOptionDelegate(new "
                     "MemberDelegate(mention));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *mention = new EMention(preview);
            mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员，或 # 提及主题")
                                                : QString("Type @ for a member or # for a topic"));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            preview->addWidget(mention);
            mention->setSuggestions({"Alice", "Bob", "Carol"});
            cases.append(
                {tr("MentionAMember"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *mention = new "
                     "EMention(preview);\nmention->setPlaceholderText(chinese ? QStringLiteral(\"输入 @ 提及成员，或 # "
                     "提及主题\") : QString(\"Type @ for a member or # for a "
                     "topic\"));\nmention->setOptions({QVariantMap{{\"label\",\"Alice "
                     "Chen\"},{\"value\",\"alice\"}},QVariantMap{{\"label\",\"Bob "
                     "Wang\"},{\"value\",\"bob\"}},QVariantMap{{\"label\",\"Carol\"},{\"value\",\"carol\"},{"
                     "\"disabled\",true}}});\npreview->addWidget(mention);\nmention->setSuggestions({\"Alice\",\"Bob\","
                     "\"Carol\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *mention = new EMention(preview);
            mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员，或 # 提及主题")
                                                : QString("Type @ for a member or # for a topic"));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            preview->addWidget(mention);
            mention->setPrefixes({"@", "#"});
            mention->setSplit(", ");
            cases.append(
                {tr("MultiplePrefixes"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *mention = new "
                     "EMention(preview);\nmention->setPlaceholderText(chinese ? QStringLiteral(\"输入 @ 提及成员，或 # "
                     "提及主题\") : QString(\"Type @ for a member or # for a "
                     "topic\"));\nmention->setOptions({QVariantMap{{\"label\",\"Alice "
                     "Chen\"},{\"value\",\"alice\"}},QVariantMap{{\"label\",\"Bob "
                     "Wang\"},{\"value\",\"bob\"}},QVariantMap{{\"label\",\"Carol\"},{\"value\",\"carol\"},{"
                     "\"disabled\",true}}});\npreview->addWidget(mention);\nmention->setPrefixes({\"@\",\"#\"});"
                     "\nmention->setSplit(\", \");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *mention = new EMention(preview);
            mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员，或 # 提及主题")
                                                : QString("Type @ for a member or # for a topic"));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            preview->addWidget(mention);
            mention->setType("textarea");
            mention->setRows(4);
            mention->setPrefixes({"@", "#"});
            cases.append(
                {tr("MultilineMentions"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *mention = new "
                     "EMention(preview);\nmention->setPlaceholderText(chinese ? QStringLiteral(\"输入 @ 提及成员，或 # "
                     "提及主题\") : QString(\"Type @ for a member or # for a "
                     "topic\"));\nmention->setOptions({QVariantMap{{\"label\",\"Alice "
                     "Chen\"},{\"value\",\"alice\"}},QVariantMap{{\"label\",\"Bob "
                     "Wang\"},{\"value\",\"bob\"}},QVariantMap{{\"label\",\"Carol\"},{\"value\",\"carol\"},{"
                     "\"disabled\",true}}});\npreview->addWidget(mention);\nmention->setType(\"textarea\");\nmention->"
                     "setRows(4);\nmention->setPrefixes({\"@\",\"#\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *mention = new EMention(preview);
            mention->setPlaceholderText(chinese ? QStringLiteral("输入 @ 提及成员，或 # 提及主题")
                                                : QString("Type @ for a member or # for a topic"));
            mention->setOptions({QVariantMap{{"label", "Alice Chen"}, {"value", "alice"}},
                                 QVariantMap{{"label", "Bob Wang"}, {"value", "bob"}},
                                 QVariantMap{{"label", "Carol"}, {"value", "carol"}, {"disabled", true}}});
            preview->addWidget(mention);
            mention->setWhole(true);
            mention->setText("@alice ");
            auto cursor = mention->textCursor();
            cursor.movePosition(QTextCursor::End);
            mention->setTextCursor(cursor);
            cases.append(
                {tr("WholeMentions"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QDir>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst "
                     "bool chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *mention = new "
                     "EMention(preview);\nmention->setPlaceholderText(chinese ? QStringLiteral(\"输入 @ 提及成员，或 # "
                     "提及主题\") : QString(\"Type @ for a member or # for a "
                     "topic\"));\nmention->setOptions({QVariantMap{{\"label\",\"Alice "
                     "Chen\"},{\"value\",\"alice\"}},QVariantMap{{\"label\",\"Bob "
                     "Wang\"},{\"value\",\"bob\"}},QVariantMap{{\"label\",\"Carol\"},{\"value\",\"carol\"},{"
                     "\"disabled\",true}}});\npreview->addWidget(mention);\nmention->setWhole(true);\nmention->setText("
                     "\"@alice \");\nauto "
                     "cursor=mention->textCursor();\ncursor.movePosition(QTextCursor::End);\nmention->setTextCursor("
                     "cursor);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
