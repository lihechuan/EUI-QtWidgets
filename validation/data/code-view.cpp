#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QClipboard>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QEnterEvent>
#include <QJsonObject>
#include <QWheelEvent>
#include <QApplication>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickItemGrabResult>

#include "ECodeView.h"
#include "EContainer.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: code_view_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QString filter = argc == 4 ? QString::fromLocal8Bit(argv[3]) : QString();
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("empty"),
                                       QString("default"),
                                       QString("plain"),
                                       QString("no-gutter"),
                                       QString("no-copy"),
                                       QString("disabled"),
                                       QString("short"),
                                       QString("narrow"),
                                       QString("odd"),
                                       QString("numbers"),
                                       QString("comments"),
                                       QString("strings"),
                                       QString("members"),
                                       QString("cpp"),
                                       QString("unknown"),
                                       QString("crlf"),
                                       QString("cr"),
                                       QString("tabs"),
                                       QString("trailing"),
                                       QString("unicode"),
                                       QString("many"),
                                       QString("long"),
                                       QString("line-height"),
                                       QString("small-line"),
                                       QString("font"),
                                       QString("colors"),
                                       QString("background"),
                                       QString("resize"),
                                       QString("theme-change"),
                                       QString("replace"),
                                       QString("copy"),
                                       QString("reset"),
                                       QString("wheel"),
                                       QString("wheel-gutter"),
                                       QString("pixel-wheel"),
                                       QString("shift-wheel"),
                                       QString("horizontal-wheel"),
                                       QString("scroll-set"),
                                       QString("scroll-bottom"),
                                       QString("select"),
                                       QString("mouse-select"),
                                       QString("double-click"),
                                       QString("select-all"),
                                       QString("case-language"),
                                       QString("fractional-line"),
                                       QString("zero"),
                                       QString("font-family"),
                                       QString("copy-click"),
                                       QString("locale"),
                                       QString("select-blur"),
                                       QString("select-font"),
                                       QString("same-code"),
                                       QString("font-point"),
                                       QString("transparent"),
                                       QString("translucent")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (!filter.isEmpty() && !name.contains(filter))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle {width:640;height:400;"
                                      "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:{ELocale.language='"
                                      "en';ETheme.setDark(%1)}"
                                      "ECodeView {objectName:'reference';x:20;y:20;width:480;height:240}}")
                                  .arg(dark ? "true" : "false")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(640, 400);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            auto *viewport  = reference->property("viewport").value<QObject *>();
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(640, 400);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::ECodeView widget(&owner);
            widget.setGeometry(20, 20, 480, 240);
            const auto eval = [&](const QString &code)
            {
                QQmlExpression expression(qmlContext(reference), reference, code);
                auto result = expression.evaluate();
                if (expression.hasError())
                    qFatal("%s", qPrintable(expression.error().toString()));
                return result;
            };
            QString code = "import EUI 1.0\n\nEButton {\n    text: \"Save\"\n    enabled: true\n    onClicked: "
                           "console.log(text)\n}";
            if (variant == "empty")
                code.clear();
            if (variant == "numbers")
                code = "property real a: 0xff + 1.25e-3\nlet n = 42; x = .5; y = 5e+2";
            if (variant == "comments")
                code = "/* first\n * second */ property int n: 3 // end\n/* open\nnext";
            if (variant == "strings")
                code = "let a = `first\nsecond`; let b = 'it\\'s'; let c = \"<b>& \\\"\"";
            if (variant == "members")
                code = "Item {\n    width: parent.width\n    onClicked: model.run(value)\n    中文: null\n}";
            if (variant == "cpp")
                code = "#include <QWidget>\nauto *button = new QWidget(parent);\nreturn nullptr;";
            if (variant == "tabs")
                code = "Item {\n\twidth: 100\n  \theight: 20\n}";
            if (variant == "unicode")
                code = "// 中文与 emoji 😀\n属性: \"宽度\"\nconst 文本 = '你好'";
            if (variant == "trailing")
                code = "first  \n\nlast\n";
            if (variant == "many" || variant == "reset" || variant.contains("wheel") || variant.startsWith("scroll-"))
            {
                code.clear();
                for (int i = 0; i < 110; ++i)
                    code += QString("property int item%1: %1\n").arg(i);
            }
            if (variant == "long")
                code = QString("property string text: \"") + QString("abcdefgh ").repeated(25) + "\"";
            if (variant.contains("wheel") || variant.startsWith("scroll-"))
                code.prepend(QString("abcdefgh ").repeated(80) + "\n");
            if (variant == "crlf")
                code.replace("\n", "\r\n");
            if (variant == "cr")
                code.replace("\n", "\r");
            reference->setProperty("code", code);
            widget.setCode(code);
            if (variant == "plain")
            {
                reference->setProperty("highlight", false);
                widget.setHighlight(false);
            }
            if (variant == "no-gutter")
            {
                reference->setProperty("showLineNumbers", false);
                widget.setShowLineNumbers(false);
            }
            if (variant == "no-copy")
            {
                reference->setProperty("showCopy", false);
                widget.setShowCopy(false);
            }
            if (variant == "disabled")
            {
                reference->setEnabled(false);
                widget.setEnabled(false);
            }
            if (variant == "cpp" || variant == "unknown")
            {
                reference->setProperty("language", variant);
                widget.setLanguage(variant);
            }
            if (variant == "case-language")
            {
                reference->setProperty("language", "QML");
                widget.setLanguage("QML");
            }
            if (variant == "font" || variant == "select-font")
            {
                eval("font.pixelSize=18; font.bold=true");
                auto font = widget.font();
                font.setPixelSize(18);
                font.setBold(true);
                widget.setFont(font);
            }
            if (variant == "line-height" || variant == "small-line")
            {
                const qreal height = variant == "line-height" ? 32 : 8;
                reference->setProperty("lineHeight", height);
                widget.setLineHeight(height);
            }
            if (variant == "fractional-line")
            {
                reference->setProperty("lineHeight", 22.5);
                widget.setLineHeight(22.5);
            }
            if (variant == "font-family")
            {
                eval("font.family='Courier New'");
                auto font = widget.font();
                font.setFamily("Courier New");
                widget.setFont(font);
            }
            if (variant == "font-point")
            {
                auto font = widget.font();
                font.setPointSize(28);
                reference->setProperty("font", font);
                widget.setFont(font);
            }
            if (variant == "colors")
            {
                eval("syntaxColors=({plain:'#c02030',property:'#2040c0',keyword:'#20a040'})");
                widget.setSyntaxColors({{"plain", "#c02030"}, {"property", "#2040c0"}, {"keyword", "#20a040"}});
            }
            if (variant == "background")
            {
                reference->setProperty("backgroundColor", QColor("#d0e0f0"));
                widget.setBackgroundColor(QColor("#d0e0f0"));
            }
            if (variant == "transparent" || variant == "translucent")
            {
                const QColor color = variant == "transparent" ? QColor(Qt::transparent) : QColor("#803080b0");
                reference->setProperty("backgroundColor", color);
                widget.setBackgroundColor(color);
            }
            const int width  = variant == "zero" ? 0 : variant == "narrow" ? 153 : variant == "odd" ? 321 : 480;
            const int height = variant == "short" ? 71 : variant == "odd" ? 181 : 240;
            reference->setWidth(width);
            reference->setHeight(height);
            widget.resize(width, height);
            owner.show();
            widget.show();
            QTest::qWait(60);
            QSignalSpy originalCopied(reference, SIGNAL(copied(QString)));
            QSignalSpy actualCopied(&widget, &EUI::ECodeView::copied);
            bool returned = true, referenceReturned = true;
            if (variant == "locale")
            {
                eval("ELocale.language='zh'");
                widget.setLocale(QLocale("zh_CN"));
            }
            if (variant == "copy-click")
            {
                auto *button = widget.findChild<EUI::ETextButton *>("codeCopyButton");
                const QPoint position(480, 34);
                QTest::mouseMove(&view, QPoint(520, 34));
                QTest::mouseMove(&view, position);
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, position);
                const auto local = button->rect().center();
                QEnterEvent enter(local, button->mapTo(&owner, local), button->mapToGlobal(local));
                QApplication::sendEvent(button, &enter);
                QTest::mouseClick(button, Qt::LeftButton);
            }
            if (variant == "copy")
            {
                referenceReturned = eval("copy()").toBool();
                returned          = widget.copy();
            }
            if (variant == "reset")
            {
                viewport->setProperty("contentY", 200);
                widget.verticalScrollBar()->setValue(20);
                eval("textItem.select(0,8); resetScroll()");
                widget.selectAll();
                widget.resetScroll();
            }
            if (variant == "replace")
            {
                reference->setProperty("code", "let n = 3");
                widget.setCode("let n = 3");
            }
            if (variant == "resize")
            {
                reference->setWidth(281);
                widget.resize(281, 240);
            }
            if (variant == "scroll-set" || variant == "scroll-bottom")
            {
                const int x =
                    variant == "scroll-set"
                        ? 97
                        : qRound(viewport->property("contentWidth").toReal() - viewport->property("width").toReal());
                const int y =
                    variant == "scroll-set"
                        ? 75
                        : qRound(viewport->property("contentHeight").toReal() - viewport->property("height").toReal());
                viewport->setProperty("contentX", x);
                viewport->setProperty("contentY", y);
                widget.horizontalScrollBar()->setValue(x);
                widget.verticalScrollBar()->setValue(y);
            }
            if (variant.contains("wheel"))
            {
                const QPoint angle            = variant == "horizontal-wheel" ? QPoint(-120, 0) : QPoint(0, -120);
                const QPoint pixel            = variant == "pixel-wheel" ? QPoint(13, -23) : QPoint();
                const auto modifiers          = variant == "shift-wheel" ? Qt::ShiftModifier : Qt::NoModifier;
                const QPoint originalPosition = variant == "wheel-gutter" ? QPoint(35, 80) : QPoint(150, 80);
                QWheelEvent originalWheel(originalPosition,
                                          view.mapToGlobal(originalPosition),
                                          pixel,
                                          angle,
                                          Qt::NoButton,
                                          modifiers,
                                          Qt::NoScrollPhase,
                                          false);
                QCoreApplication::sendEvent(&view, &originalWheel);
                QWidget *target =
                    variant == "wheel-gutter" ? widget.findChild<QWidget *>("codeLineNumbers") : widget.viewport();
                QWheelEvent actualWheel(QPoint(15, 60),
                                        target->mapToGlobal(QPoint(15, 60)),
                                        pixel,
                                        angle,
                                        Qt::NoButton,
                                        modifiers,
                                        Qt::NoScrollPhase,
                                        false);
                QCoreApplication::sendEvent(target, &actualWheel);
            }
            if (variant == "select" || variant == "select-all" || variant == "select-blur" ||
                variant == "select-font" || variant == "same-code")
            {
                eval(variant == "select" ? "textItem.select(0,16)" : "textItem.selectAll()");
                auto cursor = widget.textCursor();
                cursor.setPosition(0);
                cursor.setPosition(variant == "select" ? 16 : widget.document()->characterCount() - 1,
                                   QTextCursor::KeepAnchor);
                widget.setTextCursor(cursor);
                if (variant == "select-blur")
                {
                    eval("textItem.forceActiveFocus(); parent.forceActiveFocus()");
                    QApplication::setActiveWindow(&owner);
                    widget.setFocus();
                    owner.setFocus();
                }
                if (variant == "same-code")
                {
                    reference->setProperty("code", code);
                    widget.setCode(code);
                }
            }
            if (variant == "mouse-select" || variant == "double-click")
            {
                const QPoint originalPoint(105, 54), actualPoint(33, 33);
                if (variant == "double-click")
                {
                    QTest::mouseDClick(&view, Qt::LeftButton, Qt::NoModifier, originalPoint);
                    QTest::mouseDClick(widget.viewport(), Qt::LeftButton, Qt::NoModifier, actualPoint);
                }
                else
                {
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, originalPoint);
                    QTest::mousePress(widget.viewport(), Qt::LeftButton, Qt::NoModifier, actualPoint);
                    QMouseEvent originalMove(QEvent::MouseMove,
                                             QPointF(originalPoint + QPoint(45, 0)),
                                             QPointF(view.mapToGlobal(originalPoint + QPoint(45, 0))),
                                             Qt::NoButton,
                                             Qt::LeftButton,
                                             Qt::NoModifier);
                    QMouseEvent actualMove(QEvent::MouseMove,
                                           QPointF(actualPoint + QPoint(45, 0)),
                                           QPointF(widget.viewport()->mapToGlobal(actualPoint + QPoint(45, 0))),
                                           Qt::NoButton,
                                           Qt::LeftButton,
                                           Qt::NoModifier);
                    QCoreApplication::sendEvent(&view, &originalMove);
                    QCoreApplication::sendEvent(widget.viewport(), &actualMove);
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, originalPoint + QPoint(45, 0));
                    QTest::mouseRelease(widget.viewport(), Qt::LeftButton, Qt::NoModifier, actualPoint + QPoint(45, 0));
                }
            }
            if (variant == "theme-change")
            {
                eval(QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            QTest::qWait(60);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
            auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maxDelta = 0;
            for (int y = 0; y < original.height(); ++y)
                for (int x = 0; x < original.width(); ++x)
                {
                    const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    const int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maxDelta = qMax(maxDelta, delta);
                }
            const bool state =
                widget.lineCount() == reference->property("lineCount").toInt() &&
                qAbs(widget.contentHeight() - reference->property("contentHeight").toReal()) < .1 &&
                widget.code() == reference->property("code").toString() &&
                widget.selectedText() == reference->property("selectedText").toString() &&
                qAbs(widget.horizontalScrollBar()->value() - viewport->property("contentX").toReal()) < 1 &&
                qAbs(widget.verticalScrollBar()->value() - viewport->property("contentY").toReal()) < 1 &&
                returned == referenceReturned && actualCopied.size() == originalCopied.size();
            const bool accessible =
                widget.findChild<EUI::ETextButton *>("codeCopyButton")->accessibleName() ==
                reference->findChild<QObject *>("codeCopyButton")->property("accessibleName").toString();
            const bool matched = state && accessible && !different;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", different},
                                       {"maxDelta", maxDelta},
                                       {"referenceLines", reference->property("lineCount").toInt()},
                                       {"widgetsLines", widget.lineCount()},
                                       {"referenceHeight", reference->property("contentHeight").toReal()},
                                       {"referenceSelection", reference->property("selectedText").toString()},
                                       {"widgetsSelection", widget.selectedText()},
                                       {"referenceX", viewport->property("contentX").toReal()},
                                       {"widgetsX", widget.horizontalScrollBar()->value()},
                                       {"referenceY", viewport->property("contentY").toReal()},
                                       {"widgetsY", widget.verticalScrollBar()->value()},
                                       {"widgetsHeight", widget.contentHeight()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (filter == "guards")
    {
        const auto check = [&](const QString &name, bool ok)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", ok}});
            failures += !ok;
            qInfo() << name << ok;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.show();
        {
            EUI::ECodeView code(&owner);
            const auto text = QStringLiteral("property int count: row.index + model.value // item\n").repeated(180);
            QElapsedTimer timer;
            timer.start();
            code.setCode(text);
            code.show();
            code.resize(480, 240);
            code.resize(640, 260);
            QApplication::processEvents();
            const auto elapsed = timer.elapsed();
            qInfo() << "Highlighted code, 180 lines and two resizes (ms)" << elapsed;
            check("long-highlighted-source", code.code() == text && code.lineCount() == 181 && elapsed < 1500);
        }
        {
            auto *code = new EUI::ECodeView(&owner);
            QPointer<EUI::ECodeView> safe(code);
            code->setCode("original");
            QObject::connect(code, &EUI::ECodeView::copied, &owner, [&] { delete safe.data(); });
            const bool returned = code->copy();
            check("copied-deletes-owner", returned && !safe);
        }
        {
            auto *code = new EUI::ECodeView(&owner);
            QPointer<EUI::ECodeView> safe(code);
            code->setCode("clipboard change");
            const auto connection = QObject::connect(
                QApplication::clipboard(), &QClipboard::dataChanged, &owner, [&] { delete safe.data(); });
            const bool returned = code->copy();
            QObject::disconnect(connection);
            check("clipboard-deletes-owner", returned && !safe);
        }
        {
            auto *code = new EUI::ECodeView(&owner);
            QPointer<EUI::ECodeView> safe(code);
            QObject::connect(code, &QPlainTextEdit::textChanged, &owner, [&] { delete safe.data(); });
            code->setCode("delete from text callback");
            check("text-change-deletes-owner", !safe);
        }
        {
            EUI::ECodeView code(&owner);
            bool replaced = false;
            QObject::connect(&code,
                             &QPlainTextEdit::textChanged,
                             &owner,
                             [&]
                             {
                                 if (!replaced)
                                 {
                                     replaced = true;
                                     code.setCode("current\r\n\ttext");
                                 }
                             });
            code.setCode("stale");
            check("text-change-replaces-code",
                  code.code() == "current\r\n\ttext" && code.toPlainText() == "current\n    text");
        }
        {
            auto *code = new EUI::ECodeView(&owner);
            QPointer<EUI::ECodeView> safe(code);
            code->setCode(QString("row\n").repeated(40));
            code->show();
            QTest::qWait(30);
            code->verticalScrollBar()->setValue(60);
            QObject::connect(code->verticalScrollBar(), &QScrollBar::valueChanged, &owner, [&] { delete safe.data(); });
            code->resetScroll();
            check("reset-scroll-deletes-owner", !safe);
        }
    }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
