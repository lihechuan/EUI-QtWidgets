#pragma once

#include <QFont>
#include <QList>
#include <QColor>

class QRectF;
class QPixmap;
class QPointF;
class QWidget;
class QPainter;
class QPalette;
class QGlyphRun;
class QTextLine;
class QTextLayout;
class QTextDocument;
class QAbstractScrollArea;

namespace EUI
{
class EText;

struct EControlTokens
{
    QColor onDark;
    QColor surface;
    QColor border;
    QColor textPrimary;
    QColor textRegular;
    QColor textSecondary;
    QColor textDisabled;
    QColor borderHover;
    QColor surfaceHover;
    QColor borderDisabled;
    QColor surfacePressed;
    QColor surfaceDisabled;
};

struct EControlColors
{
    QColor text;
    QColor border;
    QColor background;
};

namespace EControlStyle
{
int height(int size);
int padding(int size);
int fontSize(int size);
QColor seed(int style);
EControlTokens tokens();
int switchHeight(int size);
int indicatorSize(int size);
QFont font(int size, bool bold = false);
void applySize(QWidget *widget, int size);
void installScrollHandles(QAbstractScrollArea *area);
QSize textSize(const QString &text, const QFont &font);
QColor mix(const QColor &first, const QColor &second, qreal weight);
void drawTextOverflow(QPainter &painter, const EText *text, QWidget *host);
void drawTextDocument(QPainter &painter, QTextDocument &document, int width);
void drawCenteredText(QPainter &painter, const QRectF &rect, const QString &text);
void drawTextLine(QPainter &painter, const QTextLine &line, const QPointF &origin);
void drawText(QPainter &painter, const QRectF &rect, int alignment, const QString &text);
void drawTextLayout(QPainter &painter, const QTextLayout &layout, const QPointF &origin);
void drawGlyphRuns(QPainter &painter, const QList<QGlyphRun> &runs, const QPointF &origin);
void drawIcon(QPainter &painter, const QRectF &rect, int source, const QColor &color, int size);
void drawPaintedTexture(QPainter &painter, const QRectF &rect, const QPixmap &texture, bool coverEdges = false);
void drawShadow(QPainter &painter, const QRectF &rect, qreal radius, int elevation, const QColor &color, qreal ratio);
EControlColors colors(
    int style, bool plain, bool textButton, bool hovered, bool pressed, bool enabled, const QColor &custom = QColor());
void drawSurface(QPainter &painter,
                 const QRectF &rect,
                 qreal radius,
                 const QColor &background,
                 const QColor &border = QColor(),
                 qreal borderWidth    = 1);
QList<QRectF> drawTextSelection(QPainter &painter,
                                const QTextLayout &layout,
                                const QPointF &origin,
                                int selectionStart,
                                int selectionEnd,
                                const QPalette &palette,
                                bool alignedBackground);
}
}
