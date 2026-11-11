#include <QDir>
#include <QUrl>
#include <QFile>
#include <QPainter>
#include <QJsonArray>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QTextDocument>
#include <QAbstractTextDocumentLayout>

#include "EText.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc != 2)
        qFatal("Usage: text_fallback output-directory");
    QDir out(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(out.path());
    QJsonArray sizes;
    int failures             = 0;
    QImage embedded(20, 20, QImage::Format_RGB32);
    embedded.fill(Qt::red);
    const auto imagePath = out.absoluteFilePath("embedded.png");
    if (!embedded.save(imagePath))
        qFatal("Cannot write embedded image");
    const QStringList values = {
        "<p>First paragraph</p><p><b>Second paragraph</b></p>",
        "<table border='1'><tr><td>A</td><td>B</td></tr><tr><td>C</td><td>D</td></tr></table>",
        "<span style='color:red;background-color:yellow'>Colored</span> plain",
        "<u>Underlined</u> <s>Struck</s>",
        "X<sup>2</sup> H<sub>2</sub>O",
        "<p align='right'>Aligned paragraph</p>",
        "<ul><li>One</li><li>Two</li></ul>",
        QString("<img src='%1'> Image").arg(QUrl::fromLocalFile(imagePath).toString())};
    for (int i = 0; i < values.size(); ++i)
    {
        EUI::EText text;
        text.setAttribute(Qt::WA_DontShowOnScreen);
        text.setTextFormat(Qt::RichText);
        text.setWordWrap(true);
        text.setText(values[i]);
        text.resize(220, 150);
        QImage image(QSize(440, 300), QImage::Format_ARGB32_Premultiplied);
        image.setDevicePixelRatio(2);
        image.fill(Qt::white);
        QPainter painter(&image);
        text.render(&painter, QPoint(), {}, QWidget::DrawChildren);
        painter.end();
        image.save(out.filePath(QString::number(i) + ".png"));
        QTextDocument document;
        document.setDocumentMargin(0);
        document.setDefaultFont(text.font());
        document.setUseDesignMetrics(true);
        auto option = document.defaultTextOption();
        option.setWrapMode(QTextOption::WordWrap);
        option.setAlignment(Qt::AlignLeft);
        document.setDefaultTextOption(option);
        document.setHtml(values[i]);
        document.setTextWidth(220);
        QImage expected(image.size(), image.format());
        expected.setDevicePixelRatio(2);
        expected.fill(Qt::white);
        QPainter reference(&expected);
        QAbstractTextDocumentLayout::PaintContext context;
        context.palette.setColor(QPalette::Text, text.palette().color(QPalette::WindowText));
        document.documentLayout()->draw(&reference, context);
        reference.end();
        expected.save(out.filePath(QString::number(i) + "-expected.png"));
        const bool matched = image == expected;
        failures += !matched;
        sizes.append(QJsonObject{{"case", i},
                                 {"matched", matched},
                                 {"width", text.sizeHint().width()},
                                 {"height", text.sizeHint().height()},
                                 {"hfw", text.heightForWidth(220)}});
    }
    QFile file(out.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    file.write(QJsonDocument(sizes).toJson());
    qInfo("Text document fallback: %d/8 differ", failures);
    return failures ? 1 : 0;
}
