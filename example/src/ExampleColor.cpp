#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> colorExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EColorPicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPicker(preview);
            preview->addWidget(picker);
            picker->setFixedWidth(48);
            picker->setShowAlpha(true);
            picker->setShowButtons(true);
            picker->setCommitOnConfirm(true);
            picker->setClearable(true);
            picker->setColorFormat("hsl");
            picker->setValue("#409eff");
            picker->setPredefine({"#409eff", "#909399", "#67c23a", "#e6a23c", "#f56c6c"});
            auto *value = new EText(picker->value().toString(), preview);
            QObject::connect(picker,
                             &EColorPicker::changed,
                             value,
                             [value](const QVariant &text) { value->setText(text.toString()); });
            preview->addWidget(value);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPicker(preview);\npreview->addWidget(picker);\npicker->setFixedWidth(48);\npicker->"
                     "setShowAlpha(true);\npicker->setShowButtons(true);\npicker->setCommitOnConfirm(true);\npicker->"
                     "setClearable(true);\npicker->setColorFormat(\"hsl\");\npicker->setValue(\"#409eff\");\npicker->"
                     "setPredefine({\"#409eff\",\"#909399\",\"#67c23a\",\"#e6a23c\",\"#f56c6c\"});\nauto *value = new "
                     "EText(picker->value().toString(),preview);\nQObject::connect(picker,&EColorPicker::changed,value,"
                     "[value](const QVariant &text) {value->setText(text.toString());});\npreview->addWidget(value);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPicker(preview);
            preview->addWidget(picker);
            picker->setFixedWidth(48);
            picker->setShowAlpha(true);
            auto *formats = new ESelect(preview);
            formats->setOptions({"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"});
            formats->setValue("hex");
            QObject::connect(formats,
                             &ESelect::changed,
                             picker,
                             [picker](const QVariant &value) { picker->setColorFormat(value.toString()); });
            preview->addWidget(formats);
            cases.append(
                {tr("ColorSelection"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPicker(preview);\npreview->addWidget(picker);\npicker->setFixedWidth(48);\npicker->"
                     "setShowAlpha(true);\nauto *formats = new "
                     "ESelect(preview);\nformats->setOptions({\"hex\",\"hex3\",\"hex4\",\"hex6\",\"hex8\",\"name\","
                     "\"rgb\",\"prgb\",\"hsl\",\"hsv\"});\nformats->setValue(\"hex\");\nQObject::connect(formats,&"
                     "ESelect::changed,picker,[picker](const QVariant &value) "
                     "{picker->setColorFormat(value.toString());});\npreview->addWidget(formats);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPicker(preview);
            preview->addWidget(picker);
            picker->setFixedWidth(48);
            picker->setShowAlpha(true);
            picker->setColorFormat("rgb");
            picker->setValue("#80409eff");
            cases.append(
                {tr("AlphaAndRGB"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPicker(preview);\npreview->addWidget(picker);\npicker->setFixedWidth(48);\npicker->"
                     "setShowAlpha(true);\npicker->setColorFormat(\"rgb\");\npicker->setValue(\"#80409eff\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPicker(preview);
            preview->addWidget(picker);
            picker->setFixedWidth(48);
            picker->setValue("#67c23a");
            picker->setShowButtons(false);
            picker->setCommitOnConfirm(false);
            picker->setPredefine({"#409eff", "#67c23a", "#e6a23c", "#f56c6c"});
            cases.append(
                {tr("PresetsAndLiveUpdates"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPicker(preview);\npreview->addWidget(picker);\npicker->setFixedWidth(48);\npicker->"
                     "setValue(\"#67c23a\");\npicker->setShowButtons(false);\npicker->setCommitOnConfirm(false);"
                     "\npicker->setPredefine({\"#409eff\",\"#67c23a\",\"#e6a23c\",\"#f56c6c\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPicker(preview);
            preview->addWidget(picker);
            picker->setFixedWidth(48);
            picker->setClearable(false);
            picker->setShowAlpha(false);
            picker->setValue("#409eff");
            picker->setColorFormat("hex");
            cases.append(
                {tr("OpaqueColor"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPicker(preview);\npreview->addWidget(picker);\npicker->setFixedWidth(48);\npicker->"
                     "setClearable(false);\npicker->setShowAlpha(false);\npicker->setValue(\"#409eff\");\npicker->"
                     "setColorFormat(\"hex\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EColorPickerPanel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPickerPanel(preview);
            preview->addWidget(picker);
            picker->setShowAlpha(true);
            picker->setShowButtons(true);
            picker->setCommitOnConfirm(true);
            picker->setClearable(true);
            picker->setColorFormat("hsl");
            picker->setValue("#409eff");
            picker->setPredefine({"#409eff", "#909399", "#67c23a", "#e6a23c", "#f56c6c"});
            auto *value = new EText(picker->value().toString(), preview);
            QObject::connect(
                picker, &EColorPickerPanel::picked, value, [value](const QString &text) { value->setText(text); });
            preview->addWidget(value);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPickerPanel(preview);\npreview->addWidget(picker);\npicker->setShowAlpha(true);\npicker->"
                     "setShowButtons(true);\npicker->setCommitOnConfirm(true);\npicker->setClearable(true);\npicker->"
                     "setColorFormat(\"hsl\");\npicker->setValue(\"#409eff\");\npicker->setPredefine({\"#409eff\",\"#"
                     "909399\",\"#67c23a\",\"#e6a23c\",\"#f56c6c\"});\nauto *value = new "
                     "EText(picker->value().toString(),preview);\nQObject::connect(picker,&EColorPickerPanel::picked,"
                     "value,[value](const QString &text) {value->setText(text);});\npreview->addWidget(value);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPickerPanel(preview);
            preview->addWidget(picker);
            picker->setShowAlpha(true);
            auto *formats = new ESelect(preview);
            formats->setOptions({"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"});
            formats->setValue("hex");
            QObject::connect(formats,
                             &ESelect::changed,
                             picker,
                             [picker](const QVariant &value) { picker->setColorFormat(value.toString()); });
            preview->addWidget(formats);
            cases.append(
                {tr("StandaloneColorPanel"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPickerPanel(preview);\npreview->addWidget(picker);\npicker->setShowAlpha(true);\nauto "
                     "*formats = new "
                     "ESelect(preview);\nformats->setOptions({\"hex\",\"hex3\",\"hex4\",\"hex6\",\"hex8\",\"name\","
                     "\"rgb\",\"prgb\",\"hsl\",\"hsv\"});\nformats->setValue(\"hex\");\nQObject::connect(formats,&"
                     "ESelect::changed,picker,[picker](const QVariant &value) "
                     "{picker->setColorFormat(value.toString());});\npreview->addWidget(formats);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPickerPanel(preview);
            preview->addWidget(picker);
            picker->setShowAlpha(true);
            picker->setColorFormat("rgb");
            picker->setValue("#80409eff");
            cases.append(
                {tr("AlphaAndRGB"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPickerPanel(preview);\npreview->addWidget(picker);\npicker->setShowAlpha(true);\npicker->"
                     "setColorFormat(\"rgb\");\npicker->setValue(\"#80409eff\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPickerPanel(preview);
            preview->addWidget(picker);
            picker->setValue("#67c23a");
            picker->setShowButtons(false);
            picker->setCommitOnConfirm(false);
            picker->setPredefine({"#409eff", "#67c23a", "#e6a23c", "#f56c6c"});
            cases.append(
                {tr("PresetsAndLiveUpdates"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPickerPanel(preview);\npreview->addWidget(picker);\npicker->setValue(\"#67c23a\");\npicker-"
                     ">setShowButtons(false);\npicker->setCommitOnConfirm(false);\npicker->setPredefine({\"#409eff\","
                     "\"#67c23a\",\"#e6a23c\",\"#f56c6c\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *picker = new EColorPickerPanel(preview);
            preview->addWidget(picker);
            picker->setClearable(false);
            picker->setShowAlpha(false);
            picker->setValue("#409eff");
            picker->setColorFormat("hex");
            cases.append(
                {tr("OpaqueColor"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *picker = new "
                     "EColorPickerPanel(preview);\npreview->addWidget(picker);\npicker->setClearable(false);\npicker->"
                     "setShowAlpha(false);\npicker->setValue(\"#409eff\");\npicker->setColorFormat(\"hex\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
