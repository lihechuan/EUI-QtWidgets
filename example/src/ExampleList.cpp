#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> listExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ETransfer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setProps({{"key", "id"}, {"label", "name"}, {"disabled", "locked"}});
            select->setTargetOrder("push");
            select->setData(
                {QVariantMap{{"id", "desktop"}, {"name", chinese ? QStringLiteral("桌面") : QString("Desktop")}},
                 QVariantMap{{"id", "web"}, {"name", "Web"}},
                 QVariantMap{{"id", "mobile"},
                             {"name", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                             {"locked", true}},
                 QVariantMap{{"id", "embedded"}, {"name", chinese ? QStringLiteral("嵌入式") : QString("Embedded")}}});
            select->setFilterMethod([](const QString &query, const QVariantMap &node)
                                    { return node.value("name").toString().contains(query, Qt::CaseInsensitive); });
            select->setFooterWidget(false,
                                    new EText(chinese ? QStringLiteral("勾选条目后点击箭头移动")
                                                      : QString("Check entries and move with the arrows"),
                                              select));
            select->setTitles(chinese ? QStringLiteral("可选项目") : QString("Available items"),
                              chinese ? QStringLiteral("已选项目") : QString("Selected items"));
            preview->addWidget(select);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                     "ETransfer(preview);\nselect->setProps({{\"key\",\"id\"},{\"label\",\"name\"},{\"disabled\","
                     "\"locked\"}});\nselect->setTargetOrder(\"push\");\nselect->setData({QVariantMap{{\"id\","
                     "\"desktop\"},{\"name\",chinese ? QStringLiteral(\"桌面\") : QString(\"Desktop\")}},\n    "
                     "QVariantMap{{\"id\",\"web\"},{\"name\",\"Web\"}},QVariantMap{{\"id\",\"mobile\"},{\"name\","
                     "chinese ? QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"locked\",true}},\n    "
                     "QVariantMap{{\"id\",\"embedded\"},{\"name\",chinese ? QStringLiteral(\"嵌入式\") : "
                     "QString(\"Embedded\")}}});\nselect->setFilterMethod([](const QString &query,const QVariantMap "
                     "&node) {return "
                     "node.value(\"name\").toString().contains(query,Qt::CaseInsensitive);});\nselect->setFooterWidget("
                     "false,new EText(chinese ? QStringLiteral(\"勾选条目后点击箭头移动\") : QString(\"Check entries "
                     "and move with the arrows\"),select));\nselect->setTitles(chinese ? QStringLiteral(\"可选项目\") "
                     ": QString(\"Available items\"),chinese ? QStringLiteral(\"已选项目\") : QString(\"Selected "
                     "items\"));\npreview->addWidget(select);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setData({QVariantMap{{"key", "qml"}, {"label", "QML"}},
                             QVariantMap{{"key", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"key", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            preview->addWidget(select);
            select->setValue({"qt"});
            cases.append({tr("TransferSelection"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                              "ETransfer(preview);\nselect->setData({QVariantMap{{\"key\",\"qml\"},{\"label\",\"QML\"}}"
                              ",QVariantMap{{\"key\",\"qt\"},{\"label\",\"Qt\"}},\n    "
                              "QVariantMap{{\"key\",\"cpp\"},{\"label\",\"C++\"},{\"disabled\",true}}});\npreview->"
                              "addWidget(select);\nselect->setValue({\"qt\"});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setData({QVariantMap{{"key", "qml"}, {"label", "QML"}},
                             QVariantMap{{"key", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"key", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            preview->addWidget(select);
            select->setReorderable(true);
            select->setValue({"qml", "qt"});
            cases.append({tr("PrimeTransferCase1"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                              "ETransfer(preview);\nselect->setData({QVariantMap{{\"key\",\"qml\"},{\"label\",\"QML\"}}"
                              ",QVariantMap{{\"key\",\"qt\"},{\"label\",\"Qt\"}},\n    "
                              "QVariantMap{{\"key\",\"cpp\"},{\"label\",\"C++\"},{\"disabled\",true}}});\npreview->"
                              "addWidget(select);\nselect->setReorderable(true);\nselect->setValue({\"qml\",\"qt\"});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setData({QVariantMap{{"key", "qml"}, {"label", "QML"}},
                             QVariantMap{{"key", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"key", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            preview->addWidget(select);
            select->setReorderable(true);
            select->setDraggable(true);
            select->setValue({"qt"});
            cases.append({tr("PrimeTransferCase2"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                              "ETransfer(preview);\nselect->setData({QVariantMap{{\"key\",\"qml\"},{\"label\",\"QML\"}}"
                              ",QVariantMap{{\"key\",\"qt\"},{\"label\",\"Qt\"}},\n    "
                              "QVariantMap{{\"key\",\"cpp\"},{\"label\",\"C++\"},{\"disabled\",true}}});\npreview->"
                              "addWidget(select);\nselect->setReorderable(true);\nselect->setDraggable(true);\nselect->"
                              "setValue({\"qt\"});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setData({QVariantMap{{"key", "qml"}, {"label", "QML"}},
                             QVariantMap{{"key", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"key", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            preview->addWidget(select);
            select->setTargetOrder("push");
            select->setValue({"qt"});
            select->setTitles(chinese ? QStringLiteral("可用技术") : QString("Available technologies"),
                              chinese ? QStringLiteral("项目技术") : QString("Project technologies"));
            cases.append(
                {tr("SelectionAndOrder"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                     "ETransfer(preview);\nselect->setData({QVariantMap{{\"key\",\"qml\"},{\"label\",\"QML\"}},"
                     "QVariantMap{{\"key\",\"qt\"},{\"label\",\"Qt\"}},\n    "
                     "QVariantMap{{\"key\",\"cpp\"},{\"label\",\"C++\"},{\"disabled\",true}}});\npreview->addWidget("
                     "select);\nselect->setTargetOrder(\"push\");\nselect->setValue({\"qt\"});\nselect->setTitles("
                     "chinese ? QStringLiteral(\"可用技术\") : QString(\"Available technologies\"),chinese ? "
                     "QStringLiteral(\"项目技术\") : QString(\"Project technologies\"));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setData({QVariantMap{{"key", "qml"}, {"label", "QML"}},
                             QVariantMap{{"key", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"key", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            preview->addWidget(select);
            select->setFilterable(true);
            select->setOptionDelegate(new QStyledItemDelegate(select));
            cases.append({tr("FilterableTransfer"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                              "ETransfer(preview);\nselect->setData({QVariantMap{{\"key\",\"qml\"},{\"label\",\"QML\"}}"
                              ",QVariantMap{{\"key\",\"qt\"},{\"label\",\"Qt\"}},\n    "
                              "QVariantMap{{\"key\",\"cpp\"},{\"label\",\"C++\"},{\"disabled\",true}}});\npreview->"
                              "addWidget(select);\nselect->setFilterable(true);\nselect->setOptionDelegate(new "
                              "QStyledItemDelegate(select));")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ETransfer(preview);
            select->setData({QVariantMap{{"key", "qml"}, {"label", "QML"}},
                             QVariantMap{{"key", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"key", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            preview->addWidget(select);
            select->setValue({"qml"});
            select->setEnabled(false);
            cases.append({tr("DisabledTransfer"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *select = new "
                              "ETransfer(preview);\nselect->setData({QVariantMap{{\"key\",\"qml\"},{\"label\",\"QML\"}}"
                              ",QVariantMap{{\"key\",\"qt\"},{\"label\",\"Qt\"}},\n    "
                              "QVariantMap{{\"key\",\"cpp\"},{\"label\",\"C++\"},{\"disabled\",true}}});\npreview->"
                              "addWidget(select);\nselect->setValue({\"qml\"});\nselect->setEnabled(false);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EListbox")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            auto *list    = new EListbox(preview);
            list->setMinimumHeight(220);
            list->setModelData(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", 1}},
                 QVariantMap{{"label", chinese ? QStringLiteral("开发") : QString("Develop")}, {"value", 2}},
                 QVariantMap{
                     {"label", chinese ? QStringLiteral("审核") : QString("Review")}, {"value", 3}, {"disabled", true}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", 4}}});
            preview->addWidget(list);
            list->setValue(1);
            cases.append({tr("PrimeListboxCase1"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *list = new "
                              "EListbox(preview);\nlist->setMinimumHeight(220);\nlist->setModelData({QVariantMap{{"
                              "\"label\",chinese ? QStringLiteral(\"设计\") : QString(\"Design\")},{\"value\",1}},\n   "
                              " QVariantMap{{\"label\",chinese ? QStringLiteral(\"开发\") : "
                              "QString(\"Develop\")},{\"value\",2}},\n    QVariantMap{{\"label\",chinese ? "
                              "QStringLiteral(\"审核\") : QString(\"Review\")},{\"value\",3},{\"disabled\",true}},\n   "
                              " QVariantMap{{\"label\",chinese ? QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"value\",4}}});\npreview->addWidget(list);\nlist->setValue(1);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *list    = new EListbox(preview);
            list->setMinimumHeight(220);
            list->setModelData(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", 1}},
                 QVariantMap{{"label", chinese ? QStringLiteral("开发") : QString("Develop")}, {"value", 2}},
                 QVariantMap{
                     {"label", chinese ? QStringLiteral("审核") : QString("Review")}, {"value", 3}, {"disabled", true}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", 4}}});
            preview->addWidget(list);
            list->setMultiple(true);
            list->setSelectedValues({1, 2});
            cases.append({tr("PrimeListboxCase2"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\nauto *list = new "
                              "EListbox(preview);\nlist->setMinimumHeight(220);\nlist->setModelData({QVariantMap{{"
                              "\"label\",chinese ? QStringLiteral(\"设计\") : QString(\"Design\")},{\"value\",1}},\n   "
                              " QVariantMap{{\"label\",chinese ? QStringLiteral(\"开发\") : "
                              "QString(\"Develop\")},{\"value\",2}},\n    QVariantMap{{\"label\",chinese ? "
                              "QStringLiteral(\"审核\") : QString(\"Review\")},{\"value\",3},{\"disabled\",true}},\n   "
                              " QVariantMap{{\"label\",chinese ? QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"value\",4}}});\npreview->addWidget(list);\nlist->setMultiple("
                              "true);\nlist->setSelectedValues({1,2});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *list    = new EListbox(preview);
            list->setMinimumHeight(220);
            list->setModelData(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", 1}},
                 QVariantMap{{"label", chinese ? QStringLiteral("开发") : QString("Develop")}, {"value", 2}},
                 QVariantMap{
                     {"label", chinese ? QStringLiteral("审核") : QString("Review")}, {"value", 3}, {"disabled", true}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", 4}}});
            preview->addWidget(list);
            list->setFilterable(true);
            cases.append(
                {tr("PrimeListboxCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\nauto *list = new "
                     "EListbox(preview);\nlist->setMinimumHeight(220);\nlist->setModelData({QVariantMap{{\"label\","
                     "chinese ? QStringLiteral(\"设计\") : QString(\"Design\")},{\"value\",1}},\n    "
                     "QVariantMap{{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Develop\")},{\"value\",2}},\n    QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"审核\") : QString(\"Review\")},{\"value\",3},{\"disabled\",true}},\n    "
                     "QVariantMap{{\"label\",chinese ? QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",4}}});\npreview->addWidget(list);\nlist->setFilterable(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *list    = new EListbox(preview);
            list->setMinimumHeight(220);
            list->setModelData(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", 1}},
                 QVariantMap{{"label", chinese ? QStringLiteral("开发") : QString("Develop")}, {"value", 2}},
                 QVariantMap{
                     {"label", chinese ? QStringLiteral("审核") : QString("Review")}, {"value", 3}, {"disabled", true}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", 4}}});
            preview->addWidget(list);
            list->setValue(2);
            list->setAccessibleDescription("Up, Down, Space, Enter");
            list->setReorderable(true);
            cases.append(
                {tr("PrimeListboxCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\nauto *list = new "
                     "EListbox(preview);\nlist->setMinimumHeight(220);\nlist->setModelData({QVariantMap{{\"label\","
                     "chinese ? QStringLiteral(\"设计\") : QString(\"Design\")},{\"value\",1}},\n    "
                     "QVariantMap{{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Develop\")},{\"value\",2}},\n    QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"审核\") : QString(\"Review\")},{\"value\",3},{\"disabled\",true}},\n    "
                     "QVariantMap{{\"label\",chinese ? QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",4}}});\npreview->addWidget(list);\nlist->setValue(2);\nlist->"
                     "setAccessibleDescription(\"Up, Down, Space, Enter\");\nlist->setReorderable(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *list    = new EListbox(preview);
            list->setMinimumHeight(220);
            list->setModelData(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", 1}},
                 QVariantMap{{"label", chinese ? QStringLiteral("开发") : QString("Develop")}, {"value", 2}},
                 QVariantMap{
                     {"label", chinese ? QStringLiteral("审核") : QString("Review")}, {"value", 3}, {"disabled", true}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", 4}}});
            preview->addWidget(list);
            class StarDelegate : public QStyledItemDelegate
            {
            public:
                using QStyledItemDelegate::QStyledItemDelegate;
                void initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const override
                {
                    QStyledItemDelegate::initStyleOption(option, index);
                    option->text = QStringLiteral("★ ") + option->text;
                }
            };
            list->setItemDelegate(new StarDelegate(list));
            cases.append(
                {tr("PrimeListboxCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\nauto *list = new "
                     "EListbox(preview);\nlist->setMinimumHeight(220);\nlist->setModelData({QVariantMap{{\"label\","
                     "chinese ? QStringLiteral(\"设计\") : QString(\"Design\")},{\"value\",1}},\n    "
                     "QVariantMap{{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Develop\")},{\"value\",2}},\n    QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"审核\") : QString(\"Review\")},{\"value\",3},{\"disabled\",true}},\n    "
                     "QVariantMap{{\"label\",chinese ? QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",4}}});\npreview->addWidget(list);\nclass StarDelegate : public "
                     "QStyledItemDelegate\n{\npublic:\n    using QStyledItemDelegate::QStyledItemDelegate;\n    void "
                     "initStyleOption(QStyleOptionViewItem *option,const QModelIndex &index) const override\n    {\n   "
                     "     QStyledItemDelegate::initStyleOption(option,index);\n        option->text = "
                     "QStringLiteral(\"★ \") + option->text;\n    }\n};\nlist->setItemDelegate(new "
                     "StarDelegate(list));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
