#include <QImage>
#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QKeyEvent>
#include <algorithm>
#include <QHeaderView>
#include <QMouseEvent>
#include <QTextLayout>
#include <QToolButton>
#include <QPainterPath>
#include <QResizeEvent>
#include <QFontMetricsF>
#include <QStyledItemDelegate>

#include "ExampleWindow.h"
#include "ExampleCatalog.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

namespace
{
QColor overviewColor(const char *light, const char *dark)
{
    return QColor(ETheme::instance()->dark() ? dark : light);
}

EText *overviewText(
    const QString &value, QWidget *parent, int pixels = 13, bool muted = false, QFont::Weight weight = QFont::Normal)
{
    auto *text = new EText(value, parent);
    text->setProperty("overviewText", true);
    auto font = text->font();
    font.setPixelSize(pixels);
    font.setWeight(weight);
    text->setFont(font);
    applyGalleryTextMetrics(text);
    text->setWordWrap(true);
    const auto refresh = [text, muted]
    { text->setColor(muted ? overviewColor("#686a70", "#aaaaaf") : overviewColor("#202124", "#f3f3f3")); };
    QObject::connect(ETheme::instance(), &ETheme::changed, text, refresh);
    refresh();
    return text;
}

void paintOverviewTextOverhang(QWidget *widget, QPainter &painter)
{
    for (auto *text : widget->findChildren<EText *>())
        if (text->property("overviewText").toBool())
            EControlStyle::drawTextOverflow(painter, text, widget);
}

class OverviewGrid : public QLayout
{
public:
    ~OverviewGrid() override;
    explicit OverviewGrid(QWidget *parent, int mode);

    int count() const override;
    QSize sizeHint() const override;
    QSize minimumSize() const override;
    bool hasHeightForWidth() const override;
    QLayoutItem *takeAt(int index) override;
    void addItem(QLayoutItem *item) override;
    int heightForWidth(int width) const override;
    void setGeometry(const QRect &rect) override;
    QLayoutItem *itemAt(int index) const override;

private:
    int arrange(const QRect &rect, bool apply) const;

    int m_mode;
    QList<QLayoutItem *> m_items;
};

// Qt Quick accumulates scene transforms in single precision before rasterizing text.
float overviewRasterX(const QWidget *widget)
{
    const int actual = widget->mapTo(widget->window(), QPoint()).x();
    for (auto *ancestor = widget; ancestor; ancestor = ancestor->parentWidget())
        if (ancestor->property("galleryRasterX").isValid())
            return float(ancestor->property("galleryRasterX").toDouble()) +
                   float(actual - ancestor->mapTo(ancestor->window(), QPoint()).x());
    return float(actual);
}

int overviewColumnTextOffset(const ETable *table, int column)
{
    const auto *card     = table->parentWidget()->parentWidget();
    const qreal fraction = card->width() - card->property("galleryNaturalWidth").toDouble();
    const float position = overviewRasterX(table->viewport()) +
                           float(column * (table->viewport()->width() - fraction) / table->columnCount());
    return qFloor(position) - table->viewport()->mapTo(table->window(), QPoint()).x() -
           table->horizontalHeader()->sectionViewportPosition(column);
}

class OverviewTableDelegate : public QStyledItemDelegate
{
public:
    explicit OverviewTableDelegate(QObject *parent);

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

class OverviewCategory : public EContainer
{
public:
    explicit OverviewCategory(QWidget *parent) : EContainer(parent) {}

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        EControlStyle::drawSurface(
            painter, rect(), 10, overviewColor("#ffffff", "#2b2b2b"), overviewColor("#e0e0e4", "#3a3a3d"), 1);
    }
};

class OverviewPage : public EContainer
{
protected:
    void paintEvent(QPaintEvent *event) override
    {
        EContainer::paintEvent(event);
        QPainter painter(this);
        for (auto *card : findChildren<EContainer *>("galleryCategoryCard"))
        {
            const QPoint origin = card->mapTo(this, QPoint());
            QRegion visible(QRect(origin, card->size()));
            for (auto *ancestor = card->parentWidget(); ancestor && ancestor != this;
                 ancestor       = ancestor->parentWidget())
                visible &= QRegion(QRect(ancestor->mapTo(this, QPoint()), ancestor->size()));
            painter.save();
            painter.setClipRegion(QRegion(QRect(origin, card->size())).subtracted(visible));
            EControlStyle::drawSurface(painter,
                                       QRect(origin, card->size()),
                                       10,
                                       overviewColor("#ffffff", "#2b2b2b"),
                                       overviewColor("#e0e0e4", "#3a3a3d"),
                                       1);
            painter.restore();
        }
    }
};

OverviewTableDelegate::OverviewTableDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}
void OverviewTableDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->fillRect(option.rect, overviewColor("#ffffff", "#1d1d1d"));
    painter->setFont(option.font);
    painter->setPen(EControlStyle::tokens().textRegular);
    EControlStyle::drawText(
        *painter,
        option.rect.adjusted(16, 0, -16, 0)
            .translated(overviewColumnTextOffset(qobject_cast<ETable *>(parent()), index.column()), 0),
        Qt::AlignVCenter | Qt::AlignLeft,
        index.data().toString());
    if (index.row() + 1 < index.model()->rowCount())
    {
        const int left   = index.column() == 0 ? 16 : 0;
        const int right  = index.column() + 1 == index.model()->columnCount() ? 16 : 0;
        const auto color = EControlStyle::tokens().border;
        painter->setOpacity(.55f);
        const auto *table = qobject_cast<ETable *>(parent());
        const int start   = option.rect.x() + left;
        const int end     = qMin(option.rect.right() + 1 - right, table->viewport()->width() - 16);
        painter->fillRect(QRect(start, option.rect.bottom(), qMax(0, end - start), 1), color);
    }
    painter->restore();
}

class OverviewPreview : public EContainer
{
public:
    explicit OverviewPreview(QWidget *parent) : EContainer(parent) {}

    void updateClip()
    {
        QTimer::singleShot(
            0,
            this,
            [this]
            {
                const qreal fraction =
                    parentWidget()->width() - parentWidget()->property("galleryNaturalWidth").toDouble();
                if (property("overviewClipped").toBool())
                    setMask(QRegion(0, 0, qRound(width() - fraction), height()));
                if (auto *table = findChild<ETable *>())
                {
                    for (auto *viewport : {table->viewport(), table->horizontalHeader()->viewport()})
                        viewport->setMask(QRegion(0, 0, qRound(viewport->width() - fraction), viewport->height()));
                    const int rowsHeight = table->verticalHeader()->length();
                    table->setMask(QRegion(1,
                                           1,
                                           qRound(table->viewport()->width() - fraction),
                                           table->horizontalHeader()->height() + rowsHeight));
                    const float columnX =
                        overviewRasterX(table->viewport()) + float((table->viewport()->width() - fraction) / 2.);
                    const int actualX = table->viewport()->mapTo(window(), QPoint()).x() + table->columnWidth(0);
                    for (auto *tag : table->findChildren<ETag *>())
                    {
                        const int shift = qRound(columnX) - actualX;
                        tag->parentWidget()->layout()->setContentsMargins(12 + shift, 0, 0, 0);
                        tag->setProperty("euiTextOffsetX", qFloor(columnX) - qRound(columnX));
                    }
                    QVariantList offsets;
                    for (int column = 0; column < table->columnCount(); ++column)
                        offsets.append(overviewColumnTextOffset(table, column));
                    table->horizontalHeader()->setProperty("euiColumnTextOffsets", offsets);
                    table->horizontalHeader()->viewport()->update();
                    table->viewport()->update();
                }
                if (auto *row = findChild<ESpace *>("galleryThemePreviewRow"))
                {
                    const qreal parentCenter = (width() - fraction) / 2.;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    const qreal center = parentCenter;
#else
                    const qreal center = qRound(parentCenter);
#endif
                    const float naturalX = overviewRasterX(this) + float(center - qRound(row->width() / 2.));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    const int rowX = qCeil(naturalX);
#else
                    const int rowX = qRound(naturalX);
#endif
                    row->move(rowX - mapTo(window(), QPoint()).x(), row->y());
                    for (auto *label : row->findChildren<EText *>(QString(), Qt::FindDirectChildrenOnly))
                    {
                        const qreal y = EControlStyle::anchorCenter(row->height()) -
                                        EControlStyle::anchorCenter(label->height());
                        const qreal x = qobject_cast<EIcon *>(label)
                                            ? EControlStyle::anchorCenter(label->width()) - label->width() / 2.
                                            : 0;
                        label->setProperty("euiTextOffsetX", naturalX - rowX + x);
                        label->setProperty("euiTextOffsetY", y - label->y());
                    }
                    for (auto *control : row->findChildren<EThemeSwitch *>())
                        control->setProperty("euiTextOffsetX", qFloor(naturalX) - rowX);
                }
            });
    }

};

class OverviewTile : public ETextButton
{
public:
    OverviewTile(const ExampleEntry &entry, const QColor &accent, bool chinese, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_glyph;
    QColor m_accent;
};

class OverviewCard : public EContainer
{
public:
    OverviewCard(const QColor &accent, std::function<void()> open, QWidget *parent);

    void watchChildren();

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void refresh();

    QColor m_accent;
    std::function<void()> m_open;
};

class OverviewHero : public QWidget
{
public:
    explicit OverviewHero(bool chinese, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
};

OverviewGrid::OverviewGrid(QWidget *parent, int mode) : QLayout(parent), m_mode(mode)
{
    setSpacing(mode == 2 ? 8 : mode == 1 ? 20 : 12);
    setContentsMargins(0, 0, 0, 0);
}
OverviewGrid::~OverviewGrid()
{
    while (auto *item = takeAt(0))
        delete item;
}
int OverviewGrid::count() const
{
    return m_items.size();
}
QSize OverviewGrid::sizeHint() const
{
    return QSize(900, heightForWidth(900));
}
QSize OverviewGrid::minimumSize() const
{
    return QSize(0, 0);
}
bool OverviewGrid::hasHeightForWidth() const
{
    return true;
}
QLayoutItem *OverviewGrid::takeAt(int index)
{
    return index >= 0 && index < count() ? m_items.takeAt(index) : nullptr;
}
void OverviewGrid::addItem(QLayoutItem *item)
{
    m_items.append(item);
}
int OverviewGrid::heightForWidth(int width) const
{
    return arrange(QRect(0, 0, width, 0), false);
}
void OverviewGrid::setGeometry(const QRect &rect)
{
    QLayout::setGeometry(rect);
    arrange(rect, true);
}
QLayoutItem *OverviewGrid::itemAt(int index) const
{
    return m_items.value(index);
}
int OverviewGrid::arrange(const QRect &rect, bool apply) const
{
    const int parentX  = parentWidget()->mapTo(parentWidget()->window(), QPoint()).x();
    qreal origin       = parentX + rect.x();
    qreal width        = rect.width() - (m_mode == 0 ? 1 : 0);
    float rasterOrigin = float(parentX + rect.x());
    for (auto *ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
        if (ancestor->property("galleryNaturalX").isValid())
        {
            origin +=
                ancestor->property("galleryNaturalX").toDouble() - ancestor->mapTo(ancestor->window(), QPoint()).x();
            rasterOrigin += float(ancestor->property("galleryRasterX").toDouble()) -
                            float(ancestor->mapTo(ancestor->window(), QPoint()).x());
            const qreal ancestorWidth = ancestor->property("galleryNaturalWidth").toDouble();
            width += ancestorWidth - qCeil(ancestorWidth);
            break;
        }
    const int columns     = m_mode == 2    ? parentWidget()->property("expanded").toBool()
                                                 ? qMax(1, qFloor((width + spacing()) / 136))
                                                 : qMax(1, qMin(3, count()))
                               : m_mode == 1 ? width >= 900   ? 3
                                               : width >= 580 ? 2
                                                              : 1
                            : width >= 660 ? 3
                            : width >= 480 ? 2
                                           : 1;
    const qreal cellWidth = qMax(qreal(0), qreal(width - spacing() * (columns - 1)) / columns);
    int y                 = 0;
    int x                 = 0;
    int rowHeight         = 0;
    for (auto *item : m_items)
    {
        const bool expanded = item->widget()->property("expanded").toBool();
        if (expanded && x > 0)
        {
            y += rowHeight + spacing();
            x         = 0;
            rowHeight = 0;
        }
        const int itemWidth = qCeil(expanded ? width : cellWidth);
        const int height    = item->hasHeightForWidth() ? item->heightForWidth(itemWidth) : item->sizeHint().height();
        if (apply)
        {
            auto *widget        = item->widget();
            const qreal offset  = origin + x * (cellWidth + spacing());
            const float rasterX = rasterOrigin + float(x * (cellWidth + spacing()));
            const int shift     = qFloor(rasterX) - qRound(offset);
            widget->setProperty("galleryNaturalX", offset);
            widget->setProperty("galleryRasterX", rasterX);
            widget->setProperty("galleryNaturalWidth", expanded ? width : cellWidth);
            widget->setProperty("galleryTextOffsetX", shift);
            for (auto *label : widget->findChildren<EText *>())
                label->setProperty("euiTextOffsetX", shift);
            for (auto *control : widget->findChildren<EThemeSwitch *>())
                control->setProperty("euiTextOffsetX", shift);
            for (auto *button : widget->findChildren<ETextButton *>("galleryCategoryToggle"))
                button->setProperty("euiTextOffsetX", shift);
            item->setGeometry(QRect(qRound(offset) - parentX, rect.y() + y, itemWidth, height));
            if (auto *preview =
                    dynamic_cast<OverviewPreview *>(widget->findChild<EContainer *>("galleryOverviewPreview")))
                preview->updateClip();
        }
        rowHeight = qMax(rowHeight, height);
        if (expanded || ++x == columns)
        {
            y += rowHeight + spacing();
            x         = 0;
            rowHeight = 0;
        }
    }
    return y + rowHeight - (rowHeight == 0 && y > 0 ? spacing() : 0);
}
OverviewTile::OverviewTile(const ExampleEntry &entry, const QColor &accent, bool chinese, QWidget *parent)
    : ETextButton(chinese ? entry.chinese : entry.english, parent), m_glyph(componentIcon(entry.name)), m_accent(accent)
{
    setObjectName("galleryCategoryLink");
    setProperty("componentName", entry.name);
    setAccessibleDescription(entry.name);
    setToolTip(entry.name);
    setFixedHeight(94);
    setStyleSheet("min-height:94px; max-height:94px; min-width:0; padding:0; border:0;");
    setMinimumWidth(0);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    connect(ETheme::instance(), &ETheme::changed, this, [this] { update(); });
}
void OverviewTile::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    EControlStyle::drawSurface(painter,
                               rect(),
                               8,
                               underMouse() || hasFocus() ? overviewColor("#e7eeff", "#2b3650")
                                                          : overviewColor("#f7f7f8", "#202020"),
                               underMouse() || hasFocus() ? m_accent : QColor(Qt::transparent));
    painter.save();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    painter.translate(overviewRasterX(this) - mapTo(window(), QPoint()).x(), 0);
    EControlStyle::drawIcon(
        painter, QRectF(0, 18, property("galleryNaturalWidth").toDouble(), 26), m_glyph, m_accent, 26);
#else
    painter.translate(property("galleryTextOffsetX").toInt(), 0);
    EControlStyle::drawIcon(painter, QRectF(0, 18, width(), 26), m_glyph, m_accent, 26);
#endif
    painter.restore();
    auto font = painter.font();
    font.setPixelSize(13);
    font.setBold(false);
    painter.setFont(font);
    painter.setPen(underMouse() ? m_accent : overviewColor("#202124", "#f3f3f3"));
    painter.translate(overviewRasterX(this) - mapTo(window(), QPoint()).x(), 0);
    const qreal naturalWidth = property("galleryNaturalWidth").toDouble();
    QTextLayout layout(text(), font);
    QTextOption option;
    option.setUseDesignMetrics(true);
    option.setWrapMode(QTextOption::WordWrap);
    option.setAlignment(Qt::AlignHCenter);
    layout.setTextOption(option);
    layout.beginLayout();
    qreal y = 0;
    for (int index = 0; index < 2; ++index)
    {
        auto line = layout.createLine();
        if (!line.isValid())
            break;
        line.setLineWidth(qMax(qreal(0), naturalWidth - 30));
        line.setPosition(QPointF(0, y));
        y += qCeil(line.height());
    }
    layout.endLayout();
    layout.draw(&painter, QPointF(15, 53));
}
OverviewCard::OverviewCard(const QColor &accent, std::function<void()> open, QWidget *parent)
    : EContainer(parent), m_accent(accent), m_open(std::move(open))
{
    setFocusPolicy(Qt::StrongFocus);
    setCursor(Qt::PointingHandCursor);
    installEventFilter(this);
    connect(ETheme::instance(), &ETheme::changed, this, [this] { refresh(); });
    refresh();
}
void OverviewCard::watchChildren()
{
    for (auto *child : findChildren<QWidget *>())
    {
        child->setFocusPolicy(Qt::NoFocus);
        child->installEventFilter(this);
    }
}
bool OverviewCard::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::Enter || event->type() == QEvent::Leave || event->type() == QEvent::FocusIn ||
        event->type() == QEvent::FocusOut)
        refresh();
    return result;
}
void OverviewCard::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space)
    {
        m_open();
        event->accept();
    }
    else
        EContainer::keyPressEvent(event);
}
bool OverviewCard::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick)
    {
        if (static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
            return true;
    }
    if (event->type() == QEvent::MouseButtonRelease)
    {
        auto *mouse  = static_cast<QMouseEvent *>(event);
        auto *widget = qobject_cast<QWidget *>(watched);
        if (mouse->button() == Qt::LeftButton && widget && widget->rect().contains(mouse->pos()))
        {
            m_open();
            return true;
        }
    }
    return EContainer::eventFilter(watched, event);
}
void OverviewCard::refresh()
{
    setStyleSheet("QFrame[overviewCard='true'] {background:transparent;border:1px solid transparent;}");
    update();
}
void OverviewCard::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto surface = overviewColor("#ffffff", "#2b2b2b");
    EControlStyle::drawSurface(painter,
                               rect(),
                               8,
                               underMouse() ? EControlStyle::mix(surface, QColor("#3267e8"), 6 / 255.) : surface,
                               underMouse() || hasFocus() ? m_accent : overviewColor("#e0e0e4", "#3a3a3d"),
                               1);
    paintOverviewTextOverhang(this, painter);
}
OverviewHero::OverviewHero(bool chinese, QWidget *parent) : QWidget(parent)
{
    setObjectName("galleryOverviewHero");
    auto *layout = new QVBoxLayout(this);
    // The last fractional column may paint one pixel beyond the flow's natural width.
    layout->setContentsMargins(12, 82, 11, 0);
    layout->setSpacing(0);
    auto *title = overviewText(galleryText("FeaturedComponents", chinese), this, 16, false, QFont::DemiBold);
    title->setObjectName("galleryFeaturedTitle");
    title->setColor(Qt::white);
    title->move(20, 20);
    auto *description = overviewText(galleryText("PreviewInteractAndViewTheQMLSource", chinese), this);
    description->setObjectName("galleryFeaturedDescription");
    description->setColor(QColor("#dde5ff"));
    description->move(20, 45);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this, title, description]
            {
                title->setColor(Qt::white);
                description->setColor(QColor("#dde5ff"));
                update();
            });
}
void OverviewHero::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    for (auto *text : findChildren<EText *>(QString(), Qt::FindDirectChildrenOnly))
        text->resize(qMax(0, width() - 40), 24);
}
void OverviewHero::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setClipRect(QRect(0, 0, width(), 132));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QLinearGradient gradient(0, 0, 1, 0);
    gradient.setCoordinateMode(QGradient::ObjectBoundingMode);
#else
    QLinearGradient gradient(0, 0, width(), 0);
#endif
    gradient.setColorAt(0, overviewColor("#264fc1", "#233f87"));
    gradient.setColorAt(1, overviewColor("#5b4ebf", "#3c3680"));
    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawRoundedRect(QRectF(0, 0, width(), 132), 8, 8);
    const qreal w = width() * .7;
    const qreal h = 132;
    QImage waves(qCeil(w), qCeil(h), QImage::Format_ARGB32_Premultiplied);
    waves.fill(Qt::transparent);
    QPainter wavePainter(&waves);
    wavePainter.setRenderHint(QPainter::Antialiasing);
    const QList<QColor> tones{QColor(55, 207, 222, 128), QColor(104, 151, 255, 128), QColor(171, 116, 235, 153)};
    for (int layer = 0; layer < tones.size(); ++layer)
    {
        const qreal offset = layer * 18;
        QPainterPath path;
        path.moveTo(w * 1.03, -h * .22 + offset);
        path.cubicTo(w * .75, -h * .42 + offset, w * .79, h * .68 + offset, w * .45, h * .57 + offset);
        path.cubicTo(w * .23, h * .48 + offset, w * .14, h * .87 + offset, -w * .12, h * .99 + offset);
        auto stroke = path;
        path.lineTo(-w * .12, h * 1.25 + offset);
        path.cubicTo(w * .18, h * 1.15 + offset, w * .25, h * .72 + offset, w * .48, h * .84 + offset);
        path.cubicTo(w * .8, h * 1.04 + offset, w * .9, h * .05 + offset, w * 1.03, h * .14 + offset);
        path.closeSubpath();
        QLinearGradient wave(0, h, w, 0);
        wave.setColorAt(0, QColor(78, 137, 242, 0));
        wave.setColorAt(.45, tones[layer]);
        wave.setColorAt(1, tones[layer]);
        wavePainter.fillPath(path, wave);
        wavePainter.setBrush(Qt::NoBrush);
        wavePainter.setPen(QColor(193, 231, 255, 82));
        wavePainter.drawPath(stroke);
    }
    wavePainter.end();
    painter.drawImage(QPointF(width() * .3, 0), waves);
}
}

void ExampleWindow::showOverview()
{
    m_selected.clear();
    if (auto *overview = findChild<QToolButton *>("galleryOverviewButton"))
        overview->setChecked(true);
    const QSignalBlocker blocker(m_tree);
    m_tree->setCurrentItem(nullptr);
    m_breadcrumb->setItems({m_chinese ? QStringLiteral("组件目录") : QStringLiteral("Components")});
    auto *page = new OverviewPage;
    page->setObjectName("galleryPage");
    page->setSpacing(24);
    page->contentLayout()->setContentsMargins(24, 24, 24, 32);
    auto *heading = new EContainer(page);
    heading->setSpacing(6);
    heading->contentLayout()->setContentsMargins(0, 0, 0, 0);
    heading->addWidget(
        overviewText(galleryText("EUIComponentPlayground", m_chinese), heading, 30, false, QFont::DemiBold));
    const auto componentCount = exampleCatalog().size();
    const auto total =
        galleryText(componentCount == 1 ? "ComponentCount" : "ComponentsCount", m_chinese).arg(componentCount);
    auto *summary = overviewText(total + QStringLiteral(" · ") + galleryText("InteractiveExamples", m_chinese),
                                 heading, 13, true);
    summary->setObjectName("galleryOverviewSummary");
    heading->addWidget(summary);
    page->addWidget(heading);
    auto *hero     = new OverviewHero(m_chinese, page);
    auto *featured = new QWidget(hero);
    featured->setObjectName("galleryFeaturedGrid");
    auto *featuredLayout = new OverviewGrid(featured, false);
    hero->layout()->addWidget(featured);
    const QStringList featuredNames{"EInput", "ETable", "EThemeSwitch"};
    const QStringList descriptions{
        "TextEntryIconsAndValidation", "DataSortingAndRowSelection", "LightDarkAndColorTransitions"};
    const QList<QColor> accents{
        overviewColor("#3267e8", "#7da5ff"), overviewColor("#088f85", "#5dd8cb"), overviewColor("#7b5be8", "#b5a2ff")};
    for (int i = 0; i < featuredNames.size(); ++i)
    {
        const auto name = featuredNames[i];
        auto *card      = new OverviewCard(accents[i], [this, name] { selectComponent(name); }, featured);
        card->setObjectName(QString("galleryFeatured%1").arg(i));
        card->setProperty("overviewCard", true);
        card->setMinimumHeight(264);
        card->setSpacing(10);
        card->contentLayout()->setContentsMargins(14, 15, 14, 15);
        card->setAccessibleName(name);
        card->setToolTip(name);
        const auto entry = *std::find_if(exampleCatalog().cbegin(),
                                         exampleCatalog().cend(),
                                         [&name](const ExampleEntry &e) { return e.name == name; });
        auto *title      = new ESpace(card);
        title->setSpacing(10);
        title->setWrap(false);
        title->setFixedHeight(38);
        auto *iconSurface = new ERectangle(title);
        iconSurface->setFixedSize(36, 36);
        iconSurface->setRadius(8);
        const auto tint = [iconSurface, accent = accents[i]]
        {
            iconSurface->setColor(EControlStyle::mix(
                overviewColor("#ffffff", "#2b2b2b"), accent, ETheme::instance()->dark() ? .18 : .09));
        };
        connect(ETheme::instance(), &ETheme::changed, iconSurface, tint);
        tint();
        auto *icon = new EIcon(iconSurface);
        icon->setGeometry(0, 0, 36, 36);
        icon->setIconSize(20);
        const int glyph = int(i == 0   ? EIcons::IconType::KEYBOARD
                              : i == 1 ? EIcons::IconType::LAYOUT_LIST
                                       : EIcons::IconType::PALETTE);
        icon->setIconSource(glyph);
        icon->setColor(accents[i]);
        QFont glyphFont("EIcons");
        glyphFont.setPixelSize(20);
        const auto ink     = QFontMetricsF(glyphFont).boundingRect(QString(QChar(glyph)));
        const int overhang = 1 + qCeil(qMax(qreal(0), qMax(-ink.left(), ink.right() - icon->sizeHint().width())));
        icon->setFixedSize(icon->sizeHint() + QSize(2 * overhang, 0));
        icon->move(18 - qRound(icon->width() / 2.), 18 - qRound(icon->height() / 2.));
        title->addWidget(iconSurface);
        auto *titleText = overviewText(m_chinese ? entry.chinese : entry.english, title, 16, false, QFont::DemiBold);
        titleText->setFixedHeight(titleText->sizeHint().height());
        title->addWidget(titleText, 1);
        card->addWidget(title);
        auto *description = overviewText(galleryText(descriptions[i], m_chinese), card, 14, true);
        applyGalleryTextMetrics(description, 1.45);
        description->setMinimumHeight(40);
        card->addWidget(description);
        auto *preview = new OverviewPreview(card);
        preview->setObjectName("galleryOverviewPreview");
        preview->setFixedHeight(110);
        preview->contentLayout()->setContentsMargins(12, 12, 12, 12);
        const auto refresh = [preview]
        {
            preview->setStyleSheet(
                QString("QFrame#galleryOverviewPreview { background:%1; border:0; border-radius:8px; }")
                    .arg(overviewColor("#f4f6fa", "#25282f").name()));
        };
        connect(ETheme::instance(), &ETheme::changed, preview, refresh);
        refresh();
        if (i == 0)
        {
            auto *input = new EInput(preview);
            input->setText("hello@eui.dev");
            input->setReadOnly(true);
            input->setPrefixIcon(int(EIcons::IconType::AT));
            input->setFixedHeight(32);
            preview->contentLayout()->setAlignment(Qt::AlignVCenter);
            preview->addWidget(input);
        }
        else if (i == 1)
        {
            preview->setProperty("overviewClipped", true);
            auto *table = new ETable(preview);
            table->setObjectName("galleryTablePreview");
            table->setBorderMode("none");
            table->setItemDelegate(new OverviewTableDelegate(table));
            auto tableFont = table->font();
            tableFont.setPixelSize(13);
            table->setFont(tableFont);
            table->setColumnDefinitions({QVariantMap{{"prop", "name"}, {"label", galleryText("Project", m_chinese)}},
                                         QVariantMap{{"prop", "status"}, {"label", galleryText("Status", m_chinese)}}});
            table->setRows({QVariantMap{{"name", "Aurora"}, {"status", galleryText("Ready", m_chinese)}},
                            QVariantMap{{"name", "Atlas"}, {"status", galleryText("Review", m_chinese)}}});
            table->verticalHeader()->hide();
            table->horizontalHeader()->setStretchLastSection(false);
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
            table->setStyleSheet(
                QString(
                    "QTableWidget#galleryTablePreview {border:1px solid transparent;border-radius:0;background:%2;} "
                    "QTableWidget#galleryTablePreview::item "
                    "{padding:0;border:0;} QHeaderView::section "
                    "{border:0;border-bottom:1px solid %1;padding:0 16px;background:%4;color:%3;font-weight:normal;}")
                    .arg(overviewColor("#e0e0e4", "#3a3a3d").name(),
                         overviewColor("#f4f6fa", "#25282f").name(),
                         overviewColor("#606266", "#cfd3dc").name(),
                         overviewColor("#f5f7fa", "#272727").name()));
            table->setCellFactory("status",
                                  [](const QVariantMap &row, const QVariantMap &, QWidget *parent)
                                  {
                                      auto *container = new ESpace(parent);
                                      container->setWrap(false);
                                      auto *tag = new ETag(container);
                                      tag->setText(row.value("status").toString());
                                      tag->setSize(ESize::Small);
                                      tag->setRound(true);
                                      tag->setStyleType(row.value("name").toString() == "Aurora" ? EStyle::Success
                                                                                                 : EStyle::Warning);
                                      container->contentLayout()->setContentsMargins(12, 0, 0, 0);
                                      container->addWidget(tag);
                                      container->contentLayout()->addStretch();
                                      return container;
                                  });
            table->setHeaderHeight(30);
            table->setRowHeight(32);
            tableFont.setBold(true);
            table->horizontalHeader()->setFont(tableFont);
            auto *headerLine = new QFrame(table->horizontalHeader()->viewport());
            headerLine->setAttribute(Qt::WA_TransparentForMouseEvents);
            const auto refreshLine = [headerLine]
            { headerLine->setStyleSheet(QString("background:%1;").arg(EControlStyle::tokens().border.name())); };
            connect(ETheme::instance(), &ETheme::changed, headerLine, refreshLine);
            connect(table->horizontalHeader(),
                    &QHeaderView::geometriesChanged,
                    headerLine,
                    [headerLine, table]
                    { headerLine->setGeometry(0, 29, table->horizontalHeader()->viewport()->width(), 1); });
            refreshLine();
            table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            preview->contentLayout()->setContentsMargins(6, 6, 6, 6);
            preview->addWidget(table);
        }
        else
        {
            auto *row = new ESpace(preview);
            row->setObjectName("galleryThemePreviewRow");
            row->setSpacing(10);
            row->setWrap(false);
            row->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
            row->addWidget(new EThemeSwitch(row));
            auto *stateIcon = new EIcon(row);
            stateIcon->setIconSize(18);
            const auto refreshIcon = [stateIcon]
            {
                stateIcon->setColor(overviewColor("#686a70", "#aaaaaf"));
                stateIcon->setIconSource(
                    int(ETheme::instance()->dark() ? EIcons::IconType::MOON : EIcons::IconType::SUN));
            };
            connect(ETheme::instance(), &ETheme::changed, stateIcon, refreshIcon);
            refreshIcon();
            row->addWidget(stateIcon);
            auto *status             = overviewText({}, row);
            const auto refreshStatus = [status, chinese = m_chinese]
            { status->setText(galleryText(ETheme::instance()->dark() ? "Dark" : "Light", chinese)); };
            connect(ETheme::instance(), &ETheme::changed, status, refreshStatus);
            refreshStatus();
            status->setFixedHeight(status->sizeHint().height());
            row->contentLayout()->setContentsMargins(0, 0, 0, 0);
            row->addWidget(status, 0);
            status->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
            preview->contentLayout()->setAlignment(Qt::AlignCenter);
            preview->addWidget(row);
        }
        card->addWidget(preview);
        auto *open = new ESpace(card);
        open->setWrap(false);
        open->setSpacing(5);
        auto *openText = overviewText(galleryText("OpenExample", m_chinese), open);
        open->setFixedHeight(openText->sizeHint().height());
        open->addWidget(openText);
        auto *arrow = new EIcon(open);
        arrow->setIconSource(int(EIcons::IconType::ARROW_RIGHT));
        arrow->setIconSize(12);
        arrow->setColor(accents[i]);
        arrow->setFixedSize(arrow->sizeHint() + QSize(2, 0));
        open->findChild<EText *>()->setColor(accents[i]);
        open->addWidget(arrow);
        open->contentLayout()->setAlignment(arrow, Qt::AlignTop);
        open->contentLayout()->addStretch();
        card->addWidget(open);
        card->watchChildren();
        featuredLayout->addWidget(card);
    }
    page->addWidget(hero);
    auto *allComponents = new EContainer(page);
    allComponents->contentLayout()->setContentsMargins(0, 0, 0, 0);
    allComponents->setSpacing(16);
    allComponents->addWidget(
        overviewText(galleryText("AllComponents", m_chinese), allComponents, 20, false, QFont::DemiBold));
    auto *categories = new QWidget(allComponents);
    categories->setObjectName("galleryCategoryGrid");
    auto *categoryLayout = new OverviewGrid(categories, true);
    const QStringList groups{
        "basic", "config", "form", "data", "navigation", "feedback", "other", "visual", "extensions"};
    const QStringList groupKeys{"BasicComponents",
                                "Configuration",
                                "FormComponents",
                                "DataDisplay",
                                "Navigation",
                                "Feedback",
                                "OtherComponents",
                                "VisualEffects",
                                "EUIExtensions"};
    for (int i = 0; i < groups.size(); ++i)
    {
        QList<ExampleEntry> entries;
        for (const auto &entry : exampleCatalog())
            if (entry.group == groups[i])
                entries.append(entry);
        auto *card = new OverviewCategory(categories);
        card->setObjectName("galleryCategoryCard");
        card->setProperty("overviewCard", true);
        card->setProperty("expanded", false);
        card->setSpacing(14);
        card->contentLayout()->setContentsMargins(15, 15, 15, 15);
        card->setStyleSheet("QFrame[overviewCard='true'] {background:transparent;border:1px solid transparent;}");
        connect(ETheme::instance(), &ETheme::changed, card, [card] { card->update(); });
        auto *header = new ESpace(card);
        header->setSpacing(12);
        header->setWrap(false);
        header->setFixedHeight(42);
        auto *iconSurface = new ERectangle(header);
        iconSurface->setFixedSize(42, 42);
        iconSurface->setRadius(10);
        const auto tint = [iconSurface, accent = accents[i % accents.size()]]
        {
            iconSurface->setColor(EControlStyle::mix(
                overviewColor("#ffffff", "#2b2b2b"), accent, ETheme::instance()->dark() ? .18 : .09));
        };
        connect(ETheme::instance(), &ETheme::changed, iconSurface, tint);
        tint();
        auto *icon = new EIcon(iconSurface);
        icon->setIconSize(20);
        icon->setGeometry(0, 0, 42, 42);
        const EIcons::IconType groupIcons[] = {EIcons::IconType::CUBES_3,
                                               EIcons::IconType::GEAR,
                                               EIcons::IconType::SLIDERS,
                                               EIcons::IconType::LAYOUT_LIST,
                                               EIcons::IconType::COMPASS,
                                               EIcons::IconType::BELL,
                                               EIcons::IconType::SHAPES_4,
                                               EIcons::IconType::PALETTE,
                                               EIcons::IconType::CODE};
        icon->setIconSource(int(groupIcons[i]));
        icon->setColor(accents[i % accents.size()]);
        icon->adjustSize();
        icon->move(21 - qRound(icon->width() / 2.), 21 - qRound(icon->height() / 2.));
        icon->setGeometry(icon->geometry().adjusted(-1, 0, 1, 0));
        header->addWidget(iconSurface);
        auto *labels = new EContainer(header);
        labels->contentLayout()->setContentsMargins(0, 0, 0, 0);
        labels->setSpacing(4);
        auto *groupTitle = overviewText(galleryText(groupKeys[i], m_chinese), labels, 16, false, QFont::DemiBold);
        auto *groupCount = overviewText(
            galleryText(entries.size() == 1 ? "ComponentCount" : "ComponentsCount", m_chinese).arg(entries.size()),
            labels,
            13,
            true);
        labels->setFixedHeight(groupTitle->sizeHint().height() + 4 + groupCount->sizeHint().height());
        const qreal offset = -qMax(0, labels->height() - header->height()) / 2.;
        groupTitle->setProperty("euiTextOffsetY", offset);
        groupCount->setProperty("euiTextOffsetY", offset);
        labels->addWidget(groupTitle);
        labels->addWidget(groupCount);
        header->addWidget(labels, 1);
        header->contentLayout()->setAlignment(labels, Qt::AlignVCenter);
        card->addWidget(header);
        auto *tiles = new QWidget(card);
        tiles->setObjectName("galleryCategoryTileGrid");
        auto *tileLayout = new OverviewGrid(tiles, 2);
        tileLayout->setContentsMargins(0, 0, 0, 0);
        tileLayout->setSpacing(8);
        const auto fill = [this, entries, card, tiles, tileLayout, accent = accents[i % accents.size()]](bool expanded)
        {
            while (auto *item = tileLayout->takeAt(0))
            {
                delete item->widget();
                delete item;
            }
            const int count = expanded ? entries.size() : qMin(3, entries.size());
            tiles->setProperty("expanded", expanded);
            for (int index = 0; index < count; ++index)
            {
                const auto entry = entries[index];
                auto *button     = new OverviewTile(entry, accent, m_chinese, tiles);
                connect(button, &QPushButton::clicked, this, [this, entry] { selectComponent(entry.name); });
                tileLayout->addWidget(button);
            }
            card->setProperty("expanded", expanded);
            card->updateGeometry();
        };
        fill(false);
        card->addWidget(tiles);
        if (entries.size() > 3)
        {
            auto *toggle = new ETextButton(galleryText("ShowAllComponents", m_chinese).arg(entries.size()), card);
            toggle->setObjectName("galleryCategoryToggle");
            toggle->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
            toggle->setFixedHeight(28);
            auto font = toggle->font();
            font.setPixelSize(13);
            font.setBold(false);
            toggle->setFont(font);
            toggle->setIconSize(12);
            toggle->setColor(accents[i % accents.size()]);
            toggle->setIconSource(int(EIcons::IconType::ARROW_RIGHT));
            connect(toggle,
                    &QPushButton::clicked,
                    card,
                    [this, fill, toggle, card, entries, categoryLayout]
                    {
                        const bool expanded = !card->property("expanded").toBool();
                        fill(expanded);
                        toggle->setText(expanded ? galleryText("ShowLess", m_chinese)
                                                 : galleryText("ShowAllComponents", m_chinese).arg(entries.size()));
                        toggle->setIconSource(
                            int(expanded ? EIcons::IconType::CHEVRON_UP : EIcons::IconType::ARROW_RIGHT));
                        categoryLayout->invalidate();
                        categoryLayout->parentWidget()->updateGeometry();
                    });
            card->addWidget(toggle);
            card->contentLayout()->setAlignment(toggle, Qt::AlignHCenter);
        }
        categoryLayout->addWidget(card);
    }
    allComponents->addWidget(categories);
    page->addWidget(allComponents);
    page->contentLayout()->addStretch();
    if (auto *old = m_content->takeWidget())
        old->deleteLater();
    m_content->setWidget(page);
}
