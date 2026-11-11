#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EText.h"
#include "EContainer.h"
#include "ETypography.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc != 2)
        qFatal("text_color output");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool typography : {false, true})
            for (bool overflow : {false, true})
                for (int style : {0, 1, 2})
                {
                    EUI::ETheme::instance()->setDark(dark);
                    EUI::EContainer host;
                    delete host.contentLayout();
                    host.setAttribute(Qt::WA_DontShowOnScreen);
                    host.setAutoFillBackground(true);
                    auto palette = host.palette();
                    palette.setColor(QPalette::Window, dark ? QColor("#141414") : QColor(Qt::white));
                    host.setPalette(palette);
                    host.resize(180, 50);
                    auto *text = typography ? new EUI::ETypography(&host) : new EUI::EText(&host);
                    text->setText("Text 123");
                    text->setWordWrap(false);
                    text->setGeometry(10, 5, overflow ? 0 : 160, 30);
                    host.setStyleSheet("QLabel{color:#606060;}");
                    host.show();
                    text->show();
                    app.processEvents();
                    if (style == 1)
                        text->setColor(QColor("#408060"));
                    if (style == 2)
                        text->setType("primary");
                    app.processEvents();
                    const auto beforeColor = text->palette().color(QPalette::WindowText);
                    const auto before      = host.grab().toImage();
                    host.setStyleSheet("QLabel{color:#c04080;}");
                    app.processEvents();
                    const auto after      = host.grab().toImage();
                    const auto afterColor = text->palette().color(QPalette::WindowText);
                    const bool matched    = style ? before == after : (beforeColor == afterColor) == (before == after);
                    failures += !matched;
                    const auto name = QString("%1-%2-%3-%4").arg(dark).arg(typography).arg(overflow).arg(style);
                    before.save(output.filePath(name + "-before.png"));
                    after.save(output.filePath(name + "-after.png"));
                    samples.append(QJsonObject{{"case", name}, {"matched", matched}});
                }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
