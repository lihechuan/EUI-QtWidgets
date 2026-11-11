#include <QTimer>
#include <QScrollBar>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> effectExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EDivider")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(22);
            auto *plain = new EDivider(preview);
            preview->addWidget(plain);
            auto *label = new EDivider(preview);
            label->setText(tr("DividerLabel"));
            preview->addWidget(label);
            auto *left = new EDivider(preview);
            left->setText(tr("VerticalDivider"));
            left->setContentPosition(Qt::AlignLeft);
            left->setColor(QColor("#67c23a"));
            preview->addWidget(left);
            auto *row = new ESpace(preview);
            row->setSize(24);
            row->setFixedHeight(84);
            row->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            preview->addWidget(row);
            auto *before = new EText(tr("LeftLabel"), row);
            before->setColor(ETheme::instance()->text());
before->setFixedHeight(84);
before->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            row->addWidget(before);
            auto *vertical = new EDivider(row);
            vertical->setVertical(true);
            vertical->setLineWidth(2);
            vertical->setVerticalHeight(84);
            vertical->setColor(QColor("#e6a23c"));
            row->addWidget(vertical);
            auto *after = new EText(tr("RightLabel"), row);
            after->setColor(ETheme::instance()->text());
after->setFixedHeight(84);
after->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            row->addWidget(after);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(22);
auto *plain = new EDivider(preview);
preview->addWidget(plain);
auto *label = new EDivider(preview);
label->setText(QStringLiteral("居中标题"));
preview->addWidget(label);
auto *left = new EDivider(preview);
left->setText(QStringLiteral("左侧标题"));
left->setContentPosition(Qt::AlignLeft);
left->setColor(QColor("#67c23a"));
preview->addWidget(left);
auto *row = new ESpace(preview);
row->setSize(24);
row->setFixedHeight(84);
row->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
preview->addWidget(row);
auto *before = new EText(QStringLiteral("左侧内容"), row);
before->setColor(ETheme::instance()->text());
before->setFixedHeight(84);
before->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
row->addWidget(before);
auto *vertical = new EDivider(row);
vertical->setVertical(true);
vertical->setLineWidth(2);
vertical->setVerticalHeight(84);
vertical->setColor(QColor("#e6a23c"));
row->addWidget(vertical);
auto *after = new EText(QStringLiteral("右侧内容"), row);
after->setColor(ETheme::instance()->text());
after->setFixedHeight(84);
after->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
row->addWidget(after);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(22);
auto *plain = new EDivider(preview);
preview->addWidget(plain);
auto *label = new EDivider(preview);
label->setText(QStringLiteral("Divider label"));
preview->addWidget(label);
auto *left = new EDivider(preview);
left->setText(QStringLiteral("Vertical divider"));
left->setContentPosition(Qt::AlignLeft);
left->setColor(QColor("#67c23a"));
preview->addWidget(left);
auto *row = new ESpace(preview);
row->setSize(24);
row->setFixedHeight(84);
row->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
preview->addWidget(row);
auto *before = new EText(QStringLiteral("Left label"), row);
before->setColor(ETheme::instance()->text());
before->setFixedHeight(84);
before->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
row->addWidget(before);
auto *vertical = new EDivider(row);
vertical->setVertical(true);
vertical->setLineWidth(2);
vertical->setVerticalHeight(84);
vertical->setColor(QColor("#e6a23c"));
row->addWidget(vertical);
auto *after = new EText(QStringLiteral("Right label"), row);
after->setColor(ETheme::instance()->text());
after->setFixedHeight(84);
after->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
row->addWidget(after);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(16);
            row->setWrap(true);
            row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            preview->addWidget(row);
            for (const auto position : {Qt::AlignLeft, Qt::AlignHCenter, Qt::AlignRight})
            {
                auto *divider = new EDivider(row);
                divider->setFixedWidth(240);
                divider->setText(tr("Group"));
                divider->setContentPosition(position);
                row->addWidget(divider);
            }
            cases.append({tr("DividerLabels"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
preview->addWidget(row);
for (const auto position : {Qt::AlignLeft, Qt::AlignHCenter, Qt::AlignRight})
{
    auto *divider = new EDivider(row);
    divider->setFixedWidth(240);
    divider->setText(QStringLiteral("分组"));
    divider->setContentPosition(position);
    row->addWidget(divider);
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
preview->addWidget(row);
for (const auto position : {Qt::AlignLeft, Qt::AlignHCenter, Qt::AlignRight})
{
    auto *divider = new EDivider(row);
    divider->setFixedWidth(240);
    divider->setText(QStringLiteral("Group"));
    divider->setContentPosition(position);
    row->addWidget(divider);
})CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(16);
            row->setWrap(true);
            row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            preview->addWidget(row);
            for (const auto &pattern : QStringList{"solid", "dashed", "dotted"})
            {
                auto *divider = new EDivider(row);
                divider->setFixedWidth(240);
                divider->setLineWidth(2);
                divider->setColor(QColor("#409eff"));
                divider->setBorderStyle(pattern);
                row->addWidget(divider);
            }
            cases.append({tr("DividerPatterns"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
preview->addWidget(row);
for (const auto &pattern : QStringList{"solid", "dashed", "dotted"})
{
    auto *divider = new EDivider(row);
    divider->setFixedWidth(240);
    divider->setLineWidth(2);
    divider->setColor(QColor("#409eff"));
    divider->setBorderStyle(pattern);
    row->addWidget(divider);
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
preview->addWidget(row);
for (const auto &pattern : QStringList{"solid", "dashed", "dotted"})
{
    auto *divider = new EDivider(row);
    divider->setFixedWidth(240);
    divider->setLineWidth(2);
    divider->setColor(QColor("#409eff"));
    divider->setBorderStyle(pattern);
    row->addWidget(divider);
})CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(16);
            row->setWrap(true);
            row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            preview->addWidget(row);
            const QStringList labels{tr("Design"), tr("Engineering"), tr("Publish")};
            for (int i = 0; i < labels.size(); ++i)
            {
                if (i > 0)
                {
                    auto *divider = new EDivider(row);
                    divider->setVertical(true);
                    divider->setVerticalHeight(24);
                    row->addWidget(divider);
                }
                row->addWidget(new EText(labels[i], row));
            }
            cases.append({tr("VerticalDivider2"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
preview->addWidget(row);
const QStringList labels{QStringLiteral("设计"), QStringLiteral("开发"), QStringLiteral("发布")};
for (int i = 0; i < labels.size(); ++i)
{
    if (i > 0)
    {
        auto *divider = new EDivider(row);
        divider->setVertical(true);
        divider->setVerticalHeight(24);
        row->addWidget(divider);
    }
    row->addWidget(new EText(labels[i], row));
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setWrap(true);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
preview->addWidget(row);
const QStringList labels{QStringLiteral("Design"), QStringLiteral("Engineering"), QStringLiteral("Publish")};
for (int i = 0; i < labels.size(); ++i)
{
    if (i > 0)
    {
        auto *divider = new EDivider(row);
        divider->setVertical(true);
        divider->setVerticalHeight(24);
        row->addWidget(divider);
    }
    row->addWidget(new EText(labels[i], row));
})CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *divider = new EDivider(preview);
            auto *content = new ESpace;
            content->setSize(8);
            content->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *icon = new EIcon(content);
            icon->setIconSize(18);
            icon->setIconSource(int(EIcons::IconType::PALETTE));
            content->addWidget(icon);
            content->addWidget(new EText(tr("AdvancedSettings"), content));
            divider->setContentWidget(content);
            preview->addWidget(divider);
            cases.append({tr("DividerContent"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *divider = new EDivider(preview);
auto *content = new ESpace;
content->setSize(8);
content->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *icon = new EIcon(content);
icon->setIconSize(18);
icon->setIconSource(int(EIcons::IconType::PALETTE));
content->addWidget(icon);
content->addWidget(new EText(QStringLiteral("高级设置"), content));
divider->setContentWidget(content);
preview->addWidget(divider);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *divider = new EDivider(preview);
auto *content = new ESpace;
content->setSize(8);
content->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *icon = new EIcon(content);
icon->setIconSize(18);
icon->setIconSource(int(EIcons::IconType::PALETTE));
content->addWidget(icon);
content->addWidget(new EText(QStringLiteral("Advanced settings"), content));
divider->setContentWidget(content);
preview->addWidget(divider);)CPP"), preview});
        }
        return cases;
    }
    if (name == "EWatermark")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *watermark = new EWatermark(preview);
            watermark->setFixedSize(480, 180);
            auto *document = new ECard;
            document->setHeader((chinese ? QStringLiteral("项目文档") : QString("Project document")));
            document->addWidget(new EText((chinese ? QStringLiteral("水印覆盖文档内容。")
                                                   : QString("The watermark covers the document content.")),
                                          document));
            watermark->setContentWidget(document);
            watermark->setText("EUI / INTERNAL");
            preview->addWidget(watermark);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese) : "
                              "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                              "\nauto *watermark=new EWatermark(preview);watermark->setFixedSize(480,180);auto "
                              "*document=new ECard;document->setHeader((chinese ? QStringLiteral(\"项目文档\") : "
                              "QString(\"Project document\")));document->addWidget(new EText((chinese ? "
                              "QStringLiteral(\"水印覆盖文档内容。\") : QString(\"The watermark covers the document "
                              "content.\")),document));watermark->setContentWidget(document);watermark->setText(\"EUI "
                              "/ INTERNAL\");preview->addWidget(watermark);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *watermark = new EWatermark(preview);
            watermark->setFixedSize(480, 180);
            auto *document = new ECard;
            document->setHeader((chinese ? QStringLiteral("项目文档") : QString("Project document")));
            document->addWidget(new EText((chinese ? QStringLiteral("水印覆盖文档内容。")
                                                   : QString("The watermark covers the document content.")),
                                          document));
            watermark->setContentWidget(document);
            watermark->setText("EUI / INTERNAL");
            watermark->setContent(QStringList{"EUI / INTERNAL", "2026"});
            preview->addWidget(watermark);
            cases.append({tr("MultilineWatermark"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese) : "
                              "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                              "\nauto *watermark=new EWatermark(preview);watermark->setFixedSize(480,180);auto "
                              "*document=new ECard;document->setHeader((chinese ? QStringLiteral(\"项目文档\") : "
                              "QString(\"Project document\")));document->addWidget(new EText((chinese ? "
                              "QStringLiteral(\"水印覆盖文档内容。\") : QString(\"The watermark covers the document "
                              "content.\")),document));watermark->setContentWidget(document);watermark->setText(\"EUI "
                              "/ INTERNAL\");watermark->setContent(QStringList{\"EUI / "
                              "INTERNAL\",\"2026\"});preview->addWidget(watermark);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *watermark = new EWatermark(preview);
            watermark->setFixedSize(480, 180);
            auto *document = new ECard;
            document->setHeader((chinese ? QStringLiteral("项目文档") : QString("Project document")));
            document->addWidget(new EText((chinese ? QStringLiteral("水印覆盖文档内容。")
                                                   : QString("The watermark covers the document content.")),
                                          document));
            watermark->setContentWidget(document);
            watermark->setText("EUI / INTERNAL");
            watermark->setRotate(-35);
            watermark->setText("EUI");
            watermark->setTileSize({100, 64});
            watermark->setGap({32, 24});
            preview->addWidget(watermark);
            cases.append(
                {tr("WatermarkSpacing"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*watermark=new EWatermark(preview);watermark->setFixedSize(480,180);auto *document=new "
                     "ECard;document->setHeader((chinese ? QStringLiteral(\"项目文档\") : QString(\"Project "
                     "document\")));document->addWidget(new EText((chinese ? QStringLiteral(\"水印覆盖文档内容。\") : "
                     "QString(\"The watermark covers the document "
                     "content.\")),document));watermark->setContentWidget(document);watermark->setText(\"EUI / "
                     "INTERNAL\");watermark->setRotate(-35);watermark->setText(\"EUI\");watermark->setTileSize({100,64}"
                     ");watermark->setGap({32,24});preview->addWidget(watermark);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *watermark = new EWatermark(preview);
            watermark->setFixedSize(480, 180);
            auto *document = new ECard;
            document->setHeader((chinese ? QStringLiteral("项目文档") : QString("Project document")));
            document->addWidget(new EText((chinese ? QStringLiteral("水印覆盖文档内容。")
                                                   : QString("The watermark covers the document content.")),
                                          document));
            watermark->setContentWidget(document);
            watermark->setText("EUI / INTERNAL");
            watermark->setTileSize({72, 72});
            watermark->setImage(QUrl("qrc:/example/eui-mark.svg"));
            preview->addWidget(watermark);
            cases.append(
                {tr("ImageWatermark"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*watermark=new EWatermark(preview);watermark->setFixedSize(480,180);auto *document=new "
                     "ECard;document->setHeader((chinese ? QStringLiteral(\"项目文档\") : QString(\"Project "
                     "document\")));document->addWidget(new EText((chinese ? QStringLiteral(\"水印覆盖文档内容。\") : "
                     "QString(\"The watermark covers the document "
                     "content.\")),document));watermark->setContentWidget(document);watermark->setText(\"EUI / "
                     "INTERNAL\");watermark->setTileSize({72,72});watermark->setImage(QUrl(\"qrc:/example/"
                     "eui-mark.svg\"));preview->addWidget(watermark);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *watermark = new EWatermark(preview);
            watermark->setFixedSize(480, 180);
            auto *document = new ECard;
            document->setHeader((chinese ? QStringLiteral("项目文档") : QString("Project document")));
            document->addWidget(new EText((chinese ? QStringLiteral("水印覆盖文档内容。")
                                                   : QString("The watermark covers the document content.")),
                                          document));
            watermark->setContentWidget(document);
            watermark->setText("EUI / INTERNAL");
            watermark->setRotate(0);
            watermark->setText("CONFIDENTIAL");
            watermark->setColor(QColor("#409eff"));
            watermark->setOffset({30, 10});
            auto font = watermark->font();
            font.setPixelSize(18);
            watermark->setFont(font);
            preview->addWidget(watermark);
            cases.append(
                {tr("WatermarkOffset"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*watermark=new EWatermark(preview);watermark->setFixedSize(480,180);auto *document=new "
                     "ECard;document->setHeader((chinese ? QStringLiteral(\"项目文档\") : QString(\"Project "
                     "document\")));document->addWidget(new EText((chinese ? QStringLiteral(\"水印覆盖文档内容。\") : "
                     "QString(\"The watermark covers the document "
                     "content.\")),document));watermark->setContentWidget(document);watermark->setText(\"EUI / "
                     "INTERNAL\");watermark->setRotate(0);watermark->setText(\"CONFIDENTIAL\");watermark->setColor("
                     "QColor(\"#409eff\"));watermark->setOffset({30,10});auto "
                     "font=watermark->font();font.setPixelSize(18);watermark->setFont(font);preview->addWidget("
                     "watermark);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EShadow")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 160);
            auto *surface = new ERectangle(stage);
            surface->setGeometry(130, 35, 220, 90);
            surface->setRadius(16);
            surface->setColor(QColor("#173958"));
            auto *shadow = new EShadow(stage);
            shadow->setRadius(16);
            shadow->setElevation(8);
            shadow->attach(surface);
            auto *label = new EText((chinese ? QStringLiteral("EUI 表面") : QString("EUI surface")), surface);
            label->setColor(QColor("#e7f0ff"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(surface->rect());
            preview->addWidget(stage);
            auto *elevation = new ESlider(preview);
            elevation->setRange(0, 32);
            elevation->setValue(8);
            elevation->setFixedWidth(280);
            preview->addWidget(elevation);
            QObject::connect(elevation, &QSlider::valueChanged, shadow, &EShadow::setElevation);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*stage=new QWidget(preview);stage->setFixedSize(480,160);auto *surface=new "
                     "ERectangle(stage);surface->setGeometry(130,35,220,90);surface->setRadius(16);surface->setColor("
                     "QColor(\"#173958\"));auto *shadow=new "
                     "EShadow(stage);shadow->setRadius(16);shadow->setElevation(8);shadow->attach(surface);auto "
                     "*label=new EText((chinese ? QStringLiteral(\"EUI 表面\") : QString(\"EUI "
                     "surface\")),surface);label->setColor(QColor(\"#e7f0ff\"));label->setAlignment(Qt::AlignCenter);"
                     "label->setGeometry(surface->rect());preview->addWidget(stage);auto *elevation=new "
                     "ESlider(preview);elevation->setRange(0,32);elevation->setValue(8);elevation->setFixedWidth(280);"
                     "preview->addWidget(elevation);QObject::connect(elevation,&QSlider::valueChanged,shadow,&EShadow::"
                     "setElevation);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 160);
            auto *surface = new ERectangle(stage);
            surface->setGeometry(130, 35, 220, 90);
            surface->setRadius(16);
            surface->setColor(QColor("#173958"));
            auto *shadow = new EShadow(stage);
            shadow->setRadius(16);
            shadow->setElevation(4);
            shadow->setColor(QColor("#66000000"));
            shadow->attach(surface);
            auto *label = new EText((chinese ? QStringLiteral("EUI 表面") : QString("EUI surface")), surface);
            label->setColor(QColor("#e7f0ff"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(surface->rect());
            preview->addWidget(stage);
            cases.append(
                {tr("LowElevation"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,160);auto *surface=new "
                                   "ERectangle(stage);surface->setGeometry(130,35,220,90);surface->setRadius(16);"
                                   "surface->setColor(QColor(\"#173958\"));auto *shadow=new "
                                   "EShadow(stage);shadow->setRadius(16);shadow->setElevation(4);shadow->setColor("
                                   "QColor(\"#66000000\"));shadow->attach(surface);auto *label=new EText((chinese ? "
                                   "QStringLiteral(\"EUI 表面\") : QString(\"EUI "
                                   "surface\")),surface);label->setColor(QColor(\"#e7f0ff\"));label->setAlignment(Qt::"
                                   "AlignCenter);label->setGeometry(surface->rect());preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 160);
            auto *surface = new ERectangle(stage);
            surface->setGeometry(130, 35, 220, 90);
            surface->setRadius(16);
            surface->setColor(QColor("#173958"));
            auto *shadow = new EShadow(stage);
            shadow->setRadius(16);
            shadow->setElevation(24);
            shadow->setColor(QColor("#88000000"));
            shadow->attach(surface);
            auto *label = new EText((chinese ? QStringLiteral("EUI 表面") : QString("EUI surface")), surface);
            label->setColor(QColor("#e7f0ff"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(surface->rect());
            preview->addWidget(stage);
            cases.append(
                {tr("HighElevation"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,160);auto *surface=new "
                                   "ERectangle(stage);surface->setGeometry(130,35,220,90);surface->setRadius(16);"
                                   "surface->setColor(QColor(\"#173958\"));auto *shadow=new "
                                   "EShadow(stage);shadow->setRadius(16);shadow->setElevation(24);shadow->setColor("
                                   "QColor(\"#88000000\"));shadow->attach(surface);auto *label=new EText((chinese ? "
                                   "QStringLiteral(\"EUI 表面\") : QString(\"EUI "
                                   "surface\")),surface);label->setColor(QColor(\"#e7f0ff\"));label->setAlignment(Qt::"
                                   "AlignCenter);label->setGeometry(surface->rect());preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 160);
            auto *surface = new ERectangle(stage);
            surface->setGeometry(130, 35, 220, 90);
            surface->setRadius(16);
            surface->setColor(QColor("#173958"));
            auto *shadow = new EShadow(stage);
            shadow->setRadius(16);
            shadow->setElevation(16);
            shadow->setColor(QColor("#80409eff"));
            shadow->attach(surface);
            auto *label = new EText((chinese ? QStringLiteral("EUI 表面") : QString("EUI surface")), surface);
            label->setColor(QColor("#e7f0ff"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(surface->rect());
            preview->addWidget(stage);
            cases.append(
                {tr("TintedShadow"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,160);auto *surface=new "
                                   "ERectangle(stage);surface->setGeometry(130,35,220,90);surface->setRadius(16);"
                                   "surface->setColor(QColor(\"#173958\"));auto *shadow=new "
                                   "EShadow(stage);shadow->setRadius(16);shadow->setElevation(16);shadow->setColor("
                                   "QColor(\"#80409eff\"));shadow->attach(surface);auto *label=new EText((chinese ? "
                                   "QStringLiteral(\"EUI 表面\") : QString(\"EUI "
                                   "surface\")),surface);label->setColor(QColor(\"#e7f0ff\"));label->setAlignment(Qt::"
                                   "AlignCenter);label->setGeometry(surface->rect());preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 160);
            auto *surface = new ERectangle(stage);
            surface->setGeometry(190, 30, 100, 100);
            surface->setRadius(50);
            surface->setColor(QColor("#67c23a"));
            auto *shadow = new EShadow(stage);
            shadow->setRadius(50);
            shadow->setElevation(16);
            shadow->attach(surface);
            preview->addWidget(stage);
            cases.append(
                {tr("RoundedShadow"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,160);auto *surface=new "
                                   "ERectangle(stage);surface->setGeometry(190,30,100,100);surface->setRadius(50);"
                                   "surface->setColor(QColor(\"#67c23a\"));auto *shadow=new "
                                   "EShadow(stage);shadow->setRadius(50);shadow->setElevation(16);shadow->attach("
                                   "surface);preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EAnimation")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new EButton("EUI Animation", preview);
            target->setFixedSize(180, 56);
            preview->addWidget(target);
            auto *effects = new ESelect(preview);
            QVariantList options;
            for (const auto &effect : EAnimation::effects())
                options.append(effect);
            effects->setOptions(options);
            effects->setValue("fadeIn");
            effects->setFixedWidth(280);
            preview->addWidget(effects);
            auto *button = new EButton((chinese ? QStringLiteral("播放动画") : QString("Play animation")), preview);
            preview->addWidget(button);
            auto *stop = new EButton((chinese ? QStringLiteral("停止并恢复") : QString("Stop and restore")), preview);
            preview->addWidget(stop);
            QObject::connect(button,
                             &EButton::clicked,
                             target,
                             [target, effects]
                             {
                                 EAnimation::play(
                                     target, effects->currentText(), QVariantMap{{"duration", 600}, {"distance", 32}});
                             });
            QObject::connect(stop, &EButton::clicked, target, [target] { EAnimation::stop(target); });
            cases.append(
                {tr("AnimationPlayground"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*target=new EButton(\"EUI "
                     "Animation\",preview);target->setFixedSize(180,56);preview->addWidget(target);auto *effects=new "
                     "ESelect(preview);QVariantList options; for (const auto &effect : EAnimation::effects()) "
                     "options.append(effect); "
                     "effects->setOptions(options);effects->setValue(\"fadeIn\");effects->setFixedWidth(280);preview->"
                     "addWidget(effects);auto *button=new EButton((chinese ? QStringLiteral(\"播放动画\") : "
                     "QString(\"Play animation\")),preview);preview->addWidget(button);auto *stop=new EButton((chinese "
                     "? QStringLiteral(\"停止并恢复\") : QString(\"Stop and "
                     "restore\")),preview);preview->addWidget(stop);QObject::connect(button,&EButton::clicked,target,["
                     "target,effects]{EAnimation::play(target,effects->currentText(),QVariantMap{{\"duration\",600},{"
                     "\"distance\",32}});});QObject::connect(stop,&EButton::clicked,target,[target]{EAnimation::stop("
                     "target);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *input = new EInput(preview);
            input->setFixedWidth(320);
            input->setPlaceholderText(
                (chinese ? QStringLiteral("输入文本后试试抖动") : QString("Enter text and try shake")));
            preview->addWidget(input);
            auto *button = new EButton((chinese ? QStringLiteral("抖动") : QString("Shake")), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, input, [input] { EAnimation::play(input, "shake"); });
            cases.append(
                {tr("AnimationShake"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*input=new EInput(preview);input->setFixedWidth(320);input->setPlaceholderText((chinese ? "
                     "QStringLiteral(\"输入文本后试试抖动\") : QString(\"Enter text and try "
                     "shake\")));preview->addWidget(input);auto *button=new EButton((chinese ? "
                     "QStringLiteral(\"抖动\") : "
                     "QString(\"Shake\")),preview);preview->addWidget(button);QObject::connect(button,&EButton::"
                     "clicked,input,[input]{EAnimation::play(input,\"shake\");});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button = new EButton((chinese ? QStringLiteral("脉动") : QString("Pulse")), preview);
            preview->addWidget(button);
            button->setStyleType(EStyle::Primary);
            QObject::connect(button, &EButton::clicked, button, [button] { EAnimation::play(button, "pulse"); });
            cases.append(
                {tr("AnimationPulse"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"脉动\") : "
                     "QString(\"Pulse\")),preview);preview->addWidget(button);button->setStyleType(EStyle::Primary);"
                     "QObject::connect(button,&EButton::clicked,button,[button]{EAnimation::play(button,\"pulse\");});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *label = new EText("EUI Animation", preview);
            preview->addWidget(label);
            for (const auto &effect : QStringList{"fadeOut", "fadeIn"})
            {
                auto *action = new EButton(effect, preview);
                preview->addWidget(action);
                QObject::connect(
                    action, &EButton::clicked, label, [label, effect] { EAnimation::play(label, effect); });
            }
            cases.append({tr("AnimationFade"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese) : "
                              "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                              "\nauto *label=new EText(\"EUI Animation\",preview);preview->addWidget(label);for(const "
                              "auto &effect:QStringList{\"fadeOut\",\"fadeIn\"}){auto *action=new "
                              "EButton(effect,preview);preview->addWidget(action);QObject::connect(action,&EButton::"
                              "clicked,label,[label,effect]{EAnimation::play(label,effect);});}")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *button =
                new EButton((chinese ? QStringLiteral("布局中的动画") : QString("Animation in a layout")), preview);
            preview->addWidget(button);
            QObject::connect(
                button,
                &EButton::clicked,
                button,
                [button] { EAnimation::play(button, "slideInUp", QVariantMap{{"duration", 500}, {"distance", 32}}); });
            cases.append(
                {tr("AnimationLayout"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*button=new EButton((chinese ? QStringLiteral(\"布局中的动画\") : QString(\"Animation in a "
                     "layout\")),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,button,["
                     "button]{EAnimation::play(button,\"slideInUp\",QVariantMap{{\"duration\",500},{\"distance\",32}});"
                     "});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EAcrylic")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 200);
            auto *backdrop = new ERectangle(stage);
            backdrop->setGradient(QColor("#409eff"), QColor("#67c23a"));
            auto *logo    = new EText("EUI", backdrop);
            auto logoFont = logo->font();
            logoFont.setPixelSize(64);
            logo->setFont(logoFont);
            logo->setColor(Qt::white);
            logo->setGeometry(0, 0, 480, 200);
            logo->setAlignment(Qt::AlignCenter);
            backdrop->setGeometry(0, 0, 480, 200);
            auto *glass = new EAcrylic(stage);
            glass->setGeometry(60, 30, 360, 140);
            glass->setSourceItem(backdrop);
            glass->setRadius(20);
            glass->setBlurRadius(24);
            glass->setTintOpacity(0.65);
            auto *title = new EText((chinese ? QStringLiteral("亚克力面板") : QString("Acrylic panel")), glass);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            auto *blur = new ESlider(preview);
            blur->setRange(0, 64);
            blur->setValue(24);
            blur->setFixedWidth(280);
            preview->addWidget(blur);
            QObject::connect(blur, &QSlider::valueChanged, glass, &EAcrylic::setBlurRadius);
            auto *tint = new ESlider(preview);
            tint->setRange(0, 100);
            tint->setValue(65);
            tint->setFixedWidth(280);
            preview->addWidget(tint);
            QObject::connect(
                tint, &QSlider::valueChanged, glass, [glass](int value) { glass->setTintOpacity(value / 100.); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,200);auto *backdrop=new "
                                   "ERectangle(stage);backdrop->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));"
                                   "auto *logo=new EText(\"EUI\",backdrop);auto "
                                   "logoFont=logo->font();logoFont.setPixelSize(64);logo->setFont(logoFont);logo->"
                                   "setColor(Qt::white);logo->setGeometry(0,0,480,200);logo->setAlignment(Qt::"
                                   "AlignCenter);backdrop->setGeometry(0,0,480,200);auto *glass=new "
                                   "EAcrylic(stage);glass->setGeometry(60,30,360,140);glass->setSourceItem(backdrop);"
                                   "glass->setRadius(20);glass->setBlurRadius(24);glass->setTintOpacity(0.65);auto "
                                   "*title=new EText((chinese ? QStringLiteral(\"亚克力面板\") : QString(\"Acrylic "
                                   "panel\")),glass);title->setColor(QColor(\"#e7f0ff\"));title->setAlignment(Qt::"
                                   "AlignCenter);glass->addWidget(title);preview->addWidget(stage);auto *blur=new "
                                   "ESlider(preview);blur->setRange(0,64);blur->setValue(24);blur->setFixedWidth(280);"
                                   "preview->addWidget(blur);QObject::connect(blur,&QSlider::valueChanged,glass,&"
                                   "EAcrylic::setBlurRadius);auto *tint=new "
                                   "ESlider(preview);tint->setRange(0,100);tint->setValue(65);tint->setFixedWidth(280);"
                                   "preview->addWidget(tint);QObject::connect(tint,&QSlider::valueChanged,glass,[glass]"
                                   "(int value){glass->setTintOpacity(value/100.);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 200);
            auto *backdrop = new ERectangle(stage);
            backdrop->setGradient(QColor("#409eff"), QColor("#67c23a"));
            auto *logo    = new EText("EUI", backdrop);
            auto logoFont = logo->font();
            logoFont.setPixelSize(64);
            logo->setFont(logoFont);
            logo->setColor(Qt::white);
            logo->setGeometry(0, 0, 480, 200);
            logo->setAlignment(Qt::AlignCenter);
            backdrop->setGeometry(0, 0, 480, 200);
            auto *glass = new EAcrylic(stage);
            glass->setGeometry(60, 30, 360, 140);
            glass->setSourceItem(backdrop);
            glass->setRadius(20);
            glass->setBlurRadius(12);
            glass->setTintOpacity(0.25);
            auto *title = new EText((chinese ? QStringLiteral("亚克力面板") : QString("Acrylic panel")), glass);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            cases.append(
                {tr("SubtleAcrylic"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,200);auto *backdrop=new "
                                   "ERectangle(stage);backdrop->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));"
                                   "auto *logo=new EText(\"EUI\",backdrop);auto "
                                   "logoFont=logo->font();logoFont.setPixelSize(64);logo->setFont(logoFont);logo->"
                                   "setColor(Qt::white);logo->setGeometry(0,0,480,200);logo->setAlignment(Qt::"
                                   "AlignCenter);backdrop->setGeometry(0,0,480,200);auto *glass=new "
                                   "EAcrylic(stage);glass->setGeometry(60,30,360,140);glass->setSourceItem(backdrop);"
                                   "glass->setRadius(20);glass->setBlurRadius(12);glass->setTintOpacity(0.25);auto "
                                   "*title=new EText((chinese ? QStringLiteral(\"亚克力面板\") : QString(\"Acrylic "
                                   "panel\")),glass);title->setColor(QColor(\"#e7f0ff\"));title->setAlignment(Qt::"
                                   "AlignCenter);glass->addWidget(title);preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 200);
            auto *backdrop = new ERectangle(stage);
            backdrop->setGradient(QColor("#409eff"), QColor("#67c23a"));
            auto *logo    = new EText("EUI", backdrop);
            auto logoFont = logo->font();
            logoFont.setPixelSize(64);
            logo->setFont(logoFont);
            logo->setColor(Qt::white);
            logo->setGeometry(0, 0, 480, 200);
            logo->setAlignment(Qt::AlignCenter);
            backdrop->setGeometry(0, 0, 480, 200);
            auto *glass = new EAcrylic(stage);
            glass->setGeometry(60, 30, 360, 140);
            glass->setSourceItem(backdrop);
            glass->setRadius(20);
            glass->setBlurRadius(40);
            glass->setTintOpacity(0.7);
            glass->setTintColor(QColor("#173958"));
            auto *title = new EText((chinese ? QStringLiteral("亚克力面板") : QString("Acrylic panel")), glass);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            cases.append(
                {tr("TintedAcrylic"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*stage=new QWidget(preview);stage->setFixedSize(480,200);auto *backdrop=new "
                     "ERectangle(stage);backdrop->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));auto *logo=new "
                     "EText(\"EUI\",backdrop);auto "
                     "logoFont=logo->font();logoFont.setPixelSize(64);logo->setFont(logoFont);logo->setColor(Qt::white)"
                     ";logo->setGeometry(0,0,480,200);logo->setAlignment(Qt::AlignCenter);backdrop->setGeometry(0,0,"
                     "480,200);auto *glass=new "
                     "EAcrylic(stage);glass->setGeometry(60,30,360,140);glass->setSourceItem(backdrop);glass->"
                     "setRadius(20);glass->setBlurRadius(40);glass->setTintOpacity(0.7);glass->setTintColor(QColor(\"#"
                     "173958\"));auto *title=new EText((chinese ? QStringLiteral(\"亚克力面板\") : QString(\"Acrylic "
                     "panel\")),glass);title->setColor(QColor(\"#e7f0ff\"));title->setAlignment(Qt::AlignCenter);glass-"
                     ">addWidget(title);preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 200);
            auto *backdrop = new EImage(stage);
            backdrop->setSource("qrc:/example/images/gallery/lake.jpg");
            backdrop->setFillMode(EImage::PreserveAspectCrop);
            backdrop->setGeometry(0, 0, 480, 200);
            auto *glass = new EAcrylic(stage);
            glass->setGeometry(60, 30, 360, 140);
            glass->setSourceItem(backdrop);
            glass->setRadius(20);
            glass->setBlurRadius(24);
            glass->setTintOpacity(0.4);
            glass->setNoiseOpacity(0);
            auto *title = new EText((chinese ? QStringLiteral("亚克力面板") : QString("Acrylic panel")), glass);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            cases.append(
                {tr("SmoothGlass"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*stage=new QWidget(preview);stage->setFixedSize(480,200);auto *backdrop=new "
                     "EImage(stage);backdrop->setSource(\"qrc:/example/images/gallery/"
                     "lake.jpg\");backdrop->setFillMode(EImage::PreserveAspectCrop);backdrop->setGeometry(0,0,480,200);"
                     "auto *glass=new "
                     "EAcrylic(stage);glass->setGeometry(60,30,360,140);glass->setSourceItem(backdrop);glass->"
                     "setRadius(20);glass->setBlurRadius(24);glass->setTintOpacity(0.4);glass->setNoiseOpacity(0);auto "
                     "*title=new EText((chinese ? QStringLiteral(\"亚克力面板\") : QString(\"Acrylic "
                     "panel\")),glass);title->setColor(QColor(\"#e7f0ff\"));title->setAlignment(Qt::AlignCenter);glass-"
                     ">addWidget(title);preview->addWidget(stage);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 200);
            auto *backdrop = new ERectangle(stage);
            backdrop->setGradient(QColor("#409eff"), QColor("#67c23a"));
            auto *logo    = new EText("EUI", backdrop);
            auto logoFont = logo->font();
            logoFont.setPixelSize(64);
            logo->setFont(logoFont);
            logo->setColor(Qt::white);
            logo->setGeometry(0, 0, 480, 200);
            logo->setAlignment(Qt::AlignCenter);
            backdrop->setGeometry(0, 0, 480, 200);
            auto *glass = new EAcrylic(stage);
            glass->setGeometry(60, 30, 360, 140);
            glass->setSourceItem(backdrop);
            glass->setRadius(20);
            glass->setBlurRadius(32);
            glass->setTintOpacity(0.7);
            auto *title = new EText((chinese ? QStringLiteral("亚克力面板") : QString("Acrylic panel")), glass);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            auto *button = new EButton(
                (chinese ? QStringLiteral("更换背景并刷新") : QString("Change background and refresh")), preview);
            preview->addWidget(button);
            QObject::connect(button,
                             &EButton::clicked,
                             glass,
                             [glass, backdrop]
                             {
                                 const bool green = backdrop->property("green").toBool();
                                 backdrop->setProperty("green", !green);
                                 backdrop->setColor(QColor(green ? "#409eff" : "#67c23a"));
                                 glass->refresh();
                             });
            cases.append({tr("RefreshCapturedBackground"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                              "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                              "QLocale(QLocale::Chinese) : "
                              "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                              "\nauto *stage=new QWidget(preview);stage->setFixedSize(480,200);auto *backdrop=new "
                              "ERectangle(stage);backdrop->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));auto "
                              "*logo=new EText(\"EUI\",backdrop);auto "
                              "logoFont=logo->font();logoFont.setPixelSize(64);logo->setFont(logoFont);logo->setColor("
                              "Qt::white);logo->setGeometry(0,0,480,200);logo->setAlignment(Qt::AlignCenter);backdrop->"
                              "setGeometry(0,0,480,200);auto *glass=new "
                              "EAcrylic(stage);glass->setGeometry(60,30,360,140);glass->setSourceItem(backdrop);glass->"
                              "setRadius(20);glass->setBlurRadius(32);glass->setTintOpacity(0.7);auto *title=new "
                              "EText((chinese ? QStringLiteral(\"亚克力面板\") : QString(\"Acrylic "
                              "panel\")),glass);title->setColor(QColor(\"#e7f0ff\"));title->setAlignment(Qt::"
                              "AlignCenter);glass->addWidget(title);preview->addWidget(stage);auto *button=new "
                              "EButton((chinese ? QStringLiteral(\"更换背景并刷新\") : QString(\"Change background and "
                              "refresh\")),preview);preview->addWidget(button);QObject::connect(button,&EButton::"
                              "clicked,glass,[glass,backdrop]{const bool "
                              "green=backdrop->property(\"green\").toBool();backdrop->setProperty(\"green\",!green);"
                              "backdrop->setColor(QColor(green ? \"#409eff\" : \"#67c23a\"));glass->refresh();});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EClip")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(440, 180);
            clip->setRadius(24);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *gradient = new ERectangle(clip);
            gradient->setGradient(QColor("#409eff"), QColor("#67c23a"));
            clip->addWidget(gradient);
            preview->addWidget(clip);
            auto *radius = new ESlider(preview);
            radius->setRange(0, 90);
            radius->setValue(24);
            radius->setFixedWidth(280);
            preview->addWidget(radius);
            QObject::connect(radius, &QSlider::valueChanged, clip, [clip](int value) { clip->setRadius(value); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *clip=new "
                                   "EClip(preview);clip->setFixedSize(440,180);clip->setRadius(24);clip->contentLayout("
                                   ")->setContentsMargins(0,0,0,0);auto *gradient=new "
                                   "ERectangle(clip);gradient->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));"
                                   "clip->addWidget(gradient);preview->addWidget(clip);auto *radius=new "
                                   "ESlider(preview);radius->setRange(0,90);radius->setValue(24);radius->setFixedWidth("
                                   "280);preview->addWidget(radius);QObject::connect(radius,&QSlider::valueChanged,"
                                   "clip,[clip](int value){clip->setRadius(value);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(0);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *gradient = new ERectangle(clip);
            gradient->setGradient(QColor("#409eff"), QColor("#67c23a"));
            clip->addWidget(gradient);
            preview->addWidget(clip);
            cases.append(
                {tr("SquareClip"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *clip=new "
                                   "EClip(preview);clip->setFixedSize(180,180);clip->setRadius(0);clip->contentLayout()"
                                   "->setContentsMargins(0,0,0,0);auto *gradient=new "
                                   "ERectangle(clip);gradient->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));"
                                   "clip->addWidget(gradient);preview->addWidget(clip);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(40);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *gradient = new ERectangle(clip);
            gradient->setGradient(QColor("#409eff"), QColor("#67c23a"));
            clip->addWidget(gradient);
            preview->addWidget(clip);
            cases.append(
                {tr("RoundedClip"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *clip=new "
                                   "EClip(preview);clip->setFixedSize(180,180);clip->setRadius(40);clip->contentLayout("
                                   ")->setContentsMargins(0,0,0,0);auto *gradient=new "
                                   "ERectangle(clip);gradient->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));"
                                   "clip->addWidget(gradient);preview->addWidget(clip);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(90);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *gradient = new ERectangle(clip);
            gradient->setGradient(QColor("#409eff"), QColor("#67c23a"));
            clip->addWidget(gradient);
            preview->addWidget(clip);
            cases.append(
                {tr("CircleClip"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *clip=new "
                                   "EClip(preview);clip->setFixedSize(180,180);clip->setRadius(90);clip->contentLayout("
                                   ")->setContentsMargins(0,0,0,0);auto *gradient=new "
                                   "ERectangle(clip);gradient->setGradient(QColor(\"#409eff\"),QColor(\"#67c23a\"));"
                                   "clip->addWidget(gradient);preview->addWidget(clip);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(24);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *image = new EImage(clip);
            image->setSource("qrc:/example/images/gallery/ocean.jpg");
            image->setFillMode(EImage::PreserveAspectCrop);
            clip->addWidget(image);
            preview->addWidget(clip);
            cases.append(
                {tr("ImageClip"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool "
                                   "chinese = true;\n\nauto *preview=new "
                                   "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                                   "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);"
                                   "\nauto *clip=new "
                                   "EClip(preview);clip->setFixedSize(180,180);clip->setRadius(24);clip->contentLayout("
                                   ")->setContentsMargins(0,0,0,0);auto *image=new "
                                   "EImage(clip);image->setSource(\"qrc:/example/images/gallery/"
                                   "ocean.jpg\");image->setFillMode(EImage::PreserveAspectCrop);clip->addWidget(image);"
                                   "preview->addWidget(clip);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EBorderBeam")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *beam = new EBorderBeam(preview);
            beam->setFixedSize(420, 96);
            beam->setStyleSheet("EUI--EBorderBeam { border:1px solid #dcdfe6; border-radius:12px; }");
            auto *label =
                new EText((chinese ? QStringLiteral("示例项目 Alpha") : QString("Sample project Alpha")), beam);
            label->setAlignment(Qt::AlignCenter);
            beam->addWidget(label);
            preview->addWidget(beam);
            cases.append(
                {tr("CoreBorderBeamBasic"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*beam=new EBorderBeam(preview);beam->setFixedSize(420,96);beam->setStyleSheet(\"EUI--EBorderBeam "
                     "{ border:1px solid #dcdfe6; border-radius:12px; }\");auto *label=new EText((chinese ? "
                     "QStringLiteral(\"示例项目 Alpha\") : QString(\"Sample project "
                     "Alpha\")),beam);label->setAlignment(Qt::AlignCenter);beam->addWidget(label);preview->addWidget("
                     "beam);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *beam = new EBorderBeam(preview);
            beam->setFixedSize(420, 96);
            beam->setStyleSheet("EUI--EBorderBeam { border:1px solid #dcdfe6; border-radius:12px; }");
            beam->setCount(3);
            beam->setSize(70);
            auto *label =
                new EText((chinese ? QStringLiteral("示例项目 Alpha") : QString("Sample project Alpha")), beam);
            label->setAlignment(Qt::AlignCenter);
            beam->addWidget(label);
            preview->addWidget(beam);
            cases.append(
                {tr("CoreBorderBeamMultiple"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*beam=new EBorderBeam(preview);beam->setFixedSize(420,96);beam->setStyleSheet(\"EUI--EBorderBeam "
                     "{ border:1px solid #dcdfe6; border-radius:12px; }\");beam->setCount(3);beam->setSize(70);auto "
                     "*label=new EText((chinese ? QStringLiteral(\"示例项目 Alpha\") : QString(\"Sample project "
                     "Alpha\")),beam);label->setAlignment(Qt::AlignCenter);beam->addWidget(label);preview->addWidget("
                     "beam);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *beam = new EBorderBeam(preview);
            beam->setFixedSize(420, 96);
            beam->setStyleSheet("EUI--EBorderBeam { border:1px solid #dcdfe6; border-radius:12px; }");
            beam->setDuration(3);
            beam->setColor(QVariantList{QVariantMap{{"color", "#3267e8"}, {"percent", 0}},
                                        QVariantMap{{"color", "#b65cff"}, {"percent", 100}}});
            auto *label =
                new EText((chinese ? QStringLiteral("示例项目 Alpha") : QString("Sample project Alpha")), beam);
            label->setAlignment(Qt::AlignCenter);
            beam->addWidget(label);
            preview->addWidget(beam);
            cases.append(
                {tr("CoreBorderBeamGradient"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*beam=new EBorderBeam(preview);beam->setFixedSize(420,96);beam->setStyleSheet(\"EUI--EBorderBeam "
                     "{ border:1px solid #dcdfe6; border-radius:12px; "
                     "}\");beam->setDuration(3);beam->setColor(QVariantList{QVariantMap{{\"color\",\"#3267e8\"},{"
                     "\"percent\",0}},QVariantMap{{\"color\",\"#b65cff\"},{\"percent\",100}}});auto *label=new "
                     "EText((chinese ? QStringLiteral(\"示例项目 Alpha\") : QString(\"Sample project "
                     "Alpha\")),beam);label->setAlignment(Qt::AlignCenter);beam->addWidget(label);preview->addWidget("
                     "beam);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *beam = new EBorderBeam(preview);
            beam->setFixedSize(420, 96);
            beam->setStyleSheet("EUI--EBorderBeam { border:1px solid #dcdfe6; border-radius:12px; }");
            beam->setOutset(3);
            beam->setRadius(16);
            beam->setLineWidth(3);
            auto *label =
                new EText((chinese ? QStringLiteral("示例项目 Alpha") : QString("Sample project Alpha")), beam);
            label->setAlignment(Qt::AlignCenter);
            beam->addWidget(label);
            preview->addWidget(beam);
            cases.append(
                {tr("CoreBorderBeamOutset"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*beam=new EBorderBeam(preview);beam->setFixedSize(420,96);beam->setStyleSheet(\"EUI--EBorderBeam "
                     "{ border:1px solid #dcdfe6; border-radius:12px; "
                     "}\");beam->setOutset(3);beam->setRadius(16);beam->setLineWidth(3);auto *label=new EText((chinese "
                     "? QStringLiteral(\"示例项目 Alpha\") : QString(\"Sample project "
                     "Alpha\")),beam);label->setAlignment(Qt::AlignCenter);beam->addWidget(label);preview->addWidget("
                     "beam);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *beam = new EBorderBeam(preview);
            beam->setFixedSize(420, 96);
            beam->setStyleSheet("EUI--EBorderBeam { border:1px solid #dcdfe6; border-radius:12px; }");
            beam->setRunning(false);
            auto *toggle = new EButton((chinese ? QStringLiteral("开始 / 暂停") : QString("Start / pause")), beam);
            beam->addWidget(toggle);
            QObject::connect(toggle, &EButton::clicked, beam, [beam] { beam->setRunning(!beam->running()); });
            preview->addWidget(beam);
            cases.append(
                {tr("CoreBorderBeamMotion"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*beam=new EBorderBeam(preview);beam->setFixedSize(420,96);beam->setStyleSheet(\"EUI--EBorderBeam "
                     "{ border:1px solid #dcdfe6; border-radius:12px; }\");beam->setRunning(false);auto *toggle=new "
                     "EButton((chinese ? QStringLiteral(\"开始 / 暂停\") : QString(\"Start / "
                     "pause\")),beam);beam->addWidget(toggle);QObject::connect(toggle,&EButton::clicked,beam,[beam]{"
                     "beam->setRunning(!beam->running());});preview->addWidget(beam);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ERipple")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new ERectangle(preview);
            auto *label  = new EText((chinese ? QStringLiteral("点击任意位置") : QString("Click anywhere")), target);
            target->setFixedSize(280, 80);
            target->setRadius(8);
            target->setColor(QColor(ETheme::instance()->dark() ? "#262727" : "#f5f7fa"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(target->rect());
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            cases.append(
                {tr("PrimeRippleCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->setGeometry(target->rect());preview->addWidget(target);auto *ripple=new "
                     "ERipple(preview);ripple->attach(target);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new ERectangle(preview);
            auto *label  = new EText((chinese ? QStringLiteral("点击任意位置") : QString("Click anywhere")), target);
            target->setFixedSize(280, 80);
            target->setRadius(8);
            target->setColor(QColor(ETheme::instance()->dark() ? "#262727" : "#f5f7fa"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(target->rect());
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            ripple->setDuration(900);
            cases.append(
                {tr("PrimeRippleCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->setGeometry(target->rect());preview->addWidget(target);auto *ripple=new "
                     "ERipple(preview);ripple->attach(target);ripple->setDuration(900);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new ERectangle(preview);
            auto *label  = new EText((chinese ? QStringLiteral("点击任意位置") : QString("Click anywhere")), target);
            target->setFixedSize(280, 80);
            target->setRadius(8);
            target->setColor(QColor(ETheme::instance()->dark() ? "#262727" : "#f5f7fa"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(target->rect());
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            ripple->setColor(QColor("#67c23a"));
            cases.append(
                {tr("PrimeRippleCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->setGeometry(target->rect());preview->addWidget(target);auto *ripple=new "
                     "ERipple(preview);ripple->attach(target);ripple->setColor(QColor(\"#67c23a\"));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new ERectangle(preview);
            auto *label  = new EText((chinese ? QStringLiteral("点击任意位置") : QString("Click anywhere")), target);
            target->setFixedSize(180, 48);
            target->setRadius(8);
            target->setColor(QColor(ETheme::instance()->dark() ? "#262727" : "#f5f7fa"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(target->rect());
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            cases.append(
                {tr("PrimeRippleCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(180,48); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->setGeometry(target->rect());preview->addWidget(target);auto *ripple=new "
                     "ERipple(preview);ripple->attach(target);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new ERectangle(preview);
            auto *label  = new EText((chinese ? QStringLiteral("点击任意位置") : QString("Click anywhere")), target);
            target->setFixedSize(280, 80);
            target->setRadius(8);
            target->setColor(QColor(ETheme::instance()->dark() ? "#262727" : "#f5f7fa"));
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(target->rect());
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            ripple->setEnabled(false);
            cases.append(
                {tr("PrimeRippleCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->setGeometry(target->rect());preview->addWidget(target);auto *ripple=new "
                     "ERipple(preview);ripple->attach(target);ripple->setEnabled(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EParallaxView")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EParallaxView(preview);
            view->setFixedSize(480, 220);
            view->setSpeed(0.35);
            auto *background = new EImage;
            background->setSource("qrc:/example/images/gallery/tree.jpg");
            background->setFillMode(EImage::PreserveAspectCrop);
            view->setBackgroundWidget(background);
            auto *content = new EContainer;
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(16, 16, 16, 16);
            for (int index = 0; index < 8; ++index)
            {
                auto *label = new EText((chinese ? QStringLiteral("内容区域 ") : QString("Content area ")) +
                                            QString::number(index + 1),
                                        content);
                label->setColor(QColor("#e7f0ff"));
                label->setFixedHeight(64);
                content->addWidget(label);
            }
            view->setWidget(content);
            preview->addWidget(view);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EParallaxView(preview);view->setFixedSize(480,220);view->setSpeed(0.35);auto "
                     "*background=new EImage; "
                     "background->setSource(\"qrc:/example/images/gallery/"
                     "tree.jpg\");background->setFillMode(EImage::PreserveAspectCrop);view->setBackgroundWidget("
                     "background);auto *content=new "
                     "EContainer;content->setSpacing(20);content->contentLayout()->setContentsMargins(16,16,16,16);for("
                     "int index=0;index<8;++index){auto *label=new EText((chinese ? QStringLiteral(\"内容区域 \") : "
                     "QString(\"Content area "
                     "\"))+QString::number(index+1),content);label->setColor(QColor(\"#e7f0ff\"));label->"
                     "setFixedHeight(64);content->addWidget(label);}view->setWidget(content);preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EParallaxView(preview);
            view->setFixedSize(480, 220);
            view->setSpeed(0.2);
            auto *background = new EImage;
            background->setSource("qrc:/example/images/gallery/tree.jpg");
            background->setFillMode(EImage::PreserveAspectCrop);
            view->setBackgroundWidget(background);
            auto *content = new EContainer;
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(16, 16, 16, 16);
            for (int index = 0; index < 8; ++index)
            {
                auto *label = new EText((chinese ? QStringLiteral("内容区域 ") : QString("Content area ")) +
                                            QString::number(index + 1),
                                        content);
                label->setColor(QColor("#e7f0ff"));
                label->setFixedHeight(64);
                content->addWidget(label);
            }
            view->setWidget(content);
            preview->addWidget(view);
            cases.append(
                {tr("SubtleParallax"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EParallaxView(preview);view->setFixedSize(480,220);view->setSpeed(0.2);auto "
                     "*background=new EImage; "
                     "background->setSource(\"qrc:/example/images/gallery/"
                     "tree.jpg\");background->setFillMode(EImage::PreserveAspectCrop);view->setBackgroundWidget("
                     "background);auto *content=new "
                     "EContainer;content->setSpacing(20);content->contentLayout()->setContentsMargins(16,16,16,16);for("
                     "int index=0;index<8;++index){auto *label=new EText((chinese ? QStringLiteral(\"内容区域 \") : "
                     "QString(\"Content area "
                     "\"))+QString::number(index+1),content);label->setColor(QColor(\"#e7f0ff\"));label->"
                     "setFixedHeight(64);content->addWidget(label);}view->setWidget(content);preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EParallaxView(preview);
            view->setFixedSize(480, 220);
            view->setSpeed(0.65);
            auto *background = new EImage;
            background->setSource("qrc:/example/images/gallery/tree.jpg");
            background->setFillMode(EImage::PreserveAspectCrop);
            view->setBackgroundWidget(background);
            auto *content = new EContainer;
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(16, 16, 16, 16);
            for (int index = 0; index < 8; ++index)
            {
                auto *label = new EText((chinese ? QStringLiteral("内容区域 ") : QString("Content area ")) +
                                            QString::number(index + 1),
                                        content);
                label->setColor(QColor("#e7f0ff"));
                label->setFixedHeight(64);
                content->addWidget(label);
            }
            view->setWidget(content);
            preview->addWidget(view);
            cases.append(
                {tr("StrongParallax"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EParallaxView(preview);view->setFixedSize(480,220);view->setSpeed(0.65);auto "
                     "*background=new EImage; "
                     "background->setSource(\"qrc:/example/images/gallery/"
                     "tree.jpg\");background->setFillMode(EImage::PreserveAspectCrop);view->setBackgroundWidget("
                     "background);auto *content=new "
                     "EContainer;content->setSpacing(20);content->contentLayout()->setContentsMargins(16,16,16,16);for("
                     "int index=0;index<8;++index){auto *label=new EText((chinese ? QStringLiteral(\"内容区域 \") : "
                     "QString(\"Content area "
                     "\"))+QString::number(index+1),content);label->setColor(QColor(\"#e7f0ff\"));label->"
                     "setFixedHeight(64);content->addWidget(label);}view->setWidget(content);preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EParallaxView(preview);
            view->setFixedSize(480, 220);
            view->setSpeed(0);
            auto *background = new EImage;
            background->setSource("qrc:/example/images/gallery/tree.jpg");
            background->setFillMode(EImage::PreserveAspectCrop);
            view->setBackgroundWidget(background);
            auto *content = new EContainer;
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(16, 16, 16, 16);
            for (int index = 0; index < 8; ++index)
            {
                auto *label = new EText((chinese ? QStringLiteral("内容区域 ") : QString("Content area ")) +
                                            QString::number(index + 1),
                                        content);
                label->setColor(QColor("#e7f0ff"));
                label->setFixedHeight(64);
                content->addWidget(label);
            }
            view->setWidget(content);
            preview->addWidget(view);
            cases.append(
                {tr("FixedBackground"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EParallaxView(preview);view->setFixedSize(480,220);view->setSpeed(0);auto "
                     "*background=new EImage; "
                     "background->setSource(\"qrc:/example/images/gallery/"
                     "tree.jpg\");background->setFillMode(EImage::PreserveAspectCrop);view->setBackgroundWidget("
                     "background);auto *content=new "
                     "EContainer;content->setSpacing(20);content->contentLayout()->setContentsMargins(16,16,16,16);for("
                     "int index=0;index<8;++index){auto *label=new EText((chinese ? QStringLiteral(\"内容区域 \") : "
                     "QString(\"Content area "
                     "\"))+QString::number(index+1),content);label->setColor(QColor(\"#e7f0ff\"));label->"
                     "setFixedHeight(64);content->addWidget(label);}view->setWidget(content);preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EParallaxView(preview);
            view->setFixedSize(480, 220);
            view->setSpeed(1);
            auto *background = new EImage;
            background->setSource("qrc:/example/images/gallery/tree.jpg");
            background->setFillMode(EImage::PreserveAspectCrop);
            view->setBackgroundWidget(background);
            auto *content = new EContainer;
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(16, 16, 16, 16);
            for (int index = 0; index < 8; ++index)
            {
                auto *label = new EText((chinese ? QStringLiteral("内容区域 ") : QString("Content area ")) +
                                            QString::number(index + 1),
                                        content);
                label->setColor(QColor("#e7f0ff"));
                label->setFixedHeight(64);
                content->addWidget(label);
            }
            view->setWidget(content);
            preview->addWidget(view);
            cases.append(
                {tr("FollowingBackground"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EParallaxView(preview);view->setFixedSize(480,220);view->setSpeed(1);auto "
                     "*background=new EImage; "
                     "background->setSource(\"qrc:/example/images/gallery/"
                     "tree.jpg\");background->setFillMode(EImage::PreserveAspectCrop);view->setBackgroundWidget("
                     "background);auto *content=new "
                     "EContainer;content->setSpacing(20);content->contentLayout()->setContentsMargins(16,16,16,16);for("
                     "int index=0;index<8;++index){auto *label=new EText((chinese ? QStringLiteral(\"内容区域 \") : "
                     "QString(\"Content area "
                     "\"))+QString::number(index+1),content);label->setColor(QColor(\"#e7f0ff\"));label->"
                     "setFixedHeight(64);content->addWidget(label);}view->setWidget(content);preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EAnimateOnScroll")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EScrollbar(preview);
            view->setFixedSize(340, 180);
            auto *content = new QWidget;
            content->setMinimumSize(320, 500);
            auto *hint = new EText((chinese ? QStringLiteral("向下滚动 ↓") : QString("Scroll down \u2193")), content);
            hint->setGeometry(0, 0, 320, 100);
            hint->setAlignment(Qt::AlignCenter);
            auto *card = new ERectangle(content);
            card->setGeometry(0, 240, 280, 90);
            card->setRadius(8);
            card->setColor(QColor("#409eff"));
            auto *label = new EText((chinese ? QStringLiteral("滚动动画") : QString("Scroll animation")), card);
            label->setColor(Qt::white);
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(card->rect());
            view->setWidget(content);
            auto *animation = new EAnimateOnScroll(preview);
            animation->setTarget(card);
            animation->setOnce(false);
            preview->addWidget(view);
            cases.append(
                {tr("PrimeAnimateOnScrollCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EScrollbar(preview);view->setFixedSize(340,180);auto *content=new "
                     "QWidget;content->setMinimumSize(320,500);auto *hint=new EText((chinese ? "
                     "QStringLiteral(\"向下滚动 ↓\") : QString(\"Scroll down "
                     "\\u2193\")),content);hint->setGeometry(0,0,320,100);hint->setAlignment(Qt::AlignCenter);auto "
                     "*card=new "
                     "ERectangle(content);card->setGeometry(0,240,280,90);card->setRadius(8);card->setColor(QColor(\"#"
                     "409eff\"));auto *label=new EText((chinese ? QStringLiteral(\"滚动动画\") : QString(\"Scroll "
                     "animation\")),card);label->setColor(Qt::white);label->setAlignment(Qt::AlignCenter);label->"
                     "setGeometry(card->rect());view->setWidget(content);auto *animation=new "
                     "EAnimateOnScroll(preview);animation->setTarget(card);animation->setOnce(false);preview->"
                     "addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EScrollbar(preview);
            view->setFixedSize(340, 180);
            auto *content = new QWidget;
            content->setMinimumSize(320, 500);
            auto *hint = new EText((chinese ? QStringLiteral("向下滚动 ↓") : QString("Scroll down \u2193")), content);
            hint->setGeometry(0, 0, 320, 100);
            hint->setAlignment(Qt::AlignCenter);
            auto *card = new ERectangle(content);
            card->setGeometry(0, 240, 280, 90);
            card->setRadius(8);
            card->setColor(QColor("#409eff"));
            auto *label = new EText((chinese ? QStringLiteral("滚动动画") : QString("Scroll animation")), card);
            label->setColor(Qt::white);
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(card->rect());
            view->setWidget(content);
            auto *animation = new EAnimateOnScroll(preview);
            animation->setTarget(card);
            animation->setOnce(false);
            preview->addWidget(view);
            cases.append(
                {tr("PrimeAnimateOnScrollCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EScrollbar(preview);view->setFixedSize(340,180);auto *content=new "
                     "QWidget;content->setMinimumSize(320,500);auto *hint=new EText((chinese ? "
                     "QStringLiteral(\"向下滚动 ↓\") : QString(\"Scroll down "
                     "\\u2193\")),content);hint->setGeometry(0,0,320,100);hint->setAlignment(Qt::AlignCenter);auto "
                     "*card=new "
                     "ERectangle(content);card->setGeometry(0,240,280,90);card->setRadius(8);card->setColor(QColor(\"#"
                     "409eff\"));auto *label=new EText((chinese ? QStringLiteral(\"滚动动画\") : QString(\"Scroll "
                     "animation\")),card);label->setColor(Qt::white);label->setAlignment(Qt::AlignCenter);label->"
                     "setGeometry(card->rect());view->setWidget(content);auto *animation=new "
                     "EAnimateOnScroll(preview);animation->setTarget(card);animation->setOnce(false);preview->"
                     "addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EScrollbar(preview);
            view->setFixedSize(340, 180);
            auto *content = new QWidget;
            content->setMinimumSize(320, 500);
            auto *hint = new EText((chinese ? QStringLiteral("向下滚动 ↓") : QString("Scroll down \u2193")), content);
            hint->setGeometry(0, 0, 320, 100);
            hint->setAlignment(Qt::AlignCenter);
            auto *card = new ERectangle(content);
            card->setGeometry(0, 240, 280, 90);
            card->setRadius(8);
            card->setColor(QColor("#409eff"));
            auto *label = new EText((chinese ? QStringLiteral("滚动动画") : QString("Scroll animation")), card);
            label->setColor(Qt::white);
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(card->rect());
            view->setWidget(content);
            auto *animation = new EAnimateOnScroll(preview);
            animation->setTarget(card);
            animation->setOnce(true);
            preview->addWidget(view);
            cases.append(
                {tr("PrimeAnimateOnScrollCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EScrollbar(preview);view->setFixedSize(340,180);auto *content=new "
                     "QWidget;content->setMinimumSize(320,500);auto *hint=new EText((chinese ? "
                     "QStringLiteral(\"向下滚动 ↓\") : QString(\"Scroll down "
                     "\\u2193\")),content);hint->setGeometry(0,0,320,100);hint->setAlignment(Qt::AlignCenter);auto "
                     "*card=new "
                     "ERectangle(content);card->setGeometry(0,240,280,90);card->setRadius(8);card->setColor(QColor(\"#"
                     "409eff\"));auto *label=new EText((chinese ? QStringLiteral(\"滚动动画\") : QString(\"Scroll "
                     "animation\")),card);label->setColor(Qt::white);label->setAlignment(Qt::AlignCenter);label->"
                     "setGeometry(card->rect());view->setWidget(content);auto *animation=new "
                     "EAnimateOnScroll(preview);animation->setTarget(card);animation->setOnce(true);preview->addWidget("
                     "view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EScrollbar(preview);
            view->setFixedSize(340, 180);
            auto *content = new QWidget;
            content->setMinimumSize(320, 500);
            auto *hint = new EText((chinese ? QStringLiteral("向下滚动 ↓") : QString("Scroll down \u2193")), content);
            hint->setGeometry(0, 0, 320, 100);
            hint->setAlignment(Qt::AlignCenter);
            auto *card = new ERectangle(content);
            card->setGeometry(0, 240, 280, 90);
            card->setRadius(8);
            card->setColor(QColor("#409eff"));
            auto *label = new EText((chinese ? QStringLiteral("滚动动画") : QString("Scroll animation")), card);
            label->setColor(Qt::white);
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(card->rect());
            view->setWidget(content);
            auto *animation = new EAnimateOnScroll(preview);
            animation->setTarget(card);
            animation->setOnce(false);
            animation->setViewport(view->viewport());
            preview->addWidget(view);
            cases.append(
                {tr("PrimeAnimateOnScrollCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EScrollbar(preview);view->setFixedSize(340,180);auto *content=new "
                     "QWidget;content->setMinimumSize(320,500);auto *hint=new EText((chinese ? "
                     "QStringLiteral(\"向下滚动 ↓\") : QString(\"Scroll down "
                     "\\u2193\")),content);hint->setGeometry(0,0,320,100);hint->setAlignment(Qt::AlignCenter);auto "
                     "*card=new "
                     "ERectangle(content);card->setGeometry(0,240,280,90);card->setRadius(8);card->setColor(QColor(\"#"
                     "409eff\"));auto *label=new EText((chinese ? QStringLiteral(\"滚动动画\") : QString(\"Scroll "
                     "animation\")),card);label->setColor(Qt::white);label->setAlignment(Qt::AlignCenter);label->"
                     "setGeometry(card->rect());view->setWidget(content);auto *animation=new "
                     "EAnimateOnScroll(preview);animation->setTarget(card);animation->setOnce(false);animation->"
                     "setViewport(view->viewport());preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new EScrollbar(preview);
            view->setFixedSize(340, 180);
            auto *content = new QWidget;
            content->setMinimumSize(320, 500);
            auto *hint = new EText((chinese ? QStringLiteral("向下滚动 ↓") : QString("Scroll down \u2193")), content);
            hint->setGeometry(0, 0, 320, 100);
            hint->setAlignment(Qt::AlignCenter);
            auto *card = new ERectangle(content);
            card->setGeometry(0, 240, 280, 90);
            card->setRadius(8);
            card->setColor(QColor("#409eff"));
            auto *label = new EText((chinese ? QStringLiteral("滚动动画") : QString("Scroll animation")), card);
            label->setColor(Qt::white);
            label->setAlignment(Qt::AlignCenter);
            label->setGeometry(card->rect());
            view->setWidget(content);
            auto *animation = new EAnimateOnScroll(preview);
            animation->setTarget(card);
            animation->setOnce(false);
            animation->setDuration(600);
            animation->setEnterEffect("slideInUp");
            preview->addWidget(view);
            cases.append(
                {tr("PrimeAnimateOnScrollCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*view=new EScrollbar(preview);view->setFixedSize(340,180);auto *content=new "
                     "QWidget;content->setMinimumSize(320,500);auto *hint=new EText((chinese ? "
                     "QStringLiteral(\"向下滚动 ↓\") : QString(\"Scroll down "
                     "\\u2193\")),content);hint->setGeometry(0,0,320,100);hint->setAlignment(Qt::AlignCenter);auto "
                     "*card=new "
                     "ERectangle(content);card->setGeometry(0,240,280,90);card->setRadius(8);card->setColor(QColor(\"#"
                     "409eff\"));auto *label=new EText((chinese ? QStringLiteral(\"滚动动画\") : QString(\"Scroll "
                     "animation\")),card);label->setColor(Qt::white);label->setAlignment(Qt::AlignCenter);label->"
                     "setGeometry(card->rect());view->setWidget(content);auto *animation=new "
                     "EAnimateOnScroll(preview);animation->setTarget(card);animation->setOnce(false);animation->"
                     "setDuration(600);animation->setEnterEffect(\"slideInUp\");preview->addWidget(view);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
