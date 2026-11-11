#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QListView>
#include <QMetaEnum>
#include <QShortcut>
#include <QClipboard>
#include <QScrollBar>
#include <QTextLayout>
#include <QApplication>
#include <QResizeEvent>
#include <QFontDatabase>
#include <QSharedPointer>
#include <QRegularExpression>
#include <QStandardItemModel>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

namespace
{
QColor galleryColor(const char *light, const char *dark)
{
    return QColor(ETheme::instance()->dark() ? dark : light);
}

EText *caption(const QString &text, QWidget *parent, bool muted = false, bool bold = false)
{
    auto *label = new EText(text, parent);
    auto font   = label->font();
    font.setPixelSize(13);
    font.setBold(bold);
    label->setFont(font);
    label->setProperty(muted ? "galleryMuted" : "galleryText", true);
    return label;
}

EContainer *column(QWidget *parent, int spacing = 16)
{
    auto *widget = new EContainer(parent);
    widget->setSpacing(spacing);
    widget->contentLayout()->setContentsMargins(0, 0, 0, 0);
    return widget;
}

class IconSurface : public EContainer
{
public:
    explicit IconSurface(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

IconSurface::IconSurface(QWidget *parent) : EContainer(parent)
{
    setSpacing(12);
    contentLayout()->setContentsMargins(16, 16, 16, 16);
    connect(ETheme::instance(), &ETheme::changed, this, qOverload<>(&QWidget::update));
}
void IconSurface::paintEvent(QPaintEvent *event)
{
    EContainer::paintEvent(event);
    QPainter painter(this);
    EControlStyle::drawSurface(painter, rect(), 8, galleryColor("#ffffff", "#2b2b2b"), galleryColor("#e0e0e4", "#3a3a3d"));
}

EContainer *surface(QWidget *parent)
{
    return new IconSurface(parent);
}

QString iconCode(const QString &name)
{
    return QString("#include <EUI.h>\n\nauto *icon = new EUI::EIcon(parent);\n"
                   "icon->setIconSize(24);\nicon->setIconSource(int(EUI::EIcons::IconType::%1));")
        .arg(name);
}

class IconDelegate : public QStyledItemDelegate
{
public:
    explicit IconDelegate(QObject *parent);

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

class IconScrollBar : public QScrollBar
{
public:
    explicit IconScrollBar(QWidget *parent) : QScrollBar(Qt::Vertical, parent) {}

protected:
    void paintEvent(QPaintEvent *event) override;
};

void IconScrollBar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto color = EControlStyle::tokens().textSecondary;
    if (underMouse() || isSliderDown())
    {
        painter.setOpacity(isSliderDown() ? .12 : .08);
        EControlStyle::drawSurface(painter, rect(), width() / 2., color);
    }
    const qreal available = qMax(0, height() - 8);
    const qreal total = maximum() - minimum() + pageStep();
    const qreal length = qMin(available, qMax(qreal(36), total > 0 ? available * pageStep() / total : available));
    const qreal position = maximum() > minimum() ? (available - length) * (value() - minimum()) / (maximum() - minimum()) : 0;
    painter.setOpacity(!isEnabled() ? .2 : isSliderDown() ? .9 : underMouse() ? .75 : .45);
    EControlStyle::drawSurface(painter, QRectF(4, 4 + position, 8, length), 4, color);
}

class IconGrid : public QListView
{
public:
    explicit IconGrid(QWidget *parent);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void refreshScrollBar();

    QScrollBar *m_scrollBar;
};

IconDelegate::IconDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}
QSize IconDelegate::sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const
{
    return static_cast<QListView *>(parent())->gridSize().expandedTo(QSize(1, 96));
}
void IconDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const bool selected = option.state & QStyle::State_Selected;
    const bool hovered  = option.state & QStyle::State_MouseOver;
    const auto accent   = galleryColor("#3267e8", "#7da5ff");
    const auto text     = galleryColor("#202124", "#f3f3f3");
    const auto rect     = QRectF(option.rect).adjusted(0, 0, -8, -8);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    EControlStyle::drawSurface(
        *painter,
        rect,
        8,
        selected  ? galleryColor("#e7eeff", "#2b3650")
        : hovered ? galleryColor("#ebebef", "#303033")
                  : galleryColor("#ffffff", "#2b2b2b"),
        selected || (option.state & QStyle::State_HasFocus) ? accent : galleryColor("#e0e0e4", "#3a3a3d"));
    EControlStyle::drawIcon(*painter,
                            QRectF(rect.x() + 10, rect.y() + 10, rect.width() - 20, 28),
                            index.data(Qt::UserRole).toInt(),
                            selected ? accent : text,
                            24);
    auto font = option.font;
    font.setPixelSize(13);
    painter->setFont(font);
    painter->setPen(galleryColor("#686a70", "#aaaaaf"));
    auto name = index.data().toString();
    name.replace('_', QString::fromUtf8("_\xe2\x80\x8b"));
    painter->setClipRect(rect.adjusted(8, 44, -8, -8));
    QTextLayout layout(name, font);
    QTextOption textOption;
    textOption.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    textOption.setUseDesignMetrics(true);
    layout.setTextOption(textOption);
    layout.beginLayout();
    for (int i = 0; i < 2; ++i)
    {
        auto line = layout.createLine();
        if (!line.isValid())
            break;
        line.setLineWidth(qMax(qreal(1), rect.width() - 16));
        line.setPosition(QPointF(rect.x() + (rect.width() - line.naturalTextWidth()) / 2, rect.y() + 44 + i * qCeil(line.height())));
    }
    layout.endLayout();
    layout.draw(painter, QPointF());
    painter->restore();
}
IconGrid::IconGrid(QWidget *parent) : QListView(parent), m_scrollBar(new IconScrollBar(this))
{
    setObjectName("galleryIconGrid");
    setViewMode(QListView::IconMode);
    setMovement(QListView::Static);
    setResizeMode(QListView::Adjust);
    setUniformItemSizes(true);
    setMouseTracking(true);
    setWrapping(true);
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setStyleSheet("QListView { background:transparent; border:0; outline:0; } "
                 "QListView::item { padding:0; } QScrollBar:vertical {width:16px;margin:4px;} "
                 "QScrollBar::handle:vertical {min-height:36px;}");
    setFixedHeight(384);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setViewportMargins(0, 0, -1, 0);
    m_scrollBar->hide();
    connect(verticalScrollBar(), &QScrollBar::rangeChanged, this, [this] { refreshScrollBar(); });
    connect(verticalScrollBar(), &QScrollBar::valueChanged, m_scrollBar, &QScrollBar::setValue);
    connect(m_scrollBar, &QScrollBar::valueChanged, verticalScrollBar(), &QScrollBar::setValue);
    setItemDelegate(new IconDelegate(this));
    QObject::connect(ETheme::instance(), &ETheme::changed, this, [this] { viewport()->update(); });
}
void IconGrid::refreshScrollBar()
{
    m_scrollBar->setGeometry(width() - 16, 0, 16, height());
    m_scrollBar->setRange(verticalScrollBar()->minimum(), verticalScrollBar()->maximum());
    m_scrollBar->setPageStep(verticalScrollBar()->pageStep());
    m_scrollBar->setSingleStep(verticalScrollBar()->singleStep());
    m_scrollBar->setValue(verticalScrollBar()->value());
    m_scrollBar->setVisible(m_scrollBar->maximum() > m_scrollBar->minimum());
    m_scrollBar->raise();
}
void IconGrid::resizeEvent(QResizeEvent *event)
{
    QListView::resizeEvent(event);
    const int columns = qMax(1, viewport()->width() / 144);
    setGridSize(QSize(viewport()->width() / columns, 96));
    if (model())
        setFixedHeight(qMin(4, qMax(1, (model()->rowCount() + columns - 1) / columns)) * 96);
    if (auto *empty = findChild<EEmpty *>("galleryIconEmptyState"))
        empty->setGeometry(viewport()->rect());
    refreshScrollBar();
}
}

QList<ExampleCase> iconExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name == "ERotatingIcon")
    {
        const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
        const char *titles[]{"BasicUsage", "RotationSpeeds", "PauseAndResume", "RotationOrigin", "StaticStatusIcon"};
        QList<ExampleCase> cases;
        for (int group = 0; group < 5; ++group)
        {
            auto *content = column(parent);
            auto *row     = new ESpace(content);
            row->setSpacing(group == 0 ? 28 : 16);
            auto *toggle = group == 2 ? new ESwitch(content) : nullptr;
            if (toggle)
            {
                toggle->setText(tr("RunAnimation"));
                toggle->setChecked(true);
                content->addWidget(toggle);
            }
            content->addWidget(row);
            QString code    = "#include <EUI.h>\n\nauto *content = new EUI::EContainer(parent);\n"
                              "content->contentLayout()->setContentsMargins(0, 0, 0, 0);\ncontent->setSpacing(16);\n"
                              "auto *row = new EUI::ESpace(content);\ncontent->addWidget(row);\n";
            const int count = group < 2 ? 3 : 1;
            for (int i = 0; i < count; ++i)
            {
                auto *icon         = new ERotatingIcon(row);
                const int size     = group == 0   ? i == 2 ? 28 : 20
                                     : group == 1 ? 28
                                     : group == 2 ? 32
                                     : group == 3 ? 24
                                                  : 36;
                const int duration = group == 0   ? i == 2 ? 900 : 1500
                                     : group == 1 ? QList<int>{600, 1400, 2800}[i]
                                                  : 1500;
                const bool running = group == 0 ? i != 1 : group < 3;
                const auto glyph   = group == 3   ? EIcons::IconType::PALETTE
                                     : group == 4 ? EIcons::IconType::CHECK
                                                  : EIcons::IconType::ARROW_ROTATE_RIGHT;
                icon->setIconSize(size);
                icon->setFixedSize(group == 3 ? 80 : size, group == 3 ? 80 : size);
                icon->setDuration(duration);
                icon->setRunning(running);
                icon->setIconSource(int(glyph));
                if (group == 0 && i == 1)
                    icon->setColor(EControlStyle::seed(int(EStyle::Warning)));
                if (group == 0 && i == 2)
                    icon->setColor(EControlStyle::seed(int(EStyle::Primary)));
                if (group == 3)
                    icon->setOrigin(QPointF(0, 40));
                if (group == 4)
                    icon->setColor(QColor("#67c23a"));
                if (toggle)
                    QObject::connect(toggle, &QCheckBox::toggled, icon, &ERotatingIcon::setRunning);
                row->addWidget(icon);
                code += QString("auto *icon%1 = new EUI::ERotatingIcon(row);\nicon%1->setIconSize(%2);\n"
                                "icon%1->setDuration(%3);\nicon%1->setRunning(%4);\nicon%1->setIconSource(int(EUI::"
                                "EIcons::IconType::%5));\n")
                            .arg(i)
                            .arg(size)
                            .arg(duration)
                            .arg(running ? "true" : "false")
                            .arg(group == 3   ? "PALETTE"
                                 : group == 4 ? "CHECK"
                                              : "ARROW_ROTATE_RIGHT");
                if (group == 3)
                    code += "icon0->setFixedSize(80, 80);\nicon0->setOrigin(QPointF(0, 40));\n";
                if (group == 4 || (group == 0 && i > 0))
                    code += QString("icon%1->setColor(QColor(\"%2\"));\n").arg(i).arg(icon->color().name());
                code += QString("row->addWidget(icon%1);\n").arg(i);
            }
            if (toggle)
                code +=
                    QString("auto *toggle = new EUI::ESwitch(content);\ntoggle->setText(QStringLiteral(\"%1\"));\n"
                            "toggle->setChecked(true);\ncontent->addWidget(toggle);\n"
                            "QObject::connect(toggle, &QCheckBox::toggled, icon0, &EUI::ERotatingIcon::setRunning);\n")
                        .arg(tr("RunAnimation"));
            row->contentLayout()->addStretch();
            cases.append({tr(titles[group]),
                          code,
                          content,
                          group == 0 ? tr("ControlRotationDurationRunningStateAndTransform") : QString(),
                          {},
                          group == 0});
        }
        return cases;
    }
    if (name != "EIcon")
        return {};
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    auto *browser = column(parent);
    browser->setObjectName("galleryIconBrowser");
    auto *description = caption(tr("ClickAnIconToCopyItsEIconsName"), browser, true);
    auto descriptionFont = description->font();
    descriptionFont.setPixelSize(14);
    description->setFont(descriptionFont);
    description->setWordWrap(true);
    description->setLineHeight(1.45);
    browser->addWidget(description);
    auto *searchRow = new ESpace(browser);
    searchRow->contentLayout()->setContentsMargins(0, 0, 0, 0);
    searchRow->setSpacing(12);
    auto *search = new EInput(searchRow);
    search->setObjectName("galleryIconSearch");
    search->setPrefixIcon(int(EIcons::IconType::MAGNIFIER));
    search->setPlaceholderText(tr("SearchIconsEGArrow"));
    search->setClearable(true);
    search->setMaximumWidth(360);
    searchRow->addWidget(search, 1);
    auto *count = caption({}, searchRow, true);
    count->setObjectName("galleryIconCount");
    count->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    searchRow->addWidget(count);
    searchRow->contentLayout()->addStretch();
    browser->addWidget(searchRow);
    auto *grid  = new IconGrid(browser);
    auto *model = new QStandardItemModel(grid);
    grid->setModel(model);
    auto *empty = new EEmpty(grid->viewport());
    empty->setObjectName("galleryIconEmptyState");
    empty->setDescription(tr("NoMatchingIconsTryAnotherName"));
    empty->setAttribute(Qt::WA_TransparentForMouseEvents);
    empty->hide();
    const auto allIcons = QMetaEnum::fromType<EIcons::IconType>();
    auto selected       = QSharedPointer<QString>::create(QString::fromLatin1(allIcons.key(0)));
    const auto filter   = [allIcons, model, grid, count, empty, selected](QString query)
    {
        query = query.trimmed();
        if (query.startsWith("EIcons.", Qt::CaseInsensitive))
            query.remove(0, 7);
        query.replace(QRegularExpression("\\s+"), "_");
        model->clear();
        for (int i = 0; i < allIcons.keyCount(); ++i)
        {
            const auto key = QString::fromLatin1(allIcons.key(i));
            if (!key.contains(query, Qt::CaseInsensitive))
                continue;
            auto *item = new QStandardItem(key);
            item->setData(allIcons.value(i), Qt::UserRole);
            item->setToolTip("EIcons." + key);
            model->appendRow(item);
        }
        count->setText(QString("%1 / %2").arg(model->rowCount()).arg(allIcons.keyCount()));
        grid->setFixedHeight(qMin(4,
                                  qMax(1,
                                       (model->rowCount() + qMax(1, grid->viewport()->width() / 144) - 1) /
                                           qMax(1, grid->viewport()->width() / 144))) *
                             96);
        grid->scrollToTop();
        empty->setGeometry(grid->viewport()->rect());
        empty->setVisible(model->rowCount() == 0);
        const auto matches = model->findItems(*selected);
        if (!matches.isEmpty())
            grid->setCurrentIndex(matches.first()->index());
    };
    QObject::connect(search, &QLineEdit::textChanged, browser, filter);
    filter({});
    browser->addWidget(grid);
    auto *selection   = surface(browser);
    auto *selectedRow = new ESpace(selection);
    selectedRow->setSpacing(12);
    selectedRow->contentLayout()->setContentsMargins(0, 0, 0, 0);
    auto *selectedIcon = new EIcon(selectedRow);
    selectedIcon->setFixedSize(32, 32);
    selectedIcon->setIconSize(24);
    selectedIcon->setProperty("galleryAccent", true);
    selectedRow->addWidget(selectedIcon);
    auto *reference = caption({}, selectedRow);
    reference->setObjectName("galleryIconReference");
    reference->setWordWrap(true);
    reference->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    auto codeFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
#if defined(Q_OS_WIN)
    codeFont.setFamily(QStringLiteral("Consolas"));
#elif defined(Q_OS_MACOS)
    codeFont.setFamily(QStringLiteral("Menlo"));
#endif
    codeFont.setPixelSize(13);
    reference->setFont(codeFont);
    selectedRow->addWidget(reference, 1);
    selection->addWidget(selectedRow);
    auto *buttons = new ESpace(selection);
    buttons->setSpacing(8);
    buttons->contentLayout()->setContentsMargins(0, 0, 0, 0);
    auto *copyName = new EButton(tr("CopyName"), buttons);
    copyName->setObjectName("galleryIconCopyName");
    copyName->setIconSource(int(EIcons::IconType::COPY));
    auto buttonFont = copyName->font();
    buttonFont.setBold(false);
    copyName->setFont(buttonFont);
    buttons->addWidget(copyName);
    auto *copyCode = new EButton(chinese ? QStringLiteral("复制 QML") : QStringLiteral("Copy QML"), buttons);
    copyCode->setObjectName("galleryIconCopyCode");
    copyCode->setPlain(true);
    copyCode->setIconSource(int(EIcons::IconType::CODE));
    copyCode->setFont(buttonFont);
    buttons->addWidget(copyCode);
    buttons->contentLayout()->addStretch();
    selection->addWidget(buttons);
    auto *feedback = caption({}, selection, true);
    feedback->setObjectName("galleryIconCopyFeedback");
    feedback->setWordWrap(true);
    feedback->hide();
    auto *feedbackTimer = new QTimer(feedback);
    feedbackTimer->setSingleShot(true);
    feedbackTimer->setInterval(2400);
    QObject::connect(feedbackTimer, &QTimer::timeout, feedback, &QWidget::hide);
    selection->addWidget(feedback);
    browser->addWidget(selection);
    const auto select = [selected, reference, selectedIcon](const QModelIndex &index)
    {
        if (!index.isValid())
            return;
        *selected = index.data().toString();
        reference->setText("EIcons." + *selected);
        selectedIcon->setIconSource(index.data(Qt::UserRole).toInt());
    };
    QObject::connect(grid->selectionModel(),
                     &QItemSelectionModel::currentChanged,
                     browser,
                     [select](const QModelIndex &current) { select(current); });
    grid->setCurrentIndex(model->index(0, 0));
    select(model->index(0, 0));
    const auto copy = [selected, feedback, feedbackTimer, browser, tr](bool code)
    {
        const auto text = code ? iconCode(*selected) : "EIcons." + *selected;
        QApplication::clipboard()->setText(text);
        feedback->setText(tr("Copied") + " " + (code ? QStringLiteral("QML") : text));
        feedback->show();
        feedbackTimer->start();
        EMessage::show(browser, tr("Copied"), 2400);
    };
    QObject::connect(copyName, &QPushButton::clicked, browser, [copy] { copy(false); });
    QObject::connect(copyCode, &QPushButton::clicked, browser, [copy] { copy(true); });
    QObject::connect(grid,
                     &QListView::clicked,
                     browser,
                     [select, copy](const QModelIndex &index)
                     {
                         select(index);
                         copy(false);
                     });
    QObject::connect(grid,
                     &QListView::activated,
                     browser,
                     [select, copy](const QModelIndex &index)
                     {
                         select(index);
                         copy(false);
                     });
    ExampleCase all{tr("AllIcons"), iconCode(*selected), browser, tr("IconGlyphsSizesAndColors")};
    all.fixedHeader = false;
    all.bindSource  = [selected, grid](ECodeView *source)
    {
        source->setCode(iconCode(*selected));
        QObject::connect(grid->selectionModel(),
                         &QItemSelectionModel::currentChanged,
                         source,
                         [selected, source] { source->setCode(iconCode(*selected)); });
    };
    auto *specimen = column(parent);
    specimen->setObjectName("galleryIconSpecimen");
    specimen->addWidget(caption(tr("SizeIconSize"), specimen, true, true));
    auto *sizes = new ESpace(specimen);
    sizes->setSpacing(12);
    sizes->contentLayout()->setContentsMargins(0, 0, 0, 0);
    for (const int size : {16, 24, 32})
    {
        auto *tile = surface(sizes);
        tile->setObjectName("galleryIconSizeTile");
        tile->setFixedHeight(104);
        tile->setSpacing(10);
        auto *icon = new EIcon(tile);
        icon->setFixedSize(36, 36);
        icon->setIconSize(size);
        icon->setIconSource(int(EIcons::IconType::FOLDER));
        icon->setProperty("galleryAccent", true);
        tile->addWidget(icon);
        tile->contentLayout()->setAlignment(icon, Qt::AlignHCenter);
        auto *label = caption(QString::number(size) + " px", tile, true);
        auto font = label->font();
        font.setPixelSize(12);
        label->setFont(font);
        label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        label->setAlignment(Qt::AlignCenter);
        tile->contentLayout()->setAlignment(Qt::AlignVCenter);
        tile->addWidget(label);
        sizes->addWidget(tile, 1);
    }
    specimen->addWidget(sizes);
    specimen->addWidget(caption(tr("SemanticColorColor"), specimen, true, true));
    auto *tones      = new QWidget(specimen);
    auto *toneLayout = new QGridLayout(tones);
    toneLayout->setContentsMargins(0, 0, 0, 0);
    toneLayout->setSpacing(12);
    const QStringList toneNames{"Primary", "Success", "Warning", "Danger"};
    const QStringList glyphNames{"BELL", "CIRCLE_CHECK", "TRIANGLE_EXCLAMATION", "CIRCLE_XMARK"};
    const QList<EStyle> styles{EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger};
    for (int i = 0; i < toneNames.size(); ++i)
    {
        auto *tile = surface(tones);
        tile->setObjectName("galleryIconToneTile");
        tile->setFixedHeight(88);
        tile->setSpacing(14);
        auto *row = new ESpace(tile);
        row->setSpacing(12);
        row->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *icon = new EIcon(row);
        icon->setFixedSize(28, 28);
        icon->setIconSize(28);
        icon->setColor(EControlStyle::seed(int(styles[i])));
        icon->setIconSource(allIcons.keyToValue(glyphNames[i].toLatin1().constData()));
        row->addWidget(icon);
        auto *toneLabel = caption(tr(toneNames[i].toLatin1().constData()), row, false, true);
        toneLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        row->addWidget(toneLabel, 1);
        tile->addWidget(row);
        auto *label = caption("EIcons." + glyphNames[i], tile, true);
        auto font = codeFont;
        font.setPixelSize(12);
        label->setFont(font);
        tile->addWidget(label);
        toneLayout->addWidget(tile, i / 2, i % 2);
    }
    specimen->addWidget(tones);
    QString sizeCode = "#include <EUI.h>\n\nauto *row = new EUI::ESpace(parent);\n"
                       "for (int size : {16, 24, 32})\n{\n    auto *icon = new EUI::EIcon(row);\n"
                       "    icon->setIconSize(size);\n    icon->setIconSource(int(EUI::EIcons::IconType::FOLDER));\n"
                       "    icon->setColor(EUI::ETheme::instance()->primary());\n    row->addWidget(icon);\n}";
    for (int i = 0; i < toneNames.size(); ++i)
        sizeCode += QString("\n\nauto *tone%1 = new EUI::EIcon(parent);\ntone%1->setIconSize(28);\n"
                            "tone%1->setIconSource(int(EUI::EIcons::IconType::%2));\n"
                            "tone%1->setColor(QColor(\"%3\"));")
                        .arg(i)
                        .arg(glyphNames[i], EControlStyle::seed(int(styles[i])).name());
    QList<ExampleCase> cases{all, {tr("SizeAndColor"), sizeCode, specimen, {}, {}, false}};
    for (int group = 0; group < 3; ++group)
    {
        auto *row = new ESpace(parent);
        row->setSpacing(16);
        row->contentLayout()->setContentsMargins(0, 0, 0, 0);
        QString code = "#include <EUI.h>\n\nauto *row = new EUI::ESpace(parent);\nrow->setSpacing(16);\n";
        if (group == 1)
        {
            auto *button = new EButton(tr("EditProject"), row);
            button->setLeftIcon(true);
            button->setIconSource(int(EIcons::IconType::PENCIL));
            button->setStyleType(EStyle::Primary);
            row->addWidget(button);
            code += QString("auto *button = new EUI::EButton(QStringLiteral(\"%1\"), row);\n"
                            "button->setLeftIcon(true);\nbutton->setIconSource(int(EUI::EIcons::IconType::PENCIL));\n"
                            "button->setStyleType(EUI::EStyle::Primary);\nrow->addWidget(button);")
                        .arg(tr("EditProject"));
        }
        else
        {
            const QList<int> scales = group == 0 ? QList<int>{32, 32, 32} : QList<int>{16, 24, 32, 48};
            const QStringList colors{"#409eff", "#67c23a", "#e6a23c"};
            for (int i = 0; i < scales.size(); ++i)
            {
                auto *icon = new EIcon(row);
                icon->setIconSize(scales[i]);
                icon->setFixedSize(scales[i], scales[i]);
                icon->setIconSource(int(EIcons::IconType::PALETTE));
                if (group == 0)
                    icon->setColor(QColor(colors[i]));
                row->addWidget(icon);
                code += QString("\nauto *icon%1 = new EUI::EIcon(row);\nicon%1->setIconSize(%2);\n"
                                "icon%1->setIconSource(int(EUI::EIcons::IconType::PALETTE));\n")
                            .arg(i)
                            .arg(scales[i]);
                if (group == 0)
                    code += QString("icon%1->setColor(QColor(\"%2\"));\n").arg(i).arg(colors[i]);
                code += QString("row->addWidget(icon%1);\n").arg(i);
            }
        }
        row->contentLayout()->addStretch();
        cases.append({tr(group == 0   ? "AccentColors"
                         : group == 1 ? "LabeledIconAction"
                                      : "IconScale"),
                      code,
                      row,
                      {},
                      {},
                      false});
    }
    return cases;
}
