#include <QFile>
#include <QtMath>
#include <QPainter>
#include <QRawFont>
#include <typeinfo>
#include <QMetaEnum>
#include <algorithm>
#include <QTextBlock>
#include <QTextFrame>
#include <QTextLayout>
#include <QApplication>
#include <QImageReader>
#include <QPaintEngine>
#include <QPainterPath>
#include <QTextDocument>
#include <QTextFragment>
#include <QAbstractTextDocumentLayout>

#include "ETheme.h"
#include "../EIcons.h"
#include "EControlStyle.h"
#include "../controls/data/EData.h"
#include "../controls/effects/EEffects.h"
#include "../controls/form/EFormControls.h"

namespace EUI
{
void EControlStyle::applySize(QWidget *widget, int size)
{
    const auto value = ESize(qBound(0, size, 2));
    if (auto *button = qobject_cast<EButton *>(widget))
        button->setSize(value);
    else if (auto *input = qobject_cast<EInput *>(widget))
        input->setSize(value);
    else if (auto *tag = qobject_cast<ETag *>(widget))
        tag->setSize(value);
    else if (auto *text = qobject_cast<EText *>(widget))
        text->setSize(value);
    else if (auto *textArea = qobject_cast<ETextArea *>(widget))
        textArea->setSize(value);
    else if (auto *checkBox = qobject_cast<ECheckBox *>(widget))
        checkBox->setSize(value);
    else if (auto *radio = qobject_cast<ERadio *>(widget))
        radio->setSize(value);
    else if (auto *toggle = qobject_cast<ESwitch *>(widget))
        toggle->setSize(value);
    else if (auto *slider = qobject_cast<ESlider *>(widget))
        slider->setSize(value);
    else if (auto *spin = qobject_cast<ESpinBox *>(widget))
        spin->setSize(value);
    else if (auto *group = qobject_cast<ECheckBoxGroup *>(widget))
        group->setSize(value);
    else if (auto *group = qobject_cast<ERadioGroup *>(widget))
        group->setSize(value);
    else if (auto *select = qobject_cast<ESelect *>(widget))
        select->setSize(value);
    else if (auto *rate = qobject_cast<ERate *>(widget))
        rate->setSize(value);
    else if (auto *inputTag = qobject_cast<EInputTag *>(widget))
        inputTag->setSize(value);
    else if (auto *inputOtp = qobject_cast<EInputOtp *>(widget))
        inputOtp->setSize(value);
    else if (auto *segmented = qobject_cast<ESegmented *>(widget))
        segmented->setSize(value);
    else if (auto *toolbar = qobject_cast<EToolBar *>(widget))
        toolbar->setSize(value);
}
int EControlStyle::height(int size)
{
    return size == 0 ? 24 : size == 2 ? 40 : 32;
}
int EControlStyle::padding(int size)
{
    return size == 0 ? 11 : size == 2 ? 19 : 15;
}
int EControlStyle::fontSize(int size)
{
    return size == 0 ? 12 : 14;
}
int EControlStyle::switchHeight(int size)
{
    return size == 0 ? 16 : size == 2 ? 24 : 20;
}
int EControlStyle::indicatorSize(int size)
{
    return size == 0 ? 12 : size == 2 ? 16 : 14;
}
qreal EControlStyle::anchorCenter(qreal extent)
{
    // Qt Quick keeps the fractional part when aligning an odd-sized item to its center.
    return (extent + int(extent) % 2) / 2;
}
QSize EControlStyle::textSize(const QString &text, const QFont &font)
{
    const auto size = textSizeF(text, font);
    return QSize(qCeil(size.width()), qCeil(size.height()));
}
QSizeF EControlStyle::textSizeF(const QString &text, const QFont &font)
{
    QTextLayout layout(text, font);
    QTextOption option;
    option.setUseDesignMetrics(true);
    layout.setTextOption(option);
    layout.beginLayout();
    auto line = layout.createLine();
    if (line.isValid())
        line.setLineWidth(1e9);
    layout.endLayout();
    return QSizeF(line.isValid() ? line.naturalTextWidth() : 0, QFontMetrics(font).height());
}
void EControlStyle::drawText(QPainter &painter, const QRectF &rect, int alignment, const QString &text)
{
    QTextLayout layout(text, painter.font());
    QTextOption option;
    option.setUseDesignMetrics(true);
    layout.setTextOption(option);
    layout.beginLayout();
    auto line = layout.createLine();
    if (line.isValid())
        line.setLineWidth(1e9);
    layout.endLayout();
    if (!line.isValid())
        return;
    // An icon can overhang its advance. Center the glyph on its advance, independent of font hinting.
    const qreal width = painter.font().family() == QStringLiteral("EIcons") ? line.horizontalAdvance()
                                                                           : qCeil(line.naturalTextWidth());
    const qreal x = alignment & Qt::AlignRight     ? rect.right() - width
                    : alignment & Qt::AlignHCenter ? rect.x() + (rect.width() - width) / 2
                                                   : rect.x();
    const qreal y = alignment & Qt::AlignBottom    ? rect.bottom() - qCeil(line.height())
                    : alignment & Qt::AlignVCenter ? rect.y() + (rect.height() - qCeil(line.height())) / 2
                                                   : rect.y();
    drawTextLine(painter, line, QPointF(x, y));
}
void EControlStyle::drawGlyphRuns(QPainter &painter, const QList<QGlyphRun> &runs, const QPointF &origin)
{
    painter.save();
    painter.translate(origin);
    const auto transform = painter.deviceTransform();
    QList<QGlyphRun> grouped;
    for (const auto &next : runs)
    {
        bool merged = false;
        for (auto &run : grouped)
        {
            if (run.rawFont() != next.rawFont()
                || (run.flags() & ~QGlyphRun::RightToLeft) != (next.flags() & ~QGlyphRun::RightToLeft))
                continue;
            const auto bounds = run.boundingRect().united(next.boundingRect());
            auto indexes = run.glyphIndexes();
            indexes += next.glyphIndexes();
            auto positions = run.positions();
            positions += next.positions();
            run.setGlyphIndexes(indexes);
            run.setPositions(positions);
            run.setBoundingRect(bounds);
            merged = true;
            break;
        }
        if (!merged)
            grouped.append(next);
    }
    for (auto &run : grouped)
    {
#ifdef Q_OS_WIN
        if (QGuiApplication::platformName() == QStringLiteral("windows") &&
            painter.paintEngine()->type() == QPaintEngine::Raster)
        {
            // Use smooth outlines without changing line metrics or reinterpreting fallback glyph indices.
            auto face           = painter.font();
            const auto original = run.rawFont();
            if (face.hintingPreference() == QFont::PreferDefaultHinting && original == QRawFont::fromFont(face))
            {
                face.setHintingPreference(QFont::PreferNoHinting);
                const auto outline = QRawFont::fromFont(face);
                if (outline.isValid() && outline.familyName() == original.familyName() &&
                    outline.styleName() == original.styleName() && outline.weight() == original.weight() &&
                    outline.style() == original.style() && outline.pixelSize() == original.pixelSize())
                    run.setRawFont(outline);
            }
            // Windows antialiasing can extend one pixel past the reported glyph bounds.
            painter.drawGlyphRun(QPointF(), run);
            continue;
        }
#endif
        const auto indexes   = run.glyphIndexes();
        const auto positions = run.positions();
        const auto font      = run.rawFont();
        QRectF bounds;
        for (int index = 0; index < qMin(indexes.size(), positions.size()); ++index)
        {
            const auto box = font.boundingRect(indexes[index]).translated(positions[index]);
            if (!index)
            {
                bounds = box;
                // Synthetic bold can extend left of a zero bearing reported by the fallback font.
                if (font.weight() >= QFont::DemiBold && box.left() == positions[index].x())
                {
                    const auto left = font.pathForGlyph(indexes[index]).boundingRect().left();
                    if (left < 0)
                        bounds.setLeft(box.left() + left);
                }
            }
            else
                bounds = QRectF(QPointF(qMin(bounds.left(), box.left()), qMin(bounds.top(), box.top())),
                                QPointF(qMax(bounds.right(), box.right()), qMax(bounds.bottom(), box.bottom())));
        }
        painter.save();
        const auto world = painter.worldTransform();
        // The scene graph rounds its dirty clip in logical coordinates before applying DPR.
        const qreal dpr        = painter.device()->devicePixelRatioF();
        const auto transformed = transform.mapRect(bounds);
        painter.setWorldTransform(QTransform::fromScale(dpr, dpr) * transform.inverted() * world);
        painter.setClipRegion(QRegion(QRectF(transformed.topLeft() / dpr, transformed.size() / dpr).toAlignedRect()),
                              Qt::IntersectClip);
        painter.setWorldTransform(world);
        painter.drawGlyphRun(QPointF(), run);
        painter.restore();
    }
    painter.restore();
}
QList<QRectF> EControlStyle::drawTextSelection(QPainter &painter,
                                               const QTextLayout &layout,
                                               const QPointF &origin,
                                               int selectionStart,
                                               int selectionEnd,
                                               const QPalette &palette,
                                               bool alignedBackground)
{
    painter.save();
    struct Selection
    {
        QRectF rect;
        QList<QGlyphRun> runs;
    };
    const auto merge = [](QList<QGlyphRun> &runs, QGlyphRun next, const QPointF &origin)
    {
        auto positions = next.positions();
        for (auto &position : positions)
            position += origin;
        const auto bounds = next.boundingRect().translated(origin);
        next.setPositions(positions);
        next.setBoundingRect(bounds);
        next.setUnderline(false);
        next.setOverline(false);
        next.setStrikeOut(false);
        for (int index = 0; index < runs.size(); ++index)
        {
            auto &run = runs[index];
            if (run.rawFont() == next.rawFont())
            {
                const auto united = run.boundingRect().united(bounds);
                auto indexes      = run.glyphIndexes();
                indexes += next.glyphIndexes();
                auto points = run.positions();
                points += positions;
                run.setGlyphIndexes(indexes);
                run.setPositions(points);
                run.setBoundingRect(united);
                return index;
            }
        }
        runs.append(next);
        return int(runs.size()) - 1;
    };
    QList<Selection> selections;
    QList<QGlyphRun> unselected;
    QList<QPair<int, int>> order;
    for (int index = 0; index < layout.lineCount(); ++index)
    {
        const auto line = layout.lineAt(index);
        const int start = qBound(line.textStart(), selectionStart, line.textStart() + line.textLength());
        const int end   = qBound(start, selectionEnd, line.textStart() + line.textLength());
        QList<QPair<QGlyphRun, bool>> nodes;
        const auto append = [&](int from, int length, bool selected)
        {
            if (length <= 0)
                return;
            for (const auto &run : line.glyphRuns(from, length))
                if (!run.boundingRect().isEmpty())
                    nodes.append({run, selected});
        };
        append(line.textStart(), start - line.textStart(), false);
        append(start, end - start, true);
        append(end, line.textStart() + line.textLength() - end, false);
        std::stable_sort(nodes.begin(),
                         nodes.end(),
                         [](const auto &a, const auto &b)
                         { return a.first.boundingRect().left() < b.first.boundingRect().left(); });
        bool selected = false;
        for (const auto &node : nodes)
        {
            if (!node.second)
            {
                const int count = unselected.size();
                const int run   = merge(unselected, node.first, origin);
                if (run == count)
                    order.append({-1, run});
            }
            else
            {
                if (!selected)
                    selections.append(Selection());
                auto &selection = selections.last();
                selection.rect  = selection.rect.united(node.first.boundingRect().translated(origin));
                const int count = selection.runs.size();
                const int run   = merge(selection.runs, node.first, origin);
                if (run == count)
                    order.append({selections.size() - 1, run});
                selection.rect.setY(origin.y() + line.y());
                selection.rect.setHeight(line.height());
            }
            selected = node.second;
        }
    }
    const auto runAt = [&](int index) -> const QGlyphRun &
    {
        const auto entry = order[index];
        return entry.first < 0 ? unselected[entry.second] : selections[entry.first].runs[entry.second];
    };
    painter.setPen(palette.color(QPalette::Text));
    for (int index = 0; index < order.size(); ++index)
        EControlStyle::drawGlyphRuns(painter, {runAt(index)}, QPointF());
    for (int index = 0; index < selections.size(); ++index)
        if (alignedBackground)
            painter.fillRect(selections[index].rect.toAlignedRect(), palette.highlight());
        else
            painter.fillRect(selections[index].rect, palette.highlight());
    for (int index = 0; index < order.size(); ++index)
    {
        if (order[index].first < 0)
            continue;
        painter.save();
        painter.setClipRect(selections[order[index].first].rect.toRect(), Qt::IntersectClip);
        painter.setPen(palette.color(QPalette::HighlightedText));
        int previous = index - 1;
        while (previous >= 0 &&
               qFuzzyCompare(runAt(previous).boundingRect().left(), runAt(index).boundingRect().left()))
            --previous;
        if (previous >= 0 && order[previous].first < 0)
            EControlStyle::drawGlyphRuns(painter, {runAt(previous)}, QPointF());
        if (index + 1 < order.size() && order[index + 1].first < 0)
            EControlStyle::drawGlyphRuns(painter, {runAt(index + 1)}, QPointF());
        EControlStyle::drawGlyphRuns(painter, {runAt(index)}, QPointF());
        painter.restore();
    }
    painter.restore();
    QList<QRectF> areas;
    for (const auto &selection : selections)
        areas.append(selection.rect);
    return areas;
}
void EControlStyle::drawTextLine(QPainter &painter, const QTextLine &line, const QPointF &origin)
{
    if (painter.paintEngine()->type() == QPaintEngine::Picture)
        line.draw(&painter, origin);
    else
        drawGlyphRuns(painter, line.glyphRuns(), origin);
}
void EControlStyle::drawTextLayout(QPainter &painter, const QTextLayout &layout, const QPointF &origin)
{
    auto remaining = layout.glyphRuns();
    if (remaining.size() <= 1)
    {
        drawGlyphRuns(painter, remaining, origin);
        return;
    }
    QList<QGlyphRun> ordered;
    // Match the scene graph's first textual occurrence, rather than QTextLayout's hash order.
    for (int index = 0; index < layout.text().size() && !remaining.isEmpty(); ++index)
        for (const auto &part : layout.glyphRuns(index, 1))
            for (int run = 0; run < remaining.size();)
                if (remaining[run].rawFont() == part.rawFont() && remaining[run].flags() == part.flags())
                    ordered.append(remaining.takeAt(run));
                else
                    ++run;
    ordered.append(remaining);
    drawGlyphRuns(painter, ordered, origin);
}
void EControlStyle::drawTextDocument(QPainter &painter, QTextDocument &document, int width)
{
    // Embedded objects, paragraph formatting and decorations use the document paint context.
    bool inlineText = document.blockCount() == 1 && document.rootFrame()->childFrames().isEmpty();
    QVector<QTextLayout::FormatRange> formats;
    document.documentLayout()->documentSize();
    const auto block = document.firstBlock();
    inlineText       = inlineText && !block.blockFormat().hasProperty(QTextFormat::BlockAlignment) &&
                 block.blockFormat().topMargin() == 0 && block.blockFormat().bottomMargin() == 0 &&
                 block.blockFormat().leftMargin() == 0 && block.blockFormat().rightMargin() == 0 &&
                 block.blockFormat().indent() == 0 && block.blockFormat().textIndent() == 0 &&
                 block.blockFormat().lineHeightType() == QTextBlockFormat::SingleHeight;
    for (auto it = block.begin(); !it.atEnd(); ++it)
    {
        const auto fragment = it.fragment();
        const auto format   = fragment.charFormat();
        inlineText          = inlineText && !format.isImageFormat() && !format.isTableCellFormat() &&
                     format.foreground().style() == Qt::NoBrush && format.background().style() == Qt::NoBrush &&
                     !format.fontUnderline() && !format.fontOverline() && !format.fontStrikeOut() &&
                     format.verticalAlignment() == QTextCharFormat::AlignNormal;
        formats.append({fragment.position(), fragment.length(), format});
    }
    if (inlineText)
    {
        QTextLayout layout(block.text(), document.defaultFont());
        layout.setTextOption(document.defaultTextOption());
        layout.setFormats(formats);
        layout.beginLayout();
        qreal y = 0;
        while (true)
        {
            auto line = layout.createLine();
            if (!line.isValid())
                break;
            line.setLineWidth(width);
            const int index = layout.lineCount() - 1;
            line.setPosition(index < block.layout()->lineCount() ? block.layout()->lineAt(index).position()
                                                                 : QPointF(0, y));
            y += qCeil(line.height());
        }
        layout.endLayout();
        EControlStyle::drawTextLayout(painter, layout, QPointF());
    }
    else
    {
        QAbstractTextDocumentLayout::PaintContext context;
        context.palette.setColor(QPalette::Text, painter.pen().color());
        document.documentLayout()->draw(&painter, context);
    }
}
void EControlStyle::drawPaintedTexture(QPainter &painter, const QRectF &rect, const QPixmap &texture, bool coverEdges)
{
    painter.save();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    coverEdges = true;
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
#endif
    // Include the device-space origin when integer widget positions land on fractional pixels.
    const auto transform = painter.deviceTransform();
    const auto bounds    = transform.mapRect(rect);
    const auto pixels    = bounds.toAlignedRect();
    if (coverEdges && bounds != QRectF(pixels))
    {
        QImage output(pixels.size(), QImage::Format_ARGB32_Premultiplied);
        output.fill(Qt::transparent);
        const auto drawing = transform * QTransform::fromTranslate(-pixels.x(), -pixels.y());
        QPainter scaled(&output);
        scaled.setWorldTransform(drawing);
        scaled.setRenderHint(QPainter::SmoothPixmapTransform, painter.testRenderHint(QPainter::SmoothPixmapTransform));
        scaled.drawPixmap(rect, texture, texture.rect());
        // QSG covers fractional boundaries; QWidget's integer clip alone leaves these edges opaque.
        QImage mask(pixels.size(), QImage::Format_ARGB32_Premultiplied);
        mask.fill(Qt::transparent);
        QPainter coverage(&mask);
        coverage.setWorldTransform(drawing);
        coverage.setRenderHint(QPainter::Antialiasing);
        coverage.setPen(Qt::NoPen);
        coverage.setBrush(Qt::white);
        coverage.drawRect(rect);
        coverage.end();
        scaled.setWorldTransform(QTransform());
        scaled.setCompositionMode(QPainter::CompositionMode_DestinationIn);
        scaled.drawImage(0, 0, mask);
        scaled.end();
        painter.setWorldTransform(transform.inverted() * painter.worldTransform());
        painter.drawImage(pixels.topLeft(), output);
        painter.restore();
        return;
    }
    painter.drawPixmap(rect, texture, texture.rect());
    painter.restore();
}
void EControlStyle::drawShadow(
    QPainter &painter, const QRectF &rect, qreal radius, int elevation, const QColor &color, qreal ratio)
{
    if (elevation <= 0 || !rect.size().isValid())
        return;
    const auto bounds = rect.adjusted(-elevation, -elevation, elevation, elevation);
    QPixmap image(qRound(bounds.width() * ratio), qRound(bounds.height() * ratio));
    image.fill(Qt::transparent);
    {
        QPainter shadow(&image);
        shadow.scale(qreal(image.width()) / bounds.width(), qreal(image.height()) / bounds.height());
        shadow.setRenderHint(QPainter::Antialiasing);
        shadow.setBrush(Qt::NoBrush);
        for (int layer = elevation; layer > 0; --layer)
        {
            const qreal distance = elevation - layer + .5;
            shadow.setOpacity(.012 * layer);
            shadow.setPen(QPen(color, 1));
            shadow.drawRoundedRect(QRectF(QPointF(), bounds.size()).adjusted(distance, distance, -distance, -distance),
                                   radius + layer,
                                   radius + layer);
        }
    }
    drawPaintedTexture(painter, bounds, image);
}

void EControlStyle::drawTextOverflow(QPainter &painter, const EText *text, QWidget *host)
{
    const bool icon = typeid(*text) == typeid(EIcon);
    if (!text->isVisibleTo(host) || (!icon && typeid(*text) != typeid(EText) && typeid(*text) != typeid(ETypography)) ||
        (icon && !qobject_cast<EContainer *>(host)))
        return;
    auto *child = static_cast<const QWidget *>(text);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (qobject_cast<const EClip *>(child) ||
            !qobject_cast<const EContainer *>(child) && !qobject_cast<const EDescriptions *>(child) &&
                !qobject_cast<const ETag *>(child) && !qobject_cast<const EStatistic *>(child) &&
                !qobject_cast<const ESegmented *>(child))
            return;
    }
    const auto origin = text->mapTo(host, QPoint());
    painter.save();
    // Each ancestor supplies only ink outside its direct child's clip, avoiding repeated antialiasing.
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    if (icon)
    {
        painter.translate(origin);
        static_cast<const EIcon *>(text)->paintIcon(painter);
    }
    else
    {
        const auto area =
            text->contentsRect().adjusted(text->margin(), text->margin(), -text->margin(), -text->margin());
        const qreal height = text->layoutText(nullptr, area.width(), area.height()).height();
        const qreal top    = text->alignment().testFlag(Qt::AlignBottom)    ? area.bottom() + 1 - height
                             : text->alignment().testFlag(Qt::AlignVCenter) ? area.y() + (area.height() - height) / 2
                                                                            : area.y();
        painter.setFont(text->font());
        painter.setPen(text->m_color.isValid() || !text->m_type.isEmpty()
                           ? text->color()
                           : text->palette().color(QPalette::WindowText));
        painter.translate(QPointF(origin) + QPointF(area.x() + text->property("euiTextOffsetX").toDouble(),
                                                    top + text->property("euiTextOffsetY").toDouble()));
        text->layoutText(&painter, area.width(), area.height());
    }
    painter.restore();
}

void EControlStyle::drawCenteredText(QPainter &painter, const QRectF &rect, const QString &text)
{
    const auto size = textSizeF(text, painter.font());
    const QPointF origin(rect.x() + anchorCenter(rect.width()) - anchorCenter(size.width()),
                         rect.y() + anchorCenter(rect.height()) - anchorCenter(size.height()));
    drawText(painter, QRectF(origin, size), Qt::AlignLeft | Qt::AlignTop, text);
}
void EControlStyle::centerLabel(EText *label, const QSize &hint)
{
    if (!label || !label->parentWidget())
        return;
    const auto area = label->parentWidget()->size();
    qreal width     = 0;
    for (const auto &line : label->text().split('\n'))
        width = qMax(width, textSizeF(line, label->font()).width());
    const int x = qRound(area.width() / 2.) - qRound(hint.width() / 2.);
    const int y = qRound(area.height() / 2.) - qRound(hint.height() / 2.);
    label->setProperty("euiTextOffsetX", anchorCenter(qCeil(width)) - anchorCenter(width));
    label->setGeometry(QRect(QPoint(x, y), hint));
}
QColor EControlStyle::seed(int style)
{
    static const QColor colors[] = {QColor("#409eff"),
                                    QColor("#409eff"),
                                    QColor("#67c23a"),
                                    QColor("#909399"),
                                    QColor("#e6a23c"),
                                    QColor("#f56c6c")};
    return style == 0 || style == 1 ? ETheme::instance()->primary() : colors[qBound(0, style, 5)];
}
QColor EControlStyle::mix(const QColor &first, const QColor &second, qreal weight)
{
    weight = qBound(qreal(0), weight, qreal(1));
    return QColor::fromRgbF(first.redF() * (1 - weight) + second.redF() * weight,
                            first.greenF() * (1 - weight) + second.greenF() * weight,
                            first.blueF() * (1 - weight) + second.blueF() * weight,
                            first.alphaF() * (1 - weight) + second.alphaF() * weight);
}
QFont EControlStyle::font(int size, bool bold)
{
    QFont result = QApplication::font();
    result.setPixelSize(fontSize(size));
    result.setBold(bold);
    return result;
}
EControlTokens EControlStyle::tokens()
{
    const QColor white("#ffffff");
    const QColor black("#141414");
    if (ETheme::instance()->dark())
        return {white,
                mix(black, white, .04),
                QColor("#4c4d4f"),
                QColor("#ebeef5"),
                QColor("#c0c4cc"),
                QColor("#a8abb2"),
                QColor("#6c6e72"),
                QColor("#6c6e72"),
                mix(black, white, .08),
                QColor("#414243"),
                mix(black, white, .12),
                mix(black, white, .06)};
    return {white,
            white,
            QColor("#dcdfe6"),
            QColor("#303133"),
            QColor("#6c6e72"),
            QColor("#909399"),
            QColor("#c0c4cc"),
            QColor("#c0c4cc"),
            QColor("#f5f7fa"),
            QColor("#e4e7ed"),
            QColor("#ebeef5"),
            QColor("#f5f7fa")};
}
EControlColors EControlStyle::colors(
    int style, bool plain, bool textButton, bool hovered, bool pressed, bool enabled, const QColor &custom)
{
    const auto theme = tokens();
    const bool dark  = ETheme::instance()->dark();
    const QColor surface(dark ? "#141414" : "#ffffff");
    const QColor contrast(dark ? "#ffffff" : "#141414");
    const QColor color  = custom.isValid() && custom.alpha() > 0 ? custom : seed(style);
    const bool semantic = style != 0 || (custom.isValid() && custom.alpha() > 0);
    const int state     = !enabled ? 3 : pressed ? 2 : hovered ? 1 : 0;
    EControlColors result;
    if (!semantic)
    {
        result.text       = !enabled ? theme.textDisabled : hovered || pressed ? seed(1) : theme.textRegular;
        result.border     = !enabled  ? theme.borderDisabled
                            : pressed ? mix(color, contrast, .2)
                            : hovered ? color
                                      : theme.border;
        result.background = !enabled  ? theme.surfaceDisabled
                            : pressed ? mix(color, surface, .8)
                            : hovered ? mix(color, surface, .9)
                                      : theme.surface;
    }
    else
    {
        static const qreal solid[]       = {0, .3, -.2, .5};
        static const qreal plainFill[]   = {.9, 0, -.2, .9};
        static const qreal plainBorder[] = {.5, 0, -.2, .8};
        static const qreal plainText[]   = {0, 0, -.2, .5};
        const auto tone   = [&](qreal amount) { return mix(color, amount < 0 ? contrast : surface, qAbs(amount)); };
        result.border     = tone(plain || textButton ? plainBorder[state] : solid[state]);
        result.background = tone(plain || textButton ? plainFill[state] : solid[state]);
        result.text = !textButton && (!plain || (state != 0 && state != 3)) ? theme.onDark : tone(plainText[state]);
    }
    if (textButton)
    {
        result.background = enabled && pressed   ? theme.surfacePressed
                            : enabled && hovered ? theme.surfaceHover
                                                 : QColor(Qt::transparent);
        result.border     = result.background;
    }
    return result;
}
void EControlStyle::drawIcon(QPainter &painter, const QRectF &rect, int source, const QColor &color, int size)
{
    const auto meta       = QMetaEnum::fromType<EIcons::IconType>();
    const char *name      = meta.valueToKey(source);
    const QString graphic = name ? QStringLiteral(":/eui/icons/%1.svg").arg(QString::fromLatin1(name)) : QString();
    if (!graphic.isEmpty() && QFile::exists(graphic))
    {
        QImageReader reader(graphic);
        reader.setScaledSize(QSize(size, size));
        const QImage image = reader.read();
        painter.drawImage(QPointF(rect.center().x() - image.width() / 2., rect.center().y() - image.height() / 2.),
                          image);
        return;
    }
    painter.save();
    QFont iconFont("EIcons");
    iconFont.setWeight(QFont::Normal);
    iconFont.setPixelSize(qMax(1, size));
    painter.setFont(iconFont);
    painter.setPen(color);
    drawText(painter, rect, Qt::AlignCenter, QString(QChar(source)));
    if (source == int(EIcons::IconType::BELL_DOT) || source == int(EIcons::IconType::CIRCLE_QUESTION_DOT) ||
        source == int(EIcons::IconType::GEAR_DOT))
        drawText(painter, rect, Qt::AlignCenter, QString(QChar(source + 1)));
    painter.restore();
}
void EControlStyle::drawSurface(QPainter &painter,
                                const QRectF &rect,
                                qreal radius,
                                const QColor &background,
                                const QColor &border,
                                qreal borderWidth)
{
    if (rect.isEmpty())
        return;
    painter.save();
    painter.translate(rect.topLeft());
    painter.setRenderHint(QPainter::Antialiasing, false);
    const qreal width  = qCeil(rect.width());
    const qreal height = qCeil(rect.height());
    radius             = qFloor(qMax(qreal(0), qMin(radius, qMin(width, height) / 2)));
    // QWidget still reports its window DPR when redirected into a lower-resolution effect snapshot.
    const auto *device = painter.paintEngine() ? painter.paintEngine()->paintDevice() : nullptr;
    const qreal dpr    = device ? device->devicePixelRatioF() : painter.device()->devicePixelRatioF();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    borderWidth = qRound(borderWidth * dpr) / dpr;
#endif
    borderWidth = border.isValid() && border.alpha() > 0 ? qBound(qreal(0), borderWidth, qMin(width, height) / 2) : 0;
    if (borderWidth > 0)
    {
        painter.fillRect(QRectF(radius, 0, width - 2 * radius, borderWidth), border);
        painter.fillRect(QRectF(radius, height - borderWidth, width - 2 * radius, borderWidth), border);
        painter.fillRect(QRectF(0, radius, borderWidth, height - 2 * radius), border);
        painter.fillRect(QRectF(width - borderWidth, radius, borderWidth, height - 2 * radius), border);
    }
    if (radius > 0)
    {
        QPixmap corners(qRound(radius * 2 * dpr), qRound(radius * 2 * dpr));
        corners.setDevicePixelRatio(dpr);
        corners.fill(Qt::transparent);
        {
            QPainter rounded(&corners);
            rounded.setRenderHint(QPainter::Antialiasing);
            rounded.setCompositionMode(QPainter::CompositionMode_Source);
            rounded.setPen(Qt::NoPen);
            if (borderWidth > 0)
            {
                rounded.setBrush(border);
                rounded.drawRoundedRect(QRectF(0, 0, radius * 2, radius * 2), radius, radius);
            }
            if (radius > borderWidth)
            {
                rounded.setBrush(background);
                rounded.drawRoundedRect(
                    QRectF(borderWidth, borderWidth, radius * 2 - borderWidth * 2, radius * 2 - borderWidth * 2),
                    radius,
                    radius);
            }
        }
        if (radius * 2 >= width && radius * 2 >= height)
            painter.drawPixmap(QRectF(0, 0, width, height), corners, corners.rect());
        else
        {
            const qreal pixels = qRound(radius * dpr);
            for (int row = 0; row < 2; ++row)
                for (int column = 0; column < 2; ++column)
                    painter.drawPixmap(QRectF(column ? width - radius : 0, row ? height - radius : 0, radius, radius),
                                       corners,
                                       QRectF(column * pixels, row * pixels, pixels, pixels));
        }
    }
    const auto brushRect =
        QRectF(0, 0, width, height).marginsRemoved(QMarginsF(borderWidth, borderWidth, borderWidth, borderWidth));
    const qreal innerRadius = qMax(0., radius - borderWidth);
    if (innerRadius > 0)
    {
        painter.fillRect(
            QRectF(QPointF(brushRect.x() + innerRadius, brushRect.y()),
                   QPointF(brushRect.x() + brushRect.width() - innerRadius, brushRect.y() + brushRect.height())),
            background);
        painter.fillRect(QRectF(QPointF(brushRect.x(), brushRect.y() + innerRadius),
                                QPointF(brushRect.x() + innerRadius, brushRect.y() + brushRect.height() - innerRadius)),
                         background);
        painter.fillRect(
            QRectF(QPointF(brushRect.x() + brushRect.width() - innerRadius, brushRect.y() + innerRadius),
                   QPointF(brushRect.x() + brushRect.width(), brushRect.y() + brushRect.height() - innerRadius)),
            background);
    }
    else
        painter.fillRect(brushRect, background);
    painter.restore();
}
}
