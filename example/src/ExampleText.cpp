#include <QFile>
#include <QMetaEnum>
#include <QJsonObject>
#include <QFontDatabase>
#include <QJsonDocument>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

int componentIcon(const QString &name)
{
    static const auto icons = []
    {
        QFile file(QStringLiteral(":/example/icons.json"));
        if (!file.open(QIODevice::ReadOnly))
            qFatal("Cannot open Gallery icons");
        return QJsonDocument::fromJson(file.readAll()).object();
    }();
    return QMetaEnum::fromType<EIcons::IconType>().keyToValue(
        icons.value(name).toString("CODE").toLatin1().constData());
}

QString galleryText(const QString &key, bool chinese)
{
    static const auto translations = []
    {
        QFile file(QStringLiteral(":/example/text.json"));
        if (!file.open(QIODevice::ReadOnly))
            qFatal("Cannot open Gallery translations");
        return QJsonDocument::fromJson(file.readAll()).object();
    }();
    return translations.value(chinese ? "zh" : "en").toObject().value(key).toString(key);
}

QList<ExampleCase> textExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name == "ECopyableText")
    {
        const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
        const char *titles[]{
            "BasicUsage", "SelectableParagraphs", "CodeSelection", "CopyableIdentifier", "ContactSelection"};
        QList<ExampleCase> cases;
        for (int group = 0; group < 5; ++group)
        {
            auto *content = new EContainer(parent);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->setSpacing(16);
            auto *text = new ECopyableText(content);
            text->setWordWrapMode(QTextOption::WordWrap);
            text->setMaximumWidth(480);
            const QString value = group == 0   ? tr("DragToSelectAndCopyThisText")
                                  : group == 1 ? tr("SelectableCopyParagraph")
                                  : group == 2 ? QStringLiteral("import EUI 1.0\nEButton { text: \"Hello\" }")
                                  : group == 3 ? QStringLiteral("PROJECT-2026-001")
                                               : QStringLiteral("support@example.com");
            text->setText(value);
            auto literal = value;
            literal.replace('\\', "\\\\").replace('"', "\\\"").replace('\n', "\\n");
            QString code =
                "#include <EUI.h>\n\nauto *text = new EUI::ECopyableText(parent);\ntext->setMaximumWidth(480);\n"
                "text->setWordWrapMode(QTextOption::WordWrap);\n";
            code += QString("text->setText(QStringLiteral(\"%1\"));\n").arg(literal);
            if (group == 2)
            {
                auto font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
#if defined(Q_OS_WIN)
                font.setFamily(QStringLiteral("Consolas"));
#elif defined(Q_OS_MACOS)
                font.setFamily(QStringLiteral("Menlo"));
#endif
                font.setPixelSize(14);
                text->setFont(font);
                code = "#include <QFontDatabase>\n" + code +
                       "text->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));\n";
            }
            if (group == 3)
            {
                auto font = text->font();
                font.setPixelSize(18);
                text->setFont(font);
                text->setColor(QColor("#409eff"));
                code +=
                    "auto font = "
                    "text->font();\nfont.setPixelSize(18);\ntext->setFont(font);\ntext->setColor(QColor(\"#409eff\"));";
            }
            if (group == 4)
            {
                auto *description = new EText(tr("DragToSelectTextAndUseTheStandard"), content);
                description->setWordWrap(true);
                content->addWidget(description);
                auto font = text->font();
                font.setUnderline(true);
                text->setFont(font);
                code += "auto font = text->font();\nfont.setUnderline(true);\ntext->setFont(font);";
            }
            content->addWidget(text);
            if (group == 0)
            {
                content->setSpacing(10);
                auto *custom = new ECopyableText(content);
                custom->setText(tr("CustomColor"));
                custom->setColor(ETheme::instance()->primary());
                content->addWidget(custom);
                code +=
                    QString(
                        "\nauto *custom = new EUI::ECopyableText(parent);\ncustom->setText(QStringLiteral(\"%1\"));\n"
                        "custom->setColor(EUI::ETheme::instance()->primary());")
                        .arg(tr("CustomColor"));
            }
            cases.append({tr(titles[group]),
                          code,
                          content,
                          group == 0 ? tr("SelectableCopyableTextWithCustomizableColors") : QString(),
                          {},
                          group == 0});
        }
        return cases;
    }
    if (name != "EText" && name != "ETypography")
        return {};
    const auto tr     = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const auto column = [parent](int spacing)
    {
        auto *content = new EContainer(parent);
        content->contentLayout()->setContentsMargins(0, 0, 0, 0);
        content->setSpacing(spacing);
        content->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        return content;
    };
    const auto row = [parent]
    {
        auto *content = new ESpace(parent);
        content->setSpacing(16);
        content->contentLayout()->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        return content;
    };
    const auto label = [&tr](const char *key, int pixels, QFont::Weight weight, QWidget *host)
    {
        auto *text = new EText(tr(key), host);
        auto font  = text->font();
        font.setPixelSize(pixels);
        font.setWeight(weight);
        text->setFont(font);
        return text;
    };
    QList<ExampleCase> cases;
    if (name == "EText")
    {
        auto *specimen = column(16);
        specimen->setObjectName("galleryTextSpecimen");
        specimen->setProperty("gallerySpecimen", true);
        specimen->setMaximumWidth(720);
        specimen->contentLayout()->setContentsMargins(27, 23, 27, 23);
        auto *eyebrow = label("READINGTYPOGRAPHY", 13, QFont::Medium, specimen);
        eyebrow->setProperty("galleryAccent", true);
        auto font = eyebrow->font();
        font.setLetterSpacing(QFont::AbsoluteSpacing, .3);
        eyebrow->setFont(font);
        specimen->addWidget(eyebrow);
        auto *heading = label("MakeInformationEasyToRead", 26, QFont::Bold, specimen);
        heading->setObjectName("galleryTextHeading");
        heading->setProperty("galleryText", true);
        heading->setMaximumWidth(664);
        heading->setWordWrap(true);
        heading->setLineHeight(1.15);
        specimen->addWidget(heading);
        auto *body = label("ClearHierarchyMakesContentEasierToScanA", 14, QFont::Normal, specimen);
        body->setObjectName("galleryTextBody");
        body->setProperty("galleryText", true);
        body->setMaximumWidth(664);
        body->setWordWrap(true);
        body->setLineHeight(1.6);
        specimen->addWidget(body);
        auto *rule = new QFrame(specimen);
        rule->setObjectName("galleryRule");
        rule->setFixedHeight(1);
        specimen->addWidget(rule);
        auto *caption = label("UpdatedToday1MinRead", 12, QFont::Normal, specimen);
        caption->setProperty("galleryMuted", true);
        caption->setMaximumWidth(664);
        caption->setWordWrap(true);
        caption->setLineHeight(1.4);
        specimen->addWidget(caption);
        cases.append(
            {tr("BasicUsage"),
             QStringLiteral(
                 "auto *heading = new EText(QObject::tr(\"Make information easy to read\"), parent);\n"
                 "auto font = heading->font();\nfont.setPixelSize(26);\nfont.setBold(true);\nheading->setFont(font);\n"
                 "heading->setWordWrap(true);\nheading->setLineHeight(1.15);\n\n"
                 "auto *body = new EText(QObject::tr(\"Clear hierarchy makes content easier to scan.\"), parent);\n"
                 "body->setWordWrap(true);\nbody->setLineHeight(1.6);"),
             specimen});
        auto *limits = column(16);
        auto *single = new EText(tr("ALongTextThatExceedsTheContainerWidth"), limits);
        single->setMaximumWidth(480);
        single->setTruncated(true);
        limits->addWidget(single);
        auto *multiple = new EText(tr("MultilineTextCanBeLimitedToASet"), limits);
        multiple->setMaximumWidth(480);
        multiple->setLineClamp(2);
        multiple->setWordWrap(true);
        limits->addWidget(multiple);
        cases.append(
            {tr("TruncationAndLineLimits"),
             QStringLiteral(
                 "auto *single = new EText(QObject::tr(\"A long text that exceeds the container width...\"), parent);\n"
                 "single->setMaximumWidth(480);\nsingle->setTruncated(true);\n\n"
                 "auto *multiple = new EText(QObject::tr(\"Multiline text can be limited to a set number of "
                 "lines...\"), parent);\n"
                 "multiple->setMaximumWidth(480);\nmultiple->setLineClamp(2);"),
             limits});
        auto *sizes = row();
        for (auto size : {ESize::Small, ESize::Medium, ESize::Large})
        {
            auto *text = new EText(tr("QtQuickClearReading"), sizes);
            text->setSize(size);
            sizes->addWidget(text);
        }
        cases.append(
            {tr("TextSizes"),
             QStringLiteral(
                 "for (auto size : {ESize::Small, ESize::Medium, ESize::Large})\n{\n"
                 "    auto *text = new EText(QObject::tr(\"Clear reading\"), parent);\n    text->setSize(size);\n}"),
             sizes});
        auto *semantic = row();
        for (const auto *type : {"primary", "success", "warning", "danger", "info"})
        {
            auto *text = new EText(tr("StatusInformation"), semantic);
            text->setType(QLatin1String(type));
            semantic->addWidget(text);
        }
        cases.append(
            {tr("SemanticText"),
             QStringLiteral(
                 "auto *text = new EText(QObject::tr(\"Status information\"), parent);\ntext->setType(\"success\");"),
             semantic});
        auto *rich = new EText(tr("BTitleBIDescriptionIBrQt"), parent);
        rich->setMaximumWidth(480);
        rich->setWordWrap(true);
        rich->setTextFormat(Qt::RichText);
        cases.append({tr("RichText"),
                      QStringLiteral(
                          "auto *text = new EText(QObject::tr(\"<b>Title</b> <i>Description</i><br/>Qt Quick &amp; "
                          "QML\"), parent);\n"
                          "text->setWordWrap(true);\ntext->setTextFormat(Qt::RichText);\ntext->setMaximumWidth(480);"),
                      rich});
        return cases;
    }
    auto *headings          = column(20);
    const QStringList texts = {
        tr("HeadingOne"), tr("HeadingTwo"), tr("HeadingThree"), tr("BodyTextUsesTheProjectFontConsistent")};
    for (int i = 0; i < texts.size(); ++i)
    {
        auto *text = new ETypography(headings);
        text->setLevel(i < 3 ? i + 1 : 0);
        text->setText(texts[i]);
        headings->addWidget(text);
    }
    cases.append(
        {tr("BasicUsage"),
         QStringLiteral(
             "auto *heading = new "
             "ETypography(parent);\nheading->setLevel(1);\nheading->setText(QObject::tr(\"Heading one\"));\n\n"
             "auto *body = new ETypography(parent);\nbody->setText(QObject::tr(\"Body text uses the project font, "
             "consistent with the controls.\"));"),
         headings});
    auto *hierarchy = row();
    for (int level = 1; level <= 6; ++level)
    {
        auto *text = new ETypography(hierarchy);
        text->setLevel(level);
        text->setText(tr("Title"));
        hierarchy->addWidget(text);
    }
    cases.append(
        {tr("HeadingHierarchy"),
         QStringLiteral("for (int level = 1; level <= 6; ++level)\n{\n    auto *text = new ETypography(parent);\n"
                        "    text->setLevel(level);\n    text->setText(QObject::tr(\"Title\"));\n}"),
         hierarchy});
    auto *paragraph = new ETypography(parent);
    paragraph->setMaximumWidth(480);
    paragraph->setLineHeight(1.65);
    paragraph->setText(tr("GiveComponentsAClearReadingHierarchyComfortableLine"));
    cases.append(
        {tr("ParagraphSpacing"),
         QStringLiteral("auto *paragraph = new ETypography(parent);\nparagraph->setMaximumWidth(480);\n"
                        "paragraph->setLineHeight(1.65);\nparagraph->setText(QObject::tr(\"Give components a clear "
                        "reading hierarchy...\"));"),
         paragraph});
    auto *details = column(16);
    auto *title   = new ETypography(details);
    title->setLevel(3);
    title->setText(tr("ProjectDetails"));
    details->addWidget(title);
    auto *caption = new ETypography(details);
    caption->setMaximumWidth(480);
    caption->setText(tr("UpdatedTodayStatusPublished"));
    caption->setProperty("gallerySecondary", true);
    details->addWidget(caption);
    cases.append({tr("HeadingAndCaption"),
                  QStringLiteral(
                      "auto *title = new "
                      "ETypography(parent);\ntitle->setLevel(3);\ntitle->setText(QObject::tr(\"Project details\"));\n\n"
                      "auto *caption = new ETypography(parent);\ncaption->setText(QObject::tr(\"Updated today · "
                      "Status: Published\"));"),
                  details});
    auto *mixed = new ETypography(parent);
    mixed->setLevel(2);
    mixed->setMaximumWidth(480);
    mixed->setText(tr("EUIDesignSystemCrossPlatformComponentPlayground"));
    cases.append(
        {tr("MixedLanguageHeading"),
         QStringLiteral("auto *title = new ETypography(parent);\ntitle->setLevel(2);\ntitle->setMaximumWidth(480);\n"
                        "title->setText(QObject::tr(\"EUI Design System · Cross-platform component playground\"));"),
         mixed});
    return cases;
}
