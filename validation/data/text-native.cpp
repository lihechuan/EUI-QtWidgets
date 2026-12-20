#include <QImage>
#include <QPainter>
#include <QRawFont>
#include <QGlyphRun>
#include <QApplication>

#include "style/ETheme.h"
#include "style/EControlStyle.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    const bool windows = app.platformName() == QStringLiteral("windows");
    int checks         = 0;
    int failures       = 0;
    for (int size : {12, 14, 18})
        for (bool bold : {false, true})
            for (bool fallback : {false, true})
                for (auto hint : {QFont::PreferDefaultHinting, QFont::PreferFullHinting, QFont::PreferNoHinting})
                {
                    auto face = app.font();
                    face.setBold(bold);
                    face.setPixelSize(size);
                    face.setHintingPreference(hint);
                    const auto raw = QRawFont::fromFont(face);
                    QGlyphRun run;
                    run.setRawFont(raw);
                    run.setGlyphIndexes(raw.glyphIndexesForString(QStringLiteral("EUI组件")));
                    run.setPositions({{0, 0}, {22, 0}, {44, 0}, {66, 0}, {88, 0}});
                    auto paintFont = face;
                    if (fallback)
                        paintFont.setPixelSize(size + 2);
                    const auto render = [&](bool reference)
                    {
                        QImage image(136, 48, QImage::Format_ARGB32_Premultiplied);
                        image.fill(Qt::white);
                        QPainter painter(&image);
                        painter.setFont(paintFont);
                        if (reference)
                        {
                            painter.translate(8, 30);
                            painter.drawGlyphRun({}, run);
                        }
                        else
                            EUI::EControlStyle::drawGlyphRuns(painter, {run}, {8, 30});
                        painter.end();
                        return image;
                    };
                    const auto actual = render(false);
                    if (windows && !fallback && hint == QFont::PreferDefaultHinting)
                    {
                        face.setHintingPreference(QFont::PreferNoHinting);
                        run.setRawFont(QRawFont::fromFont(face));
                    }
                    const auto expected = render(true);
                    ++checks;
                    if (actual != expected)
                    {
                        ++failures;
                        qWarning("Glyph mismatch at %dpx bold=%d fallback=%d hint=%d", size, bold, fallback, hint);
                    }
                }
    qInfo("Glyph rendering: %d checks, %d failures", checks, failures);
    return failures ? 1 : 0;
}
