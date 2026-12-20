#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> sliderExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ESlider")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ESlider(preview);
            slider->setMaximumWidth(520);
            slider->setValue(50);
            slider->setNumberStep(25);
            slider->setShowInput(true);
            slider->setShowStops(true);
            slider->setMarks({{"0", "0%"}, {"25", "25%"}, {"50", "50%"}, {"75", "75%"}, {"100", "100%"}});
            slider->setFormatTooltip([](double value) { return QString::number(value) + "%"; });
            preview->addWidget(slider);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setMaximumWidth(520);
slider->setValue(50);
slider->setNumberStep(25);
slider->setShowInput(true);
slider->setShowStops(true);
slider->setMarks({{"0", "0%"}, {"25", "25%"}, {"50", "50%"}, {"75", "75%"}, {"100", "100%"}});
slider->setFormatTooltip([](double value) { return QString::number(value) + "%"; });
preview->addWidget(slider);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setMaximumWidth(520);
slider->setValue(50);
slider->setNumberStep(25);
slider->setShowInput(true);
slider->setShowStops(true);
slider->setMarks({{"0", "0%"}, {"25", "25%"}, {"50", "50%"}, {"75", "75%"}, {"100", "100%"}});
slider->setFormatTooltip([](double value) { return QString::number(value) + "%"; });
preview->addWidget(slider);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            for (int i = 0; i < 3; ++i)
            {
                auto *slider = new ESlider(preview);
                slider->setMaximumWidth(520);
                if (i == 1)
                {
                    slider->setRange(0, 10);
                    slider->setValue(6);
                    slider->setStyleType(EStyle::Success);
                    slider->setColor(QColor("#67c23a"));
                }
                else
                {
                    slider->setRange(0, 100);
                    slider->setValue(i == 0 ? 30 : 45);
                    if (i == 2)
                    {
                        slider->setNumberStep(5);
                        slider->setHandleSize(24);
                        slider->setTrackSize(8);
                        slider->setSize(ESize::Large);
                    }
                }
                preview->addWidget(slider);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (int i = 0; i < 3; ++i)
{
    auto *slider = new ESlider(preview);
    slider->setMaximumWidth(520);
    if (i == 1)
    {
        slider->setRange(0, 10);
        slider->setValue(6);
        slider->setStyleType(EStyle::Success);
        slider->setColor(QColor("#67c23a"));
    }
    else
    {
        slider->setRange(0, 100);
        slider->setValue(i == 0 ? 30 : 45);
        if (i == 2)
        {
            slider->setNumberStep(5);
            slider->setHandleSize(24);
            slider->setTrackSize(8);
            slider->setSize(ESize::Large);
        }
    }
    preview->addWidget(slider);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (int i = 0; i < 3; ++i)
{
    auto *slider = new ESlider(preview);
    slider->setMaximumWidth(520);
    if (i == 1)
    {
        slider->setRange(0, 10);
        slider->setValue(6);
        slider->setStyleType(EStyle::Success);
        slider->setColor(QColor("#67c23a"));
    }
    else
    {
        slider->setRange(0, 100);
        slider->setValue(i == 0 ? 30 : 45);
        if (i == 2)
        {
            slider->setNumberStep(5);
            slider->setHandleSize(24);
            slider->setTrackSize(8);
            slider->setSize(ESize::Large);
        }
    }
    preview->addWidget(slider);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ESlider(preview);
            slider->setFixedWidth(480);
            slider->setValue(35);
            slider->setNumberStep(10);
            slider->setShowStops(true);
            preview->addWidget(slider);
            cases.append({tr("StepsAndStops"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setFixedWidth(480);
slider->setValue(35);
slider->setNumberStep(10);
slider->setShowStops(true);
preview->addWidget(slider);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setFixedWidth(480);
slider->setValue(35);
slider->setNumberStep(10);
slider->setShowStops(true);
preview->addWidget(slider);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ESlider(preview);
            slider->setFixedWidth(480);
            slider->setValue(35);
            slider->setFormatTooltip([](double value) { return QString::number(qRound(value)) + "%"; });
            slider->setMarks({{"0", tr("Lowest")}, {"25", tr("Recommended")}, {"75", tr("Higher")}, {"100", tr("Highest")}});
            preview->addWidget(slider);
            cases.append({tr("MarksAndFormattedTooltip"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setFixedWidth(480);
slider->setValue(35);
slider->setFormatTooltip([](double value) { return QString::number(qRound(value)) + "%"; });
slider->setMarks({{"0", QStringLiteral("最低")}, {"25", QStringLiteral("推荐")}, {"75", QStringLiteral("较高")}, {"100", QStringLiteral("最高")}});
preview->addWidget(slider);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setFixedWidth(480);
slider->setValue(35);
slider->setFormatTooltip([](double value) { return QString::number(qRound(value)) + "%"; });
slider->setMarks({{"0", QStringLiteral("Lowest")}, {"25", QStringLiteral("Recommended")}, {"75", QStringLiteral("Higher")}, {"100", QStringLiteral("Highest")}});
preview->addWidget(slider);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ESlider(preview);
            slider->setFixedWidth(480);
            slider->setRange(0, 100);
            slider->setValue(35);
            slider->setEnabled(false);
            slider->setShowTooltip(false);
            preview->addWidget(slider);
            cases.append({tr("DisabledRange"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setFixedWidth(480);
slider->setRange(0, 100);
slider->setValue(35);
slider->setEnabled(false);
slider->setShowTooltip(false);
preview->addWidget(slider);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ESlider(preview);
slider->setFixedWidth(480);
slider->setRange(0, 100);
slider->setValue(35);
slider->setEnabled(false);
slider->setShowTooltip(false);
preview->addWidget(slider);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ERangeSlider")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ERangeSlider(preview);
            slider->setMaximumWidth(520);
            slider->setNumberStep(10);
            slider->setValues(20, 80);
            slider->setShowStops(true);
            slider->setMarks({{"0", "0"}, {"50", "50"}, {"100", "100"}});
            preview->addWidget(slider);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setMaximumWidth(520);
slider->setNumberStep(10);
slider->setValues(20, 80);
slider->setShowStops(true);
slider->setMarks({{"0", "0"}, {"50", "50"}, {"100", "100"}});
preview->addWidget(slider);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setMaximumWidth(520);
slider->setNumberStep(10);
slider->setValues(20, 80);
slider->setShowStops(true);
slider->setMarks({{"0", "0"}, {"50", "50"}, {"100", "100"}});
preview->addWidget(slider);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ERangeSlider(preview);
            slider->setFixedWidth(420);
            slider->setNumberStep(5);
            slider->setValues(20, 70);
            preview->addWidget(slider);
            auto *status = new EText(preview);
            status->setProperty("galleryRegular", true);
            preview->addWidget(status);
            const auto refresh = [slider, status, chinese] {
                status->setText((chinese ? QStringLiteral("已选范围：%1–%2") : QStringLiteral("Selected range: %1–%2"))
                                    .arg(slider->firstValue()).arg(slider->secondValue()));
            };
            QObject::connect(slider, &ERangeSlider::numberValuesChanged, status, refresh);
            refresh();
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
const bool chinese = true;
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(420);
slider->setNumberStep(5);
slider->setValues(20, 70);
preview->addWidget(slider);
auto *status = new EText(preview);
status->setProperty("galleryRegular", true);
preview->addWidget(status);
const auto refresh = [slider, status, chinese] {
    status->setText((chinese ? QStringLiteral("已选范围：%1–%2") : QStringLiteral("Selected range: %1–%2"))
                        .arg(slider->firstValue()).arg(slider->secondValue()));
};
QObject::connect(slider, &ERangeSlider::numberValuesChanged, status, refresh);
refresh();)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
const bool chinese = false;
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(420);
slider->setNumberStep(5);
slider->setValues(20, 70);
preview->addWidget(slider);
auto *status = new EText(preview);
status->setProperty("galleryRegular", true);
preview->addWidget(status);
const auto refresh = [slider, status, chinese] {
    status->setText((chinese ? QStringLiteral("已选范围：%1–%2") : QStringLiteral("Selected range: %1–%2"))
                        .arg(slider->firstValue()).arg(slider->secondValue()));
};
QObject::connect(slider, &ERangeSlider::numberValuesChanged, status, refresh);
refresh();)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ERangeSlider(preview);
            slider->setFixedWidth(480);
            slider->setNumberStep(10);
            slider->setValues(20, 70);
            slider->setShowStops(true);
            preview->addWidget(slider);
            cases.append({tr("StepsAndStops"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(480);
slider->setNumberStep(10);
slider->setValues(20, 70);
slider->setShowStops(true);
preview->addWidget(slider);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(480);
slider->setNumberStep(10);
slider->setValues(20, 70);
slider->setShowStops(true);
preview->addWidget(slider);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ERangeSlider(preview);
            slider->setFixedWidth(480);
            slider->setValues(20, 70);
            slider->setFormatTooltip([](double value) { return QString::number(qRound(value)) + "%"; });
            slider->setMarks({{"0", tr("Lowest")}, {"25", tr("Recommended")}, {"75", tr("Higher")}, {"100", tr("Highest")}});
            preview->addWidget(slider);
            cases.append({tr("MarksAndFormattedTooltip"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(480);
slider->setValues(20, 70);
slider->setFormatTooltip([](double value) { return QString::number(qRound(value)) + "%"; });
slider->setMarks({{"0", QStringLiteral("最低")}, {"25", QStringLiteral("推荐")}, {"75", QStringLiteral("较高")}, {"100", QStringLiteral("最高")}});
preview->addWidget(slider);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(480);
slider->setValues(20, 70);
slider->setFormatTooltip([](double value) { return QString::number(qRound(value)) + "%"; });
slider->setMarks({{"0", QStringLiteral("Lowest")}, {"25", QStringLiteral("Recommended")}, {"75", QStringLiteral("Higher")}, {"100", QStringLiteral("Highest")}});
preview->addWidget(slider);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *slider = new ERangeSlider(preview);
            slider->setFixedWidth(480);
            slider->setRange(0, 100);
            slider->setValues(20, 70);
            slider->setEnabled(false);
            slider->setShowTooltip(false);
            preview->addWidget(slider);
            cases.append({tr("DisabledRange"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(480);
slider->setRange(0, 100);
slider->setValues(20, 70);
slider->setEnabled(false);
slider->setShowTooltip(false);
preview->addWidget(slider);
)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *slider = new ERangeSlider(preview);
slider->setFixedWidth(480);
slider->setRange(0, 100);
slider->setValues(20, 70);
slider->setEnabled(false);
slider->setShowTooltip(false);
preview->addWidget(slider);
)CPP"),
                          preview});
        }
        return cases;
    }
    return {};
}
