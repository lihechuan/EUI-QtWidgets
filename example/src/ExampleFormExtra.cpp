#include <QTextCursor>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> formExtraExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ECaptcha")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *captcha = new ECaptcha(preview);
            preview->addWidget(captcha);
            preview->addWidget(new EText(
                chinese ? QStringLiteral("点击验证码可刷新") : QString("Click the code to refresh"), preview));
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *captcha = new "
                     "ECaptcha(preview);\npreview->addWidget(captcha);\npreview->addWidget(new EText(chinese ? "
                     "QStringLiteral(\"点击验证码可刷新\") : QString(\"Click the code to refresh\"),preview));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *row = new ESpace(preview);
            for (int length : {3, 4, 6, 8})
            {
                auto *captcha = new ECaptcha(row);
                captcha->setLength(length);
                row->addWidget(captcha);
            }
            preview->addWidget(row);
            cases.append(
                {tr("CaptchaLengths"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *row = new ESpace(preview);\nfor (int "
                     "length : {3,4,6,8}) {auto *captcha=new "
                     "ECaptcha(row);captcha->setLength(length);row->addWidget(captcha);}\npreview->addWidget(row);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *captcha = new ECaptcha(preview);
            preview->addWidget(captcha);
            captcha->setColor(QColor("#409eff"));
            captcha->setBackgroundColor(QColor("#ecf5ff"));
            auto *other = new ECaptcha(preview);
            other->setColor(QColor("#f56c6c"));
            other->setBackgroundColor(QColor("#fef0f0"));
            preview->addWidget(other);
            cases.append({tr("CaptchaColors"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *captcha = new "
                              "ECaptcha(preview);\npreview->addWidget(captcha);\ncaptcha->setColor(QColor(\"#409eff\"))"
                              ";\ncaptcha->setBackgroundColor(QColor(\"#ecf5ff\"));\nauto *other = new "
                              "ECaptcha(preview);\nother->setColor(QColor(\"#f56c6c\"));\nother->setBackgroundColor("
                              "QColor(\"#fef0f0\"));\npreview->addWidget(other);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *captcha = new ECaptcha(preview);
            preview->addWidget(captcha);
            auto *refresh = new EButton(chinese ? QStringLiteral("刷新验证码") : QString("Refresh code"), preview);
            QObject::connect(refresh, &EButton::clicked, captcha, &ECaptcha::refresh);
            preview->addWidget(refresh);
            cases.append({tr("ManualRefresh"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *captcha = new "
                              "ECaptcha(preview);\npreview->addWidget(captcha);\nauto *refresh = new EButton(chinese ? "
                              "QStringLiteral(\"刷新验证码\") : QString(\"Refresh "
                              "code\"),preview);\nQObject::connect(refresh,&EButton::clicked,captcha,&ECaptcha::"
                              "refresh);\npreview->addWidget(refresh);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *captcha = new ECaptcha(preview);
            preview->addWidget(captcha);
            auto *input = new EInput(preview);
            input->setPlaceholderText(chinese ? QStringLiteral("输入验证码，不区分大小写")
                                              : QString("Enter the code, case insensitive"));
            auto *verify = new EButton(chinese ? QStringLiteral("验证") : QString("Verify"), preview);
            auto *status = new EText(preview);
            QObject::connect(verify,
                             &EButton::clicked,
                             status,
                             [captcha, input, status, chinese]
                             {
                                 status->setText(
                                     captcha->verify(input->text())
                                         ? (chinese ? QStringLiteral("验证通过") : QString("Valid code"))
                                         : (chinese ? QStringLiteral("验证码不匹配") : QString("Code does not match")));
                             });
            preview->addWidget(input);
            preview->addWidget(verify);
            preview->addWidget(status);
            cases.append(
                {tr("CaptchaValidation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *captcha = new "
                     "ECaptcha(preview);\npreview->addWidget(captcha);\nauto *input = new "
                     "EInput(preview);\ninput->setPlaceholderText(chinese ? "
                     "QStringLiteral(\"输入验证码，不区分大小写\") : QString(\"Enter the code, case "
                     "insensitive\"));\nauto *verify = new EButton(chinese ? QStringLiteral(\"验证\") : "
                     "QString(\"Verify\"),preview);\nauto *status = new "
                     "EText(preview);\nQObject::connect(verify,&EButton::clicked,status,[captcha,input,status,chinese] "
                     "{status->setText(captcha->verify(input->text()) ? (chinese ? QStringLiteral(\"验证通过\") : "
                     "QString(\"Valid code\")) : (chinese ? QStringLiteral(\"验证码不匹配\") : QString(\"Code does not "
                     "match\")));});\npreview->addWidget(input);preview->addWidget(verify);preview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EShortcutPicker")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *picker = new EShortcutPicker(preview);
            picker->setFixedWidth(360);
            picker->setSequence("Ctrl+Shift+P");
            preview->addWidget(picker);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(360);
picker->setSequence("Ctrl+Shift+P");
preview->addWidget(picker);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(360);
picker->setSequence("Ctrl+Shift+P");
preview->addWidget(picker);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *picker = new EShortcutPicker(preview);
            picker->setFixedWidth(480);
            picker->setSequence("Ctrl+Shift+S");
            preview->addWidget(picker);
            cases.append({tr("DefaultShortcut"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
picker->setSequence("Ctrl+Shift+S");
preview->addWidget(picker);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
picker->setSequence("Ctrl+Shift+S");
preview->addWidget(picker);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *picker = new EShortcutPicker(preview);
            picker->setFixedWidth(480);
            preview->addWidget(picker);
            auto *status      = new EText(preview);
            const auto update = [picker, status, empty = tr("ClickToRecordAShortcut")]
            { status->setText(picker->sequence().isEmpty() ? empty : picker->sequence()); };
            QObject::connect(picker, &EShortcutPicker::sequenceChanged, status, update);
            update();
            preview->addWidget(status);
            cases.append({tr("ShortcutBinding"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
preview->addWidget(picker);
auto *status = new EText(preview);
const auto update = [picker, status, empty = QStringLiteral("点击后录入快捷键")]
{
    status->setText(picker->sequence().isEmpty() ? empty : picker->sequence());
};
QObject::connect(picker, &EShortcutPicker::sequenceChanged, status, update);
update();
preview->addWidget(status);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
preview->addWidget(picker);
auto *status = new EText(preview);
const auto update = [picker, status, empty = QStringLiteral("Click to record a shortcut")]
{
    status->setText(picker->sequence().isEmpty() ? empty : picker->sequence());
};
QObject::connect(picker, &EShortcutPicker::sequenceChanged, status, update);
update();
preview->addWidget(status);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *picker = new EShortcutPicker(preview);
            picker->setFixedWidth(480);
            picker->setEnabled(false);
            picker->setSequence("Alt+F4");
            preview->addWidget(picker);
            cases.append({tr("DisabledPicker"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
picker->setEnabled(false);
picker->setSequence("Alt+F4");
preview->addWidget(picker);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
picker->setEnabled(false);
picker->setSequence("Alt+F4");
preview->addWidget(picker);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *picker = new EShortcutPicker(preview);
            picker->setFixedWidth(480);
            picker->setSequence("Ctrl+K");
            preview->addWidget(picker);
            auto *clear = new EButton(tr("ClearShortcut"), preview);
            QObject::connect(clear, &EButton::clicked, picker, &EShortcutPicker::clear);
            preview->addWidget(clear);
            cases.append({tr("ClearAndRecord"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
picker->setSequence("Ctrl+K");
preview->addWidget(picker);
auto *clear = new EButton(QStringLiteral("清除快捷键"), preview);
QObject::connect(clear, &EButton::clicked, picker, &EShortcutPicker::clear);
preview->addWidget(clear);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *picker = new EShortcutPicker(preview);
picker->setFixedWidth(480);
picker->setSequence("Ctrl+K");
preview->addWidget(picker);
auto *clear = new EButton(QStringLiteral("Clear shortcut"), preview);
QObject::connect(clear, &EButton::clicked, picker, &EShortcutPicker::clear);
preview->addWidget(clear);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EKnob")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *knob = new EKnob(preview);
            knob->setFixedSize(120, 120);
            knob->setNumberValue(65);
            preview->addWidget(knob);
            cases.append({tr("PrimeKnobCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(65);
preview->addWidget(knob);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(65);
preview->addWidget(knob);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *knob = new EKnob(preview);
            knob->setFixedSize(120, 120);
            knob->setNumberRange(-20, 20);
            knob->setNumberStep(5);
            knob->setNumberValue(10);
            preview->addWidget(knob);
            cases.append({tr("PrimeKnobCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberRange(-20, 20);
knob->setNumberStep(5);
knob->setNumberValue(10);
preview->addWidget(knob);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberRange(-20, 20);
knob->setNumberStep(5);
knob->setNumberValue(10);
preview->addWidget(knob);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *knob = new EKnob(preview);
            knob->setFixedSize(120, 120);
            knob->setNumberValue(40);
            knob->setSuffix("%");
            preview->addWidget(knob);
            cases.append({tr("PrimeKnobCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(40);
knob->setSuffix("%");
preview->addWidget(knob);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(40);
knob->setSuffix("%");
preview->addWidget(knob);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *knob = new EKnob(preview);
            knob->setFixedSize(120, 120);
            knob->setNumberValue(75);
            knob->setStrokeWidth(16);
            knob->setColor(QColor("#67c23a"));
            preview->addWidget(knob);
            cases.append({tr("PrimeKnobCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(75);
knob->setStrokeWidth(16);
knob->setColor(QColor("#67c23a"));
preview->addWidget(knob);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(75);
knob->setStrokeWidth(16);
knob->setColor(QColor("#67c23a"));
preview->addWidget(knob);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *knob = new EKnob(preview);
            knob->setFixedSize(120, 120);
            knob->setNumberValue(80);
            knob->setReadOnly(true);
            preview->addWidget(knob);
            cases.append({tr("PrimeKnobCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(80);
knob->setReadOnly(true);
preview->addWidget(knob);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *knob = new EKnob(preview);
knob->setFixedSize(120, 120);
knob->setNumberValue(80);
knob->setReadOnly(true);
preview->addWidget(knob);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ETextEditor")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *rich = new ETextEditor(preview);
            rich->setMinimumSize(480, 260);
            preview->addWidget(rich);
            rich->setPlaceholderText(chinese ? QStringLiteral("开始编写富文本…") : QString("Start writing rich text…"));
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *rich = new "
                              "ETextEditor(preview);\nrich->setMinimumSize(480,260);\npreview->addWidget(rich);\nrich->"
                              "setPlaceholderText(chinese ? QStringLiteral(\"开始编写富文本…\") : QString(\"Start "
                              "writing rich text…\"));")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *rich = new ETextEditor(preview);
            rich->setMinimumSize(480, 260);
            preview->addWidget(rich);
            rich->setHtml("<p>Qt Widgets rich text</p>");
            auto cursor = rich->editor()->textCursor();
            cursor.setPosition(0);
            cursor.setPosition(10, QTextCursor::KeepAnchor);
            rich->editor()->setTextCursor(cursor);
            rich->applyFormat("bold", true);
            rich->applyFormat("italic", true);
            rich->applyFormat("color", QColor("#409eff"));
            rich->applyFormat("size", 16);
            rich->applyFormat("link", "https://www.qt.io");
            cases.append({tr("CharacterFormattingAndLinks"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *rich = new "
                              "ETextEditor(preview);\nrich->setMinimumSize(480,260);\npreview->addWidget(rich);\nrich->"
                              "setHtml(\"<p>Qt Widgets rich text</p>\");\nauto cursor = "
                              "rich->editor()->textCursor();cursor.setPosition(0);cursor.setPosition(10,QTextCursor::"
                              "KeepAnchor);rich->editor()->setTextCursor(cursor);\nrich->applyFormat(\"bold\",true);"
                              "rich->applyFormat(\"italic\",true);rich->applyFormat(\"color\",QColor(\"#409eff\"));"
                              "rich->applyFormat(\"size\",16);\nrich->applyFormat(\"link\",\"https://www.qt.io\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *rich = new ETextEditor(preview);
            rich->setMinimumSize(480, 260);
            preview->addWidget(rich);
            rich->setHtml("<p>Qt Widgets</p><p>C++</p><p>EUI</p>");
            rich->editor()->selectAll();
            rich->applyFormat("list", "ordered");
            rich->applyFormat("align", int(Qt::AlignLeft));
            auto cursor = rich->editor()->textCursor();
            cursor.clearSelection();
            rich->editor()->setTextCursor(cursor);
            cases.append({tr("ListsAndAlignment"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *rich = new "
                              "ETextEditor(preview);\nrich->setMinimumSize(480,260);\npreview->addWidget(rich);\nrich->"
                              "setHtml(\"<p>Qt "
                              "Widgets</p><p>C++</p><p>EUI</"
                              "p>\");\nrich->editor()->selectAll();rich->applyFormat(\"list\",\"ordered\");rich->"
                              "applyFormat(\"align\",int(Qt::AlignLeft));\nauto "
                              "cursor=rich->editor()->textCursor();cursor.clearSelection();rich->editor()->"
                              "setTextCursor(cursor);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *rich = new ETextEditor(preview);
            rich->setMinimumSize(480, 260);
            preview->addWidget(rich);
            rich->setHtml("<h3>EUI</h3><p>Native rich text, read only.</p>");
            rich->setReadOnly(true);
            cases.append({tr("ReadonlyAndDisabled"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *rich = new "
                              "ETextEditor(preview);\nrich->setMinimumSize(480,260);\npreview->addWidget(rich);\nrich->"
                              "setHtml(\"<h3>EUI</h3><p>Native rich text, read only.</p>\");\nrich->setReadOnly(true);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *rich = new ETextEditor(preview);
            rich->setMinimumSize(480, 260);
            preview->addWidget(rich);
            rich->setShowToolbar(false);
            rich->setHtml("<p>Write <b>rich text</b> without the toolbar.</p>");
            auto *undo = new EButton(chinese ? QStringLiteral("撤销") : QString("Undo"), preview);
            auto *redo = new EButton(chinese ? QStringLiteral("重做") : QString("Redo"), preview);
            QObject::connect(undo, &EButton::clicked, rich, &ETextEditor::undo);
            QObject::connect(redo, &EButton::clicked, rich, &ETextEditor::redo);
            preview->addWidget(undo);
            preview->addWidget(redo);
            cases.append(
                {tr("EditorWithoutToolbar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTextCursor>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *rich = new "
                     "ETextEditor(preview);\nrich->setMinimumSize(480,260);\npreview->addWidget(rich);\nrich->"
                     "setShowToolbar(false);\nrich->setHtml(\"<p>Write <b>rich text</b> without the "
                     "toolbar.</p>\");\nauto *undo = new EButton(chinese ? QStringLiteral(\"撤销\") : "
                     "QString(\"Undo\"),preview);\nauto *redo = new EButton(chinese ? QStringLiteral(\"重做\") : "
                     "QString(\"Redo\"),preview);\nQObject::connect(undo,&EButton::clicked,rich,&ETextEditor::undo);"
                     "QObject::connect(redo,&EButton::clicked,rich,&ETextEditor::redo);\npreview->addWidget(undo);"
                     "preview->addWidget(redo);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
