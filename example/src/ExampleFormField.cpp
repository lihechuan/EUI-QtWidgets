#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> formFieldExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ERate")
    {
        QList<ExampleCase> cases;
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
            auto *rate = new ERate(row);
            rate->setValue(3);
            rate->setShowText(true);
            rate->setAllowHalf(true);
            rate->setColors(
                {QColor("#909399"), QColor("#e6a23c"), QColor("#e6a23c"), QColor("#e6a23c"), QColor("#e6a23c")});
            rate->setTexts({tr("Poor"), tr("Fair"), tr("Good"), tr("Great"), tr("Excellent")});
            row->addWidget(rate);
            auto *readonlyRate = new ERate(row);
            readonlyRate->setValue(4.5);
            readonlyRate->setReadOnly(true);
            readonlyRate->setShowScore(true);
            readonlyRate->setScoreTemplate("{value}/5");
            row->addWidget(readonlyRate);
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
auto *rate = new ERate(row);
rate->setValue(3);
rate->setShowText(true);
rate->setAllowHalf(true);
rate->setColors({QColor("#909399"), QColor("#e6a23c"), QColor("#e6a23c"), QColor("#e6a23c"), QColor("#e6a23c")});
rate->setTexts({QStringLiteral("较差"), QStringLiteral("一般"), QStringLiteral("不错"), QStringLiteral("很好"), QStringLiteral("出色")});
row->addWidget(rate);
auto *readonlyRate = new ERate(row);
readonlyRate->setValue(4.5);
readonlyRate->setReadOnly(true);
readonlyRate->setShowScore(true);
readonlyRate->setScoreTemplate("{value}/5");
row->addWidget(readonlyRate);)CPP")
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
auto *rate = new ERate(row);
rate->setValue(3);
rate->setShowText(true);
rate->setAllowHalf(true);
rate->setColors({QColor("#909399"), QColor("#e6a23c"), QColor("#e6a23c"), QColor("#e6a23c"), QColor("#e6a23c")});
rate->setTexts({QStringLiteral("Poor"), QStringLiteral("Fair"), QStringLiteral("Good"), QStringLiteral("Great"), QStringLiteral("Excellent")});
row->addWidget(rate);
auto *readonlyRate = new ERate(row);
readonlyRate->setValue(4.5);
readonlyRate->setReadOnly(true);
readonlyRate->setShowScore(true);
readonlyRate->setScoreTemplate("{value}/5");
row->addWidget(readonlyRate);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *rate = new ERate(preview);
            rate->setValue(3.5);
            rate->setAllowHalf(true);
            rate->setClearable(true);
            preview->addWidget(rate);
            cases.append({tr("HalfStarRating"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *rate = new ERate(preview);
rate->setValue(3.5);
rate->setAllowHalf(true);
rate->setClearable(true);
preview->addWidget(rate);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *rate = new ERate(preview);
rate->setValue(3.5);
rate->setAllowHalf(true);
rate->setClearable(true);
preview->addWidget(rate);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *rate = new ERate(preview);
            rate->setValue(3.5);
            rate->setAllowHalf(true);
            rate->setShowScore(true);
            rate->setScoreTemplate("{value} / 5");
            preview->addWidget(rate);
            cases.append({tr("HalfStarsAndScore"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *rate = new ERate(preview);
rate->setValue(3.5);
rate->setAllowHalf(true);
rate->setShowScore(true);
rate->setScoreTemplate("{value} / 5");
preview->addWidget(rate);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *rate = new ERate(preview);
rate->setValue(3.5);
rate->setAllowHalf(true);
rate->setShowScore(true);
rate->setScoreTemplate("{value} / 5");
preview->addWidget(rate);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *rate = new ERate(preview);
            rate->setValue(4);
            rate->setReadOnly(true);
            rate->setShowText(true);
            rate->setTexts({tr("Poor"), tr("Fair"), tr("Satisfied"), tr("Great"), tr("Excellent2")});
            preview->addWidget(rate);
            cases.append({tr("ReadOnlyRating"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *rate = new ERate(preview);
rate->setValue(4);
rate->setReadOnly(true);
rate->setShowText(true);
rate->setTexts({QStringLiteral("较差"), QStringLiteral("一般"), QStringLiteral("满意"), QStringLiteral("很好"), QStringLiteral("优秀")});
preview->addWidget(rate);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *rate = new ERate(preview);
rate->setValue(4);
rate->setReadOnly(true);
rate->setShowText(true);
rate->setTexts({QStringLiteral("Poor"), QStringLiteral("Fair"), QStringLiteral("Satisfied"), QStringLiteral("Great"), QStringLiteral("Excellent")});
preview->addWidget(rate);)CPP"),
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
            for (auto size : {ESize::Small, ESize::Medium, ESize::Large})
            {
                auto *rate = new ERate(row);
                rate->setValue(3);
                rate->setEnabled(false);
                rate->setSize(size);
                row->addWidget(rate);
            }
            cases.append({tr("DisabledSizes"),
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
for (auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *rate = new ERate(row);
    rate->setValue(3);
    rate->setEnabled(false);
    rate->setSize(size);
    row->addWidget(rate);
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
for (auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *rate = new ERate(row);
    rate->setValue(3);
    rate->setEnabled(false);
    rate->setSize(size);
    row->addWidget(rate);
})CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EInputTag")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tags = new EInputTag(preview);
            tags->setMaximum(5);
            tags->setDelimiter(",");
            tags->setClearable(true);
            tags->setValues({"Qt", "QML", "Desktop"});
            auto *prefix = new EIcon(tags);
            prefix->setIconSource(int(EIcons::IconType::TAG));
            prefix->setIconSize(16);
            tags->setPrefixWidget(prefix);
            preview->addWidget(tags);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setMaximum(5);
tags->setDelimiter(",");
tags->setClearable(true);
tags->setValues({"Qt", "QML", "Desktop"});
auto *prefix = new EIcon(tags);
prefix->setIconSource(int(EIcons::IconType::TAG));
prefix->setIconSize(16);
tags->setPrefixWidget(prefix);
preview->addWidget(tags);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setMaximum(5);
tags->setDelimiter(",");
tags->setClearable(true);
tags->setValues({"Qt", "QML", "Desktop"});
auto *prefix = new EIcon(tags);
prefix->setIconSource(int(EIcons::IconType::TAG));
prefix->setIconSize(16);
tags->setPrefixWidget(prefix);
preview->addWidget(tags);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tags = new EInputTag(preview);
            tags->setMaximumWidth(520);
            tags->setMaximum(5);
            tags->setValues({"Qt", "QML"});
            tags->setPlaceholderText(tr("PressEnterToAdd"));
            preview->addWidget(tags);
            cases.append({tr("TagInput"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setMaximumWidth(520);
tags->setMaximum(5);
tags->setValues({"Qt", "QML"});
tags->setPlaceholderText(QStringLiteral("回车添加"));
preview->addWidget(tags);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setMaximumWidth(520);
tags->setMaximum(5);
tags->setValues({"Qt", "QML"});
tags->setPlaceholderText(QStringLiteral("Press Enter to add"));
preview->addWidget(tags);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tags = new EInputTag(preview);
            tags->setFixedWidth(480);
            tags->setMaximum(6);
            tags->setClearable(true);
            tags->setCollapseTags(true, 2);
            tags->setValues({"QML", "Qt", "C++", tr("Design")});
            preview->addWidget(tags);
            cases.append({tr("TagLimitsAndCollapse"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setFixedWidth(480);
tags->setMaximum(6);
tags->setClearable(true);
tags->setCollapseTags(true, 2);
tags->setValues({"QML", "Qt", "C++", QStringLiteral("设计")});
preview->addWidget(tags);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setFixedWidth(480);
tags->setMaximum(6);
tags->setClearable(true);
tags->setCollapseTags(true, 2);
tags->setValues({"QML", "Qt", "C++", QStringLiteral("Design")});
preview->addWidget(tags);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tags = new EInputTag(preview);
            tags->setFixedWidth(480);
            tags->setEnabled(false);
            tags->setClosable(false);
            tags->setValues({tr("Desktop"), tr("Web")});
            auto *prefix = new EIcon(tags);
            prefix->setIconSource(int(EIcons::IconType::TAG));
            prefix->setIconSize(16);
            tags->setPrefixWidget(prefix);
            preview->addWidget(tags);
            cases.append({tr("ReadOnlyTags"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setFixedWidth(480);
tags->setEnabled(false);
tags->setClosable(false);
tags->setValues({QStringLiteral("桌面端"), QStringLiteral("网页端")});
auto *prefix = new EIcon(tags);
prefix->setIconSource(int(EIcons::IconType::TAG));
prefix->setIconSize(16);
tags->setPrefixWidget(prefix);
preview->addWidget(tags);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setFixedWidth(480);
tags->setEnabled(false);
tags->setClosable(false);
tags->setValues({QStringLiteral("Desktop"), QStringLiteral("Web")});
auto *prefix = new EIcon(tags);
prefix->setIconSource(int(EIcons::IconType::TAG));
prefix->setIconSize(16);
tags->setPrefixWidget(prefix);
preview->addWidget(tags);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tags = new EInputTag(preview);
            tags->setFixedWidth(480);
            tags->setDelimiter(",");
            tags->setDraggable(true);
            tags->setValues({"QML", "Qt", "C++"});
            tags->setPlaceholderText(tr("TypeACommaToCompleteATag"));
            preview->addWidget(tags);
            cases.append({tr("DelimiterAndSorting"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setFixedWidth(480);
tags->setDelimiter(",");
tags->setDraggable(true);
tags->setValues({"QML", "Qt", "C++"});
tags->setPlaceholderText(QStringLiteral("输入逗号完成标签"));
preview->addWidget(tags);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tags = new EInputTag(preview);
tags->setFixedWidth(480);
tags->setDelimiter(",");
tags->setDraggable(true);
tags->setValues({"QML", "Qt", "C++"});
tags->setPlaceholderText(QStringLiteral("Type a comma to complete a tag"));
preview->addWidget(tags);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EInputOtp")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            auto *code    = new EInputOtp(preview);
            code->setLength(6);
            preview->addWidget(code);
            cases.append({tr("SixDigitVerificationCode"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *code = new EInputOtp(preview);
code->setLength(6);
preview->addWidget(code);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            for (int length : {4, 6, 8})
            {
                auto *code = new EInputOtp(preview);
                code->setLength(length);
                code->setSize(ESize::Small);
                preview->addWidget(code);
            }
            cases.append({tr("CodeLengths"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
for (int length : {4, 6, 8})
{
    auto *code = new EInputOtp(preview);
    code->setLength(length);
    code->setSize(ESize::Small);
    preview->addWidget(code);
}
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *code    = new EInputOtp(preview);
            code->setLength(6);
            code->setMasked(true);
            code->setNumericOnly(false);
            code->setValue("ABC123");
            preview->addWidget(code);
            cases.append({tr("MaskedAlphanumericCode"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *code = new EInputOtp(preview);
code->setLength(6);
code->setMasked(true);
code->setNumericOnly(false);
code->setValue("ABC123");
preview->addWidget(code);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *code    = new EInputOtp(preview);
            code->setLength(6);
            code->setValue("123456");
            code->setEnabled(false);
            preview->addWidget(code);
            cases.append({tr("DisabledCode"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *code = new EInputOtp(preview);
code->setLength(6);
code->setValue("123456");
code->setEnabled(false);
preview->addWidget(code);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setSpacing(16);
            auto *code = new EInputOtp(preview);
            code->setLength(4);
            preview->addWidget(code);
            auto *status = new EText(preview);
            preview->addWidget(status);
            const auto refresh = [code, status, chinese]
            {
                status->setText(code->value().size() == code->length()
                                    ? (chinese ? QStringLiteral("输入完成：") : QString("Input complete: ")) +
                                          code->value()
                                    : (chinese ? QStringLiteral("等待完整验证码")
                                               : QString("Waiting for the complete verification code")));
            };
            QObject::connect(code, &EInputOtp::valueChanged, status, refresh);
            refresh();
            cases.append({tr("CodeCompletion"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setSpacing(16);
auto *code = new EInputOtp(preview);
code->setLength(4);
preview->addWidget(code);
auto *status = new EText(preview);
preview->addWidget(status);
const auto refresh = [code, status, chinese]
{
    status->setText(code->value().size() == code->length() ? (chinese ? QStringLiteral("输入完成：") : QString("Input complete: ")) + code->value() : (chinese ? QStringLiteral("等待完整验证码") : QString("Waiting for the complete verification code")));
};
QObject::connect(code, &EInputOtp::valueChanged, status, refresh);
refresh();
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EInputGroup")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *group = new EInputGroup(preview);
            group->setFixedWidth(480);
            preview->addWidget(group);
            auto *input = new EInput(group);
            input->setPlaceholderText(chinese ? QStringLiteral("搜索") : QString("Search"));
            auto *search = new EButton(chinese ? QStringLiteral("搜索") : QString("Search"), group);
            group->addWidget(input, 1);
            group->addWidget(search);
            QObject::connect(
                search,
                &EButton::clicked,
                input,
                [input, chinese]
                { input->setPlaceholderText(chinese ? QStringLiteral("已执行搜索") : QString("Search requested")); });
            cases.append(
                {tr("PrimeInputGroupCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*group=new EInputGroup(preview);group->setFixedWidth(480);preview->addWidget(group);\nauto "
                     "*input=new EInput(group);input->setPlaceholderText(chinese ? QStringLiteral(\"搜索\") : "
                     "QString(\"Search\"));auto *search=new EButton(chinese ? QStringLiteral(\"搜索\") : "
                     "QString(\"Search\"),group);group->addWidget(input,1);group->addWidget(search);QObject::connect("
                     "search,&EButton::clicked,input,[input,chinese]{input->setPlaceholderText(chinese ? "
                     "QStringLiteral(\"已执行搜索\") : QString(\"Search requested\"));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *group = new EInputGroup(preview);
            group->setFixedWidth(480);
            preview->addWidget(group);
            auto *scheme = new ESelect(group);
            scheme->setOptions({"https://", "http://"});
            scheme->selectValue("https://");
            scheme->setFixedWidth(120);
            auto *input = new EInput(group);
            input->setText("example.com");
            group->addWidget(scheme);
            group->addWidget(input, 1);
            cases.append(
                {tr("PrimeInputGroupCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*group=new EInputGroup(preview);group->setFixedWidth(480);preview->addWidget(group);\nauto "
                     "*scheme=new "
                     "ESelect(group);scheme->setOptions({\"https://\",\"http://\"});scheme->selectValue(\"https://"
                     "\");scheme->setFixedWidth(120);auto *input=new "
                     "EInput(group);input->setText(\"example.com\");group->addWidget(scheme);group->addWidget(input,1)"
                     ";")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *group = new EInputGroup(preview);
            group->setFixedWidth(480);
            preview->addWidget(group);
            auto *icon = new EButton(group);
            icon->setIconSource(int(EIcons::IconType::MAGNIFIER));
            icon->setEnabled(false);
            group->addWidget(icon);
            group->addWidget(new EInput(group), 1);
            cases.append(
                {tr("PrimeInputGroupCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*group=new EInputGroup(preview);group->setFixedWidth(480);preview->addWidget(group);\nauto "
                     "*icon=new "
                     "EButton(group);icon->setIconSource(int(EIcons::IconType::MAGNIFIER));icon->setEnabled(false);"
                     "group->addWidget(icon);group->addWidget(new EInput(group),1);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMaximumWidth(480);
            auto *group = new EInputGroup(preview);
            auto *first = new EInput(group);
            auto *last  = new EInput(group);
            first->setPlaceholderText("First");
            last->setPlaceholderText(EConfigProvider::textFor(preview, "DemoLast"));
            group->addWidget(first, first->sizeHint().width());
            group->addWidget(last, last->sizeHint().width());
            preview->addWidget(group);
            cases.append(
                {tr("PrimeInputGroupCase4"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setMaximumWidth(480);
auto *group = new EInputGroup(preview);
auto *first = new EInput(group);
auto *last  = new EInput(group);
first->setPlaceholderText("First");
last->setPlaceholderText(EConfigProvider::textFor(preview, "DemoLast"));
group->addWidget(first, first->sizeHint().width());
group->addWidget(last, last->sizeHint().width());
preview->addWidget(group);)CPP")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *group = new EInputGroup(preview);
            group->setFixedWidth(480);
            preview->addWidget(group);
            auto *input = new EInput(group);
            input->setText("100");
            auto *currency = new EButton("USD", group);
            currency->setEnabled(false);
            group->addWidget(input, 1);
            group->addWidget(currency);
            cases.append(
                {tr("PrimeInputGroupCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*group=new EInputGroup(preview);group->setFixedWidth(480);preview->addWidget(group);\nauto "
                     "*input=new EInput(group);input->setText(\"100\");auto *currency=new "
                     "EButton(\"USD\",group);currency->setEnabled(false);group->addWidget(input,1);group->addWidget("
                     "currency);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMaximumWidth(480);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSpacing(12);
            row->setWrap(false);
            row->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            const auto addLabel = [row](const QString &text)
            {
                auto *label = new EText(text, row);
                label->setContentsMargins(0, 0, 0, label->sizeHint().height() % 2);
                row->addWidget(label);
            };
            addLabel(EConfigProvider::textFor(preview, "PrimeInputGroupSpacing"));
            auto *gap = new ESpinBox(row);
            gap->setObjectName("inputGroupSpacingControl");
            gap->setEditable(true);
            gap->setRange(0, 48);
            gap->setSingleStep(4);
            gap->setValue(16);
            row->addWidget(gap);
            addLabel("px");
            preview->addWidget(row);
            auto *group = new EInputGroup(preview);
            auto *first = new EInput(group);
            auto *last  = new EInput(group);
            first->setPlaceholderText("First");
            last->setPlaceholderText(EConfigProvider::textFor(preview, "DemoLast"));
            group->addWidget(first, first->sizeHint().width());
            group->addWidget(last, last->sizeHint().width());
            preview->addWidget(group);
            group->setObjectName("customSpacingInputGroup");
            group->setSpacing(int(gap->value()));
            QObject::connect(gap,
                             QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                             group,
                             [group](double value) { group->setSpacing(int(value)); });
            cases.append(
                {tr("PrimeInputGroupCase6"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setMaximumWidth(480);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSpacing(12);
row->setWrap(false);
row->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
const auto addLabel = [row](const QString &text)
{
    auto *label = new EText(text, row);
    label->setContentsMargins(0, 0, 0, label->sizeHint().height() % 2);
    row->addWidget(label);
};
addLabel(EConfigProvider::textFor(preview, "PrimeInputGroupSpacing"));
auto *gap = new ESpinBox(row);
gap->setObjectName("inputGroupSpacingControl");
gap->setEditable(true);
gap->setRange(0, 48);
gap->setSingleStep(4);
gap->setValue(16);
row->addWidget(gap);
addLabel("px");
preview->addWidget(row);
auto *group = new EInputGroup(preview);
auto *first = new EInput(group);
auto *last  = new EInput(group);
first->setPlaceholderText("First");
last->setPlaceholderText(EConfigProvider::textFor(preview, "DemoLast"));
group->addWidget(first, first->sizeHint().width());
group->addWidget(last, last->sizeHint().width());
preview->addWidget(group);
group->setObjectName("customSpacingInputGroup");
group->setSpacing(int(gap->value()));
QObject::connect(gap,
                 QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                 group,
                 [group](double value) { group->setSpacing(int(value)); });)CPP")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ETextArea")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *area = new ETextArea(preview);
            area->setMaximumWidth(560);
            area->setMaximumLength(120);
            area->setResizeMode("vertical");
            area->setShowWordLimit(true);
            area->setAutosize(3, 6);
            area->setPlaceholderText(tr("TypeMultipleLinesDragTheLowerRightCorner2"));
            preview->addWidget(area);
            cases.append({tr("MultilineInputWordCountAndAutosize"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *area = new ETextArea(preview);
area->setMaximumWidth(560);
area->setMaximumLength(120);
area->setResizeMode("vertical");
area->setShowWordLimit(true);
area->setAutosize(3, 6);
area->setPlaceholderText(QStringLiteral("输入多行内容；右下角可调整高度"));
preview->addWidget(area);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *area = new ETextArea(preview);
area->setMaximumWidth(560);
area->setMaximumLength(120);
area->setResizeMode("vertical");
area->setShowWordLimit(true);
area->setAutosize(3, 6);
area->setPlaceholderText(QStringLiteral("Type multiple lines\n\n                drag the lower right corner to resize"));
preview->addWidget(area);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            auto *area = new ETextArea(preview);
            area->setMaximumWidth(520);
            area->setPlaceholderText(tr("EnterMultipleLines"));
            preview->addWidget(area);
            auto *fixed = new ETextArea(preview);
            fixed->setMaximumWidth(520);
            fixed->setAdaptiveHeight(false);
            fixed->setSize(ESize::Small);
            fixed->setFixedHeight(72);
            fixed->setPlainText(tr("FixedHeight"));
            preview->addWidget(fixed);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
auto *area = new ETextArea(preview);
area->setMaximumWidth(520);
area->setPlaceholderText(QStringLiteral("请输入多行内容"));
preview->addWidget(area);
auto *fixed = new ETextArea(preview);
fixed->setMaximumWidth(520);
fixed->setAdaptiveHeight(false);
fixed->setSize(ESize::Small);
fixed->setFixedHeight(72);
fixed->setPlainText(QStringLiteral("固定高度"));
preview->addWidget(fixed);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
auto *area = new ETextArea(preview);
area->setMaximumWidth(520);
area->setPlaceholderText(QStringLiteral("Enter multiple lines"));
preview->addWidget(area);
auto *fixed = new ETextArea(preview);
fixed->setMaximumWidth(520);
fixed->setAdaptiveHeight(false);
fixed->setSize(ESize::Small);
fixed->setFixedHeight(72);
fixed->setPlainText(QStringLiteral("Fixed height"));
preview->addWidget(fixed);)CPP"),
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
                auto *area = new ETextArea(row);
                area->setSize(size);
                area->setRows(3);
                area->setFixedWidth(220);
                area->setPlainText(tr("TwoLineSample"));
                row->addWidget(area);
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
    auto *area = new ETextArea(row);
    area->setSize(size);
    area->setRows(3);
    area->setFixedWidth(220);
    area->setPlainText(QStringLiteral("第一行\n第二行"));
    row->addWidget(area);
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
    auto *area = new ETextArea(row);
    area->setSize(size);
    area->setRows(3);
    area->setFixedWidth(220);
    area->setPlainText(QStringLiteral("First line\nSecond line"));
    row->addWidget(area);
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
                auto *area = new ETextArea(row);
                area->setRows(3);
                area->setFixedWidth(220);
                area->setReadOnly(i == 0);
                area->setEnabled(i == 0);
                area->setPlainText(tr("TwoLineSample"));
                row->addWidget(area);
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
    auto *area = new ETextArea(row);
    area->setRows(3);
    area->setFixedWidth(220);
    area->setReadOnly(i == 0);
    area->setEnabled(i == 0);
    area->setPlainText(QStringLiteral("第一行\n第二行"));
    row->addWidget(area);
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
    auto *area = new ETextArea(row);
    area->setRows(3);
    area->setFixedWidth(220);
    area->setReadOnly(i == 0);
    area->setEnabled(i == 0);
    area->setPlainText(QStringLiteral("First line\nSecond line"));
    row->addWidget(area);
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
                auto *area = new ETextArea(row);
                area->setRows(3);
                area->setFixedWidth(220);
                area->setPlainText(tr("TwoLineSample"));
                area->setValidationState(state);
                area->setValidationMessage(tr("ValidationMessage"));
                row->addWidget(area);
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
    auto *area = new ETextArea(row);
    area->setRows(3);
    area->setFixedWidth(220);
    area->setPlainText(QStringLiteral("第一行\n第二行"));
    area->setValidationState(state);
    area->setValidationMessage(QStringLiteral("校验信息"));
    row->addWidget(area);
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
    auto *area = new ETextArea(row);
    area->setRows(3);
    area->setFixedWidth(220);
    area->setPlainText(QStringLiteral("First line\nSecond line"));
    area->setValidationState(state);
    area->setValidationMessage(QStringLiteral("Validation message"));
    row->addWidget(area);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *area = new ETextArea(preview);
            area->setFixedWidth(480);
            area->setMaximumLength(80);
            area->setShowWordLimit(true);
            area->setAutosize(2, 5);
            area->setPlaceholderText(tr("UpTo80Characters"));
            preview->addWidget(area);
            cases.append({tr("WordCountAndAutosize"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *area = new ETextArea(preview);
area->setFixedWidth(480);
area->setMaximumLength(80);
area->setShowWordLimit(true);
area->setAutosize(2, 5);
area->setPlaceholderText(QStringLiteral("最多 80 个字符"));
preview->addWidget(area);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *area = new ETextArea(preview);
area->setFixedWidth(480);
area->setMaximumLength(80);
area->setShowWordLimit(true);
area->setAutosize(2, 5);
area->setPlaceholderText(QStringLiteral("Up to 80 characters"));
preview->addWidget(area);)CPP"),
                          preview});
        }
        return cases;
    }
    return {};
}
