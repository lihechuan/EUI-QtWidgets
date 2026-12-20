#include <QTimer>
#include <QPainter>
#include <QScroller>
#include <QClipboard>
#include <QScrollBar>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QApplication>
#include <QRegularExpression>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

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
            before->setContentsMargins(0, 0, 0, before->sizeHint().height() % 2);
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
            after->setContentsMargins(0, 0, 0, after->sizeHint().height() % 2);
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
before->setContentsMargins(0, 0, 0, before->sizeHint().height() % 2);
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
after->setContentsMargins(0, 0, 0, after->sizeHint().height() % 2);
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
before->setContentsMargins(0, 0, 0, before->sizeHint().height() % 2);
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
after->setContentsMargins(0, 0, 0, after->sizeHint().height() % 2);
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
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *watermark = new EWatermark(preview);
            watermark->setFixedHeight(260);
            watermark->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            watermark->setZIndex(9);
            watermark->setRotate(-18);
            watermark->setTileSize({150, 72});
            watermark->setGap({42, 30});
            watermark->setOffset({16, 10});
            watermark->setContent(QStringList{"EUI", chinese ? QStringLiteral("内部资料") : QString("Internal use")});
            auto font = watermark->font();
            font.setPixelSize(15);
            font.setBold(true);
            watermark->setFont(font);
            auto *surface = new ERectangle;
            surface->setRadius(8);
            auto *layout = new QVBoxLayout(surface);
            layout->setContentsMargins(40, 0, 40, 0);
            auto *body = new EText(text("WatermarksOverlayContentWithoutTakingUpLayout"), surface);
            body->setWordWrap(true);
            body->setAlignment(Qt::AlignCenter);
            layout->addWidget(body, 0, Qt::AlignVCenter);
            watermark->setContentWidget(surface);
            preview->addWidget(watermark);
            auto *help = new EText(text("TheWatermarkOverlaysTheContentWhileButtonsAnd"), preview);
            help->setWordWrap(true);
            preview->addWidget(help);
            const auto refresh = [watermark, surface, body, help]
            {
                const auto tokens = EControlStyle::tokens();
                watermark->setColor(ETheme::instance()->primary());
                surface->setColor(tokens.surfaceHover);
                body->setColor(tokens.textRegular);
                help->setColor(tokens.textRegular);
            };
            QObject::connect(ETheme::instance(), &ETheme::changed, preview, refresh);
            refresh();
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *watermark = new EWatermark(preview);
watermark->setFixedHeight(260);
watermark->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
watermark->setZIndex(9);
watermark->setRotate(-18);
watermark->setTileSize({150, 72});
watermark->setGap({42, 30});
watermark->setOffset({16, 10});
watermark->setContent(QStringList{"EUI", chinese ? QStringLiteral("内部资料") : QString("Internal use")});
auto font = watermark->font();
font.setPixelSize(15);
font.setBold(true);
watermark->setFont(font);
auto *surface = new ERectangle;
surface->setRadius(8);
auto *layout = new QVBoxLayout(surface);
layout->setContentsMargins(40, 0, 40, 0);
auto *body = new EText(text("WatermarksOverlayContentWithoutTakingUpLayout"), surface);
body->setWordWrap(true);
body->setAlignment(Qt::AlignCenter);
layout->addWidget(body, 0, Qt::AlignVCenter);
watermark->setContentWidget(surface);
preview->addWidget(watermark);
auto *help = new EText(text("TheWatermarkOverlaysTheContentWhileButtonsAnd"), preview);
help->setWordWrap(true);
preview->addWidget(help);
const auto refresh = [watermark, surface, body, help]
{
    const auto tokens = EControlStyle::tokens();
    watermark->setColor(ETheme::instance()->primary());
    surface->setColor(tokens.surfaceHover);
    body->setColor(tokens.textRegular);
    help->setColor(tokens.textRegular);
};
QObject::connect(ETheme::instance(), &ETheme::changed, preview, refresh);
refresh();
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *watermark = new EWatermark(preview);
            watermark->setMaximumWidth(480);
            watermark->setFixedHeight(180);
            auto *document = new ECard;
            document->setHeader(text("ProjectDocument"));
            auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
            label->setWordWrap(true);
            document->addWidget(label);
            watermark->setContentWidget(document);
            watermark->setContent(QStringList{"EUI / INTERNAL", "2026"});
            preview->addWidget(watermark);
            cases.append(
                {tr("MultilineWatermark"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *watermark = new EWatermark(preview);
watermark->setMaximumWidth(480);
watermark->setFixedHeight(180);
auto *document = new ECard;
document->setHeader(text("ProjectDocument"));
auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
label->setWordWrap(true);
document->addWidget(label);
watermark->setContentWidget(document);
watermark->setContent(QStringList{"EUI / INTERNAL", "2026"});
preview->addWidget(watermark);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *watermark = new EWatermark(preview);
            watermark->setMaximumWidth(480);
            watermark->setFixedHeight(180);
            auto *document = new ECard;
            document->setHeader(text("ProjectDocument"));
            auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
            label->setWordWrap(true);
            document->addWidget(label);
            watermark->setContentWidget(document);
            watermark->setRotate(-35);
            watermark->setText("EUI");
            watermark->setTileSize({100, 64});
            watermark->setGap({32, 24});
            preview->addWidget(watermark);
            cases.append(
                {tr("WatermarkSpacing"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *watermark = new EWatermark(preview);
watermark->setMaximumWidth(480);
watermark->setFixedHeight(180);
auto *document = new ECard;
document->setHeader(text("ProjectDocument"));
auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
label->setWordWrap(true);
document->addWidget(label);
watermark->setContentWidget(document);
watermark->setRotate(-35);
watermark->setText("EUI");
watermark->setTileSize({100, 64});
watermark->setGap({32, 24});
preview->addWidget(watermark);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *watermark = new EWatermark(preview);
            watermark->setMaximumWidth(480);
            watermark->setFixedHeight(180);
            auto *document = new ECard;
            document->setHeader(text("ProjectDocument"));
            auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
            label->setWordWrap(true);
            document->addWidget(label);
            watermark->setContentWidget(document);
            watermark->setTileSize({72, 72});
            watermark->setImage(QUrl("qrc:/example/eui-mark.svg"));
            preview->addWidget(watermark);
            cases.append(
                {tr("ImageWatermark"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *watermark = new EWatermark(preview);
watermark->setMaximumWidth(480);
watermark->setFixedHeight(180);
auto *document = new ECard;
document->setHeader(text("ProjectDocument"));
auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
label->setWordWrap(true);
document->addWidget(label);
watermark->setContentWidget(document);
watermark->setTileSize({72, 72});
watermark->setImage(QUrl("qrc:/example/eui-mark.svg"));
preview->addWidget(watermark);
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *watermark = new EWatermark(preview);
            watermark->setMaximumWidth(480);
            watermark->setFixedHeight(180);
            auto *document = new ECard;
            document->setHeader(text("ProjectDocument"));
            auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
            label->setWordWrap(true);
            document->addWidget(label);
            watermark->setContentWidget(document);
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
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *watermark = new EWatermark(preview);
watermark->setMaximumWidth(480);
watermark->setFixedHeight(180);
auto *document = new ECard;
document->setHeader(text("ProjectDocument"));
auto *label = new EText(text("TheWatermarkCoversTheDocumentContent"), document);
label->setWordWrap(true);
document->addWidget(label);
watermark->setContentWidget(document);
watermark->setRotate(0);
watermark->setText("CONFIDENTIAL");
watermark->setColor(QColor("#409eff"));
watermark->setOffset({30, 10});
auto font = watermark->font();
font.setPixelSize(18);
watermark->setFont(font);
preview->addWidget(watermark);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EShadow")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *stage = new QWidget(preview);
            stage->setFixedHeight(170);
            stage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            auto *layout  = new QVBoxLayout(stage);
            auto *surface = new ERectangle(stage);
            surface->setRadius(8);
            surface->setFixedSize(220, 100);
            layout->addWidget(surface, 0, Qt::AlignCenter);
            auto *shadow = new EShadow(stage);
            shadow->setRadius(8);
            shadow->setElevation(8);
            shadow->attach(surface);
            auto *title = new EText(chinese ? QStringLiteral("控件层次") : QStringLiteral("Elevation"), surface);
            auto font   = title->font();
            font.setPixelSize(18);
            title->setFont(font);
            title->setGeometry(surface->rect());
            title->setAlignment(Qt::AlignCenter);
            preview->addWidget(stage);
            auto *label = new EText(chinese ? QStringLiteral("阴影高度") : QStringLiteral("Shadow elevation"), preview);
            preview->addWidget(label);
            auto *slider = new ESlider(preview);
            slider->setRange(0, 32);
            slider->setValue(8);
            slider->setFixedWidth(280);
            preview->addWidget(slider);
            QObject::connect(slider, &QSlider::valueChanged, shadow, &EShadow::setElevation);
            const auto colors = [surface, title, label]
            {
                const auto palette = EControlStyle::tokens();
                surface->setColor(palette.surface);
                title->setColor(palette.textRegular);
                label->setColor(palette.textRegular);
            };
            QObject::connect(ETheme::instance(), &ETheme::changed, stage, colors);
            colors();
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *stage = new QWidget(preview);
stage->setFixedHeight(170);
stage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
auto *layout  = new QVBoxLayout(stage);
auto *surface = new ERectangle(stage);
surface->setRadius(8);
surface->setFixedSize(220, 100);
layout->addWidget(surface, 0, Qt::AlignCenter);
auto *shadow = new EShadow(stage);
shadow->setRadius(8);
shadow->setElevation(8);
shadow->attach(surface);
auto *title = new EText(chinese ? QStringLiteral("控件层次") : QStringLiteral("Elevation"), surface);
auto font   = title->font();
font.setPixelSize(18);
title->setFont(font);
title->setGeometry(surface->rect());
title->setAlignment(Qt::AlignCenter);
preview->addWidget(stage);
auto *label = new EText(chinese ? QStringLiteral("阴影高度") : QStringLiteral("Shadow elevation"), preview);
preview->addWidget(label);
auto *slider = new ESlider(preview);
slider->setRange(0, 32);
slider->setValue(8);
slider->setFixedWidth(280);
preview->addWidget(slider);
QObject::connect(slider, &QSlider::valueChanged, shadow, &EShadow::setElevation);
const auto colors = [surface, title, label]
{
    const auto palette = EControlStyle::tokens();
    surface->setColor(palette.surface);
    title->setColor(palette.textRegular);
    label->setColor(palette.textRegular);
};
QObject::connect(ETheme::instance(), &ETheme::changed, stage, colors);
colors();
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            preview->setSpacing(16);
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *form      = new ESpace(preview);
            form->setSize(16);
            form->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            const auto field = [form, text](const char *key, QWidget *widget, int width)
            {
                auto *column = new EContainer(form);
                auto *label  = new EText(text(key), column);
                column->setSpacing(8);
                column->setFixedWidth(width);
                column->contentLayout()->setContentsMargins(0, 0, 0, 0);
                widget->setFixedWidth(width);
                column->addWidget(label);
                column->addWidget(widget);
                form->addWidget(column);
                return label;
            };
            auto *categories = new ESelect(form);
            auto *effects    = new ESelect(form);
            auto *duration   = new ESpinBox(form);
            auto *distance   = new ESlider(form);
            categories->setObjectName("animationCategorySelector");
            effects->setObjectName("animationEffectSelector");
            duration->setObjectName("animationDurationInput");
            distance->setObjectName("animationDistanceInput");
            duration->setRange(0, 2000);
            duration->setNumberStep(50);
            duration->setEditable(true);
            duration->setValue(300);
            distance->setRange(0, 80);
            distance->setValue(24);
            field("AnimationCategory", categories, 200);
            field("AnimationEffect", effects, 200);
            field("AnimationDuration", duration, duration->sizeHint().width());
            auto *distanceLabel = field("AnimationDistance", distance, 180);
            preview->addWidget(form);
            auto *count = new EText(preview);
            count->setObjectName("animationEffectCount");
            count->setWordWrap(true);
            preview->addWidget(count);
            auto *stage = new QWidget(preview);
            stage->setFixedHeight(180);
            stage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            auto *layout = new QVBoxLayout(stage);
            auto *card   = new ERectangle(stage);
            card->setFixedSize(220, 100);
            card->setObjectName("animationPreviewCard");
            card->setRadius(12);
            layout->addWidget(card, 0, Qt::AlignCenter);
            auto *logo = new EText("EUI", card);
            auto font  = logo->font();
            font.setPixelSize(28);
            font.setWeight(QFont::DemiBold);
            logo->setFont(font);
            logo->setColor(Qt::white);
            EControlStyle::centerLabel(logo, logo->sizeHint());
            preview->addWidget(stage);
            auto *tools = new ESpace(preview);
            auto *play  = new EButton(text("AnimationPlay"), tools);
            auto *reset = new EButton(text("AnimationReset"), tools);
            auto *copy  = new EButton(text("AnimationCopyCall"), tools);
            tools->setSize(12);
            tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            play->setStyleType(EStyle::Primary);
            play->setObjectName("animationPlayButton");
            reset->setObjectName("animationResetButton");
            copy->setObjectName("animationCopyButton");
            tools->addWidget(play);
            tools->addWidget(reset);
            tools->addWidget(copy);
            preview->addWidget(tools);
            auto *invocation = new ECopyableText(preview);
            invocation->setObjectName("animationInvocation");
            auto codeFont = invocation->font();
            codeFont.setFamily("Consolas");
            codeFont.setPixelSize(14);
            invocation->setFont(codeFont);
            preview->addWidget(invocation);
            const auto colors = [card, invocation]
            {
                const auto color = QColor(ETheme::instance()->dark() ? "#7da5ff" : "#3267e8");
                card->setColor(color);
                invocation->setColor(color);
            };
            colors();
            QObject::connect(ETheme::instance(), &ETheme::changed, preview, colors);
            const auto showCall = [=]
            {
                distanceLabel->setText(text("AnimationDistance").arg(distance->value()));
                invocation->setText(
                    QStringLiteral("EAnimation::play(animationCard, \"%1\", {{\"duration\", %2}, {\"distance\", %3}});")
                        .arg(effects->value().toString())
                        .arg(duration->numberValue().toInt())
                        .arg(distance->value()));
            };
            const auto category = [text](const char *key, const char *pattern)
            {
                return QVariantMap{{"label", text(key)}, {"value", QString::fromLatin1(pattern)}};
            };
            categories->setOptions({
                category("AnimationAll", "all"),
                category("AnimationFade", "fade"),
                category("AnimationSlide", "slide"),
                category("AnimationScaleZoom", "scale|zoom"),
                category("AnimationRotateRoll", "rotate|roll|spin"),
                category("AnimationBounce", "bounce"),
                category("AnimationFlip", "flip"),
                category("AnimationAttention", "shake|pulse|swing|tada|wobble|jello|rubberBand|flash|heartBeat|headShake"),
                category("AnimationLightSpeed", "lightSpeed")});
            const auto filter = [=]
            {
                const auto pattern = categories->value().toString();
                const auto names   = EAnimation::effects();
                const auto active  = pattern == "all" ? names : names.filter(QRegularExpression("^(" + pattern + ")"));
                QVariantList options;
                for (const auto &effect : active)
                    options.append(effect);
                effects->setOptions(options);
                effects->setValue(active.value(0));
                count->setText(text("AnimationCount").arg(active.size()).arg(names.size()));
                showCall();
            };
            categories->setValue("all");
            filter();
            QObject::connect(categories, &ESelect::valueChanged, preview, filter);
            QObject::connect(effects, &ESelect::valueChanged, preview, showCall);
            QObject::connect(duration, &ESpinBox::numberValueChanged, preview, showCall);
            QObject::connect(distance, &QSlider::valueChanged, preview, showCall);
            QObject::connect(play,
                             &EButton::clicked,
                             card,
                             [=]
                             {
                                 EAnimation::play(card,
                                                  effects->value().toString(),
                                                  {{"duration", duration->numberValue()}, {"distance", distance->value()}});
                             });
            QObject::connect(reset, &EButton::clicked, card, [card] { EAnimation::stop(card); });
            QObject::connect(copy,
                             &EButton::clicked,
                             invocation,
                             [invocation] { QApplication::clipboard()->setText(invocation->text()); });
            const auto source = [invocation]
            {
                return QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
auto *animationCard = new ERectangle(parent);
animationCard->setFixedSize(220, 100);
animationCard->setColor(QColor("#3267e8"));
animationCard->setRadius(12);
auto *button = new EButton("Play", parent);
QObject::connect(button, &EButton::clicked, animationCard, [animationCard] {
    %1
});
)CPP")
                    .arg(invocation->text());
            };
            cases.append({tr("AnimationPlayground"), source(), preview});
            cases.last().bindSource = [invocation, source](ECodeView *code)
            {
                const auto update = [code, source] { code->setCode(source()); };
                QObject::connect(invocation, &QTextEdit::textChanged, code, update);
                update();
            };
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *input = new EInput(preview);
            input->setFixedWidth(320);
            input->setPlaceholderText(text("AnimationInputHint"));
            preview->addWidget(input);
            auto *button = new EButton(text("AnimationShake"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, input, [input] { EAnimation::play(input, "shake"); });
            cases.append(
                {tr("AnimationShake"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *input = new EInput(preview);
input->setFixedWidth(320);
input->setPlaceholderText(text("AnimationInputHint"));
preview->addWidget(input);
auto *button = new EButton(text("AnimationShake"), preview);
preview->addWidget(button);
QObject::connect(button, &EButton::clicked, input, [input] { EAnimation::play(input, "shake"); });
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
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *button = new EButton(text("AnimationPulse"), preview);
            preview->addWidget(button);
            button->setStyleType(EStyle::Primary);
            QObject::connect(button, &EButton::clicked, button, [button] { EAnimation::play(button, "pulse"); });
            cases.append(
                {tr("AnimationPulse"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *button = new EButton(text("AnimationPulse"), preview);
preview->addWidget(button);
button->setStyleType(EStyle::Primary);
QObject::connect(button, &EButton::clicked, button, [button] { EAnimation::play(button, "pulse"); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EText("EUI Animation", preview);
            label->setObjectName("animationFadeLabel");
            auto font = label->font();
            font.setPixelSize(24);
            label->setFont(font);
            preview->addWidget(label);
            auto *buttons = new ESpace(preview);
            buttons->setSize(12);
            buttons->setWrap(true);
            for (const auto &effect : QStringList{"fadeOut", "fadeIn"})
            {
                auto *action = new EButton(effect, buttons);
                buttons->addWidget(action);
                QObject::connect(action, &EButton::clicked, label, [label, effect] { EAnimation::play(label, effect); });
            }
            preview->addWidget(buttons);
            cases.append(
                {tr("AnimationFade"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EText("EUI Animation", preview);
label->setObjectName("animationFadeLabel");
auto font = label->font();
font.setPixelSize(24);
label->setFont(font);
preview->addWidget(label);
auto *buttons = new ESpace(preview);
buttons->setSize(12);
buttons->setWrap(true);
for (const auto &effect : QStringList{"fadeOut", "fadeIn"})
{
    auto *action = new EButton(effect, buttons);
    buttons->addWidget(action);
    QObject::connect(action, &EButton::clicked, label, [label, effect] { EAnimation::play(label, effect); });
}
preview->addWidget(buttons);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            preview->setFixedHeight(140);
            auto *button = new EButton(text("AnimationLayout"), preview);
            preview->contentLayout()->addWidget(button, 0, Qt::AlignCenter);
            QObject::connect(button, &EButton::clicked, button, [button]
            {
                EAnimation::play(button, "slideInUp", {{"duration", 500}, {"distance", 32}});
            });
            cases.append(
                {tr("AnimationLayout"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
preview->setFixedHeight(140);
auto *button = new EButton(text("AnimationLayout"), preview);
preview->contentLayout()->addWidget(button, 0, Qt::AlignCenter);
QObject::connect(button, &EButton::clicked, button, [button]
{
    EAnimation::play(button, "slideInUp", {{"duration", 500}, {"distance", 32}});
});
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EAcrylic")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *stage = new QWidget(preview);
            stage->setFixedHeight(240);
            auto *layers   = new QGridLayout(stage);
            auto *backdrop = new EImage(stage);
            layers->setContentsMargins(0, 0, 0, 0);
            backdrop->setSource("qrc:/example/images/gallery/lake.jpg");
            backdrop->setFillMode(EImage::PreserveAspectCrop);
            layers->addWidget(backdrop, 0, 0);
            auto *glass = new EAcrylic(stage);
            glass->setFixedSize(320, 170);
            glass->setSourceItem(backdrop);
            QObject::connect(backdrop, &EImage::loaded, glass, &EAcrylic::refresh);
            glass->setRadius(8);
            glass->setBlurRadius(24);
            glass->setTintOpacity(.65);
            layers->addWidget(glass, 0, 0, Qt::AlignCenter);
            auto *title = new EText(chinese ? QStringLiteral("模糊与色调") : QStringLiteral("Blur and tint"), glass);
            auto font   = title->font();
            font.setBold(true);
            font.setPixelSize(20);
            title->setFont(font);
            EControlStyle::centerLabel(title, title->sizeHint());
            preview->addWidget(stage);
            auto *tools = new ESpace(preview);
            tools->setSize(20);
            tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            const auto slider = [tools](const QString &text, int maximum, int value)
            {
                auto *column = new EContainer(tools);
                auto *label  = new EText(text, column);
                auto *input  = new ESlider(column);
                column->setSpacing(8);
                column->setFixedWidth(200);
                column->contentLayout()->setContentsMargins(0, 0, 0, 0);
                input->setRange(0, maximum);
                input->setValue(value);
                column->addWidget(label);
                column->addWidget(input);
                tools->addWidget(column);
                return input;
            };
            auto *blur = slider(chinese ? QStringLiteral("模糊半径") : QStringLiteral("Blur radius"), 64, 24);
            auto *tint = slider(chinese ? QStringLiteral("色调透明度") : QStringLiteral("Tint opacity"), 20, 13);
            auto *refresh = new EButton(chinese ? QStringLiteral("刷新背景") : QStringLiteral("Refresh backdrop"), tools);
            tools->addWidget(refresh);
            preview->addWidget(tools);
            const auto colors = [tools, title]
            {
                const auto palette = EControlStyle::tokens();
                title->setColor(palette.textPrimary);
                for (auto *label : tools->findChildren<EText *>())
                    label->setColor(palette.textRegular);
            };
            QObject::connect(ETheme::instance(), &ETheme::changed, stage, colors);
            QObject::connect(blur, &QSlider::valueChanged, glass, &EAcrylic::setBlurRadius);
            QObject::connect(tint, &QSlider::valueChanged, glass, [glass](int value) { glass->setTintOpacity(value / 20.); });
            QObject::connect(refresh, &EButton::clicked, glass, &EAcrylic::refresh);
            colors();
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QGridLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *stage = new QWidget(preview);
stage->setFixedHeight(240);
auto *layers   = new QGridLayout(stage);
auto *backdrop = new EImage(stage);
layers->setContentsMargins(0, 0, 0, 0);
backdrop->setSource("qrc:/example/images/gallery/lake.jpg");
backdrop->setFillMode(EImage::PreserveAspectCrop);
layers->addWidget(backdrop, 0, 0);
auto *glass = new EAcrylic(stage);
glass->setFixedSize(320, 170);
glass->setSourceItem(backdrop);
QObject::connect(backdrop, &EImage::loaded, glass, &EAcrylic::refresh);
glass->setRadius(8);
glass->setBlurRadius(24);
glass->setTintOpacity(.65);
layers->addWidget(glass, 0, 0, Qt::AlignCenter);
auto *title = new EText(chinese ? QStringLiteral("模糊与色调") : QStringLiteral("Blur and tint"), glass);
auto font   = title->font();
font.setBold(true);
font.setPixelSize(20);
title->setFont(font);
EControlStyle::centerLabel(title, title->sizeHint());
preview->addWidget(stage);
auto *tools = new ESpace(preview);
tools->setSize(20);
tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
const auto slider = [tools](const QString &text, int maximum, int value)
{
    auto *column = new EContainer(tools);
    auto *label  = new EText(text, column);
    auto *input  = new ESlider(column);
    column->setSpacing(8);
    column->setFixedWidth(200);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    input->setRange(0, maximum);
    input->setValue(value);
    column->addWidget(label);
    column->addWidget(input);
    tools->addWidget(column);
    return input;
};
auto *blur = slider(chinese ? QStringLiteral("模糊半径") : QStringLiteral("Blur radius"), 64, 24);
auto *tint = slider(chinese ? QStringLiteral("色调透明度") : QStringLiteral("Tint opacity"), 20, 13);
auto *refresh = new EButton(chinese ? QStringLiteral("刷新背景") : QStringLiteral("Refresh backdrop"), tools);
tools->addWidget(refresh);
preview->addWidget(tools);
const auto colors = [tools, title]
{
    const auto palette = EControlStyle::tokens();
    title->setColor(palette.textPrimary);
    for (auto *label : tools->findChildren<EText *>())
        label->setColor(palette.textRegular);
};
QObject::connect(ETheme::instance(), &ETheme::changed, stage, colors);
QObject::connect(blur, &QSlider::valueChanged, glass, &EAcrylic::setBlurRadius);
QObject::connect(tint, &QSlider::valueChanged, glass, [glass](int value) { glass->setTintOpacity(value / 20.); });
QObject::connect(refresh, &EButton::clicked, glass, &EAcrylic::refresh);
colors();
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            auto *title = new EText(EConfigProvider::textFor(preview, "AcrylicLabel"), glass);
            auto font = title->font();
            font.setPixelSize(20);
            title->setFont(font);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            cases.append(
                {tr("SubtleAcrylic"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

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
auto *title = new EText(EConfigProvider::textFor(preview, "AcrylicLabel"), glass);
auto font = title->font();
font.setPixelSize(20);
title->setFont(font);
title->setColor(QColor("#e7f0ff"));
title->setAlignment(Qt::AlignCenter);
glass->addWidget(title);
preview->addWidget(stage);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            auto *title = new EText(EConfigProvider::textFor(preview, "AcrylicLabel"), glass);
            auto font = title->font();
            font.setPixelSize(20);
            title->setFont(font);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            cases.append(
                {tr("TintedAcrylic"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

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
auto *title = new EText(EConfigProvider::textFor(preview, "AcrylicLabel"), glass);
auto font = title->font();
font.setPixelSize(20);
title->setFont(font);
title->setColor(QColor("#e7f0ff"));
title->setAlignment(Qt::AlignCenter);
glass->addWidget(title);
preview->addWidget(stage);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            QObject::connect(backdrop, &EImage::loaded, glass, &EAcrylic::refresh);
            glass->setRadius(20);
            glass->setBlurRadius(24);
            glass->setTintOpacity(0.4);
            glass->setNoiseOpacity(0);
            auto *title = new EText(EConfigProvider::textFor(preview, "AcrylicLabel"), glass);
            auto font = title->font();
            font.setPixelSize(20);
            title->setFont(font);
            title->setColor(QColor("#e7f0ff"));
            title->setAlignment(Qt::AlignCenter);
            glass->addWidget(title);
            preview->addWidget(stage);
            cases.append(
                {tr("SmoothGlass"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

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
QObject::connect(backdrop, &EImage::loaded, glass, &EAcrylic::refresh);
glass->setRadius(20);
glass->setBlurRadius(24);
glass->setTintOpacity(0.4);
glass->setNoiseOpacity(0);
auto *title = new EText(EConfigProvider::textFor(preview, "AcrylicLabel"), glass);
auto font = title->font();
font.setPixelSize(20);
title->setFont(font);
title->setColor(QColor("#e7f0ff"));
title->setAlignment(Qt::AlignCenter);
glass->addWidget(title);
preview->addWidget(stage);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *stage = new QWidget(preview);
            stage->setFixedSize(480, 180);
            auto *backdrop = new ERectangle(stage);
            backdrop->setGeometry(stage->rect());
            backdrop->setColor(QColor("#409eff"));
            auto *glass = new EAcrylic(stage);
            glass->setLive(false);
            glass->setGeometry(48, 30, 384, 120);
            glass->setSourceItem(backdrop);
            preview->addWidget(stage);
            auto *refresh = new EButton(EConfigProvider::textFor(preview, "ChangeBackgroundAndRefresh"), preview);
            preview->contentLayout()->addWidget(refresh, 0, Qt::AlignLeft);
            QObject::connect(refresh,
                             &EButton::clicked,
                             glass,
                             [glass, backdrop, alternate = false]() mutable
                             {
                                 alternate = !alternate;
                                 backdrop->setColor(QColor(alternate ? "#67c23a" : "#409eff"));
                                 glass->refresh();
                             });
            cases.append(
                {tr("RefreshCapturedBackground"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *stage = new QWidget(preview);
stage->setFixedSize(480, 180);
auto *backdrop = new ERectangle(stage);
backdrop->setGeometry(stage->rect());
backdrop->setColor(QColor("#409eff"));
auto *glass = new EAcrylic(stage);
glass->setLive(false);
glass->setGeometry(48, 30, 384, 120);
glass->setSourceItem(backdrop);
preview->addWidget(stage);
auto *refresh = new EButton(EConfigProvider::textFor(preview, "ChangeBackgroundAndRefresh"), preview);
preview->contentLayout()->addWidget(refresh, 0, Qt::AlignLeft);
QObject::connect(refresh,
                 &EButton::clicked,
                 glass,
                 [glass, backdrop, alternate = false]() mutable
                 {
                     alternate = !alternate;
                     backdrop->setColor(QColor(alternate ? "#67c23a" : "#409eff"));
                     glass->refresh();
                 });
)CPP"),
                 preview});
        }
        return cases;
    }
    if (name == "EClip")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            class ClipPattern : public QWidget
            {
            public:
                using QWidget::QWidget;

            protected:
                void paintEvent(QPaintEvent *) override
                {
                    QPainter painter(this);
                    painter.setRenderHint(QPainter::Antialiasing);
                    painter.fillRect(rect(), EControlStyle::seed(1));
                    const QPointF center(width() / 2., height() / 4.);
                    painter.translate(center);
                    painter.rotate(-20);
                    painter.translate(-center);
                    painter.fillRect(QRectF(0, 0, width(), height() / 2.), EControlStyle::seed(2));
                }
            };
            auto *clip = new EClip(preview);
            clip->setFixedSize(440, 180);
            clip->setRadius(32);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *pattern = new ClipPattern(clip);
            auto *layout  = new QVBoxLayout(pattern);
            const auto clicks = chinese ? QStringLiteral("点击次数：%1") : QStringLiteral("Clicks: %1");
            auto *button = new EButton(clicks.arg(0), pattern);
            layout->addWidget(button, 0, Qt::AlignCenter);
            QObject::connect(button, &EButton::clicked, button,
                             [button, clicks, count = 0]() mutable { button->setText(clicks.arg(++count)); });
            clip->addWidget(pattern);
            preview->addWidget(clip);
            auto *label = new EText(chinese ? QStringLiteral("圆角半径") : QStringLiteral("Corner radius"), preview);
            label->setColor(EControlStyle::tokens().textRegular);
            preview->addWidget(label);
            auto *radius = new ESlider(preview);
            radius->setRange(0, 80);
            radius->setValue(32);
            radius->setFixedWidth(280);
            preview->addWidget(radius);
            QObject::connect(radius, &QSlider::valueChanged, clip, [clip](int value) { clip->setRadius(value); });
            QObject::connect(ETheme::instance(), &ETheme::changed, label,
                             [label] { label->setColor(EControlStyle::tokens().textRegular); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
class ClipPattern : public QWidget
{
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), EControlStyle::seed(1));
        const QPointF center(width() / 2., height() / 4.);
        painter.translate(center);
        painter.rotate(-20);
        painter.translate(-center);
        painter.fillRect(QRectF(0, 0, width(), height() / 2.), EControlStyle::seed(2));
    }
};
auto *clip = new EClip(preview);
clip->setFixedSize(440, 180);
clip->setRadius(32);
clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *pattern = new ClipPattern(clip);
auto *layout  = new QVBoxLayout(pattern);
const auto clicks = chinese ? QStringLiteral("点击次数：%1") : QStringLiteral("Clicks: %1");
auto *button = new EButton(clicks.arg(0), pattern);
layout->addWidget(button, 0, Qt::AlignCenter);
QObject::connect(button, &EButton::clicked, button,
                 [button, clicks, count = 0]() mutable { button->setText(clicks.arg(++count)); });
clip->addWidget(pattern);
preview->addWidget(clip);
auto *label = new EText(chinese ? QStringLiteral("圆角半径") : QStringLiteral("Corner radius"), preview);
label->setColor(EControlStyle::tokens().textRegular);
preview->addWidget(label);
auto *radius = new ESlider(preview);
radius->setRange(0, 80);
radius->setValue(32);
radius->setFixedWidth(280);
preview->addWidget(radius);
QObject::connect(radius, &QSlider::valueChanged, clip, [clip](int value) { clip->setRadius(value); });
QObject::connect(ETheme::instance(), &ETheme::changed, label,
                 [label] { label->setColor(EControlStyle::tokens().textRegular); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        class ClipGradient : public QWidget
        {
        public:
            using QWidget::QWidget;

        protected:
            void paintEvent(QPaintEvent *) override
            {
                QPainter painter(this);
                painter.translate(width() / 2., height() / 2.);
                painter.rotate(25);
                QLinearGradient gradient(0, -120, 0, 120);
                gradient.setColorAt(0, QColor("#409eff"));
                gradient.setColorAt(1, QColor("#67c23a"));
                painter.fillRect(QRect(-120, -120, 240, 240), gradient);
            }
        };
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(0);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            clip->addWidget(new ClipGradient(clip));
            preview->addWidget(clip);
            cases.append(
                {tr("SquareClip"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>

using namespace EUI;

class ClipGradient : public QWidget
{
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.translate(width() / 2., height() / 2.);
        painter.rotate(25);
        QLinearGradient gradient(0, -120, 0, 120);
        gradient.setColorAt(0, QColor("#409eff"));
        gradient.setColorAt(1, QColor("#67c23a"));
        painter.fillRect(QRect(-120, -120, 240, 240), gradient);
    }
};

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *clip = new EClip(preview);
clip->setFixedSize(180, 180);
clip->setRadius(0);
clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
clip->addWidget(new ClipGradient(clip));
preview->addWidget(clip);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(40);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            clip->addWidget(new ClipGradient(clip));
            preview->addWidget(clip);
            cases.append(
                {tr("RoundedClip"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>

using namespace EUI;

class ClipGradient : public QWidget
{
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.translate(width() / 2., height() / 2.);
        painter.rotate(25);
        QLinearGradient gradient(0, -120, 0, 120);
        gradient.setColorAt(0, QColor("#409eff"));
        gradient.setColorAt(1, QColor("#67c23a"));
        painter.fillRect(QRect(-120, -120, 240, 240), gradient);
    }
};

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *clip = new EClip(preview);
clip->setFixedSize(180, 180);
clip->setRadius(40);
clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
clip->addWidget(new ClipGradient(clip));
preview->addWidget(clip);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *clip = new EClip(preview);
            clip->setFixedSize(180, 180);
            clip->setRadius(90);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            clip->addWidget(new ClipGradient(clip));
            preview->addWidget(clip);
            cases.append(
                {tr("CircleClip"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>

using namespace EUI;

class ClipGradient : public QWidget
{
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.translate(width() / 2., height() / 2.);
        painter.rotate(25);
        QLinearGradient gradient(0, -120, 0, 120);
        gradient.setColorAt(0, QColor("#409eff"));
        gradient.setColorAt(1, QColor("#67c23a"));
        painter.fillRect(QRect(-120, -120, 240, 240), gradient);
    }
};

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *clip = new EClip(preview);
clip->setFixedSize(180, 180);
clip->setRadius(90);
clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
clip->addWidget(new ClipGradient(clip));
preview->addWidget(clip);
)CPP"),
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
        const char *titles[] = {"CoreBorderBeamBasic",
                                "CoreBorderBeamMultiple",
                                "CoreBorderBeamGradient",
                                "CoreBorderBeamOutset",
                                "CoreBorderBeamMotion"};
        QList<ExampleCase> cases;
        for (int index = 0; index < 5; ++index)
        {
            auto *beam = new EBorderBeam(parent);
            beam->setFixedHeight(96);
            beam->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *surface = new ERectangle(beam);
            surface->setRadius(12);
            surface->setBorderWidth(1);
            const auto colors = [surface]
            {
                surface->setColor(ETheme::instance()->surface());
                surface->setBorderColor(ETheme::instance()->border());
            };
            QObject::connect(ETheme::instance(), &ETheme::changed, surface, colors);
            colors();
            beam->addWidget(surface);
            auto *layout = new QVBoxLayout(surface);
            layout->setContentsMargins(0, 0, 0, 0);
            auto code = QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QVBoxLayout>

using namespace EUI;

auto *beam = new EBorderBeam(parent);
beam->setFixedHeight(96);
beam->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *surface = new ERectangle(beam);
surface->setRadius(12);
surface->setBorderWidth(1);
const auto colors = [surface]
{
    surface->setColor(ETheme::instance()->surface());
    surface->setBorderColor(ETheme::instance()->border());
};
QObject::connect(ETheme::instance(), &ETheme::changed, surface, colors);
colors();
beam->addWidget(surface);
auto *layout = new QVBoxLayout(surface);
layout->setContentsMargins(0, 0, 0, 0);
)CPP");
            if (index == 1)
            {
                beam->setCount(3);
                beam->setSize(70);
                code += "beam->setCount(3);\nbeam->setSize(70);\n";
            }
            else if (index == 2)
            {
                beam->setDuration(3);
                beam->setColor(QVariantList{QVariantMap{{"color", "#3267e8"}, {"percent", 0}},
                                            QVariantMap{{"color", "#b65cff"}, {"percent", 100}}});
                code += QStringLiteral(R"CPP(beam->setDuration(3);
beam->setColor(QVariantList{QVariantMap{{"color", "#3267e8"}, {"percent", 0}},
                            QVariantMap{{"color", "#b65cff"}, {"percent", 100}}});
)CPP");
            }
            else if (index == 3)
            {
                beam->setOutset(3);
                beam->setRadius(16);
                beam->setLineWidth(3);
                code += "beam->setOutset(3);\nbeam->setRadius(16);\nbeam->setLineWidth(3);\n";
            }
            if (index == 4)
            {
                beam->setRunning(false);
                auto *toggle = new EButton(tr("CoreSampleSave"), surface);
                layout->addWidget(toggle, 0, Qt::AlignCenter);
                QObject::connect(toggle, &EButton::clicked, beam, [beam] { beam->setRunning(!beam->running()); });
                code += QStringLiteral(R"CPP(beam->setRunning(false);
auto *toggle = new EButton(QStringLiteral("%1"), surface);
layout->addWidget(toggle, 0, Qt::AlignCenter);
QObject::connect(toggle, &EButton::clicked, beam, [beam] { beam->setRunning(!beam->running()); });)CPP")
                            .arg(toggle->text());
            }
            else
            {
                auto *label = new EText(tr("CoreSampleAlpha"), surface);
                layout->addWidget(label, 0, Qt::AlignCenter);
                code += QStringLiteral(R"CPP(auto *label = new EText(QStringLiteral("%1"), surface);
layout->addWidget(label, 0, Qt::AlignCenter);)CPP")
                            .arg(label->text());
            }
            cases.append({tr(titles[index]), code, beam});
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
            label->adjustSize();
            label->move((target->width() - label->width()) / 2, (target->height() - label->height()) / 2);
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            cases.append(
                {tr("PrimeRippleCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->adjustSize();label->move((target->width() - label->width()) / 2, "
                     "(target->height() - label->height()) / 2);preview->addWidget(target);auto *ripple=new "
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
            label->adjustSize();
            label->move((target->width() - label->width()) / 2, (target->height() - label->height()) / 2);
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            ripple->setDuration(900);
            cases.append(
                {tr("PrimeRippleCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->adjustSize();label->move((target->width() - label->width()) / 2, "
                     "(target->height() - label->height()) / 2);preview->addWidget(target);auto *ripple=new "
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
            label->adjustSize();
            label->move((target->width() - label->width()) / 2, (target->height() - label->height()) / 2);
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            ripple->setColor(QColor("#67c23a"));
            cases.append(
                {tr("PrimeRippleCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->adjustSize();label->move((target->width() - label->width()) / 2, "
                     "(target->height() - label->height()) / 2);preview->addWidget(target);auto *ripple=new "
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
            label->adjustSize();
            label->move((target->width() - label->width()) / 2, (target->height() - label->height()) / 2);
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            cases.append(
                {tr("PrimeRippleCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(180,48); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->adjustSize();label->move((target->width() - label->width()) / 2, "
                     "(target->height() - label->height()) / 2);preview->addWidget(target);auto *ripple=new "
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
            label->adjustSize();
            label->move((target->width() - label->width()) / 2, (target->height() - label->height()) / 2);
            preview->addWidget(target);
            auto *ripple = new ERipple(preview);
            ripple->attach(target);
            ripple->setEnabled(false);
            cases.append(
                {tr("PrimeRippleCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview=new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target "
                     "= new ERectangle(preview); auto *label = new EText((chinese ? QStringLiteral(\"点击任意位置\") : "
                     "QString(\"Click anywhere\")), target);target->setFixedSize(280,80); target->setRadius(8); "
                     "target->setColor(QColor(ETheme::instance()->dark() ? \"#262727\" : \"#f5f7fa\")); "
                     "label->setAlignment(Qt::AlignCenter); "
                     "label->adjustSize();label->move((target->width() - label->width()) / 2, "
                     "(target->height() - label->height()) / 2);preview->addWidget(target);auto *ripple=new "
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
        const auto add = [&](const char *title, double speed, bool basic)
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *view = new EParallaxView(preview);
            view->setSpeed(speed);
            view->setFixedHeight(basic ? 280 : 220);
            view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            if (!basic)
                view->setMaximumWidth(480);
            auto *background = new EImage;
            background->setSource("qrc:/example/images/gallery/tree.jpg");
            background->setFillMode(EImage::PreserveAspectCrop);
            auto *shade  = new ERectangle(background);
            auto *layers = new QVBoxLayout(background);
            layers->setContentsMargins(0, 0, 0, 0);
            shade->setColor(QColor("#66000000"));
            layers->addWidget(shade);
            view->setBackgroundWidget(background);
            auto *content = new EContainer;
            content->setSpacing(basic ? 24 : 20);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            const auto prefix = EConfigProvider::textFor(preview, basic ? "ScrollableContent" : "ContentArea");
            for (int index = 0; index < (basic ? 10 : 8); ++index)
            {
                auto *label = new EText(prefix + QString::number(index + 1), content);
                label->setColor(basic ? QColor(Qt::white) : QColor("#e7f0ff"));
                label->setFixedHeight(basic ? 48 : 64);
                content->addWidget(label);
            }
            view->setWidget(content);
            preview->addWidget(view);
            const auto sample = QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QVBoxLayout>

using namespace EUI;
const bool basic   = %1;
const double speed = %2;
const bool chinese = %3;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *view = new EParallaxView(preview);
view->setSpeed(speed);
view->setFixedHeight(basic ? 280 : 220);
view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
if (!basic)
    view->setMaximumWidth(480);
auto *background = new EImage;
background->setSource("qrc:/example/images/gallery/tree.jpg");
background->setFillMode(EImage::PreserveAspectCrop);
auto *shade  = new ERectangle(background);
auto *layers = new QVBoxLayout(background);
layers->setContentsMargins(0, 0, 0, 0);
shade->setColor(QColor("#66000000"));
layers->addWidget(shade);
view->setBackgroundWidget(background);
auto *content = new EContainer;
content->setSpacing(basic ? 24 : 20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
const auto prefix = EConfigProvider::textFor(preview, basic ? "ScrollableContent" : "ContentArea");
for (int index = 0; index < (basic ? 10 : 8); ++index)
{
    auto *label = new EText(prefix + QString::number(index + 1), content);
    label->setColor(basic ? QColor(Qt::white) : QColor("#e7f0ff"));
    label->setFixedHeight(basic ? 48 : 64);
    content->addWidget(label);
}
view->setWidget(content);
preview->addWidget(view);
)CPP")
                                    .arg(basic ? "true" : "false")
                                    .arg(speed)
                                    .arg(chinese ? "true" : "false");
            cases.append({tr(title), sample, preview});
        };
        add("BasicUsage", .35, true);
        add("SubtleParallax", .2, false);
        add("StrongParallax", .7, false);
        add("FixedBackground", 0, false);
        add("FollowingBackground", 1, false);
        return cases;
    }
    if (name == "EAnimateOnScroll")
    {
        QList<ExampleCase> cases;
        for (int i = 0; i < 5; ++i)
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *view = new QScrollArea(preview);
            view->setFixedSize(340, 180);
            view->setFrameShape(QFrame::NoFrame);
            view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            view->viewport()->setAutoFillBackground(false);
            QScroller::grabGesture(view->viewport(), QScroller::LeftMouseButtonGesture);
            auto *content = new QWidget;
            content->setFixedSize(340, 500);
            auto *hint = new EText(EConfigProvider::textFor(preview, "DemoScrollDown"), content);
            hint->adjustSize();
            hint->move((320 - hint->width()) / 2, (100 - hint->height()) / 2);
            auto *card = new ERectangle(content);
            card->setGeometry(0, 240, 280, 90);
            card->setRadius(8);
            card->setColor(QColor("#409eff"));
            auto *label = new EText(EConfigProvider::textFor(preview, "DemoScrollAnimation"), card);
            label->setColor(Qt::white);
            label->adjustSize();
            label->move((280 - label->width()) / 2, (90 - label->height()) / 2);
            view->setWidget(content);
            content->setAutoFillBackground(false);
            auto *animation = new EAnimateOnScroll(preview);
            animation->setTarget(card);
            QString options;
            if (i == 1 || i == 2)
            {
                animation->setOnce(i == 2);
                options = i == 2 ? "animation->setOnce(true);\n" : "animation->setOnce(false);\n";
            }
            else if (i == 3)
            {
                animation->setViewport(view->viewport());
                options = "animation->setViewport(view->viewport());\n";
            }
            else if (i == 4)
            {
                animation->setDuration(600);
                animation->setEnterEffect("slideInUp");
                options = "animation->setDuration(600);\nanimation->setEnterEffect(\"slideInUp\");\n";
            }
            preview->addWidget(view);
            const auto sample = QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScroller>

using namespace EUI;
const bool chinese = %1;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *view = new QScrollArea(preview);
view->setFixedSize(340, 180);
view->setFrameShape(QFrame::NoFrame);
view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
view->viewport()->setAutoFillBackground(false);
QScroller::grabGesture(view->viewport(), QScroller::LeftMouseButtonGesture);
auto *content = new QWidget;
content->setFixedSize(340, 500);
auto *hint = new EText(EConfigProvider::textFor(preview, "DemoScrollDown"), content);
hint->adjustSize();
hint->move((320 - hint->width()) / 2, (100 - hint->height()) / 2);
auto *card = new ERectangle(content);
card->setGeometry(0, 240, 280, 90);
card->setRadius(8);
card->setColor(QColor("#409eff"));
auto *label = new EText(EConfigProvider::textFor(preview, "DemoScrollAnimation"), card);
label->setColor(Qt::white);
label->adjustSize();
label->move((280 - label->width()) / 2, (90 - label->height()) / 2);
view->setWidget(content);
content->setAutoFillBackground(false);
auto *animation = new EAnimateOnScroll(preview);
animation->setTarget(card);
%2preview->addWidget(view);
)CPP")
                                    .arg(chinese ? "true" : "false", options);
            const auto title = galleryText(QString("PrimeAnimateOnScrollCase%1").arg(i + 1), chinese);
            cases.append({title, sample, preview});
        }
        return cases;
    }
    return {};
}
