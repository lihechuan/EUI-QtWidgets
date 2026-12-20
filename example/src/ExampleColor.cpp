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
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EColorPicker(preview);
            picker->setObjectName("webFormEColorPicker");
            picker->setFixedWidth(48);
            picker->setShowAlpha(true);
            picker->setShowButtons(true);
            picker->setCommitOnConfirm(true);
            picker->setColorFormat("rgb");
            picker->setValue("#409eff");
            picker->setPredefine({"#409eff", "#909399", "#67c23a", "#e6a23c", "#f56c6c"});
            preview->addWidget(picker);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPicker(preview);
picker->setObjectName("webFormEColorPicker");
picker->setFixedWidth(48);
picker->setShowAlpha(true);
picker->setShowButtons(true);
picker->setCommitOnConfirm(true);
picker->setColorFormat("rgb");
picker->setValue("#409eff");
picker->setPredefine({"#409eff", "#909399", "#67c23a", "#e6a23c", "#f56c6c"});
preview->addWidget(picker);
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
            auto *picker = new EColorPicker(preview);
            picker->setFixedWidth(48);
            picker->setShowAlpha(true);
            preview->addWidget(picker);
            cases.append(
                {tr("ColorSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPicker(preview);
picker->setFixedWidth(48);
picker->setShowAlpha(true);
preview->addWidget(picker);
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
            auto *picker = new EColorPicker(preview);
            picker->setFixedWidth(48);
            picker->setShowAlpha(true);
            picker->setColorFormat("rgb");
            picker->setValue("#80409eff");
            preview->addWidget(picker);
            cases.append(
                {tr("AlphaAndRGB"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPicker(preview);
picker->setFixedWidth(48);
picker->setShowAlpha(true);
picker->setColorFormat("rgb");
picker->setValue("#80409eff");
preview->addWidget(picker);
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
            auto *picker = new EColorPicker(preview);
            picker->setFixedWidth(48);
            picker->setValue("#67c23a");
            picker->setShowButtons(false);
            picker->setCommitOnConfirm(false);
            picker->setPredefine({"#409eff", "#67c23a", "#e6a23c", "#e6a23c"});
            preview->addWidget(picker);
            cases.append(
                {tr("PresetsAndLiveUpdates"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPicker(preview);
picker->setFixedWidth(48);
picker->setValue("#67c23a");
picker->setShowButtons(false);
picker->setCommitOnConfirm(false);
picker->setPredefine({"#409eff", "#67c23a", "#e6a23c", "#e6a23c"});
preview->addWidget(picker);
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
            auto *picker = new EColorPicker(preview);
            picker->setFixedWidth(48);
            picker->setClearable(false);
            picker->setShowAlpha(false);
            picker->setValue("#409eff");
            picker->setColorFormat("hex");
            preview->addWidget(picker);
            cases.append(
                {tr("OpaqueColor"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPicker(preview);
picker->setFixedWidth(48);
picker->setClearable(false);
picker->setShowAlpha(false);
picker->setValue("#409eff");
picker->setColorFormat("hex");
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            formats->setMaximumWidth(300);
            formats->setOptions({"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"});
            formats->setValue("hex");
            QObject::connect(formats,
                             &ESelect::changed,
                             picker,
                             [picker](const QVariant &value) { picker->setColorFormat(value.toString()); });
            preview->addWidget(formats);
            auto *value = new EText(picker->value().toString(), preview);
            preview->addWidget(value);
            QObject::connect(picker, &EColorPicker::valueChanged, value,
                             [value](const QVariant &next) { value->setText(next.toString()); });
            cases.append(
                {tr("ColorSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                           : QLocale(QLocale::English, QLocale::UnitedStates));
auto *picker = new EColorPicker(preview);
preview->addWidget(picker);
picker->setFixedWidth(48);
picker->setShowAlpha(true);
auto *formats = new ESelect(preview);
formats->setMaximumWidth(300);
formats->setOptions({"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"});
formats->setValue("hex");
QObject::connect(formats,
                 &ESelect::changed,
                 picker,
                 [picker](const QVariant &value) { picker->setColorFormat(value.toString()); });
preview->addWidget(formats);
auto *value = new EText(picker->value().toString(), preview);
preview->addWidget(value);
QObject::connect(picker, &EColorPicker::valueChanged, value,
                 [value](const QVariant &next) { value->setText(next.toString()); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EColorPickerPanel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *picker = new EColorPickerPanel(preview);
            picker->setObjectName("webFormEColorPickerPanel");
            picker->setMaximumWidth(300);
            picker->setShowAlpha(true);
            picker->setShowButtons(true);
            picker->setCommitOnConfirm(true);
            picker->setColorFormat("hsl");
            picker->setValue("#409eff");
            picker->setPredefine({"#409eff", "#909399", "#67c23a", "#e6a23c", "#f56c6c"});
            picker->setFixedHeight(370);
            preview->addWidget(picker);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPickerPanel(preview);
picker->setObjectName("webFormEColorPickerPanel");
picker->setMaximumWidth(300);
picker->setShowAlpha(true);
picker->setShowButtons(true);
picker->setCommitOnConfirm(true);
picker->setColorFormat("hsl");
picker->setValue("#409eff");
picker->setPredefine({"#409eff", "#909399", "#67c23a", "#e6a23c", "#f56c6c"});
picker->setFixedHeight(370);
preview->addWidget(picker);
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
            auto *picker = new EColorPickerPanel(preview);
            picker->setMaximumWidth(300);
            picker->setShowAlpha(true);
            picker->setFixedHeight(290);
            preview->addWidget(picker);
            cases.append(
                {tr("StandaloneColorPanel"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPickerPanel(preview);
picker->setMaximumWidth(300);
picker->setShowAlpha(true);
picker->setFixedHeight(290);
preview->addWidget(picker);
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
            auto *picker = new EColorPickerPanel(preview);
            picker->setMaximumWidth(300);
            picker->setShowAlpha(true);
            picker->setColorFormat("rgb");
            picker->setValue("#80409eff");
            picker->setFixedHeight(290);
            preview->addWidget(picker);
            cases.append(
                {tr("AlphaAndRGB"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPickerPanel(preview);
picker->setMaximumWidth(300);
picker->setShowAlpha(true);
picker->setColorFormat("rgb");
picker->setValue("#80409eff");
picker->setFixedHeight(290);
preview->addWidget(picker);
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
            auto *picker = new EColorPickerPanel(preview);
            picker->setMaximumWidth(300);
            picker->setValue("#67c23a");
            picker->setShowButtons(false);
            picker->setCommitOnConfirm(false);
            picker->setPredefine({"#409eff", "#67c23a", "#e6a23c", "#e6a23c"});
            picker->setFixedHeight(290);
            preview->addWidget(picker);
            cases.append(
                {tr("PresetsAndLiveUpdates"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPickerPanel(preview);
picker->setMaximumWidth(300);
picker->setValue("#67c23a");
picker->setShowButtons(false);
picker->setCommitOnConfirm(false);
picker->setPredefine({"#409eff", "#67c23a", "#e6a23c", "#e6a23c"});
picker->setFixedHeight(290);
preview->addWidget(picker);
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
            auto *picker = new EColorPickerPanel(preview);
            picker->setMaximumWidth(300);
            picker->setClearable(false);
            picker->setShowAlpha(false);
            picker->setValue("#409eff");
            picker->setColorFormat("hex");
            picker->setFixedHeight(254);
            preview->addWidget(picker);
            cases.append(
                {tr("OpaqueColor"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *picker = new EColorPickerPanel(preview);
picker->setMaximumWidth(300);
picker->setClearable(false);
picker->setShowAlpha(false);
picker->setValue("#409eff");
picker->setColorFormat("hex");
picker->setFixedHeight(254);
preview->addWidget(picker);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            formats->setMaximumWidth(300);
            formats->setOptions({"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"});
            formats->setValue("hex");
            QObject::connect(formats,
                             &ESelect::changed,
                             picker,
                             [picker](const QVariant &value) { picker->setColorFormat(value.toString()); });
            preview->addWidget(formats);
            auto *value = new EText(picker->value().toString(), preview);
            preview->addWidget(value);
            QObject::connect(picker, &EColorPickerPanel::valueChanged, value,
                             [value](const QVariant &next) { value->setText(next.toString()); });
            cases.append(
                {tr("StandaloneColorPanel"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                           : QLocale(QLocale::English, QLocale::UnitedStates));
auto *picker = new EColorPickerPanel(preview);
preview->addWidget(picker);
picker->setShowAlpha(true);
auto *formats = new ESelect(preview);
formats->setMaximumWidth(300);
formats->setOptions({"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"});
formats->setValue("hex");
QObject::connect(formats,
                 &ESelect::changed,
                 picker,
                 [picker](const QVariant &value) { picker->setColorFormat(value.toString()); });
preview->addWidget(formats);
auto *value = new EText(picker->value().toString(), preview);
preview->addWidget(value);
QObject::connect(picker, &EColorPickerPanel::valueChanged, value,
                 [value](const QVariant &next) { value->setText(next.toString()); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    return {};
}
