#include <QDir>
#include <QFile>
#include <QPointer>
#include <QJsonObject>
#include <QTextCursor>
#include <QApplication>
#include <QJsonDocument>

#include "style/ETheme.h"
#ifdef EUI_TEXT_AREA_BASELINE
#include "../../build/text-area-before/BaselineFormControls.h"
#else
#include "ETextArea.h"
#endif

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("text_area_safety output case; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    const QString mode = QString::fromLocal8Bit(argv[2]);
    if (mode == "native-cursor-delete" || mode == "native-set-text-delete")
    {
        auto *native = new QTextEdit;
        native->setPlainText("ABCDEFG");
        QPointer<QTextEdit> guard(native);
        QObject::connect(native, &QTextEdit::textChanged, native, [native] { delete native; });
        if (mode == "native-set-text-delete")
            native->setPlainText("ABC");
        else
        {
            auto cursor = native->textCursor();
            cursor.setPosition(3);
            cursor.movePosition(QTextCursor::End, QTextCursor::KeepAnchor);
            cursor.removeSelectedText();
        }
        QFile file(output.filePath("report.json"));
        file.open(QIODevice::WriteOnly);
        file.write(QJsonDocument(QJsonObject{{"case", mode}, {"passed", !guard}}).toJson());
        return guard ? 1 : 0;
    }
    auto *area = new EUI::ETextArea;
    QPointer<EUI::ETextArea> safe(area);
    area->setAttribute(Qt::WA_DontShowOnScreen);
    area->setPlainText("ABCDEFG");
    bool handled = false;
    bool passed  = false;
    if (mode == "truncate-normal")
    {
        area->setMaximumLength(3);
        passed = area->toPlainText() == "ABC" && area->maximumLength() == 3;
    }
    else if (mode == "truncate-delete")
    {
        QObject::connect(area, &QTextEdit::textChanged, area, [&] { delete area; });
        area->setMaximumLength(3);
        passed = !safe;
    }
    else if (mode == "truncate-deferred-delete")
    {
        QObject::connect(area, &QTextEdit::textChanged, area, &QObject::deleteLater);
        area->setMaximumLength(3);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        passed = !safe;
    }
    else if (mode == "truncate-reentrant-limit")
    {
        QObject::connect(area,
                         &QTextEdit::textChanged,
                         area,
                         [&]
                         {
                             if (!handled)
                             {
                                 handled = true;
                                 area->setMaximumLength(0);
                             }
                         });
        area->setMaximumLength(3);
        passed = safe && area->maximumLength() == 0 && area->toPlainText().isEmpty();
    }
    else if (mode == "truncate-reentrant-text")
    {
        QObject::connect(area,
                         &QTextEdit::textChanged,
                         area,
                         [&]
                         {
                             if (!handled)
                             {
                                 handled = true;
                                 area->setPlainText("123456");
                             }
                         });
        area->setMaximumLength(3);
        passed = safe && area->toPlainText() == "123";
    }
    const QJsonObject result{{"case", mode},
                             {"passed", passed},
                             {"survived", bool(safe)},
                             {"text", safe ? area->toPlainText() : QString()},
                             {"maximumLength", safe ? area->maximumLength() : -1}};
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(result).toJson());
    if (safe)
        delete area;
    return passed ? 0 : 1;
}
