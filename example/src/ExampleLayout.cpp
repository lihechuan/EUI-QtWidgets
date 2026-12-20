#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QScrollBar>
#include <QResizeEvent>

#include "ExampleWindow.h"
#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

namespace
{
class ResponsiveRow : public ERow
{
public:
    using ERow::ERow;

protected:
    void resizeEvent(QResizeEvent *event) override;
};

void ResponsiveRow::resizeEvent(QResizeEvent *event)
{
    ERow::resizeEvent(event);
    if (viewportWidth() != width())
        setViewportWidth(width());
}

class MasonryPreview : public QWidget
{
public:
    explicit MasonryPreview(QWidget *parent);

protected:
    void resizeEvent(QResizeEvent *event) override;
};

MasonryPreview::MasonryPreview(QWidget *parent) : QWidget(parent)
{
    new EStaggeredLayout(this);
}
void MasonryPreview::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    static_cast<EStaggeredLayout *>(layout())->setColumns(width() < 500 ? 2 : 4);
}

EContainer *layoutColumn(QWidget *parent)
{
    auto *content = new EContainer(parent);
    content->setSpacing(16);
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    return content;
}

class GridLabel : public EText
{
public:
    using EText::EText;

protected:
    void paintEvent(QPaintEvent *) override;
};

void GridLabel::paintEvent(QPaintEvent *)
{
    const auto geometry = property("euiLayoutRect").isValid() ? property("euiLayoutRect")
                                                            : parentWidget()->property("euiLayoutRect");
    QPainter painter(this);
    if (property("galleryGridBorder").toBool())
        EControlStyle::drawSurface(painter, rect(), 4, Qt::transparent, ETheme::instance()->border());
    painter.setFont(font());
    painter.setPen(color());
    QRectF bounds(rect());
    if (geometry.isValid())
    {
        const auto area = geometry.toRectF();
        bounds.setX(area.x() - qRound(area.x()));
        bounds.setWidth(area.width());
    }
    EControlStyle::drawCenteredText(painter, bounds, text());
}

EText *gridLabel(const QString &text, const QString &color, QWidget *parent, int height, int radius = 8)
{
    auto *label = new GridLabel(text, parent);
    label->setAlignment(Qt::AlignCenter);
    label->setFixedHeight(height);
    label->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    label->setStyleSheet(QString("background:%1; color:white; border-radius:%2px;").arg(color).arg(radius));
    label->setColor(Qt::white);
    label->setProperty("galleryLayoutFill", QColor(color));
    label->setProperty("galleryLayoutRadius", radius);
    return label;
}

QString spaceCode(const QStringList &texts, const QString &settings, bool tags = false)
{
    QString code = "#include <EUI.h>\n\nauto *space = new EUI::ESpace(parent);\n" + settings;
    for (int i = 0; i < texts.size(); ++i)
    {
        if (tags)
            code += QString("\nauto *tag%1 = new EUI::ETag(space);\ntag%1->setText(QStringLiteral(\"%2\"));\n"
                            "space->addWidget(tag%1);\n")
                        .arg(i)
                        .arg(texts[i]);
        else
            code += QString("space->addWidget(new EUI::EButton(QStringLiteral(\"%1\"), space));\n").arg(texts[i]);
    }
    return code;
}

QList<ExampleCase> rowExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    const QStringList colors{"#409eff", "#67c23a", "#909399"};
    for (int group = 0; group < 5; ++group)
    {
        const bool responsive = group == 0 || group == 4;
        auto *row             = responsive ? new ResponsiveRow(parent) : new ERow(parent);
        row->setObjectName("galleryRowSpecimen");
        row->setGutter(responsive ? 12 : 16);
        QString code = "#include <EUI.h>\n\n";
        if (responsive)
            code += "struct ResponsiveRow : EUI::ERow\n{\n    using ERow::ERow;\n"
                    "    void resizeEvent(QResizeEvent *event) override\n    {\n        ERow::resizeEvent(event);\n"
                    "        if (viewportWidth() != width())\n            setViewportWidth(width());\n    }\n};\n\n"
                    "auto *row = new ResponsiveRow(parent);\n";
        else
            code += "auto *row = new EUI::ERow(parent);\n";
        code += QString("row->setGutter(%1);\n").arg(row->horizontalGutter());
        if (group == 3)
        {
            row->setAlign(Qt::AlignVCenter);
            row->setJustify("space-between");
            code += "row->setAlign(Qt::AlignVCenter);\nrow->setJustify(\"space-between\");\n";
            const QStringList texts{tr("ActionA"), tr("PrimaryAction"), tr("ActionB")};
            for (int i = 0; i < texts.size(); ++i)
            {
                auto *button = new EButton(texts[i], row);
                if (i == 1)
                {
                    button->setSize(ESize::Large);
                    button->setStyleType(EStyle::Primary);
                }
                row->addWidget(button, 0);
                code +=
                    QString("auto *button%1 = new EUI::EButton(QStringLiteral(\"%2\"), row);\n").arg(i).arg(texts[i]);
                if (i == 1)
                    code += "button1->setSize(EUI::ESize::Large);\nbutton1->setStyleType(EUI::EStyle::Primary);\n";
                code += QString("row->addWidget(button%1, 0);\n").arg(i);
            }
        }
        else
        {
            for (int i = 0; i < (responsive ? 3 : 2); ++i)
            {
                auto *col      = new ECol(row);
                const int span = group == 1 && i == 1 ? 16 : 8;
                col->setSpan(span);
                QString text = group == 1   ? QString("%1 / 24").arg(span)
                               : group == 2 ? i == 0 ? "8 / offset 4" : "8 / 24"
                               : group == 4 ? tr("ResponsiveLabel")
                               : i == 0     ? "xs 24 / sm 12 / md 8"
                                            : "Responsive column";
                if (group == 2 && i == 0)
                    col->setOffset(4);
                if (responsive)
                {
                    col->setResponsive(0, {{"span", 24}});
                    col->setResponsive(768, {{"span", group == 0 && i == 2 ? 24 : 12}});
                    col->setResponsive(992, {{"span", 8}});
                }
                const auto color = group == 4 && i == 2 ? QStringLiteral("#f56c6c") : colors[i];
                auto *label      = gridLabel(text, color, col, responsive ? group == 4 ? 60 : 56 : 64);
                if (group == 1)
                {
                    label->setProperty("galleryRegular", true);
                    label->setProperty("galleryGridBorder", true);
                    const auto refresh = [label]
                    {
                        label->setStyleSheet("background:transparent; border:1px solid transparent;");
                        label->setColor(ETheme::instance()->text());
                    };
                    QObject::connect(ETheme::instance(), &ETheme::changed, label, refresh);
                    refresh();
                }
                col->addWidget(label);
                row->addWidget(col);
                code += QString("\nauto *column%1 = new EUI::ECol(row);\ncolumn%1->setSpan(%2);\n").arg(i).arg(span);
                if (group == 2 && i == 0)
                    code += "column0->setOffset(4);\n";
                if (responsive)
                    code += QString("column%1->setResponsive(0, {{\"span\", 24}});\n"
                                    "column%1->setResponsive(768, {{\"span\", %2}});\n"
                                    "column%1->setResponsive(992, {{\"span\", 8}});\n")
                                .arg(i)
                                .arg(group == 0 && i == 2 ? 24 : 12);
                code +=
                    QString("auto *label%1 = new EUI::EText(QStringLiteral(\"%2\"), column%1);\n"
                            "label%1->setAlignment(Qt::AlignCenter);\nlabel%1->setFixedHeight(%3);\n"
                            "label%1->setStyleSheet(\"background:%4; color:white; border-radius:8px;\");\n"
                            "label%1->setColor(Qt::white);\ncolumn%1->addWidget(label%1);\nrow->addWidget(column%1);\n")
                        .arg(i)
                        .arg(text)
                        .arg(responsive ? group == 4 ? 60 : 56 : 64)
                        .arg(color);
            }
        }
        const char *titles[]{
            "ResponsiveGridAndAlignment", "BasicUsage", "GridOffsets", "RowAlignment", "ResponsiveRow"};
        cases.append({tr(titles[group]), code, row, {}, {}, group < 2});
    }
    return cases;
}

QList<ExampleCase> spaceExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *space = new ESpace(parent);
        QString settings;
        QStringList texts;
        if (group == 0)
        {
            space->setSize(QSize(20, 14));
            space->setSpacer(QString::fromUtf8("·"));
            settings = "space->setSize(QSize(20, 14));\nspace->setSpacer(QString::fromUtf8(\"·\"));\n";
            texts    = QStringList{"Design", "Components", "Interaction", "Accessibility"};
        }
        else if (group == 1)
        {
            space->setSize(16);
            settings = "space->setSize(16);\n";
            texts    = QStringList{tr("Create"), tr("Edit"), tr("Save")};
        }
        else if (group == 3)
        {
            space->setSize(QSize(12, 20));
            space->setMaximumWidth(360);
            space->setSpacer(QString::fromUtf8("·"));
            settings = "space->setSize(QSize(12, "
                       "20));\nspace->setMaximumWidth(360);\nspace->setSpacer(QString::fromUtf8(\"·\"));\n";
            texts    = QStringList{"QML", "Qt Quick", "C++", tr("Design"), "Windows", "macOS"};
        }
        else
        {
            texts = QStringList{tr("Design"), tr("Engineering"), tr("Publish")};
            space->setMaximumWidth(480);
            settings = "space->setMaximumWidth(480);\n";
            if (group == 2)
            {
                space->setSize(20);
                space->setOrientation(Qt::Vertical);
                space->setAlignment(Qt::AlignLeft);
                settings +=
                    "space->setSize(20);\nspace->setOrientation(Qt::Vertical);\nspace->setAlignment(Qt::AlignLeft);\n";
            }
            else
            {
                space->setSize(12);
                space->setFill(true);
                space->setFillRatio(100);
                settings += "space->setSize(12);\nspace->setFill(true);\nspace->setFillRatio(100);\n";
            }
        }
        for (const auto &text : texts)
            if (group == 3)
            {
                auto *tag = new ETag(space);
                tag->setText(text);
                space->addWidget(tag);
            }
            else
                space->addWidget(new EButton(text, space));
        const char *titles[]{
            "PairGapsWrappingAndSpacers", "BasicUsage", "VerticalSpacing", "WrappingAndSeparators", "EqualWidthSpace"};
        cases.append({tr(titles[group]), spaceCode(texts, settings, group == 3), space, {}, {}, group < 2});
    }
    return cases;
}

QList<ExampleCase> appBarExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    auto *preview = new ESpace(parent);
    auto *open    = new EButton(chinese ? QStringLiteral("打开预览窗口") : QString("Open preview window"), preview);
    open->setObjectName("galleryOpenAppBarPreview");
    preview->addWidget(open);
    preview->contentLayout()->addStretch();
    QObject::connect(
        open,
        &QPushButton::clicked,
        preview,
        [parent, chinese]
        {
            auto *owner  = parent->window();
            auto *window = owner->findChild<EApplicationWindow *>("galleryAppBarPreview", Qt::FindDirectChildrenOnly);
            if (window)
            {
                window->show();
                return;
            }
            window = new EApplicationWindow(owner);
            window->setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
            window->setAttribute(Qt::WA_DontShowOnScreen, owner->testAttribute(Qt::WA_DontShowOnScreen));
            window->setAttribute(Qt::WA_QuitOnClose, false);
            window->setAttribute(Qt::WA_DeleteOnClose);
            window->setObjectName("galleryAppBarPreview");
            window->resize(620, 260);
            auto *body = new EContainer(window);
            body->setSpacing(0);
            body->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *bar      = new EAppBar(body);
            auto *language = new ETextButton(bar);
            language->setObjectName("galleryAppBarPreviewLanguage");
            bar->addActionWidget(language);
            bar->addActionWidget(new EThemeSwitch(bar));
            body->addWidget(bar);
            auto *label = new EText(body);
            label->setWordWrap(true);
            label->setAlignment(Qt::AlignCenter);
            label->setContentsMargins(24, 24, 24, 24);
            body->addWidget(label, 1);
            window->setCentralWidget(body);
            const auto translate = [window, bar, language, label](bool nextChinese)
            {
                window->setProperty("chinese", nextChinese);
                window->setWindowTitle(galleryText("Eui", nextChinese));
                bar->setTitle(galleryText("Eui", nextChinese));
                label->setText(galleryText("AppBarPreview", nextChinese));
                language->setText(galleryText(nextChinese ? "English" : "SimplifiedChinese", nextChinese));
            };
            translate(chinese);
            if (auto *gallery = qobject_cast<ExampleWindow *>(owner))
            {
                QObject::connect(gallery, &ExampleWindow::languageChanged, window, translate);
                QObject::connect(language,
                                 &QPushButton::clicked,
                                 gallery,
                                 [gallery, window] { gallery->setChinese(!window->property("chinese").toBool()); });
            }
            window->show();
        });
    QString code = "#include <EUI.h>\n\nauto *window = new EUI::EApplicationWindow(parent);\n"
                   "window->setWindowFlags(Qt::Window | Qt::FramelessWindowHint);\nwindow->resize(620, 260);\n"
                   "auto *body = new EUI::EContainer(window);\nbody->contentLayout()->setContentsMargins(0, 0, 0, 0);\n"
                   "auto *bar = new EUI::EAppBar(body);\nbar->setTitle(QStringLiteral(\"EUI\"));\n"
                   "bar->addActionWidget(new EUI::EThemeSwitch(bar));\nbody->addWidget(bar);\n"
                   "body->addWidget(new EUI::EText(QStringLiteral(\"EUI\"), body), 1);\n"
                   "window->setCentralWidget(body);\nwindow->show();";
    QList<ExampleCase> cases{{tr("BasicUsage"), code, preview, tr("AppBarIntroduction")}};
    for (int group = 0; group < 4; ++group)
    {
        auto *sample = new EAppBar(parent);
        sample->setShowClose(false);
        sample->setShowMaximize(false);
        sample->setShowMinimize(false);
        sample->setTitle(tr(group == 3 ? "EUIDesignSystemAProjectNameThatShould" : "EUIWorkspace"));
        code = "#include <EUI.h>\n\nauto *bar = new EUI::EAppBar(parent);\n"
               "bar->setShowClose(false);\nbar->setShowMaximize(false);\nbar->setShowMinimize(false);\n";
        code += QString("bar->setTitle(QStringLiteral(\"%1\"));\n").arg(sample->title());
        if (group == 0)
        {
            sample->setIconSource(int(EIcons::IconType::PALETTE));
            code += "bar->setIconSource(int(EUI::EIcons::IconType::PALETTE));";
        }
        else if (group == 1)
        {
            sample->setTextColor(QColor("#e7f0ff"));
            sample->setBackgroundColor(QColor("#173958"));
            code += "bar->setTextColor(QColor(\"#e7f0ff\"));\nbar->setBackgroundColor(QColor(\"#173958\"));";
        }
        else if (group == 2)
        {
            auto *help = new ETextButton(tr("Help"), sample);
            sample->addActionWidget(help);
            code += QString("bar->addActionWidget(new EUI::ETextButton(QStringLiteral(\"%1\"), bar));").arg(tr("Help"));
        }
        const char *titles[]{"TitleIcon", "AppBarColors", "AppBarActions", "AppBarTruncation"};
        cases.append({tr(titles[group]), code, sample, {}, {}, false});
    }
    return cases;
}

QList<ExampleCase> containerExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"BasicUsage", "HeaderAndMain", "AsideAndMain", "MainAndFooter", "NestedWorkspace"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *container = layoutColumn(parent);
        container->setFixedHeight(group == 0 ? 210 : 200);
        container->setSpacing(0);
        QString code = "#include <EUI.h>\n\nauto *container = new EUI::EContainer(parent);\n"
                       "container->contentLayout()->setContentsMargins(0, 0, 0, 0);\ncontainer->setSpacing(0);\n";
        code += QString("container->setFixedHeight(%1);\n").arg(group == 0 ? 210 : 200);
        const auto append = [&tr, &code, group](EContainer *host,
                                         const QString &hostName,
                                         const QString &type,
                                         const QString &variable,
                                         const char *key,
                                         int stretch)
        {
            EContainer *region = type == "EHeader"   ? static_cast<EContainer *>(new EHeader(host))
                                 : type == "EFooter" ? static_cast<EContainer *>(new EFooter(host))
                                 : type == "EAside"  ? static_cast<EContainer *>(new EAside(host))
                                                     : new EMain(host);
            auto *label        = new EText(tr(key), region);
            label->setWordWrap(true);
            if (group == 0)
                label->setProperty("galleryRegular", true);
            region->addWidget(label);
            host->addWidget(region, stretch);
            code += QString("auto *%1 = new EUI::%2(%3);\n"
                            "%1->addWidget(new EUI::EText(QStringLiteral(\"%4\"), %1));\n%3->addWidget(%1, %5);\n")
                        .arg(variable, type, hostName, tr(key))
                        .arg(stretch);
            return region;
        };
        if (group == 0 || group == 1 || group == 4)
            append(container,
                   "container",
                   "EHeader",
                   "header",
                   group == 0   ? "HeaderNavigation"
                   : group == 4 ? "ProjectName"
                                : "WorkspaceHeader",
                   0);
        if (group == 0 || group == 2 || group == 4)
        {
            auto *body = layoutColumn(container);
            body->setOrientation(Qt::Horizontal);
            body->setSpacing(0);
            container->addWidget(body, 1);
            code += "auto *body = new EUI::EContainer(container);\nbody->setOrientation(Qt::Horizontal);\n"
                    "body->contentLayout()->setContentsMargins(0, 0, 0, "
                    "0);\nbody->setSpacing(0);\ncontainer->addWidget(body, 1);\n";
            auto *aside = append(body,
                                 "body",
                                 "EAside",
                                 "aside",
                                 group == 0   ? "Sidebar"
                                 : group == 4 ? "Directory"
                                              : "ResourceDirectory",
                                 0);
            aside->setFixedWidth(group == 0 ? 180 : 120);
            code += QString("aside->setFixedWidth(%1);\n").arg(group == 0 ? 180 : 120);
            append(body, "body", "EMain", "main", group == 4 ? "Canvas" : group == 2 ? "ProjectContent" : "MainContent", 1);
        }
        else
            append(container, "container", "EMain", "main", group == 3 ? "MainWorkspace" : "MainContentArea", 1);
        if (group == 0 || group == 3 || group == 4)
            append(container, "container", "EFooter", "footer", group == 4 ? "Saved2" : group == 3 ? "StatusBar" : "Footer", 0);
        cases.append({tr(titles[group]), code, container, {}, {}, group == 0});
    }
    return cases;
}

QList<ExampleCase> masonryExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{"BasicUsage", "TwoColumns", "CompactMasonry", "ResponsiveColumns", "SingleColumn"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        const QList<int> heights =
            group == 0 ? QList<int>{90, 150, 110, 180, 120, 80} : QList<int>{80, 120, 100, 64, 110, 90};
        auto *content = group == 3 ? static_cast<QWidget *>(new MasonryPreview(parent)) : new QWidget(parent);
        auto *layout  = group == 3 ? static_cast<EStaggeredLayout *>(content->layout()) : new EStaggeredLayout(content);
        const int columns = group == 1 ? 2 : group == 4 ? 1 : group == 3 ? 4 : 3;
        const int spacing = group == 2 ? 8 : group == 3 ? 16 : group == 4 ? 20 : 12;
        layout->setColumns(columns);
        layout->setSpacing(spacing);
        QString code = "#include <EUI.h>\n\nauto *content = new QWidget(parent);\n"
                       "auto *layout = new EUI::EStaggeredLayout(content);\n";
        code += QString("layout->setColumns(%1);\nlayout->setSpacing(%2);\n").arg(columns).arg(spacing);
        if (group == 3)
        {
            code = "#include <EUI.h>\n#include <QResizeEvent>\n\nclass MasonryPreview : public QWidget {\n"
                   "public:\n    explicit MasonryPreview(QWidget *parent) : QWidget(parent) { new "
                   "EUI::EStaggeredLayout(this); }\n"
                   "protected:\n    void resizeEvent(QResizeEvent *event) override {\n"
                   "        QWidget::resizeEvent(event);\n        static_cast<EUI::EStaggeredLayout "
                   "*>(layout())->setColumns(width() < 500 ? 2 : 4);\n"
                   "    }\n};\nauto *content = new MasonryPreview(parent);\n"
                   "auto *layout = static_cast<EUI::EStaggeredLayout *>(content->layout());\nlayout->setSpacing(16);\n";
        }
        for (int i = 0; i < heights.size(); ++i)
        {
            const auto color = group == 0 ? ETheme::instance()->surface().name() : i % 2 ? "#67c23a" : "#409eff";
            auto *tile       = gridLabel(group == 0 ? QString::number(i + 1) : tr("PanelNumber").arg(i + 1),
                                   color,
                                   content,
                                   heights[i],
                                   group == 0 ? 6 : 12);
            if (group == 0)
            {
                tile->setStyleSheet("border-radius:6px; background:palette(alternate-base);");
                tile->setProperty("galleryRegular", true);
            }
            layout->addWidget(tile);
            code += QString("auto *tile%1 = new EUI::EText(QStringLiteral(\"%2\"), content);\n"
                            "tile%1->setFixedHeight(%3);\ntile%1->setAlignment(Qt::AlignCenter);\n"
                            "tile%1->setStyleSheet(\"background:%4; border-radius:12px;\");\n"
                            "tile%1->setColor(Qt::white);\nlayout->addWidget(tile%1);\n")
                        .arg(i)
                        .arg(tile->text())
                        .arg(heights[i])
                        .arg(color);
            if (group == 0)
            {
                const auto refresh = [tile]
                {
                    const auto tokens = EControlStyle::tokens();
                    tile->setStyleSheet(QString("background:%1; border-radius:6px;").arg(tokens.surfacePressed.name()));
                    tile->setColor(tokens.textRegular);
                    tile->setProperty("galleryLayoutFill", tokens.surfacePressed);
                };
                QObject::connect(ETheme::instance(), &ETheme::changed, tile, refresh);
                refresh();
                code += QString("const auto refresh%1 = [tile%1] {\n"
                                "    const bool dark = EUI::ETheme::instance()->dark();\n"
                                "    tile%1->setStyleSheet(QString(\"background:%2; border-radius:6px;\").arg(dark ? "
                                "\"#303030\" : \"#f5f5f5\"));\n"
                                "    tile%1->setColor(QColor(dark ? \"#c0c4cc\" : \"#6c6e72\"));\n};\n"
                                "QObject::connect(EUI::ETheme::instance(), &EUI::ETheme::changed, tile%1, "
                                "refresh%1);\nrefresh%1();\n")
                            .arg(i)
                            .arg("%1");
            }
        }
        cases.append({tr(titles[group]), code, content, {}, {}, group == 0});
    }
    return cases;
}

QList<ExampleCase> scrollbarExamples(bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{
        "ScrollPositioningAndEdgeMasks", "BasicUsage", "PersistentScrollbar", "HorizontalScrolling", "ScrollPosition"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        auto *content = layoutColumn(parent);
        content->setSpacing(group == 0 ? 12 : 16);
        auto *scroll = new EScrollbar(content);
        const int height = group < 2 ? 160 : group == 3 ? 140 : group == 4 ? 180 : 200;
        scroll->setFixedHeight(height);
        if (group != 1)
            scroll->setMaximumWidth(group == 0 ? 560 : 480);
        if (group == 0 || group == 3)
        {
            scroll->setEdgeMask(true);
            scroll->setMaskSize(group == 3 ? 32 : 40);
        }
        scroll->setAlways(group == 0 || group == 2);
        auto *body = layoutColumn(scroll);
        body->setSpacing(group == 0 ? 8 : 12);
        QString code = "#include <EUI.h>\n#include <QScrollBar>\n\nauto *content = new EUI::EContainer(parent);\n"
                       "content->contentLayout()->setContentsMargins(0, 0, 0, 0);\n";
        code += QString("content->setSpacing(%1);\nauto *scroll = new EUI::EScrollbar(content);\n"
                        "scroll->setFixedHeight(%2);\nscroll->setAlways(%3);\n")
                    .arg(group == 0 ? 12 : 16).arg(height).arg(group == 0 || group == 2 ? "true" : "false");
        if (group != 1)
            code += QString("scroll->setMaximumWidth(%1);\n").arg(group == 0 ? 560 : 480);
        if (group == 0 || group == 3)
            code += QString("scroll->setEdgeMask(true);\nscroll->setMaskSize(%1);\n").arg(group == 3 ? 32 : 24);
        code += QString("auto *body = new EUI::EContainer(scroll);\n"
                        "body->contentLayout()->setContentsMargins(0, 0, 0, 0);\nbody->setSpacing(%1);\n")
                    .arg(group == 0 ? 8 : 12);
        if (group == 0)
        {
            for (int i = 0; i < 12; ++i)
            {
                auto *card = new ECard(body);
                card->setHeader(QString("Item %1").arg(i + 1));
                card->contentLayout()->setContentsMargins(12, 12, 12, 12);
                body->addWidget(card);
            }
            code += "for (int i = 0; i < 12; ++i)\n{\n    auto *card = new EUI::ECard(body);\n"
                    "    card->setHeader(QString(\"Item %1\").arg(i + 1));\n"
                    "    card->contentLayout()->setContentsMargins(12, 12, 12, 12);\n    body->addWidget(card);\n}\n";
        }
        else if (group == 1)
        {
            for (int i = 0; i < 20; ++i)
            {
                auto *label = new EText(tr("ScrollableItem1").arg(i + 1), body);
                label->setProperty("galleryRegular", true);
                body->addWidget(label);
            }
            code += QString("for (int i = 0; i < 20; ++i)\n    body->addWidget(new "
                            "EUI::EText(QStringLiteral(\"%1\").arg(i + 1), body));\n").arg(tr("ScrollableItem1"));
        }
        else
        {
            auto *text = new EText(tr(group == 3 ? "DesignDevelopDeploy"
                                     : group == 4 ? "ScrollToSeeTheCurrentPosition" : "ScrollableContentSample"), body);
            body->addWidget(text);
            code += QString("auto *text = new EUI::EText(QStringLiteral(\"%1\"), body);\nbody->addWidget(text);\n")
                        .arg(QString(text->text()).replace('\\', "\\\\").replace('"', "\\\"").replace('\n', "\\n"));
            if (group == 3)
            {
                body->setFixedSize(900, 100);
                auto font = text->font();
                font.setPixelSize(24);
                text->setFont(font);
                scroll->setWidgetResizable(false);
                code += "body->setFixedSize(900, 100);\nscroll->setWidgetResizable(false);\n"
                        "auto font = text->font();\nfont.setPixelSize(24);\ntext->setFont(font);\n";
            }
            else
            {
                text->setFixedHeight(group == 2 ? 600 : 500);
                code += QString("text->setFixedHeight(%1);\n").arg(group == 2 ? 600 : 500);
            }
        }
        scroll->setWidget(body);
        content->addWidget(scroll);
        code += "scroll->setWidget(body);\ncontent->addWidget(scroll);\n";
        if (group == 0 || group == 2)
        {
            auto *actions = new ESpace(content);
            actions->setSize(8);
            actions->contentLayout()->setAlignment(Qt::AlignLeft);
            content->addWidget(actions);
            code += "auto *actions = new EUI::ESpace(content);\nactions->setSize(8);\n"
                    "actions->contentLayout()->setAlignment(Qt::AlignLeft);\ncontent->addWidget(actions);\n";
            for (int i = 0; i < (group == 0 ? 2 : 1); ++i)
            {
                const auto text = tr(i ? "BackToTop2" : group == 0 ? "ScrollToBottom" : "ScrollToTheEnd");
                auto *button = new EButton(text, actions);
                actions->addWidget(button);
                QObject::connect(button, &QPushButton::clicked, scroll,
                                 [scroll, i] { scroll->setScrollTop(i ? 0 : scroll->verticalScrollBar()->maximum()); });
                code += QString("auto *button%1 = new EUI::EButton(QStringLiteral(\"%2\"), actions);\n"
                                "actions->addWidget(button%1);\nQObject::connect(button%1, &QPushButton::clicked, scroll, "
                                "[scroll] { scroll->setScrollTop(%3); });\n")
                            .arg(i).arg(text, i ? "0" : "scroll->verticalScrollBar()->maximum()");
            }
        }
        if (group == 4)
        {
            auto *status = new EText(tr("ScrollPosition2") + "0", content);
            content->addWidget(status);
            QObject::connect(scroll->verticalScrollBar(), &QScrollBar::valueChanged, status,
                             [status, prefix = tr("ScrollPosition2")](int value) { status->setText(prefix + QString::number(value)); });
            code += QString("auto *status = new EUI::EText(QStringLiteral(\"%1\") + \"0\", content);\ncontent->addWidget(status);\n"
                            "QObject::connect(scroll->verticalScrollBar(), &QScrollBar::valueChanged, status, "
                            "[status](int value) { status->setText(QStringLiteral(\"%1\") + QString::number(value)); });\n")
                        .arg(tr("ScrollPosition2"));
        }
        cases.append({tr(titles[group]), code, content, {}, {}, group < 2});
    }
    return cases;
}

QList<ExampleCase> splitterExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    const char *titles[]{
        "DragSizingCollapseAndDeferredResizing", "BasicUsage", "VerticalSplitter", "PanelConstraints", "PanelCollapse"};
    QList<ExampleCase> cases;
    for (int group = 0; group < 5; ++group)
    {
        if (name == "ESplitterPanel" && group == 1)
            continue;
        auto *content  = layoutColumn(parent);
        auto *splitter = new ESplitter(content);
        splitter->setFixedHeight(group < 2 ? group == 0 ? 180 : 160 : 200);
        auto *first  = new ESplitterPanel(splitter);
        auto *second = new ESplitterPanel(splitter);
        first->contentLayout()->setContentsMargins(0, 0, 0, 0);
        second->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *firstCard  = new ECard(first);
        auto *secondCard = new ECard(second);
        firstCard->setHeader(name == "ESplitterPanel" && group == 0 ? QStringLiteral("20% ≤ panel ≤ 70%") : tr("Resources"));
        secondCard->setHeader(tr(name == "ESplitterPanel" && group == 0 ? "DemoRemainingSpace" : "Workspace"));
        first->addWidget(firstCard, 1);
        second->addWidget(secondCard, 1);
        if (group == 1)
        {
            delete firstCard;
            delete secondCard;
            for (int i = 0; i < 2; ++i)
            {
                auto *panel = i ? second : first;
                auto *label = gridLabel(tr(i ? "RightPanel" : "LeftPanel"), "transparent", panel, 160, 4);
                label->setProperty("galleryGridBorder", true);
                label->setStyleSheet("background:transparent; border:1px solid transparent;");
                label->setProperty("galleryRegular", true);
                panel->addWidget(label, 1);
            }
        }
        first->setMinimumExtent(group == 0 || group == 3 ? 100 : 0);
        first->setPanelSize(group == 1 ? QVariant(200) : QVariant(group == 2 ? "40%" : "35%"));
        second->setMinimumExtent(group == 0 ? 120 : 80);
        if (group == 0 || group == 4)
            first->setCollapsible(true);
        if (group == 2)
            splitter->setOrientation(Qt::Vertical);
        if (group == 3)
            first->setMaximumExtent("70%");
        if (name == "ESplitterPanel" && group == 0)
        {
            first->setPanelSize("40%");
            first->setMinimumExtent("20%");
            first->setMaximumExtent("70%");
            second->setMinimumExtent(100);
        }
        QString code = "#include <EUI.h>\n\nauto *content = new EUI::EContainer(parent);\n"
                       "content->contentLayout()->setContentsMargins(0, 0, 0, 0);\ncontent->setSpacing(16);\n"
                       "auto *splitter = new EUI::ESplitter(content);\n";
        code += QString("splitter->setFixedHeight(%1);\n").arg(splitter->height());
        if (group == 2)
            code += "splitter->setOrientation(Qt::Vertical);\n";
        code += "auto *first = new EUI::ESplitterPanel(splitter);\nauto *second = new EUI::ESplitterPanel(splitter);\n";
        code += QString("first->setPanelSize(\"%1\");\nfirst->setMinimumExtent(%2);\nsecond->setMinimumExtent(%3);\n")
                    .arg(group == 2 ? "40%" : "35%")
                    .arg(group == 0 || group == 3 ? 100 : 0)
                    .arg(group == 0 ? 120 : 80);
        if (group == 0 || group == 4)
            code += "first->setCollapsible(true);\n";
        if (group == 3)
            code += "first->setMaximumExtent(\"70%\");\n";
        if (name == "ESplitterPanel" && group == 0)
            code += "first->setPanelSize(\"40%\");\nfirst->setMinimumExtent(\"20%\");\nfirst->setMaximumExtent(\"70%\")"
                    ";\nsecond->setMinimumExtent(100);\n";
        code += QString("first->contentLayout()->setContentsMargins(0, 0, 0, 0);\n"
                        "second->contentLayout()->setContentsMargins(0, 0, 0, 0);\n"
                        "auto *firstCard = new EUI::ECard(first);\nfirstCard->setHeader(QStringLiteral(\"%1\"));\n"
                        "first->addWidget(firstCard, 1);\nauto *secondCard = new EUI::ECard(second);\n"
                        "secondCard->setHeader(QStringLiteral(\"%2\"));\nsecond->addWidget(secondCard, 1);\n")
                    .arg(tr(group == 1 ? "LeftPanel" : "Resources"), tr(group == 1 ? "RightPanel" : "Workspace"));
        if (group == 0 && name == "ESplitter")
        {
            auto *lazy = new ESwitch(content);
            lazy->setText(tr("ResizeAfterRelease"));
            content->addWidget(lazy);
            QObject::connect(
                lazy, &QCheckBox::toggled, splitter, [splitter](bool checked) { splitter->setOpaqueResize(!checked); });
            code +=
                QString("auto *lazy = new "
                        "EUI::ESwitch(content);\nlazy->setText(QStringLiteral(\"%1\"));\ncontent->addWidget(lazy);\n"
                        "QObject::connect(lazy, &QCheckBox::toggled, splitter, [splitter](bool checked) { "
                        "splitter->setOpaqueResize(!checked); });\n")
                    .arg(tr("ResizeAfterRelease"));
        }
        if (group == 4)
        {
            auto *collapse = new EButton(tr("CollapseRestore"), content);
            content->addWidget(collapse);
            QObject::connect(
                collapse, &QPushButton::clicked, first, [first] { first->setCollapsed(!first->collapsed()); });
            code += QString("auto *collapse = new EUI::EButton(QStringLiteral(\"%1\"), "
                            "content);\ncontent->addWidget(collapse);\n"
                            "QObject::connect(collapse, &QPushButton::clicked, first, [first] { "
                            "first->setCollapsed(!first->collapsed()); });\n")
                        .arg(tr("CollapseRestore"));
        }
        content->addWidget(splitter);
        code += "content->addWidget(splitter);";
        cases.append({tr(name == "ESplitterPanel" && group == 0 ? "PercentageSizesAndConstraints" : titles[group]),
                      code,
                      content,
                      {},
                      {},
                      group < 2});
    }
    if (name == "ESplitterPanel")
    {
        auto *splitter = new ESplitter(parent);
        splitter->setFixedHeight(180);
        auto *fixed = new ESplitterPanel(splitter);
        fixed->setMinimumExtent(160);
        fixed->setMaximumExtent(160);
        fixed->setPanelSize(160);
        fixed->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *fixedCard = new ECard(fixed);
        fixedCard->setHeader(tr("FixedResourceSidebar"));
        fixed->addWidget(fixedCard, 1);
        auto *adaptive = new ESplitterPanel(splitter);
        adaptive->setMinimumExtent(80);
        adaptive->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *adaptiveCard = new ECard(adaptive);
        adaptiveCard->setHeader(tr("AdaptiveWorkspace"));
        adaptive->addWidget(adaptiveCard, 1);
        cases.append({tr("FixedPanel"),
                      "#include <EUI.h>\n\nauto *splitter = new EUI::ESplitter(parent);\n"
                      "splitter->setFixedHeight(180);\nauto *fixed = new EUI::ESplitterPanel(splitter);\n"
                      "fixed->setMinimumExtent(160);\nfixed->setMaximumExtent(160);\nfixed->setPanelSize(160);\n"
                      "auto *adaptive = new EUI::ESplitterPanel(splitter);\nadaptive->setMinimumExtent(80);",
                      splitter,
                      {},
                      {},
                      false});
    }
    return cases;
}
}

QList<ExampleCase> layoutExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name == "ERow")
        return rowExamples(chinese, parent);
    if (name == "ESpace")
        return spaceExamples(chinese, parent);
    if (name == "EAppBar")
        return appBarExamples(chinese, parent);
    if (name == "EContainer")
        return containerExamples(chinese, parent);
    if (name == "EScrollbar")
        return scrollbarExamples(chinese, parent);
    if (name == "EStaggeredLayout")
        return masonryExamples(chinese, parent);
    if (name == "ESplitter" || name == "ESplitterPanel")
        return splitterExamples(name, chinese, parent);
    return {};
}
