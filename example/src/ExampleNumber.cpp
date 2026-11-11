#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> numberExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name != "ESpinBox")
        return {};
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        auto *row = new ESpace(preview);
        row->setWrap(true);
        row->setSize(16);
        row->setAlignment(Qt::AlignTop);
        preview->addWidget(row);
        auto *integer = new ESpinBox(row);
        integer->setRange(-10, 20);
        integer->setValue(7);
        integer->setEditable(true);
        row->addWidget(integer);
        auto *decimal = new ESpinBox(row);
        decimal->setPrefix("$");
        decimal->setPrecision(2);
        decimal->setEditable(true);
        decimal->setNumberFrom(-1.5);
        decimal->setNumberTo(20.5);
        decimal->setNumberStep(0.25);
        decimal->setNumberValue(1.25);
        decimal->setStepStrictly(true);
        decimal->setControlsPosition("right");
        row->addWidget(decimal);
        cases.append({tr("BasicUsage"),
                      chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *integer = new ESpinBox(row);
integer->setRange(-10, 20);
integer->setValue(7);
integer->setEditable(true);
row->addWidget(integer);
auto *decimal = new ESpinBox(row);
decimal->setPrefix("$");
decimal->setPrecision(2);
decimal->setEditable(true);
decimal->setNumberFrom(-1.5);
decimal->setNumberTo(20.5);
decimal->setNumberStep(0.25);
decimal->setNumberValue(1.25);
decimal->setStepStrictly(true);
decimal->setControlsPosition("right");
row->addWidget(decimal);)CPP")
                              : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *integer = new ESpinBox(row);
integer->setRange(-10, 20);
integer->setValue(7);
integer->setEditable(true);
row->addWidget(integer);
auto *decimal = new ESpinBox(row);
decimal->setPrefix("$");
decimal->setPrecision(2);
decimal->setEditable(true);
decimal->setNumberFrom(-1.5);
decimal->setNumberTo(20.5);
decimal->setNumberStep(0.25);
decimal->setNumberValue(1.25);
decimal->setStepStrictly(true);
decimal->setControlsPosition("right");
row->addWidget(decimal);)CPP"),
                      preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        auto *row = new ESpace(preview);
        row->setWrap(true);
        row->setSize(24);
        row->setAlignment(Qt::AlignTop);
        preview->addWidget(row);
        for (int i = 0; i < 3; ++i)
        {
            auto *column = new EContainer(row);
            column->setFixedWidth(220);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            column->contentLayout()->setAlignment(Qt::AlignTop);
            column->setSpacing(10);
            auto *title = new EText(i == 0 ? tr("Default2") : i == 1 ? tr("Input") + " · ±2" : tr("Validate"), column);
            QFont font  = title->font();
            font.setPixelSize(14);
            font.setBold(true);
            title->setFont(font);
            column->addWidget(title);
            auto *spin = new ESpinBox(column);
            spin->setFixedWidth(220);
            spin->setRange(i == 1 ? -20 : 0, i == 0 ? 10 : i == 1 ? 20 : 100);
            spin->setNumberStep(i == 0 ? 1 : i == 1 ? 2 : 5);
            spin->setValue(i == 0 ? 2 : i == 1 ? 0 : 20);
            spin->setEditable(i != 0);
            if (i == 2)
            {
                spin->setSize(ESize::Large);
                spin->setIconSize(18);
                spin->setIndicatorWidth(42);
                spin->setIndicatorHeight(38);
                spin->setStyleType(EStyle::Warning);
                spin->setValidationState(2, tr("EnterAValue"));
                spin->setTextColor(QColor("#e6a23c"));
            }
            column->addWidget(spin);
            auto *tag = new ETag(column);
            tag->setText(i == 0 ? QStringLiteral("0 – 10") : i == 1 ? QStringLiteral("−20 – 20") : tr("EnterAValue"));
            tag->setStyleType(i == 2 ? EStyle::Warning : EStyle::Info);
            if (i != 2)
                tag->setEffect("plain");
            column->addWidget(tag);
            row->addWidget(column);
        }
        cases.append({tr("BasicUsage"),
                      chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(24);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *column = new EContainer(row);
    column->setFixedWidth(220);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    column->contentLayout()->setAlignment(Qt::AlignTop);
    column->setSpacing(10);
    auto *title = new EText(i == 0 ? QStringLiteral("默认") : i == 1 ? QStringLiteral("输入") + " · ±2" : QStringLiteral("校验"), column);
    QFont font = title->font();
    font.setPixelSize(14);
    font.setBold(true);
    title->setFont(font);
    column->addWidget(title);
    auto *spin = new ESpinBox(column);
    spin->setFixedWidth(220);
    spin->setRange(i == 1 ? -20 : 0, i == 0 ? 10 : i == 1 ? 20 : 100);
    spin->setNumberStep(i == 0 ? 1 : i == 1 ? 2 : 5);
    spin->setValue(i == 0 ? 2 : i == 1 ? 0 : 20);
    spin->setEditable(i != 0);
    if (i == 2)
    {
        spin->setSize(ESize::Large);
        spin->setIconSize(18);
        spin->setIndicatorWidth(42);
        spin->setIndicatorHeight(38);
        spin->setStyleType(EStyle::Warning);
        spin->setValidationState(2, QStringLiteral("请检查数值"));
        spin->setTextColor(QColor("#e6a23c"));
    }
    column->addWidget(spin);
    auto *tag = new ETag(column);
    tag->setText(i == 0 ? QStringLiteral("0 – 10") : i == 1 ? QStringLiteral("−20 – 20") : QStringLiteral("请检查数值"));
    tag->setStyleType(i == 2 ? EStyle::Warning : EStyle::Info);
    if (i != 2)
        tag->setEffect("plain");
    column->addWidget(tag);
    row->addWidget(column);
})CPP")
                              : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(24);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *column = new EContainer(row);
    column->setFixedWidth(220);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    column->contentLayout()->setAlignment(Qt::AlignTop);
    column->setSpacing(10);
    auto *title = new EText(i == 0 ? QStringLiteral("Default") : i == 1 ? QStringLiteral("Input") + " · ±2" : QStringLiteral("Validate"), column);
    QFont font = title->font();
    font.setPixelSize(14);
    font.setBold(true);
    title->setFont(font);
    column->addWidget(title);
    auto *spin = new ESpinBox(column);
    spin->setFixedWidth(220);
    spin->setRange(i == 1 ? -20 : 0, i == 0 ? 10 : i == 1 ? 20 : 100);
    spin->setNumberStep(i == 0 ? 1 : i == 1 ? 2 : 5);
    spin->setValue(i == 0 ? 2 : i == 1 ? 0 : 20);
    spin->setEditable(i != 0);
    if (i == 2)
    {
        spin->setSize(ESize::Large);
        spin->setIconSize(18);
        spin->setIndicatorWidth(42);
        spin->setIndicatorHeight(38);
        spin->setStyleType(EStyle::Warning);
        spin->setValidationState(2, QStringLiteral("Enter a value"));
        spin->setTextColor(QColor("#e6a23c"));
    }
    column->addWidget(spin);
    auto *tag = new ETag(column);
    tag->setText(i == 0 ? QStringLiteral("0 – 10") : i == 1 ? QStringLiteral("−20 – 20") : QStringLiteral("Enter a value"));
    tag->setStyleType(i == 2 ? EStyle::Warning : EStyle::Info);
    if (i != 2)
        tag->setEffect("plain");
    column->addWidget(tag);
    row->addWidget(column);
})CPP"),
                      preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        auto *row = new ESpace(preview);
        row->setWrap(true);
        row->setSize(16);
        row->setAlignment(Qt::AlignTop);
        preview->addWidget(row);
        for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
        {
            auto *spin = new ESpinBox(row);
            spin->setFixedWidth(220);
            spin->setEditable(true);
            spin->setPrecision(1);
            spin->setNumberStep(0.5);
            spin->setNumberValue(12.5);
            spin->setSize(size);
            row->addWidget(spin);
        }
        cases.append({tr("ThreeSizes2"),
                      chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *spin = new ESpinBox(row);
    spin->setFixedWidth(220);
    spin->setEditable(true);
    spin->setPrecision(1);
    spin->setNumberStep(0.5);
    spin->setNumberValue(12.5);
    spin->setSize(size);
    row->addWidget(spin);
})CPP")
                              : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *spin = new ESpinBox(row);
    spin->setFixedWidth(220);
    spin->setEditable(true);
    spin->setPrecision(1);
    spin->setNumberStep(0.5);
    spin->setNumberValue(12.5);
    spin->setSize(size);
    row->addWidget(spin);
})CPP"),
                      preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        auto *row = new ESpace(preview);
        row->setWrap(true);
        row->setSize(16);
        row->setAlignment(Qt::AlignTop);
        preview->addWidget(row);
        for (int i = 0; i < 2; ++i)
        {
            auto *spin = new ESpinBox(row);
            spin->setFixedWidth(220);
            spin->setEditable(true);
            spin->setPrecision(1);
            spin->setNumberStep(0.5);
            spin->setNumberValue(12.5);
            spin->setReadOnly(i == 0);
            spin->setEnabled(i == 0);
            row->addWidget(spin);
        }
        cases.append({tr("ReadOnlyAndDisabled"),
                      chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 2; ++i)
{
    auto *spin = new ESpinBox(row);
    spin->setFixedWidth(220);
    spin->setEditable(true);
    spin->setPrecision(1);
    spin->setNumberStep(0.5);
    spin->setNumberValue(12.5);
    spin->setReadOnly(i == 0);
    spin->setEnabled(i == 0);
    row->addWidget(spin);
})CPP")
                              : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 2; ++i)
{
    auto *spin = new ESpinBox(row);
    spin->setFixedWidth(220);
    spin->setEditable(true);
    spin->setPrecision(1);
    spin->setNumberStep(0.5);
    spin->setNumberValue(12.5);
    spin->setReadOnly(i == 0);
    spin->setEnabled(i == 0);
    row->addWidget(spin);
})CPP"),
                      preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        auto *row = new ESpace(preview);
        row->setWrap(true);
        row->setSize(16);
        row->setAlignment(Qt::AlignTop);
        preview->addWidget(row);
        for (int state = 1; state <= 3; ++state)
        {
            auto *spin = new ESpinBox(row);
            spin->setFixedWidth(220);
            spin->setEditable(true);
            spin->setPrecision(1);
            spin->setNumberStep(0.5);
            spin->setNumberValue(12.5);
            spin->setValidationState(state, tr("ValidationMessage"));
            row->addWidget(spin);
        }
        cases.append({tr("ValidationStates"),
                      chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int state = 1; state <= 3; ++state)
{
    auto *spin = new ESpinBox(row);
    spin->setFixedWidth(220);
    spin->setEditable(true);
    spin->setPrecision(1);
    spin->setNumberStep(0.5);
    spin->setNumberValue(12.5);
    spin->setValidationState(state, QStringLiteral("校验信息"));
    row->addWidget(spin);
})CPP")
                              : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int state = 1; state <= 3; ++state)
{
    auto *spin = new ESpinBox(row);
    spin->setFixedWidth(220);
    spin->setEditable(true);
    spin->setPrecision(1);
    spin->setNumberStep(0.5);
    spin->setNumberValue(12.5);
    spin->setValidationState(state, QStringLiteral("Validation message"));
    row->addWidget(spin);
})CPP"),
                      preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        auto *spin = new ESpinBox(preview);
        spin->setFixedWidth(480);
        spin->setPrefix("$");
        spin->setPrecision(2);
        spin->setNumberFrom(0);
        spin->setNumberTo(100);
        spin->setEditable(true);
        spin->setNumberStep(0.25);
        spin->setNumberValue(24.5);
        spin->setControlsPosition("right");
        preview->addWidget(spin);
        cases.append({tr("CurrencyAndRightControls"),
                      chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *spin = new ESpinBox(preview);
spin->setFixedWidth(480);
spin->setPrefix("$");
spin->setPrecision(2);
spin->setNumberFrom(0);
spin->setNumberTo(100);
spin->setEditable(true);
spin->setNumberStep(0.25);
spin->setNumberValue(24.5);
spin->setControlsPosition("right");
preview->addWidget(spin);)CPP")
                              : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *spin = new ESpinBox(preview);
spin->setFixedWidth(480);
spin->setPrefix("$");
spin->setPrecision(2);
spin->setNumberFrom(0);
spin->setNumberTo(100);
spin->setEditable(true);
spin->setNumberStep(0.25);
spin->setNumberValue(24.5);
spin->setControlsPosition("right");
preview->addWidget(spin);)CPP"),
                      preview});
    }
    return cases;
}
