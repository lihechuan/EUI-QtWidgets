#include <QTimer>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> treeChoiceExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ETreeSelect")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ETreeSelect(preview);
            select->setNodes(nodes);
            select->setMultiple(true);
            select->setFilterable(true);
            select->setShowCheckbox(true);
            select->setClearable(true);
            select->setCacheData({QVariantMap{
                {"value", "archived"}, {"label", chinese ? QStringLiteral("归档项目") : QString("Archived item")}}});
            select->setValue(QVariantList{"archived"});
            select->setNodeDelegate(new QStyledItemDelegate(select));
            preview->addWidget(select);
            auto *lazy = new ETreeSelect(preview);
            lazy->setLazy(true);
            lazy->setMultiple(true);
            lazy->setShowCheckbox(true);
            lazy->setNodes({QVariantMap{
                {"value", "remote"},
                {"label", chinese ? QStringLiteral("展开以异步加载") : QString("Expand to load children")}}});
            lazy->setLoad(
                [lazy](const QVariantMap &, auto resolve)
                {
                    QTimer::singleShot(
                        300,
                        lazy,
                        [resolve] {
                            resolve({QVariantMap{{"value", "loaded"}, {"label", "Qt Widgets"}, {"leaf", true}}},
                                    QString());
                        });
                });
            preview->addWidget(lazy);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ETreeSelect(preview);\nselect->setNodes(nodes);\nselect->setMultiple(true);\nselect->"
                     "setFilterable(true);\nselect->setShowCheckbox(true);\nselect->setClearable(true);\nselect->"
                     "setCacheData({QVariantMap{{\"value\",\"archived\"},{\"label\",chinese ? "
                     "QStringLiteral(\"归档项目\") : QString(\"Archived "
                     "item\")}}});\nselect->setValue(QVariantList{\"archived\"});\nselect->setNodeDelegate(new "
                     "QStyledItemDelegate(select));\npreview->addWidget(select);\nauto *lazy = new "
                     "ETreeSelect(preview);\nlazy->setLazy(true);\nlazy->setMultiple(true);\nlazy->setShowCheckbox("
                     "true);\nlazy->setNodes({QVariantMap{{\"value\",\"remote\"},{\"label\",chinese ? "
                     "QStringLiteral(\"展开以异步加载\") : QString(\"Expand to load "
                     "children\")}}});\nlazy->setLoad([lazy](const QVariantMap &,auto resolve) {\n    "
                     "QTimer::singleShot(300,lazy,[resolve] { "
                     "resolve({QVariantMap{{\"value\",\"loaded\"},{\"label\",\"Qt "
                     "Widgets\"},{\"leaf\",true}}},QString()); });\n});\npreview->addWidget(lazy);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ETreeSelect(preview);
            select->setNodes(nodes);
            select->setValue("qml");
            select->setClearable(true);
            preview->addWidget(select);
            cases.append(
                {tr("TreeNodeSelection"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ETreeSelect(preview);\nselect->setNodes(nodes);\nselect->setValue(\"qml\");\nselect->"
                     "setClearable(true);\npreview->addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ETreeSelect(preview);
            select->setNodes(nodes);
            select->setNodeKey("id");
            select->setLeavesOnly(true);
            select->setDefaultExpandAll(true);
            select->setValue("icon");
            preview->addWidget(select);
            cases.append(
                {tr("LeafSelection"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ETreeSelect(preview);\nselect->setNodes(nodes);\nselect->setNodeKey(\"id\");\nselect->"
                     "setLeavesOnly(true);\nselect->setDefaultExpandAll(true);\nselect->setValue(\"icon\");\npreview->"
                     "addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ETreeSelect(preview);
            select->setNodes(nodes);
            select->setNodeKey("id");
            select->setShowCheckbox(true);
            select->setCheckStrictly(true);
            select->setDefaultExpandAll(true);
            select->setValue("design");
            preview->addWidget(select);
            cases.append(
                {tr("IndependentSelection"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ETreeSelect(preview);\nselect->setNodes(nodes);\nselect->setNodeKey(\"id\");\nselect->"
                     "setShowCheckbox(true);\nselect->setCheckStrictly(true);\nselect->setDefaultExpandAll(true);"
                     "\nselect->setValue(\"design\");\npreview->addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ETreeSelect(preview);
            select->setNodes(nodes);
            select->setNodeKey("id");
            select->setExpandedKeys({"design"});
            select->setValue("theme");
            select->setEnabled(false);
            preview->addWidget(select);
            cases.append(
                {tr("ExpandedDisabledTree"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ETreeSelect(preview);\nselect->setNodes(nodes);\nselect->setNodeKey(\"id\");\nselect->"
                     "setExpandedKeys({\"design\"});\nselect->setValue(\"theme\");\nselect->setEnabled(false);"
                     "\npreview->addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ECascader")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ECascader(preview);
            select->setOptions(nodes);
            select->setMultiple(true);
            select->setFilterable(true);
            select->setCollapseTags(true);
            select->setMaxCollapseTags(2);
            select->setNodeDelegate(new QStyledItemDelegate(select));
            select->setValue(QVariantList{QVariant(QVariantList{"design", "icon"})});
            preview->addWidget(select);
            auto *lazy = new ECascader(preview);
            lazy->setLazy(true);
            lazy->setOptions(
                {QVariantMap{{"value", "cn"}, {"label", chinese ? QStringLiteral("中国") : QString("China")}}});
            lazy->setLazyLoad(
                [lazy](const QVariantMap &, auto resolve)
                {
                    QTimer::singleShot(
                        300,
                        lazy,
                        [resolve] {
                            resolve({QVariantMap{{"value", "hz"}, {"label", "Hangzhou"}, {"leaf", true}}}, QString());
                        });
                });
            preview->addWidget(lazy);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ECascader(preview);\nselect->setOptions(nodes);\nselect->setMultiple(true);\nselect->"
                     "setFilterable(true);\nselect->setCollapseTags(true);\nselect->setMaxCollapseTags(2);\nselect->"
                     "setNodeDelegate(new "
                     "QStyledItemDelegate(select));\nselect->setValue(QVariantList{QVariant(QVariantList{\"design\","
                     "\"icon\"})});\npreview->addWidget(select);\nauto *lazy = new "
                     "ECascader(preview);\nlazy->setLazy(true);\nlazy->setOptions({QVariantMap{{\"value\",\"cn\"},{"
                     "\"label\",chinese ? QStringLiteral(\"中国\") : "
                     "QString(\"China\")}}});\nlazy->setLazyLoad([lazy](const QVariantMap &,auto resolve) {\n    "
                     "QTimer::singleShot(300,lazy,[resolve] { "
                     "resolve({QVariantMap{{\"value\",\"hz\"},{\"label\",\"Hangzhou\"},{\"leaf\",true}}},QString()); "
                     "});\n});\npreview->addWidget(lazy);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ECascader(preview);
            select->setOptions(nodes);
            select->setOptions({QVariantMap{
                {"value", "cn"},
                {"label", chinese ? QStringLiteral("中国") : QString("China")},
                {"children",
                 QVariantList{
                     QVariantMap{
                         {"value", "zj"},
                         {"label", chinese ? QStringLiteral("浙江") : QString("Zhejiang")},
                         {"children",
                          QVariantList{QVariantMap{{"value", "hz"},
                                                   {"label", chinese ? QStringLiteral("杭州") : QString("Hangzhou")}},
                                       QVariantMap{{"value", "nb"},
                                                   {"label", chinese ? QStringLiteral("宁波") : QString("Ningbo")}}}}},
                     QVariantMap{{"value", "sh"},
                                 {"label", chinese ? QStringLiteral("上海") : QString("Shanghai")}}}}}});
            select->setValue(QVariantList{"cn", "zj", "hz"});
            preview->addWidget(select);
            cases.append(
                {tr("CascadingCitySelection"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ECascader(preview);\nselect->setOptions(nodes);\nselect->setOptions({QVariantMap{{\"value\","
                     "\"cn\"},{\"label\",chinese ? QStringLiteral(\"中国\") : "
                     "QString(\"China\")},{\"children\",QVariantList{\n    "
                     "QVariantMap{{\"value\",\"zj\"},{\"label\",chinese ? QStringLiteral(\"浙江\") : "
                     "QString(\"Zhejiang\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"value\",\"hz\"},{\"label\",chinese ? QStringLiteral(\"杭州\") : "
                     "QString(\"Hangzhou\")}},\n        QVariantMap{{\"value\",\"nb\"},{\"label\",chinese ? "
                     "QStringLiteral(\"宁波\") : QString(\"Ningbo\")}}}}},\n    "
                     "QVariantMap{{\"value\",\"sh\"},{\"label\",chinese ? QStringLiteral(\"上海\") : "
                     "QString(\"Shanghai\")}}}}}});\nselect->setValue(QVariantList{\"cn\",\"zj\",\"hz\"});\npreview->"
                     "addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ECascader(preview);
            select->setOptions(nodes);
            select->setEmitPath(false);
            select->setClearable(true);
            select->setValue("icon");
            preview->addWidget(select);
            cases.append(
                {tr("LeafValues"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ECascader(preview);\nselect->setOptions(nodes);\nselect->setEmitPath(false);\nselect->"
                     "setClearable(true);\nselect->setValue(\"icon\");\npreview->addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ECascader(preview);
            select->setOptions(nodes);
            select->setMultiple(true);
            select->setCollapseTags(true);
            select->setMaxCollapseTags(1);
            select->setValue(
                QVariantList{QVariant(QVariantList{"design", "icon"}), QVariant(QVariantList{"dev", "qml"})});
            preview->addWidget(select);
            cases.append(
                {tr("MultiplePaths"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ECascader(preview);\nselect->setOptions(nodes);\nselect->setMultiple(true);\nselect->"
                     "setCollapseTags(true);\nselect->setMaxCollapseTags(1);\nselect->setValue(QVariantList{QVariant("
                     "QVariantList{\"design\",\"icon\"}),QVariant(QVariantList{\"dev\",\"qml\"})});\npreview->"
                     "addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            const QVariantList nodes{
                QVariantMap{
                    {"id", "design"},
                    {"value", "design"},
                    {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                    {"children",
                     QVariantList{QVariantMap{{"id", "icon"},
                                              {"value", "icon"},
                                              {"label", chinese ? QStringLiteral("图标") : QString("Icons")}},
                                  QVariantMap{{"id", "theme"},
                                              {"value", "theme"},
                                              {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}}}},
                QVariantMap{{"id", "dev"},
                            {"value", "dev"},
                            {"label", chinese ? QStringLiteral("工程") : QString("Engineering")},
                            {"children",
                             QVariantList{QVariantMap{{"id", "qml"}, {"value", "qml"}, {"label", "QML"}},
                                          QVariantMap{{"id", "cpp"}, {"value", "cpp"}, {"label", "C++"}},
                                          QVariantMap{{"id", "mobile"},
                                                      {"value", "mobile"},
                                                      {"label", chinese ? QStringLiteral("移动端") : QString("Mobile")},
                                                      {"disabled", true}}}}}};
            auto *select = new ECascader(preview);
            select->setOptions(nodes);
            select->setFilterable(true);
            select->setCheckStrictly(true);
            select->setSeparator(QStringLiteral(" → "));
            select->setExpandTrigger("hover");
            select->setValue(QVariantList{"dev"});
            preview->addWidget(select);
            cases.append(
                {tr("FilteringAndStrictSelection"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nconst QVariantList "
                     "nodes{\n    QVariantMap{{\"id\",\"design\"},{\"value\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : QString(\"Design\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"icon\"},{\"value\",\"icon\"},{\"label\",chinese ? QStringLiteral(\"图标\") "
                     ": QString(\"Icons\")}},\n        "
                     "QVariantMap{{\"id\",\"theme\"},{\"value\",\"theme\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题\") : QString(\"Theme\")}}}}},\n    "
                     "QVariantMap{{\"id\",\"dev\"},{\"value\",\"dev\"},{\"label\",chinese ? QStringLiteral(\"工程\") : "
                     "QString(\"Engineering\")},{\"children\",QVariantList{\n        "
                     "QVariantMap{{\"id\",\"qml\"},{\"value\",\"qml\"},{\"label\",\"QML\"}},\n        "
                     "QVariantMap{{\"id\",\"cpp\"},{\"value\",\"cpp\"},{\"label\",\"C++\"}},\n        "
                     "QVariantMap{{\"id\",\"mobile\"},{\"value\",\"mobile\"},{\"label\",chinese ? "
                     "QStringLiteral(\"移动端\") : QString(\"Mobile\")},{\"disabled\",true}}}}}};\nauto *select = new "
                     "ECascader(preview);\nselect->setOptions(nodes);\nselect->setFilterable(true);\nselect->"
                     "setCheckStrictly(true);\nselect->setSeparator(QStringLiteral(\" → "
                     "\"));\nselect->setExpandTrigger(\"hover\");\nselect->setValue(QVariantList{\"dev\"});\npreview->"
                     "addWidget(select);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
