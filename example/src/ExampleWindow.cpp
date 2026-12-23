#include <QDir>
#include <QSet>
#include <QUrl>
#include <QFile>
#include <QLabel>
#include <QTimer>
#include <QtMath>
#include <QLocale>
#include <QPainter>
#include <QShortcut>
#include <QClipboard>
#include <QJsonArray>
#include <QScrollBar>
#include <QJsonObject>
#include <QTextLayout>
#include <QToolButton>
#include <QApplication>
#include <QResizeEvent>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QJsonDocument>
#include <QDesktopServices>
#include <QStyledItemDelegate>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

#include "ExampleWindow.h"
#include "ExampleCatalog.h"
#include "ExampleUpdater.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

void installGalleryStyle()
{
    auto font = QApplication::font();
    font.setPixelSize(14);
    if (QApplication::platformName() == "windows")
        font.setHintingPreference(QFont::PreferNoHinting);
    qApp->setProperty("euiGalleryFont", font);
    QApplication::setFont(font);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt 5 modal overlays inherit Fusion's shadow instead of the Qt Quick Gallery color.
    const auto applyShadow = []
    {
        auto palette = QApplication::palette();
        palette.setColor(QPalette::Shadow, QColor("#28282a"));
        QApplication::setPalette(palette);
    };
    QObject::connect(ETheme::instance(), &ETheme::changed, qApp, applyShadow);
    applyShadow();
#endif
}

namespace
{
struct GalleryLine
{
    int height;
    qreal scale  = 1;
    qreal offset = 0;
};

GalleryLine galleryLine(const QFont &font)
{
    const QFontMetricsF metrics(font);
    const int height = qCeil(metrics.height());
#ifdef Q_OS_WIN
    if (height > 0 && font.family() == QStringLiteral("Microsoft YaHei UI"))
    {
        // Keep the same logical line heights and baselines as GalleryStyle.qml across display scales.
        static constexpr struct
        {
            int pixels;
            int height;
            int ascent;
        } lines[] = {{12, 17, 13}, {13, 19, 15}, {14, 20, 16}, {16, 21, 17},
                     {18, 24, 19}, {20, 27, 21}, {30, 39, 31}};
        for (const auto &line : lines)
            if (line.pixels == font.pixelSize() && metrics.height() < line.height)
                return {line.height, qreal(line.height) / height, line.ascent - metrics.ascent()};
    }
#endif
    return {height};
}
}

void applyGalleryTextMetrics(EText *text, qreal spacing)
{
    const auto line = galleryLine(text->font());
    text->setProperty("euiTextOffsetY", line.offset);
    text->setLineHeight(spacing * line.scale);
}

namespace
{
QString presentationText(const QJsonValue &value, bool chinese)
{
    return value.isObject()   ? value.toObject().value(chinese ? "zh" : "en").toString()
           : value.isString() ? galleryText(value.toString(), chinese)
                              : QString();
}

void alignPreview(QWidget *widget, const QJsonObject &node, bool chinese)
{
    const auto width    = qRound(node.value(chinese && node.contains("widthZh") ? "widthZh" : "width").toDouble());
    const auto typeName = node.value("type").toString();
    const bool text     = typeName == "EText" || typeName == "ETypography" || typeName == "EIcon" ||
                          typeName == "EStatistic";
    const auto mode     = node.value("widthMode").toString();
    if (!text && width > 0 && mode == "fixed")
    {
        const auto nativeType = QString::fromLatin1(widget->metaObject()->className()).section("::", -1);
        const auto children   = node.value("children").toArray();
        if ((typeName == "QQuickColumn" || typeName == "QQuickRow") && children.size() == 1 &&
            children.first().toObject().value("type").toString() == nativeType)
        {
            alignPreview(widget, children.first().toObject(), chinese);
            return;
        }
        const bool intrinsic = nativeType == typeName &&
                               (qobject_cast<EButton *>(widget) || qobject_cast<ETag *>(widget) ||
                                qobject_cast<EBadge *>(widget) || qobject_cast<ERadio *>(widget) ||
                                qobject_cast<ECheckBox *>(widget) || qobject_cast<ESwitch *>(widget) ||
                                qobject_cast<ERate *>(widget) || qobject_cast<ERadioGroup *>(widget) ||
                                qobject_cast<ECheckBoxGroup *>(widget));
        if (!intrinsic)
            widget->setFixedWidth(width);
    }
    else if (!text && width > 0 && mode == "bounded")
    {
        widget->setMinimumWidth(qMin(widget->minimumWidth(), width));
        widget->setMaximumWidth(width);
    }
    auto *container     = qobject_cast<EContainer *>(widget);
    const auto type     = node.value("type").toString();
    const bool layout   = type == "QQuickColumn" || type == "QQuickRow" || type == "QQuickFlow";
    auto *contentLayout = container ? container->contentLayout() : widget->layout();
    if (!contentLayout || !layout)
        return;
    if (container)
        container->setSizePolicy(QSizePolicy::Ignored, container->sizePolicy().verticalPolicy());
    contentLayout->setContentsMargins(0, 0, 0, 0);
    if (node.contains("spacing"))
        contentLayout->setSpacing(qRound(node.value("spacing").toDouble()));
    if (auto *space = qobject_cast<ESpace *>(container))
    {
        space->setWrap(type == "QQuickFlow");
        space->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    }
    QList<QWidget *> children;
    for (int index = 0; index < contentLayout->count(); ++index)
        if (auto *child = contentLayout->itemAt(index)->widget())
            children.append(child);
    const auto reference = node.value("children").toArray();
    if (children.size() != reference.size())
        return;
    if (container && type != "QQuickFlow")
        container->setOrientation(type == "QQuickRow" ? Qt::Horizontal : Qt::Vertical);
    for (int index = 0; index < children.size(); ++index)
    {
        alignPreview(children[index], reference[index].toObject(), chinese);
        if (type == "QQuickRow" || type == "QQuickFlow")
        {
            auto *item = contentLayout->itemAt(contentLayout->indexOf(children[index]));
            if (item && !(item->alignment() & Qt::AlignVertical_Mask))
                item->setAlignment(item->alignment() | Qt::AlignTop);
        }
    }
    if (container && type == "QQuickColumn" && children.size() == 1 &&
        children.first()->maximumWidth() < QWIDGETSIZE_MAX && children.first()->hasHeightForWidth())
    {
        // A vertical box measures wrapping at the column width, ignoring the child's width limit.
        container->setOrientation(Qt::Horizontal);
        container->contentLayout()->setStretch(0, 1);
        container->contentLayout()->addStretch();
    }
}

void alignExamples(const QString &name, bool chinese, QList<ExampleCase> &cases)
{
    static const auto presentations = []
    {
        QFile file(QStringLiteral(":/example/presentation.json"));
        return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object() : QJsonObject();
    }();
    const auto reference = presentations.value(name).toArray();
    QSet<int> used;
    for (int index = 0; index < cases.size(); ++index)
    {
        auto &example = cases[index];
        int selected  = reference.size() == cases.size() ? index : -1;
        if (selected < 0)
            for (int candidate = 0; candidate < reference.size(); ++candidate)
                if (!used.contains(candidate) &&
                    presentationText(reference[candidate].toObject().value("title"), chinese) == example.title)
                {
                    selected = candidate;
                    break;
                }
        if (selected < 0)
            continue;
        used.insert(selected);
        const auto row       = reference[selected].toObject();
        example.title        = presentationText(row.value("title"), chinese);
        example.introduction = presentationText(row.value("introduction"), chinese);
        example.description  = presentationText(row.value("description"), chinese);
        example.fixedHeader  = row.value("fixedHeader").toBool();
        example.spacingBefore = row.value("spacingBefore").toInt(24);
        auto content         = row.value("content").toObject();
        const auto children  = content.value("children").toArray();
        if (children.size() == 1)
        {
            const auto child      = children.first().toObject();
            const auto type       = child.value("type").toString();
            const auto nativeType = QString::fromLatin1(example.preview->metaObject()->className()).section("::", -1);
            auto matching         = child;
            while (matching.value("type").toString() != nativeType &&
                   QStringList{"QQuickItem", "QQuickColumn", "QQuickRow"}.contains(matching.value("type").toString()) &&
                   matching.value("children").toArray().size() == 1)
                matching = matching.value("children").toArray().first().toObject();
            const auto *container = qobject_cast<EContainer *>(example.preview);
            if (matching.value("type").toString() == nativeType)
                content = matching;
            else if (!container || example.preview->objectName() == "galleryTextSpecimen" ||
                     QString::fromLatin1(example.preview->metaObject()->className()).section("::", -1) == type ||
                     (type == "QQuickColumn" || type == "QQuickRow" || type == "QQuickFlow") &&
                         (qobject_cast<ESpace *>(example.preview) ||
                          container->contentLayout()->count() != children.size()))
                content = child;
        }
        alignPreview(example.preview, content, chinese);
    }
}

void setTextFont(QWidget *widget, int pixels, QFont::Weight weight = QFont::Normal)
{
    auto font = widget->font();
    font.setPixelSize(pixels);
    font.setWeight(weight);
    widget->setFont(font);
    if (auto *text = qobject_cast<EText *>(widget))
        applyGalleryTextMetrics(text);
}

QIcon galleryIcon(int glyph, const QColor &color, int size)
{
    QPixmap image(size * 2, size * 2);
    image.fill(Qt::transparent);
    image.setDevicePixelRatio(2);
    QPainter painter(&image);
    EControlStyle::drawIcon(painter, QRectF(0, 0, size, size), glyph, color, size);
    painter.end();
    return QIcon(image);
}

void applyGalleryColors(QWidget *root)
{
    const bool dark = ETheme::instance()->dark();
    if (auto *bar = root->findChild<EAppBar *>("galleryAppBar"))
    {
        bar->setTextColor(QColor(dark ? "#aaaaaf" : "#686a70"));
        bar->setBackgroundColor(QColor(dark ? "#202020" : "#f3f3f3"));
        if (auto *repository = bar->findChild<ETextButton *>("galleryRepositoryLink"))
            repository->setIconSource(int(dark ? EIcons::IconType::GITHUB_DARK : EIcons::IconType::GITHUB_LIGHT));
    }
    for (auto *widget : root->findChildren<QWidget *>())
    {
        QColor color;
        if (widget->objectName() == "gallerySourceLanguage")
            widget->setStyleSheet(QString("background:%1; border-radius:5px;").arg(dark ? "#2b3650" : "#e7eeff"));
        if (widget->objectName() == "galleryComponentIdentifier")
        {
            widget->setStyleSheet(QString("background:%1;border-radius:5px;padding:0 8px;color:%2;")
                                      .arg(dark ? "#303033" : "#ebebef", dark ? "#aaaaaf" : "#686a70"));
            color = QColor(dark ? "#aaaaaf" : "#686a70");
        }
        if (auto *tile = qobject_cast<ERectangle *>(widget))
            if (tile->objectName() == "galleryComponentTile")
            {
                tile->setColor(QColor(dark ? "#2b3650" : "#e7eeff"));
                tile->setBorderColor(QColor(dark ? "#3a3a3d" : "#e0e0e4"));
            }
        if (widget->property("galleryText").toBool())
            color = QColor(dark ? "#f3f3f3" : "#202124");
        if (widget->property("galleryMuted").toBool())
            color = QColor(dark ? "#aaaaaf" : "#686a70");
        if (widget->property("galleryAccent").toBool())
            color = QColor(dark ? "#7da5ff" : "#3267e8");
        if (widget->property("galleryRegular").toBool())
            color = EControlStyle::tokens().textRegular;
        if (widget->property("gallerySecondary").toBool())
            color = EControlStyle::tokens().textSecondary;
        if (color.isValid())
        {
            if (auto *icon = qobject_cast<EIcon *>(widget))
                icon->setColor(color);
            else if (auto *text = qobject_cast<EText *>(widget))
                text->setColor(color);
        }
        if (auto *button = qobject_cast<QToolButton *>(widget))
            if (button->property("galleryIcon").isValid())
                button->setIcon(
                    galleryIcon(button->property("galleryIcon").toInt(),
                                QColor(button->objectName() == "galleryOverviewButton" ? dark ? "#7da5ff" : "#3267e8"
                                       : dark                                          ? "#aaaaaf"
                                                                                       : "#686a70"),
                                14));
    }
}

class GalleryHeaderButton : public ETextButton
{
public:
    explicit GalleryHeaderButton(EAppBar *bar);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    EAppBar *m_bar;
};

GalleryHeaderButton::GalleryHeaderButton(EAppBar *bar) : ETextButton(bar), m_bar(bar)
{
    setStyleSheet("min-height:0; min-width:0; padding:0; border:0;");
    setFixedHeight(28);
    setTextFont(this, 14);
}
QSize GalleryHeaderButton::sizeHint() const
{
    if (text().isEmpty())
        return QSize(32, 28);
    const bool update = objectName() == "galleryUpdateButton";
    return QSize(EControlStyle::textSize(text(), font()).width() + (update ? 38 : 30), 28);
}
void GalleryHeaderButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const bool update = objectName() == "galleryUpdateButton";
    if (isEnabled() && (underMouse() || isDown()))
    {
        const auto background = update     ? QColor(ETheme::instance()->dark() ? "#303033" : "#ebebef")
                                : isDown() ? m_bar->buttonPressedColor()
                                           : m_bar->buttonHoverColor();
        EControlStyle::drawSurface(painter, rect(), 4, background);
    }
    const auto color =
        update ? EControlStyle::colors(0, true, true, underMouse(), isDown(), isEnabled(), m_bar->textColor()).text
               : EControlStyle::tokens().textRegular;
    if (iconSource())
    {
        const int pixels = update ? 16 : 22;
        QFont iconFont("EIcons");
        iconFont.setPixelSize(pixels);
        const int glyphHeight = QFontMetrics(iconFont).height();
        EControlStyle::drawIcon(painter,
                                QRectF(update ? 8 : qRound(width() / 2.) - qRound(pixels / 2.),
                                       qRound(height() / 2.) - qRound(glyphHeight / 2.),
                                       pixels,
                                       glyphHeight),
                                iconSource(),
                                color,
                                pixels);
    }
    painter.setFont(font());
    painter.setPen(color);
    const int textWidth = EControlStyle::textSize(text(), font()).width();
    EControlStyle::drawCenteredText(
        painter, QRectF(update ? 30 : 0, 0, update ? textWidth : width(), height()), text());
}

constexpr int navigationEntryHeight = 32;

class GalleryNavigationTree : public QTreeWidget
{
public:
    using QTreeWidget::QTreeWidget;

protected:
    void resizeEvent(QResizeEvent *event) override;
};

class GalleryNavigationDelegate : public QStyledItemDelegate
{
public:
    explicit GalleryNavigationDelegate(QObject *parent);

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

qreal gallerySpecimenHeight(QWidget *specimen)
{
    auto *layout     = specimen->layout();
    const auto outer = specimen->contentsMargins();
    const auto inner = layout->contentsMargins();
    qreal height     = outer.top() + outer.bottom() + inner.top() + inner.bottom();
    for (int index = 0; index < layout->count(); ++index)
    {
        auto *widget = layout->itemAt(index)->widget();
        if (auto *text = qobject_cast<EText *>(widget))
        {
            QTextLayout lines(text->text(), text->font());
            QTextOption option;
            option.setUseDesignMetrics(true);
            option.setWrapMode(text->wordWrap() ? QTextOption::WordWrap : QTextOption::NoWrap);
            lines.setTextOption(option);
            lines.beginLayout();
            while (true)
            {
                auto line = lines.createLine();
                if (!line.isValid())
                    break;
                line.setLineWidth(text->width());
                height += qCeil(line.height()) * text->lineHeight();
            }
            lines.endLayout();
        }
        else
            height += widget->height();
        if (index > 0)
            height += layout->spacing();
    }
    return height;
}

class GalleryLogo : public QLabel
{
public:
    explicit GalleryLogo(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

GalleryLogo::GalleryLogo(QWidget *parent) : QLabel(parent)
{
    setObjectName("galleryLogo");
    setFixedSize(34, 34);
}
void GalleryLogo::paintEvent(QPaintEvent *)
{
    static const QPixmap mark(QStringLiteral(":/example/eui-mark.svg"));
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(QRect(2, 2, 30, 30), mark);
}

class GalleryApiLoader : public EContainer
{
public:
    GalleryApiLoader(const ExampleEntry &entry, bool chinese, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    const bool m_chinese;
    bool m_loaded = false;
    const ExampleEntry m_entry;
};

GalleryApiLoader::GalleryApiLoader(const ExampleEntry &entry, bool chinese, QWidget *parent)
    : EContainer(parent), m_chinese(chinese), m_entry(entry)
{
    setObjectName("galleryApiLoader");
    setMinimumHeight(400);
    contentLayout()->setContentsMargins(0, 0, 0, 0);
}
void GalleryApiLoader::paintEvent(QPaintEvent *event)
{
    EContainer::paintEvent(event);
    if (m_loaded)
        return;
    m_loaded = true;
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           if (!isVisible())
                           {
                               m_loaded = false;
                               return;
                           }
                           auto *section = createExampleApi(m_entry, m_chinese, this);
                           addWidget(section);
                           setMinimumHeight(0);
                           section->show();
                           auto *page = parentWidget();
                           if (page && page->height() < page->sizeHint().height())
                               page->resize(page->width(), page->sizeHint().height());
                       });
}

class GalleryPage : public EContainer
{
protected:
    void paintEvent(QPaintEvent *event) override
    {
        EContainer::paintEvent(event);
        QPainter painter(this);
        const bool dark = ETheme::instance()->dark();
        for (auto *heading : findChildren<EContainer *>("galleryHeaderContent"))
        {
            const qreal extra = gallerySpecimenHeight(heading) - heading->height();
            if (extra <= 0)
                continue;
            auto *panel       = heading->parentWidget()->parentWidget();
            const auto bounds = QRect(panel->mapTo(this, QPoint()), panel->size());
            painter.save();
            painter.setClipRegion(QRegion(rect()).subtracted(QRegion(bounds)));
            EControlStyle::drawSurface(painter,
                                       QRectF(bounds.topLeft(), QSizeF(panel->width(), panel->height() + extra)),
                                       12,
                                       QColor(dark ? "#2b2b2b" : "#ffffff"),
                                       QColor(dark ? "#3a3a3d" : "#e0e0e4"));
            painter.restore();
        }
        for (auto *specimen : findChildren<EContainer *>("EText"))
        {
            if (!specimen->property("gallerySpecimen").toBool())
                continue;
            auto *panel = specimen->parentWidget();
            while (panel && panel->objectName() != "galleryExamplePanel")
                panel = panel->parentWidget();
            if (!panel)
                continue;
            const qreal height = panel->height() + gallerySpecimenHeight(specimen) - specimen->height();
            EControlStyle::drawSurface(painter,
                                       QRectF(panel->mapTo(this, QPoint()), QSizeF(panel->width(), height)),
                                       12,
                                       QColor(dark ? "#2b2b2b" : "#ffffff"),
                                       QColor(dark ? "#3a3a3d" : "#e0e0e4"));
        }
    }
};

class GalleryPreview : public EContainer
{
public:
    explicit GalleryPreview(QWidget *parent) : EContainer(parent) {}

protected:
    void paintEvent(QPaintEvent *event) override
    {
        EContainer::paintEvent(event);
        for (auto *label : findChildren<EText *>())
        {
            if (!label->property("galleryLayoutFill").isValid())
                continue;
            const auto bounds = QRect(label->mapTo(this, QPoint()), label->size());
            const auto parentBounds =
                QRect(label->parentWidget()->mapTo(this, QPoint()), label->parentWidget()->size());
            if (parentBounds.contains(bounds))
                continue;
            QPainter painter(this);
            painter.setClipRegion(QRegion(bounds).subtracted(QRegion(parentBounds)));
            EControlStyle::drawSurface(painter,
                                       bounds,
                                       label->property("galleryLayoutRadius").toInt(),
                                       label->property("galleryLayoutFill").value<QColor>());
        }
        auto *specimen = findChild<EContainer *>("EText");
        if (!specimen || !specimen->property("gallerySpecimen").toBool())
            return;
        QPainter painter(this);
        const bool dark = ETheme::instance()->dark();
        EControlStyle::drawSurface(
            painter,
            QRectF(specimen->mapTo(this, QPoint()), QSizeF(specimen->width(), gallerySpecimenHeight(specimen))),
            8,
            QColor(dark ? "#2b2b2b" : "#ffffff"),
            QColor(dark ? "#3a3a3d" : "#e0e0e4"));
    }
};

class GallerySourceView : public ECodeView
{
public:
    explicit GallerySourceView(QWidget *parent);

    QSize sizeHint() const override;
};

GallerySourceView::GallerySourceView(QWidget *parent) : ECodeView(parent)
{
    setObjectName("galleryCode");
    setShowCopy(false);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(this, &QPlainTextEdit::textChanged, this, &QWidget::updateGeometry);
}
QSize GallerySourceView::sizeHint() const
{
    return QSize(ECodeView::sizeHint().width(), qMin(360, qRound(contentHeight())));
}

class GalleryPanel : public EContainer
{
public:
    explicit GalleryPanel(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

class GallerySearch : public EInput
{
public:
    explicit GallerySearch(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

class GalleryWorkspace : public EContainer
{
public:
    explicit GalleryWorkspace(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QFrame *m_divider;
};

class GalleryNavigationButton : public QToolButton
{
public:
    explicit GalleryNavigationButton(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

class GalleryOverlayScrollbar : public QScrollBar
{
public:
    explicit GalleryOverlayScrollbar(QAbstractScrollArea *area);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void refresh();
    bool eventFilter(QObject *watched, QEvent *event) override;

    QAbstractScrollArea *m_area;
};

GalleryPanel::GalleryPanel(QWidget *parent) : EContainer(parent)
{
    setObjectName("galleryExamplePanel");
    setStyleSheet(
        "QFrame#galleryExamplePanel {background:transparent;border:1px solid transparent;border-radius:12px;}");
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
void GalleryPanel::paintEvent(QPaintEvent *)
{
    if (property("galleryUnclippedSurface").toBool())
        return;
    qreal height = this->height();
    if (auto *heading = findChild<EContainer *>("galleryHeaderContent"))
        height += qMax(qreal(0), gallerySpecimenHeight(heading) - heading->height());
    QPainter painter(this);
    const bool dark = ETheme::instance()->dark();
    EControlStyle::drawSurface(painter,
                               QRectF(0, 0, width(), height),
                               12,
                               QColor(dark ? "#2b2b2b" : "#ffffff"),
                               QColor(dark ? "#3a3a3d" : "#e0e0e4"));
}

GallerySearch::GallerySearch(QWidget *parent) : EInput(parent)
{
    setSurfaceVisible(false);
}
void GallerySearch::paintEvent(QPaintEvent *event)
{
    const bool dark = ETheme::instance()->dark();
    {
        QPainter painter(this);
        EControlStyle::drawSurface(painter,
                                   rect(),
                                   5,
                                   QColor(dark ? "#2b2b2b" : "#ffffff"),
                                   QColor(hasFocus() ? dark ? "#7da5ff" : "#3267e8"
                                          : dark     ? "#3a3a3d"
                                                     : "#e0e0e4"));
    }
    EInput::paintEvent(event);
}

GalleryWorkspace::GalleryWorkspace(QWidget *parent) : EContainer(parent), m_divider(new QFrame(this))
{
    m_divider->setAttribute(Qt::WA_TransparentForMouseEvents);
    const auto refresh = [this]
    {
        m_divider->setStyleSheet(
            QString("background:%1;border:0;").arg(ETheme::instance()->dark() ? "#3a3a3d" : "#e0e0e4"));
    };
    connect(ETheme::instance(), &ETheme::changed, this, refresh);
    refresh();
}
void GalleryWorkspace::paintEvent(QPaintEvent *event)
{
    EContainer::paintEvent(event);
    QPainter painter(this);
    const QColor line(ETheme::instance()->dark() ? "#3a3a3d" : "#e0e0e4");
    painter.fillRect(0, 43, width(), 1, line);
}
void GalleryWorkspace::resizeEvent(QResizeEvent *event)
{
    EContainer::resizeEvent(event);
    m_divider->setGeometry(0, 0, 1, height());
    m_divider->raise();
}

GalleryNavigationButton::GalleryNavigationButton(QWidget *parent) : QToolButton(parent)
{
}
void GalleryNavigationButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const bool dark       = ETheme::instance()->dark();
    const bool overview   = objectName() == "galleryOverviewButton";
    const bool expanded   = toolButtonStyle() != Qt::ToolButtonIconOnly;
    const auto background = isChecked()                 ? QColor(dark ? "#363639" : "#e2e3e8")
                            : !overview || underMouse() ? QColor(dark ? "#303033" : "#ebebef")
                                                        : QColor(Qt::transparent);
    EControlStyle::drawSurface(painter, rect(), 5, background);
    const int size = overview ? 16 : 14;
    EControlStyle::drawIcon(painter,
                            QRectF(overview && expanded ? 12 : qRound(width() / 2.) - qRound(size / 2.),
                                   qRound(height() / 2.) - qRound(size / 2.),
                                   size,
                                   size),
                            property("galleryIcon").toInt(),
                            overview ? QColor(dark ? "#7da5ff" : "#3267e8")
                                     : EControlStyle::colors(0, true, true, underMouse(), isDown(), isEnabled()).text,
                            size);
    if (overview && expanded)
    {
        painter.setFont(font());
        painter.setPen(QColor(dark ? "#f3f3f3" : "#202124"));
        const auto top = EControlStyle::anchorCenter(height()) - EControlStyle::anchorCenter(fontMetrics().height());
        EControlStyle::drawText(painter, QRectF(40, top, width() - 52, height()), Qt::AlignTop, text());
    }
}

GalleryOverlayScrollbar::GalleryOverlayScrollbar(QAbstractScrollArea *area)
    : QScrollBar(Qt::Vertical, area), m_area(area)
{
    setObjectName("galleryOverlayScrollbar");
    area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    area->installEventFilter(this);
    area->viewport()->installEventFilter(this);
    connect(area->verticalScrollBar(),
            &QScrollBar::rangeChanged,
            this,
            [this](int minimum, int maximum)
            {
                setRange(minimum, maximum);
                refresh();
            });
    connect(area->verticalScrollBar(), &QScrollBar::valueChanged, this, &QScrollBar::setValue);
    connect(this, &QScrollBar::valueChanged, area->verticalScrollBar(), &QScrollBar::setValue);
    connect(ETheme::instance(), &ETheme::changed, this, &GalleryOverlayScrollbar::refresh);
    refresh();
}
void GalleryOverlayScrollbar::refresh()
{
    const auto color = EControlStyle::tokens().textSecondary;
    setStyleSheet(QString("QScrollBar:vertical { width:8px; min-width:8px; margin:4px; border:0; "
                          "background:transparent; } QScrollBar::handle:vertical { min-height:36px; "
                          "border-radius:4px; background:rgba(%1,%2,%3,115); } "
                          "QScrollBar::handle:vertical:hover { background:rgba(%1,%2,%3,191); } "
                          "QScrollBar::handle:vertical:pressed { background:rgba(%1,%2,%3,230); } "
                          "QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical { height:0; } "
                          "QScrollBar::add-page:vertical,QScrollBar::sub-page:vertical { background:transparent; }")
                      .arg(color.red())
                      .arg(color.green())
                      .arg(color.blue()));
    setFixedWidth(16);
    setGeometry(m_area->width() - 16, 0, 16, m_area->height());
    setPageStep(m_area->verticalScrollBar()->pageStep());
    setVisible(maximum() > minimum());
    raise();
}
bool GalleryOverlayScrollbar::eventFilter(QObject *, QEvent *event)
{
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
    {
        setGeometry(m_area->width() - 16, 0, 16, m_area->height());
        setPageStep(m_area->verticalScrollBar()->pageStep());
        raise();
    }
    return false;
}
void GalleryOverlayScrollbar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto color = EControlStyle::tokens().textSecondary;
    if (underMouse() || isSliderDown())
    {
        painter.setOpacity(isSliderDown() ? .12 : .08);
        EControlStyle::drawSurface(painter, rect(), width() / 2., color);
    }
    const qreal available = qMax(0, height() - 8);
    const qreal total     = maximum() - minimum() + pageStep();
    const qreal length    = qMin(available, qMax(qreal(36), total > 0 ? available * pageStep() / total : available));
    const qreal position =
        maximum() > minimum() ? (available - length) * (value() - minimum()) / (maximum() - minimum()) : 0;
    painter.setOpacity(!isEnabled() ? .2 : isSliderDown() ? .9 : underMouse() ? .75 : .45);
    EControlStyle::drawSurface(painter, QRectF(4, 4 + position, 8, length), 4, color);
}

void positionNavigationItem(QTreeWidget *tree, int position)
{
    auto *item = tree->currentItem();
    if (!item || !item->parent() || !item->parent()->isExpanded())
        return;
    auto *bar     = tree->verticalScrollBar();
    const int top = bar->value() + tree->visualItemRect(item).top();
    const int low = top + navigationEntryHeight - tree->viewport()->height();
    bar->setValue(qBound(qMin(low, top), position, top));
}

void GalleryNavigationTree::resizeEvent(QResizeEvent *event)
{
    QTreeWidget::resizeEvent(event);
    positionNavigationItem(this, verticalScrollBar()->value());
}

GalleryNavigationDelegate::GalleryNavigationDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}
QSize GalleryNavigationDelegate::sizeHint(const QStyleOptionViewItem &, const QModelIndex &index) const
{
    const auto parentIndex = index.parent();
    if (parentIndex.isValid())
        return QSize(208,
                     index.row() + 1 == index.model()->rowCount(parentIndex)
                         ? parentIndex.row() + 1 == index.model()->rowCount() ? 32 : 35
                         : 33);
    const auto *tree = qobject_cast<QTreeWidget *>(parent());
    return QSize(208, tree && tree->isExpanded(index) ? 36 : index.row() + 1 == index.model()->rowCount() ? 34 : 37);
}
void GalleryNavigationDelegate::paint(QPainter *painter,
                                      const QStyleOptionViewItem &option,
                                      const QModelIndex &index) const
{
    const bool dark  = ETheme::instance()->dark();
    const bool child = index.parent().isValid();
    const auto box   = QRect(option.rect.topLeft(), QSize(option.rect.width(), child ? navigationEntryHeight : 34));
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::NoPen);
    if (option.state & QStyle::State_Selected)
    {
        EControlStyle::drawSurface(*painter, box, 5, QColor(dark ? "#363639" : "#e2e3e8"));
        EControlStyle::drawSurface(*painter,
                                   QRectF(box.x(), box.y() + qRound(box.height() / 2.) - 8, 3, 16),
                                   1,
                                   QColor(dark ? "#7da5ff" : "#3267e8"));
    }
    else if (option.state & QStyle::State_MouseOver)
    {
        EControlStyle::drawSurface(*painter, box, 5, QColor(dark ? "#303033" : "#ebebef"));
    }
    if (box.width() <= 40)
    {
        const auto muted = QColor(dark ? "#aaaaaf" : "#686a70");
        const auto glyph =
            child ? componentIcon(index.data(Qt::UserRole).toString()) : index.data(Qt::UserRole + 1).toInt();
        EControlStyle::drawIcon(*painter, box, glyph, muted, 16);
        painter->restore();
        return;
    }
    if (!child)
    {
        const QColor muted(dark ? "#aaaaaf" : "#686a70");
        EControlStyle::drawIcon(*painter,
                                QRectF(box.x() + 12, box.center().y() - 7.5, 16, 16),
                                index.data(Qt::UserRole + 1).toInt(),
                                muted,
                                16);
        painter->save();
        QFont iconFont("EIcons");
        iconFont.setPixelSize(10);
        const int height = QFontMetrics(iconFont).height();
        QRectF chevron(box.right() - 21, box.y() + 17 - EControlStyle::anchorCenter(height), 10, height);
        if (option.state & QStyle::State_Open)
        {
            painter->translate(chevron.center());
            painter->rotate(180);
            chevron.moveCenter(QPointF());
        }
        EControlStyle::drawIcon(*painter, chevron, int(EIcons::IconType::CHEVRON_DOWN), muted, 10);
        painter->restore();
    }
    painter->setPen(QColor(dark ? "#f3f3f3" : "#202124"));
    painter->setFont(option.font);
    const auto line = galleryLine(option.font);
    const auto top  = EControlStyle::anchorCenter(box.height()) - EControlStyle::anchorCenter(line.height) + line.offset;
    EControlStyle::drawText(*painter,
                            QRectF(box.adjusted(40, 0, -12, 0)).translated(0, top),
                            Qt::AlignTop | Qt::AlignLeft,
                            option.fontMetrics.elidedText(index.data().toString(), Qt::ElideRight, box.width() - 52));
    painter->restore();
}
}

ExampleWindow::ExampleWindow(bool chinese, QWidget *parent)
    : QMainWindow(parent, Qt::FramelessWindowHint), m_tree(new GalleryNavigationTree(this)), m_chinese(chinese),
      m_search(new GallerySearch(this)), m_appBar(new EAppBar(this)), m_content(new EScrollbar(this)),
      m_language(new GalleryHeaderButton(m_appBar)), m_breadcrumb(new EBreadcrumb(this))
{
    setMinimumSize(820, 600);
    resize(1280, 840);
    auto *root = new EContainer(this);
    root->setObjectName("galleryRoot");
    root->contentLayout()->setContentsMargins(0, 0, 0, 0);
    root->contentLayout()->setSpacing(0);
    setCentralWidget(root);
    m_appBar->setObjectName("galleryAppBar");
    auto *update = new GalleryHeaderButton(m_appBar);
    update->setObjectName("galleryUpdateButton");
    update->setIconSource(int(EIcons::IconType::ARROW_DOWN_TO_LINE));
    m_appBar->addActionWidget(update);
    m_updater = new ExampleUpdater(this);
    m_updater->setObjectName("galleryUpdater");
    m_updateDetails = new EPopover(this);
    m_updateDetails->setObjectName("galleryUpdateDetails");
    m_updateDetails->setTrigger("manual");
    m_updateDetails->setPlacement("bottom-right");
    m_updateDetails->setReference(update);
    auto *details = new EContainer;
    details->setFixedWidth(250);
    auto *updateVersion = new EText(QStringLiteral("EUI Qt Widgets ") + m_updater->currentVersion(), details);
    details->addWidget(updateVersion);
    auto *progress = new EProgress(details);
    progress->setObjectName("galleryUpdateProgress");
    details->addWidget(progress);
    auto *status = new EText(details);
    status->setObjectName("galleryUpdateStatus");
    status->setWordWrap(true);
    details->addWidget(status);
    m_updateDetails->setContent(details);
    connect(m_updater, &ExampleUpdater::changed, this, &ExampleWindow::updateStatus);
    connect(m_updater, &ExampleUpdater::restartReady, qApp, &QCoreApplication::quit);
    connect(update,
            &QPushButton::clicked,
            this,
            [this]
            {
                m_updateDetails->show();
                if (m_updater->busy() || m_updater->stage() == "completed")
                    return;
                if (m_updater->stage() == "available")
                    m_updater->install(m_chinese ? "zh" : "en", ETheme::instance()->dark());
                else
                    m_updater->check();
            });
    auto *repository = new GalleryHeaderButton(m_appBar);
    repository->setAccessibleName("GitHub");
    repository->setObjectName("galleryRepositoryLink");
    repository->setFixedWidth(32);
    m_appBar->addActionWidget(repository);
    connect(repository,
            &QPushButton::clicked,
            this,
            [] { QDesktopServices::openUrl(QUrl(QStringLiteral("https://github.com/lihechuan/EUI-QtWidgets"))); });
    m_language->setObjectName("galleryLanguageSwitch");
    m_appBar->addActionWidget(m_language);
    auto *theme = new EThemeSwitch(m_appBar);
    theme->setObjectName("galleryThemeSwitch");
    m_appBar->addActionWidget(theme);
    m_appBar->actionsLayout()->setAlignment(theme, Qt::AlignVCenter);
    root->addWidget(m_appBar);
    auto *splitter = new QSplitter(root);
    auto *sidebar  = new EContainer(splitter);
    sidebar->setObjectName("gallerySidebar");
    sidebar->contentLayout()->setContentsMargins(0, 0, 0, 0);
    sidebar->contentLayout()->setSpacing(0);
    auto *brand = new ESpace(sidebar);
    brand->setObjectName("galleryBrand");
    brand->setFixedHeight(82);
    brand->setSpacing(10);
    brand->contentLayout()->setContentsMargins(16, 22, 12, 0);
    brand->contentLayout()->setAlignment(Qt::AlignTop);
    auto *mark = new GalleryLogo(brand);
    brand->addWidget(mark);
    brand->contentLayout()->setAlignment(mark, Qt::AlignTop);
    auto *brandText = new EContainer(brand);
    brandText->contentLayout()->setContentsMargins(0, 0, 0, 0);
    brandText->setObjectName("galleryBrandText");
    brandText->contentLayout()->setSpacing(3);
    auto *brandTitle = new ETypography(brandText);
    brandTitle->setText("EUI Gallery");
    setTextFont(brandTitle, 18, QFont::DemiBold);
    brandTitle->setProperty("galleryText", true);
    brandText->addWidget(brandTitle);
    auto *subtitle = new EText(brandText);
    subtitle->setObjectName("galleryBrandSubtitle");
    subtitle->setProperty("galleryMuted", true);
    setTextFont(subtitle, 13);
    brandText->addWidget(subtitle);
    brand->addWidget(brandText, 1);
    sidebar->addWidget(brand);
    auto *navigation = new EContainer(sidebar);
    navigation->contentLayout()->setContentsMargins(12, 0, 12, 0);
    navigation->setSpacing(10);
    m_search->setObjectName("gallerySearch");
    m_search->setFixedHeight(32);
    m_search->setPrefixIcon(int(EIcons::IconType::MAGNIFIER));
    m_search->setClearable(true);
    navigation->addWidget(m_search);
    auto *overview = new GalleryNavigationButton(navigation);
    overview->setObjectName("galleryOverviewButton");
    overview->setStyleSheet("min-height:36px;max-height:36px;min-width:0;padding:0;border:0;");
    overview->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    overview->setFixedHeight(36);
    setTextFont(overview, 14);
    overview->setCheckable(true);
    overview->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    overview->setText(galleryText("ComponentOverview", chinese));
    overview->setProperty("galleryIcon", int(EIcons::IconType::HOUSE));
    connect(overview, &QToolButton::clicked, this, &ExampleWindow::showOverview);
    navigation->addWidget(overview);
    navigation->addWidget(m_tree, 1);
    sidebar->addWidget(navigation, 1);
    sidebar->setFixedWidth(232);
    setTextFont(m_tree, 14);
    m_tree->setHeaderHidden(true);
    m_tree->setObjectName("galleryNavigation");
    m_tree->setIndentation(0);
    m_tree->setRootIsDecorated(false);
    m_tree->setMouseTracking(true);
    m_tree->setItemDelegate(new GalleryNavigationDelegate(m_tree));
    const auto updateRow = [this](const QModelIndex &index) { emit m_tree->itemDelegate()->sizeHintChanged(index); };
    connect(m_tree, &QTreeView::expanded, m_tree, updateRow);
    connect(m_tree, &QTreeView::collapsed, m_tree, updateRow);
    m_tree->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_tree->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    new GalleryOverlayScrollbar(m_tree);
    auto *footer = new ESpace(sidebar);
    footer->setFixedHeight(64);
    footer->setSpacing(10);
    footer->setWrap(false);
    footer->contentLayout()->setContentsMargins(12, 12, 12, 16);
    auto *navigationToggle = new GalleryNavigationButton(footer);
    navigationToggle->setObjectName("galleryNavigationToggle");
    navigationToggle->setFixedSize(36, 36);
    navigationToggle->setProperty("galleryIcon", int(EIcons::IconType::BARS));
    navigationToggle->setStyleSheet("min-height:36px; min-width:36px; padding:0; border:0;");
    footer->addWidget(navigationToggle);
    auto *footerText = new QWidget(footer);
    footerText->setObjectName("galleryFooterText");
    footerText->setFixedHeight(36);
    auto *technology = new EText(QStringLiteral("Qt · Desktop"), footerText);
    technology->setAccessibleDescription(QStringLiteral("Qt Widgets · C++"));
    technology->setProperty("galleryText", true);
    setTextFont(technology, 14);
    technology->setGeometry(0, -2, 162, 19);
    auto *version = new EText(QStringLiteral("EUI ") + EUI_VERSION, footerText);
    version->setObjectName("galleryVersion");
    version->setProperty("galleryMuted", true);
    setTextFont(version, 13);
    version->setGeometry(0, 20, 162, 19);
    footer->addWidget(footerText, 1);
    connect(navigationToggle,
            &QToolButton::clicked,
            this,
            [this]
            {
                m_navigationExpanded = !m_navigationExpanded;
                updateNavigation();
                rebuildTree();
            });
    sidebar->addWidget(footer);
    splitter->setHandleWidth(0);
    splitter->addWidget(sidebar);
    auto *workspace = new GalleryWorkspace(splitter);
    workspace->setObjectName("galleryWorkspace");
    workspace->setSpacing(0);
    workspace->contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_breadcrumb->setObjectName("galleryBreadcrumb");
    setTextFont(m_breadcrumb, 14);
    m_breadcrumb->setFixedHeight(44);
    m_breadcrumb->contentLayout()->setContentsMargins(28, 6, 0, 6);
    m_breadcrumb->contentLayout()->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    connect(m_breadcrumb, &EBreadcrumb::clicked, this, &ExampleWindow::showOverview);
    workspace->addWidget(m_breadcrumb);
    m_content->setObjectName("galleryContent");
    workspace->addWidget(m_content, 1);
    splitter->addWidget(workspace);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({232, 1048});
    root->addWidget(splitter, 1);
    connect(m_search, &QLineEdit::textChanged, this, &ExampleWindow::rebuildTree);
    connect(m_search,
            &QLineEdit::returnPressed,
            this,
            [this]
            {
                if (m_tree->topLevelItemCount() > 0 && m_tree->topLevelItem(0)->childCount() > 0)
                    selectComponent(m_tree->topLevelItem(0)->child(0)->data(0, Qt::UserRole).toString());
            });
    connect(m_language, &QPushButton::clicked, this, [this] { setChinese(!m_chinese); });
    connect(m_tree,
            &QTreeWidget::currentItemChanged,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (item && !item->data(0, Qt::UserRole).toString().isEmpty())
                    showComponent(item->data(0, Qt::UserRole).toString());
            });
    connect(m_tree,
            &QTreeWidget::itemClicked,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (!item)
                    return;
                if (item->parent())
                {
                    m_content->verticalScrollBar()->setValue(0);
                    return;
                }
                if (!m_navigationExpanded)
                {
                    m_navigationExpanded = true;
                    updateNavigation();
                }
                if (m_search->text().trimmed().isEmpty())
                {
                    const bool expand = !item->isExpanded();
                    m_tree->collapseAll();
                    item->setExpanded(expand);
                }
                else
                    m_tree->expandAll();
            });
    auto *shortcut = new QShortcut(QKeySequence("Ctrl+K"), this);
    connect(shortcut,
            &QShortcut::activated,
            this,
            [this]
            {
                if (!m_navigationExpanded)
                {
                    m_navigationExpanded = true;
                    updateNavigation();
                    rebuildTree();
                }
                m_search->setFocus();
                m_search->selectAll();
            });
    setChinese(chinese);
    applyGalleryColors(this);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                applyGalleryColors(this);
                updateWindowControls();
            });
}
void ExampleWindow::showEvent(QShowEvent *event)
{
    if (!m_content->widget())
        showOverview();
    QMainWindow::showEvent(event);
}

void ExampleWindow::changeEvent(QEvent *event)
{
    QMainWindow::changeEvent(event);
    if (event->type() == QEvent::WindowStateChange || event->type() == QEvent::WindowTitleChange)
        updateWindowControls();
}

void ExampleWindow::updateWindowControls()
{
    for (const auto &entry : QList<QPair<QString, QString>>{
             {"eAppBarCloseButton", "Close"},
             {"eAppBarMinimizeButton", "Minimize"},
             {"eAppBarMaximizeButton", isMaximized() || isFullScreen() ? "Restore" : "Maximize"}})
        m_appBar->findChild<ETextButton *>(entry.first)->setAccessibleName(galleryText(entry.second, m_chinese));
}
#ifdef Q_OS_WIN
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
bool ExampleWindow::nativeEvent(const QByteArray &eventType, void *message, qintptr *result)
#else
bool ExampleWindow::nativeEvent(const QByteArray &eventType, void *message, long *result)
#endif
{
    const auto *native = static_cast<MSG *>(message);
    if (native->message == WM_NCHITTEST && !isMaximized() && !isFullScreen())
    {
        const auto point = mapFromGlobal(QPoint(short(LOWORD(native->lParam)), short(HIWORD(native->lParam))));
        if (rect().contains(point))
        {
            const bool left   = point.x() < 6;
            const bool top    = point.y() < 6;
            const bool right  = point.x() >= width() - 6;
            const bool bottom = point.y() >= height() - 6;
            const int hit     = top      ? left    ? HTTOPLEFT
                                           : right ? HTTOPRIGHT
                                                   : HTTOP
                                : bottom ? left    ? HTBOTTOMLEFT
                                           : right ? HTBOTTOMRIGHT
                                                   : HTBOTTOM
                                : left   ? HTLEFT
                                : right  ? HTRIGHT
                                         : HTCLIENT;
            if (hit != HTCLIENT)
            {
                *result = hit;
                return true;
            }
        }
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}
#endif

void ExampleWindow::updateStatus()
{
    if (!m_updater || !m_updateDetails)
        return;
    const auto stage    = m_updater->stage();
    const bool updating = m_updater->busy() && stage != "checking";
    const auto tr       = [this](const QString &key) { return galleryText(key, m_chinese); };
    auto text           = !m_updater->error().isEmpty() ? tr("UpdateError_" + m_updater->error())
                          : stage == "available"        ? tr("UpdateAvailable").arg(m_updater->latestVersion())
                                                        : tr("UpdateStage_" + stage);
    if (stage == "idle")
        text.clear();
    if (auto *button = findChild<ETextButton *>("galleryUpdateButton"))
    {
        button->setText(updating
                            ? tr("UpdateInProgress") + " " + QString::number(int(m_updater->progress() * 100)) + "%"
                        : stage == "checking"  ? tr("UpdateStage_checking")
                        : stage == "available" ? tr("UpdateNow")
                        : stage == "failed"    ? tr("UpdateRetry")
                        : stage == "completed" ? tr("UpdateStage_completed")
                                               : tr("CheckForUpdates"));
        button->setAccessibleName(text.isEmpty() ? button->text() : text);
    }
    if (auto *status = m_updateDetails->findChild<EText *>("galleryUpdateStatus"))
    {
        status->setText(text);
        status->setVisible(!text.isEmpty());
        status->setColor(stage == "failed" ? EControlStyle::seed(5) : ETheme::instance()->text());
    }
    if (auto *progress = m_updateDetails->findChild<EProgress *>("galleryUpdateProgress"))
    {
        progress->setValue(int(m_updater->progress() * 100));
        progress->setIndeterminate(stage == "checksums");
        progress->setVisible(updating || stage == "completed");
    }
    m_updateDetails->updateGeometry();
}
void ExampleWindow::setChinese(bool chinese)
{
    m_chinese = chinese;
    setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, QLocale::UnitedStates));
    setWindowTitle(galleryText("EuiComponentGallery", chinese));
    m_language->setText(galleryText(chinese ? "English" : "SimplifiedChinese", chinese));
    updateStatus();
    updateWindowControls();
    m_search->setPlaceholderText(galleryText("SearchComponents", chinese));
    if (auto *overview = findChild<QToolButton *>("galleryOverviewButton"))
        overview->setText(galleryText("ComponentOverview", chinese));
    if (auto *subtitle = findChild<EText *>("galleryBrandSubtitle"))
        subtitle->setText(galleryText("EUIComponentLibrary", chinese));
    rebuildTree();
    updateNavigation();
    if (!m_selected.isEmpty())
        showComponent(m_selected);
    else if (m_content->widget())
        showOverview();
    emit languageChanged(chinese);
}
void ExampleWindow::updateNavigation()
{
    const bool expanded = m_navigationExpanded;
    if (auto *sidebar = findChild<QWidget *>("gallerySidebar"))
        sidebar->setFixedWidth(expanded ? 232 : 64);
    for (const auto &name : {"galleryBrandText", "galleryFooterText"})
        if (auto *widget = findChild<QWidget *>(name))
            widget->setVisible(expanded);
    m_search->setVisible(expanded);
    if (auto *overview = findChild<QToolButton *>("galleryOverviewButton"))
    {
        overview->setToolButtonStyle(expanded ? Qt::ToolButtonTextBesideIcon : Qt::ToolButtonIconOnly);
        overview->setToolTip(galleryText("ComponentOverview", m_chinese));
    }
    if (auto *toggle = findChild<QToolButton *>("galleryNavigationToggle"))
    {
        const auto text = galleryText(expanded ? "CollapseNavigation" : "ExpandNavigation", m_chinese);
        toggle->setToolTip(text);
        toggle->setAccessibleName(text);
    }
    m_tree->viewport()->update();
}
void ExampleWindow::rebuildTree()
{
    const QSignalBlocker blocker(m_tree);
    m_tree->clear();
    const auto query = m_search->text().trimmed();
    QMap<QString, QTreeWidgetItem *> groups;
    const QMap<QString, QStringList> labels = {
        {"basic", {QStringLiteral("基础组件"), QStringLiteral("Basic components")}},
        {"config", {QStringLiteral("配置组件"), QStringLiteral("Configuration")}},
        {"form", {QStringLiteral("表单组件"), QStringLiteral("Form components")}},
        {"data", {QStringLiteral("数据展示"), QStringLiteral("Data display")}},
        {"navigation", {QStringLiteral("导航组件"), QStringLiteral("Navigation")}},
        {"feedback", {QStringLiteral("反馈组件"), QStringLiteral("Feedback")}},
        {"other", {QStringLiteral("其他组件"), QStringLiteral("Other components")}},
        {"visual", {QStringLiteral("视觉效果"), QStringLiteral("Visual effects")}},
        {"extensions", {QStringLiteral("EUI 扩展"), QStringLiteral("EUI extensions")}}};
    const QMap<QString, int> icons = {{"basic", int(EIcons::IconType::CUBES_3)},
                                      {"config", int(EIcons::IconType::GEAR)},
                                      {"form", int(EIcons::IconType::SLIDERS)},
                                      {"data", int(EIcons::IconType::LAYOUT_LIST)},
                                      {"navigation", int(EIcons::IconType::COMPASS)},
                                      {"feedback", int(EIcons::IconType::BELL)},
                                      {"other", int(EIcons::IconType::SHAPES_4)},
                                      {"visual", int(EIcons::IconType::PALETTE)},
                                      {"extensions", int(EIcons::IconType::CODE)}};
    for (const auto &entry : exampleCatalog())
    {
        const auto groupLabels = labels.value(entry.group);
        if (!(entry.name + entry.chinese + entry.english + groupLabels.join(' ')).contains(query, Qt::CaseInsensitive))
            continue;
        auto *group = groups.value(entry.group);
        if (!group)
        {
            group = new QTreeWidgetItem(m_tree, {labels.value(entry.group).value(m_chinese ? 0 : 1)});
            group->setData(0, Qt::UserRole + 1, icons.value(entry.group));
            group->setFlags(Qt::ItemIsEnabled);
            groups.insert(entry.group, group);
        }
        auto *item = new QTreeWidgetItem(group, {m_chinese ? entry.chinese : entry.english});
        item->setData(0, Qt::UserRole, entry.name);
        item->setToolTip(0, entry.name + " · " + (m_chinese ? entry.chinese : entry.english));
        if (entry.name == m_selected)
        {
            m_tree->setCurrentItem(item);
            group->setExpanded(m_navigationExpanded);
        }
    }
    if (m_navigationExpanded && !query.isEmpty())
        m_tree->expandAll();
    else if (m_navigationExpanded && m_selected.isEmpty() && groups.contains("basic"))
        groups.value("basic")->setExpanded(true);
    auto *empty = m_tree->viewport()->findChild<EText *>("galleryEmptySearch");
    if (!empty)
    {
        empty = new EText(m_tree->viewport());
        empty->setObjectName("galleryEmptySearch");
        empty->setProperty("galleryMuted", true);
        empty->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        empty->setWordWrap(true);
        setTextFont(empty, 14);
    }
    empty->setText(galleryText("NoMatchingResults", m_chinese));
    const int width = m_navigationExpanded ? 208 : 40;
    empty->setGeometry(0, 0, width, empty->heightForWidth(width));
    empty->setVisible(groups.isEmpty());
    m_tree->doItemsLayout();
}
bool ExampleWindow::selectComponent(const QString &name)
{
    if (name.isEmpty() || name.compare("overview", Qt::CaseInsensitive) == 0)
    {
        showOverview();
        return true;
    }
    for (const auto &entry : exampleCatalog())
        if (entry.name == name)
        {
            if (m_selected == name)
                m_content->verticalScrollBar()->setValue(0);
            else
                showComponent(name);
            const QSignalBlocker blocker(m_tree);
            const int position = m_tree->verticalScrollBar()->value();
            for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
            {
                auto *group   = m_tree->topLevelItem(i);
                bool selected = false;
                for (int j = 0; j < group->childCount(); ++j)
                    if (group->child(j)->data(0, Qt::UserRole).toString() == name)
                    {
                        m_tree->setCurrentItem(group->child(j));
                        selected = true;
                    }
                group->setExpanded(m_navigationExpanded && (selected || !m_search->text().trimmed().isEmpty()));
            }
            m_tree->doItemsLayout();
            QTimer::singleShot(0,
                               m_tree,
                               [this, name, position]
                               {
                                   auto *item = m_tree->currentItem();
                                   if (!m_navigationExpanded || !item || item->data(0, Qt::UserRole) != name)
                                       return;
                                   positionNavigationItem(m_tree, position);
                               });
            return true;
        }
    return false;
}
void ExampleWindow::showComponent(const QString &name)
{
    for (const auto &entry : exampleCatalog())
    {
        if (entry.name != name)
            continue;
        m_selected = name;
        if (auto *overview = findChild<QToolButton *>("galleryOverviewButton"))
            overview->setChecked(false);
        auto *page = new GalleryPage;
        page->setLocale(locale());
        page->setObjectName("galleryPage");
        page->contentLayout()->setContentsMargins(28, 32, 28, 32);
        page->setSpacing(0);
        const auto title = m_chinese ? entry.chinese : entry.english;
        QString groupTitle;
        for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
            for (int j = 0; j < m_tree->topLevelItem(i)->childCount(); ++j)
                if (m_tree->topLevelItem(i)->child(j)->data(0, Qt::UserRole).toString() == name)
                    groupTitle = m_tree->topLevelItem(i)->text(0);
        QStringList path{m_chinese ? QStringLiteral("组件目录") : QStringLiteral("Components")};
        if (!groupTitle.isEmpty())
            path.append(groupTitle);
        path.append(title);
        m_breadcrumb->setItems(path);
        auto cases = effectExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = feedbackExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = textExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = iconExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = buttonExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = linkExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = layoutExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = basicExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = coreExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = choiceExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = choiceGroupExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = numberExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = sliderExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = formExtraExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = formFieldExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = navigationScrollExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = navigationFlowExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = navigationPaletteExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = navigationMenuExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = navigationPanelExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = formExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = pickerExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = treeChoiceExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = dataViewExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = listExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = colorExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = fileExamples(name, m_chinese, page);
        if (cases.isEmpty())
            cases = uploadExamples(name, m_chinese, page);
        const auto more = workbenchExamples(name, m_chinese, page);
        if (cases.isEmpty() && more.isEmpty())
        {
            auto *widget = entry.create(page);
            widget->setProperty("componentName", entry.name);
            configureExample(widget, m_chinese);
            cases.append({galleryText("BasicUsage", m_chinese), entry.source, widget});
        }
        alignExamples(name, m_chinese, cases);
        cases.append(more);
        auto *headingRow = new ESpace(page);
        headingRow->setSpacing(20);
        headingRow->contentLayout()->setAlignment(Qt::AlignTop);
        auto *tile = new ERectangle(headingRow);
        tile->setObjectName("galleryComponentTile");
        tile->setFixedSize(56, 56);
        tile->setStyleSheet("background:transparent;border:0;");
        tile->setRadius(14);
        tile->setBorderWidth(1);
        auto *icon = new EIcon(tile);
        icon->setIconSource(componentIcon(name));
        icon->setIconSize(28);
        const auto iconSize = icon->sizeHint();
        icon->setGeometry(28 - qRound(iconSize.width() / 2.),
                          28 - qRound(iconSize.height() / 2.),
                          iconSize.width(),
                          iconSize.height());
        icon->setGeometry(icon->geometry().adjusted(-1, 0, 1, 0));
        icon->setProperty("galleryAccent", true);
        headingRow->addWidget(tile);
        headingRow->contentLayout()->setAlignment(tile, Qt::AlignTop);
        auto *labels = new EContainer(headingRow);
        labels->contentLayout()->setContentsMargins(0, 0, 0, 0);
        labels->setSpacing(8);
        auto *heading = new EText(title, labels);
        heading->setObjectName("galleryComponentTitle");
        heading->setProperty("galleryText", true);
        heading->setWordWrap(true);
        setTextFont(heading, 30, QFont::DemiBold);
        labels->addWidget(heading);
        auto *identifier = new EText(entry.name, labels);
        identifier->setObjectName("galleryComponentIdentifier");
        identifier->setAlignment(Qt::AlignCenter);
        identifier->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
        auto codeFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
#if defined(Q_OS_WIN)
        codeFont.setFamily(QStringLiteral("Consolas"));
#elif defined(Q_OS_MACOS)
        codeFont.setFamily(QStringLiteral("Menlo"));
#endif
        codeFont.setPixelSize(13);
        identifier->setFont(codeFont);
        identifier->setFixedHeight(23);
        labels->addWidget(identifier);
        auto *note = new EText(
            QString::number(cases.size()) + galleryText("ExamplesInteractAndExploreTheSource", m_chinese), labels);
        note->setObjectName("galleryExampleCount");
        note->setProperty("galleryMuted", true);
        setTextFont(note, 13);
        labels->addWidget(note);
        headingRow->addWidget(labels, 1);
        page->addWidget(headingRow);
        for (int i = 0; i < cases.size(); ++i)
        {
            const auto &example = cases[i];
            page->contentLayout()->addSpacing(example.spacingBefore);
            EContainer *group = page;
            if (!example.introduction.isEmpty())
            {
                group = new EContainer(page);
                group->contentLayout()->setContentsMargins(0, 0, 0, 0);
                group->setSpacing(20);
                auto *text = new EText(example.introduction, group);
                text->setProperty("galleryMuted", true);
                text->setWordWrap(true);
                applyGalleryTextMetrics(text, 1.45);
                group->addWidget(text);
                page->addWidget(group);
            }
            auto *panel = new GalleryPanel(group);
            panel->setObjectName("galleryExamplePanel");
            panel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
            panel->contentLayout()->setContentsMargins(0, 0, 0, 0);
            panel->setSpacing(0);
            auto *header = new ESpace(panel);
            if (example.fixedHeader)
            {
                header->setFixedHeight(54);
                header->contentLayout()->setContentsMargins(24, 0, 24, 0);
            }
            else
            {
                header->setMinimumHeight(52);
                header->contentLayout()->setContentsMargins(24, 18, 24, 18);
            }
            header->setSpacing(10);
            auto *codeIcon = new EIcon(header);
            codeIcon->setIconSource(int(EIcons::IconType::CODE));
            codeIcon->setIconSize(16);
            codeIcon->setProperty("galleryAccent", true);
            codeIcon->setFixedSize(16, 16);
            codeIcon->setProperty("euiTextOffsetY", example.fixedHeader ? 0 : 1);
            header->addWidget(codeIcon);
            if (!example.fixedHeader)
                header->contentLayout()->setAlignment(codeIcon, Qt::AlignTop);
            auto *label = new EText(example.title, header);
            label->setProperty("galleryText", true);
            label->setWordWrap(!example.fixedHeader);
            label->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
            setTextFont(label, 16, QFont::DemiBold);
            if (example.description.isEmpty())
            {
                header->addWidget(label, 1);
                if (example.fixedHeader)
                    header->contentLayout()->setAlignment(label, Qt::AlignVCenter);
            }
            else
            {
                auto *headingContent = new EContainer(header);
                headingContent->setObjectName("galleryHeaderContent");
                headingContent->contentLayout()->setContentsMargins(0, 0, 0, 0);
                headingContent->setSpacing(6);
                headingContent->addWidget(label);
                auto *description = new EText(example.description, headingContent);
                description->setProperty("galleryMuted", true);
                description->setWordWrap(true);
                applyGalleryTextMetrics(description, 1.45);
                headingContent->addWidget(description);
                header->addWidget(headingContent, 1);
            }
            panel->addWidget(header);
            auto *preview = new GalleryPreview(panel);
            preview->setObjectName("galleryPreview");
            preview->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
            preview->contentLayout()->setContentsMargins(24, 23, 24, 24);
            preview->setMinimumHeight(96);
            if (name == "EIcon" && i == 0)
                if (auto *description = example.preview->findChild<EText *>("galleryIconDescription"))
                    applyGalleryTextMetrics(description, 1.45);
            example.preview->setObjectName(i == 0 ? entry.name : entry.name + QString::number(i));
            if (example.preview->property("gallerySpecimen").toBool())
            {
                example.preview->setStyleSheet(
                    "QFrame[gallerySpecimen='true'] {background:transparent;border:1px solid transparent;}");
                panel->setProperty("galleryUnclippedSurface", true);
            }
            if (name == "EText" || name == "ETypography")
            {
                example.preview->setSizePolicy(QSizePolicy::Expanding, example.preview->sizePolicy().verticalPolicy());
                auto *row = new ESpace(preview);
                row->addWidget(example.preview);
                row->contentLayout()->addStretch(1);
                preview->addWidget(row);
            }
            else
                preview->addWidget(example.preview);
            if (name != "EText" && name != "ETypography" && name != "EButton" && name != "ELink")
                preview->contentLayout()->setAlignment(example.preview, Qt::AlignTop);
            panel->addWidget(preview);
            auto *toolbar = new ESpace(panel);
            toolbar->setObjectName("galleryCodeToolbar");
            toolbar->setFixedHeight(48);
            toolbar->contentLayout()->setContentsMargins(16, 0, 16, 0);
            auto *toggle = new ETextButton(toolbar);
            toggle->setObjectName("gallerySourceToggle");
            toggle->setLeftIcon(true);
            toggle->setIconSource(int(EIcons::IconType::CODE));
            toggle->setIconSize(14);
            toggle->setText(galleryText("ShowSource", m_chinese));
            setTextFont(toggle, 13);
            toolbar->addWidget(toggle);
            auto *language = new EText("C++", toolbar);
            language->setObjectName("gallerySourceLanguage");
            language->setAlignment(Qt::AlignCenter);
            language->setFixedSize(44, 22);
            language->setProperty("galleryAccent", true);
            setTextFont(language, 11, QFont::DemiBold);
            language->hide();
            toolbar->addWidget(language);
            toolbar->contentLayout()->addStretch();
            auto *copy = new ETextButton(toolbar);
            copy->setObjectName("gallerySourceCopy");
            copy->setLeftIcon(true);
            copy->setIconSource(int(EIcons::IconType::COPY));
            copy->setIconSize(14);
            copy->setText(galleryText("CopySource", m_chinese));
            setTextFont(copy, 13);
            toolbar->addWidget(copy);
            panel->addWidget(toolbar);
            const auto sourceView = [panel, code = example.source, bind = example.bindSource]
            {
                if (auto *view = panel->findChild<ECodeView *>("galleryCode", Qt::FindDirectChildrenOnly))
                    return view;
                ECodeView *view = new GallerySourceView(panel);
                view->hide();
                panel->addWidget(view);
                view->setCode(code);
                if (bind)
                    bind(view);
                return view;
            };
            connect(copy, &QPushButton::clicked, panel, [sourceView] { sourceView()->copy(); });
            connect(toggle,
                    &QPushButton::clicked,
                    panel,
                    [this, sourceView, toggle, language]
                    {
                        auto *source = sourceView();
                        source->setVisible(source->isHidden());
                        language->setVisible(source->isVisible());
                        toggle->setIconSource(
                            int(source->isHidden() ? EIcons::IconType::CODE : EIcons::IconType::CHEVRON_UP));
                        toggle->setText(galleryText(source->isHidden() ? "ShowSource" : "HideSource", m_chinese));
                    });
            group->addWidget(panel);
        }
        page->contentLayout()->addSpacing(24);
        page->addWidget(new GalleryApiLoader(entry, m_chinese, page));
        page->contentLayout()->addStretch();
        if (auto *old = m_content->takeWidget())
            old->deleteLater();
        m_content->setWidget(page);
        applyGalleryColors(this);
        return;
    }
}
void ExampleWindow::renderAll(const QString &directory)
{
    QDir().mkpath(directory);
    setAttribute(Qt::WA_DontShowOnScreen);
    show();
    for (const auto &entry : exampleCatalog())
    {
        showComponent(entry.name);
        qApp->processEvents();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        auto image = grab();
        if (!image.save(QDir(directory).filePath(entry.name + ".png")))
            qWarning("Cannot save screenshot");
    }
}
