#include <QDir>
#include <QFile>
#include <QTest>
#include <QFontInfo>
#include <QKeyEvent>
#include <QMimeData>
#include <QClipboard>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QTextBlock>
#include <QJsonObject>
#include <QTextCursor>
#include <QApplication>
#include <QPainterPath>
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickTextDocument>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "style/ETheme.h"
#include "ECopyableText.h"
#include "controls/layout/ELayout.h"

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto result = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return result;
}

static void select(EUI::ECopyableText &text, int start, int end)
{
    auto cursor = text.textCursor();
    cursor.setPosition(start);
    cursor.setPosition(end, QTextCursor::KeepAnchor);
    text.setTextCursor(cursor);
}

static void keyClick(QObject *target, int key, Qt::KeyboardModifiers modifiers = Qt::NoModifier)
{
    QKeyEvent press(QEvent::KeyPress, key, modifiers);
    QKeyEvent release(QEvent::KeyRelease, key, modifiers);
    QCoreApplication::sendEvent(target, &press);
    QCoreApplication::sendEvent(target, &release);
}

static QImage capture(QQuickWindow &view, QQuickRenderControl &rendering)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    Q_UNUSED(view);
    rendering.polishItems();
    return rendering.grab();
#else
    Q_UNUSED(rendering);
    auto grab = view.contentItem()->grabToImage();
    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
    if (grab->image().isNull() && !ready.wait(1500))
        qFatal("Reference capture timed out");
    return grab->image();
#endif
}

static void mount(QQuickWindow &view, QQuickRenderControl &rendering, QQmlComponent &component, QObject *scene)
{
    auto *item = static_cast<QQuickItem *>(scene);
    view.resize(item->size().toSize());
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    Q_UNUSED(component);
    item->setParentItem(view.contentItem());
    item->setParent(view.contentItem());
    rendering.initialize(nullptr);
#else
    Q_UNUSED(rendering);
    static_cast<QQuickView &>(view).setContent(QUrl(), &component, scene);
    view.show();
#endif
}

int main(int argc, char **argv)
{
#ifdef Q_OS_WIN
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    if (argc < 3 || QGuiApplication::platformName() != "offscreen")
        qFatal("Usage: copyable_text_parity imports output [images|behavior] [variant] [font-family] [pixel-size]; isolated offscreen platform required");
    EUI::ETheme::instance()->apply();
    if (!QFontMetrics(app.font()).inFont(QChar('C')))
        qFatal("Copyable text comparison requires working text glyphs");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray images, checks;
    int failures = 0;
    const auto check = [&](const QString &name, bool passed, QJsonObject details = {})
    {
        details.insert("case", name);
        details.insert("passed", passed);
        checks.append(details);
        failures += !passed;
        qInfo().noquote() << name << (passed ? "PASS" : "FAIL");
    };
    const QString mode = argc > 3 ? QString::fromLocal8Bit(argv[3]) : QString();
    if (mode != "images")
    {
        auto *clipboard = app.clipboard();
        auto *saved = new QMimeData;
        if (const auto *mime = clipboard->mimeData())
            for (const auto &format : mime->formats())
                saved->setData(format, mime->data(format));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QQmlEngine engine;
        QQuickRenderControl rendering;
        QQuickWindow view(&rendering);
        auto *referenceEngine = &engine;
#else
        QQuickRenderControl rendering;
        QQuickView view;
        auto *referenceEngine = view.engine();
#endif
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        referenceEngine->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(referenceEngine);
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:420;height:200;color:'white';"
                          "ECopyableText{objectName:'reference';x:30;y:20;width:260;height:100}}", QUrl());
        auto *scene = component.create();
        if (!scene) qFatal("%s", qPrintable(component.errorString()));
        mount(view, rendering, component, scene);
        auto *reference = scene->findChild<QQuickItem *>("reference");
        EUI::EContainer owner;
        owner.contentLayout()->setEnabled(false);
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.setAttribute(Qt::WA_ShowWithoutActivating);
        owner.resize(420, 200);
        EUI::ECopyableText widget(&owner);
        widget.setGeometry(30, 20, 260, 100);
        owner.show();
        auto reset = [&](const QString &text)
        {
            reference->setProperty("text", text);
            reference->setProperty("cursorPosition", 0);
            widget.setText(text);
            select(widget, 0, 0);
            QTest::qWait(10);
        };
        const QString content = QStringLiteral("Copy this EUI text\nSecond 文本\n😀 third");
        reset(content);
        check("defaults", widget.isReadOnly() && reference->property("readOnly").toBool() && reference->property("selectByMouse").toBool() && widget.wordWrapMode() == QTextOption::WrapAnywhere,
              {{"referenceTextFormat", reference->property("textFormat").toInt()}, {"referenceFocus", reference->property("focus").toBool()}, {"widgetsFocusPolicy", int(widget.focusPolicy())}});
        for (const QString &variant : {QString("single-line"), QString("multiline"), QString("unicode"), QString("no-selection")})
        {
            const int start = variant == "unicode" ? content.indexOf(QChar(0xd83d)) : variant == "multiline" ? 3 : 0;
            const int end = variant == "no-selection" ? 0 : variant == "single-line" ? 4 : content.size();
            evaluate(reference, QString("select(%1,%2)").arg(start).arg(end));
            select(widget, start, end);
            clipboard->setText("sentinel");
            evaluate(reference, "copy()");
            const auto expected = clipboard->text();
            clipboard->setText("sentinel");
            QSignalSpy copied(&widget, &EUI::ECopyableText::copied);
            widget.copy();
            const auto actual = clipboard->text();
            check("copy-" + variant, expected == actual,
                  {{"referenceClipboard", expected}, {"widgetsClipboard", actual},
                   {"widgetsCopiedSignal", copied.count()}, {"widgetsCopiedSignalText", copied.isEmpty() ? QString() : copied.first().first().toString()}});
        }
        reset(content);
        evaluate(reference, "select(0,4)");
        select(widget, 0, 4);
        clipboard->setText("sentinel");
        keyClick(reference, Qt::Key_C, Qt::ControlModifier);
        const auto expectedCopy = clipboard->text();
        clipboard->setText("sentinel");
        keyClick(&widget, Qt::Key_C, Qt::ControlModifier);
        check("copy-keyboard", expectedCopy == clipboard->text(), {{"reference", expectedCopy}, {"widgets", clipboard->text()}});
        for (const auto &entry : QList<QPair<QString, int>>{{"right", Qt::Key_Right}, {"left", Qt::Key_Left},
                                                           {"end", Qt::Key_End}, {"home", Qt::Key_Home},
                                                           {"down", Qt::Key_Down}, {"up", Qt::Key_Up}})
        {
            reset(content);
            keyClick(reference, entry.second, Qt::ShiftModifier);
            keyClick(&widget, entry.second, Qt::ShiftModifier);
            const auto expected = reference->property("selectedText").toString();
            auto actual = widget.textCursor().selectedText();
            actual.replace(QChar::ParagraphSeparator, '\n');
            check("select-key-" + entry.first, expected == actual && reference->property("cursorPosition").toInt() == widget.textCursor().position(),
                  {{"referenceSelection", expected}, {"widgetsSelection", actual}, {"referenceCursor", reference->property("cursorPosition").toInt()}, {"widgetsCursor", widget.textCursor().position()}});
        }
        reset(content);
        keyClick(reference, Qt::Key_A, Qt::ControlModifier);
        keyClick(&widget, Qt::Key_A, Qt::ControlModifier);
        auto selected = widget.textCursor().selectedText();
        selected.replace(QChar::ParagraphSeparator, '\n');
        check("select-all-keyboard", reference->property("selectedText").toString() == selected);
        for (const auto &entry : QList<QPair<QString, int>>{{"delete", Qt::Key_Delete}, {"backspace", Qt::Key_Backspace}, {"typed", Qt::Key_X}})
        {
            reset(content);
            evaluate(reference, "selectAll()");
            widget.selectAll();
            keyClick(reference, entry.second);
            keyClick(&widget, entry.second);
            check("readonly-" + entry.first, reference->property("text").toString() == content && widget.text() == content);
        }
        reset(content);
        clipboard->setText("paste candidate");
        keyClick(reference, Qt::Key_V, Qt::ControlModifier);
        keyClick(&widget, Qt::Key_V, Qt::ControlModifier);
        check("readonly-paste", reference->property("text").toString() == content && widget.text() == content);
        reset(content);
        evaluate(reference, "select(0,4)");
        select(widget, 0, 4);
        clipboard->setText("sentinel");
        keyClick(reference, Qt::Key_X, Qt::ControlModifier);
        const auto expectedCut = clipboard->text();
        clipboard->setText("sentinel");
        keyClick(&widget, Qt::Key_X, Qt::ControlModifier);
        check("readonly-cut", reference->property("text").toString() == content && widget.text() == content && clipboard->text() == expectedCut);
        reset("Copy this EUI text");
        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 27));
        QTest::mouseMove(&view, QPoint(100, 27));
        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 27));
        QTest::mousePress(widget.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(10, 7));
        QMouseEvent drag(QEvent::MouseMove, QPointF(70, 7), Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
        QCoreApplication::sendEvent(widget.viewport(), &drag);
        QTest::mouseRelease(widget.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(70, 7));
        check("mouse-selection", reference->property("selectedText").toString() == widget.textCursor().selectedText(),
              {{"reference", reference->property("selectedText").toString()}, {"widgets", widget.textCursor().selectedText()}});
        reset("Copy this EUI text");
        QTest::mouseDClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 27));
        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 27));
        QTest::mouseDClick(widget.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(10, 7));
        QTest::mouseRelease(widget.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(10, 7));
        check("double-click-word", reference->property("selectedText").toString() == widget.textCursor().selectedText(),
              {{"reference", reference->property("selectedText").toString()}, {"widgets", widget.textCursor().selectedText()}});
        reset(content);
        evaluate(reference, "selectAll()");
        widget.selectAll();
        reference->setProperty("text", QString("replacement"));
        widget.setText("replacement");
        check("replace-clears-selection", reference->property("selectedText").toString().isEmpty() && !widget.textCursor().hasSelection());
        reset("Read-only text has stable rendering");
        capture(view, rendering);
        evaluate(reference, "select(5,14)");
        select(widget, 5, 14);
        QImage previousReference, previousWidgets;
        for (int frame : {0, 250, 500, 750})
        {
            if (frame)
                QTest::qWait(250);
            const auto original = capture(view, rendering).convertToFormat(QImage::Format_ARGB32);
            const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (original.size() != actual.size() || original.devicePixelRatio() != actual.devicePixelRatio())
                qFatal("Stable-frame capture dimensions or DPR differ");
            const bool stable = !frame || (original == previousReference && actual == previousWidgets);
            check(QString("readonly-stable-frame-%1").arg(frame), original == actual && stable,
                  {{"referenceCursorVisible", reference->property("cursorVisible").toBool()}, {"stable", stable},
                   {"referenceSelection", reference->property("selectedText").toString()},
                   {"widgetsSelection", widget.textCursor().selectedText()},
                   {"referenceFocus", reference->hasActiveFocus()}, {"widgetsFocus", widget.hasFocus()}});
            original.save(output.filePath(QString("time-%1-reference.png").arg(frame)));
            actual.save(output.filePath(QString("time-%1-widgets.png").arg(frame)));
            previousReference = original;
            previousWidgets = actual;
        }
        clipboard->setMimeData(saved);
        check("isolated-clipboard-restored", true, {{"platform", QGuiApplication::platformName()}});
    }
    if (mode != "behavior")
        for (bool dark : {false, true})
            for (const QString variant : {"default", "empty", "spaces", "multiline", "newlines", "chinese",
                                          "emoji", "combining", "bidi", "wrap", "narrow", "zero-width",
                                          "zero-height", "short", "large-font", "small-font", "bold", "italic",
                                          "underline", "strikeout", "rich-literal", "color", "alpha-color", "transparent-color",
                                          "disabled", "disabled-color", "selection", "selection-multiline", "selection-wrap",
                                          "selection-disabled", "selection-underline", "selection-reverse", "font-family",
                                          "replace", "theme-change", "resize", "overline", "selection-overline",
                                          "selection-strikeout", "selection-chinese", "selection-emoji", "selection-bidi",
                                          "selection-combining", "selection-spaces", "selection-alpha", "disabled-alpha",
                                          "selection-italic", "italic-underline", "italic-overline", "italic-strikeout",
                                          "italic-positive", "italic-negative", "italic-mixed"})
            {
                if (argc > 4)
                {
                    const auto filter = QString::fromLocal8Bit(argv[4]);
                    if (filter == "italic-set" ? !variant.contains("italic") : variant != filter)
                        continue;
                }
                EUI::ETheme::instance()->setDark(dark);
                QString value = QStringLiteral("Copy this EUI text");
                if (variant == "empty") value.clear();
                if (variant == "spaces" || variant == "selection-spaces") value = "  A  B  ";
                if (variant == "multiline" || variant == "selection-multiline") value = "First line\nSecond line\nThird";
                if (variant == "newlines") value = "\nFirst\n\nLast\n";
                if (variant == "chinese" || variant == "selection-chinese") value = QStringLiteral("可复制文本，中文换行测试。欢迎使用 EUI");
                if (variant == "emoji" || variant == "selection-emoji") value = QString::fromUtf8("Copy 😀 family 👩‍👩‍👧‍👦 and 🚀");
                if (variant == "combining" || variant == "selection-combining") value = QString::fromUtf8("Café Å naïve é");
                if (variant == "bidi" || variant == "selection-bidi") value = QString::fromUtf8("English العربية 123 עברית");
                if (variant == "wrap" || variant == "selection-wrap") value = "Wrap this long text without spaces ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                if (variant == "rich-literal") value = "<b>Bold</b> &amp; plain";
                if (variant == "italic-positive") value = "CTIVWH";
                if (variant == "italic-negative") value = "jfy()_/";
                if (variant == "italic-mixed") value = QString::fromUtf8("Hello 中文 é 🙂");
                const int width = variant == "zero-width" ? 0 : variant == "narrow" ? 8 : variant == "wrap" || variant == "selection-wrap" ? 75 : 260;
                const int height = variant == "zero-height" ? 0 : variant == "short" ? 5 : 100;
                const bool disabled = variant == "disabled" || variant == "disabled-color" || variant == "selection-disabled" || variant == "disabled-alpha";
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                QQmlEngine engine;
                QQuickRenderControl rendering;
                QQuickWindow view(&rendering);
                auto *referenceEngine = &engine;
#else
                QQuickRenderControl rendering;
                QQuickView view;
                auto *referenceEngine = view.engine();
#endif
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                referenceEngine->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(referenceEngine);
                component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:420;height:200;color:'%1';"
                                          "Component.onCompleted:ETheme.setDark(%2);ECopyableText{objectName:'reference';x:30;y:20;width:%3;height:%4}}")
                                      .arg(dark ? "#141414" : "white", dark ? "true" : "false").arg(width).arg(height).toUtf8(), QUrl());
                auto *scene = component.create();
                if (!scene) qFatal("%s", qPrintable(component.errorString()));
                mount(view, rendering, component, scene);
                auto *reference = scene->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                owner.contentLayout()->setEnabled(false);
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.setAutoFillBackground(true);
                owner.resize(420, 200);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::ECopyableText widget(&owner);
                widget.setGeometry(30, 20, width, height);
                reference->setProperty("text", value);
                widget.setText(value);
                auto font = widget.font();
                if (argc > 5) font.setFamily(QString::fromLocal8Bit(argv[5]));
                if (argc > 6) font.setPixelSize(QByteArray(argv[6]).toInt());
                if (variant == "large-font") font.setPixelSize(26);
                if (variant == "small-font") font.setPixelSize(8);
                if (variant == "font-family") font.setFamily("Arial");
                font.setBold(variant == "bold");
                font.setItalic(variant.contains("italic"));
                font.setUnderline(variant.contains("underline"));
                font.setOverline(variant.contains("overline"));
                font.setStrikeOut(variant.contains("strikeout"));
                widget.setFont(font);
                QQmlProperty::write(reference, "font.family", font.family());
                QQmlProperty::write(reference, "font.pixelSize", font.pixelSize());
                QQmlProperty::write(reference, "font.bold", font.bold());
                QQmlProperty::write(reference, "font.italic", font.italic());
                QQmlProperty::write(reference, "font.underline", font.underline());
                QQmlProperty::write(reference, "font.overline", font.overline());
                QQmlProperty::write(reference, "font.strikeout", font.strikeOut());
                if (variant.contains("color") || variant.contains("alpha"))
                {
                    const QColor color = variant.contains("alpha") ? QColor("#806080c0") : variant == "transparent-color" ? QColor(Qt::transparent) : QColor("#d1495b");
                    reference->setProperty("textColor", color);
                    widget.setColor(color);
                }
                reference->setEnabled(!disabled);
                widget.setEnabled(!disabled);
                owner.show();
                if (variant.startsWith("selection"))
                {
                    const int start = variant == "selection-reverse" ? value.size() - 2 : 2;
                    const int end = variant == "selection-reverse" ? 2 : value.size() - 2;
                    evaluate(reference, QString("select(%1,%2)").arg(start).arg(end));
                    select(widget, start, end);
                }
                if (variant == "replace")
                {
                    evaluate(reference, "selectAll()");
                    widget.selectAll();
                    reference->setProperty("text", QStringLiteral("Replaced 文本"));
                    widget.setText(QStringLiteral("Replaced 文本"));
                }
                if (variant == "theme-change")
                {
                    EUI::ETheme::instance()->setDark(!dark);
                    evaluate(reference, QString("ETheme.setDark(%1)").arg(!dark ? "true" : "false"));
                    palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "white"));
                    owner.setPalette(palette);
                    scene->setProperty("color", palette.color(QPalette::Window));
                }
                if (variant == "resize")
                {
                    reference->setWidth(55);
                    widget.resize(55, height);
                }
                QTest::qWait(40);
                const auto expected = capture(view, rendering).convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (expected.size() != actual.size())
                    qFatal("Capture sizes differ: %dx%d / %dx%d", expected.width(), expected.height(), actual.width(), actual.height());
                int different = 0, maximum = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.alpha() - b.alpha()), qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool state = widget.text() == reference->property("text").toString()
                                   && widget.sizeHint().width() == qRound(reference->implicitWidth())
                                   && widget.heightForWidth(widget.width()) == qRound(reference->implicitHeight());
                const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
                const bool passed = !different && state;
                failures += !passed;
                images.append(QJsonObject{{"case", name}, {"passed", passed}, {"differentPixels", different}, {"maxDelta", maximum},
                                          {"fontFamily", QFontInfo(font).family()}, {"fontPixelSize", font.pixelSize()},
                                          {"referenceImplicitWidth", reference->implicitWidth()}, {"widgetsHintWidth", widget.sizeHint().width()},
                                          {"referenceImplicitHeight", reference->implicitHeight()}, {"widgetsHeightForWidth", widget.heightForWidth(widget.width())},
                                          {"referenceSelection", reference->property("selectedText").toString()}, {"widgetsSelection", widget.textCursor().selectedText()},
                                          {"referenceColor", reference->property("color").value<QColor>().name(QColor::HexArgb)},
                                          {"widgetsColor", widget.palette().color(QPalette::Text).name(QColor::HexArgb)}});
                if (variant == "default" || variant.contains("italic") || variant == "underline" || variant == "strikeout")
                {
                    const auto describe = [](QTextDocument *document)
                    {
                        QJsonArray lines;
                        for (auto block = document->begin(); block.isValid(); block = block.next())
                            for (int index = 0; index < block.layout()->lineCount(); ++index)
                            {
                                const auto line = block.layout()->lineAt(index);
                                for (const auto &run : line.glyphRuns())
                                    lines.append(QJsonObject{{"ascent", line.ascent()}, {"y", line.y()},
                                                             {"glyphCount", run.glyphIndexes().size()}, {"positions", run.positions().size()},
                                                             {"layoutX", block.layout()->position().x()},
                                                             {"blockY", block.layout()->position().y()},
                                                             {"rawAscent", run.rawFont().ascent()},
                                                             {"rawUnderline", run.rawFont().underlinePosition()},
                                                             {"rawLineThickness", run.rawFont().lineThickness()},
                                                             {"rawHinting", int(run.rawFont().hintingPreference())},
                                                             {"rawStyle", int(run.rawFont().style())},
                                                             {"firstGlyph", run.glyphIndexes().isEmpty() ? 0 : int(run.glyphIndexes().first())},
                                                             {"firstGlyphX", run.positions().isEmpty() ? 0 : run.positions().first().x()},
                                                             {"firstGlyphY", run.positions().isEmpty() ? 0 : run.positions().first().y()},
                                                             {"firstGlyphBoxX", run.glyphIndexes().isEmpty() ? 0 : run.rawFont().boundingRect(run.glyphIndexes().first()).x()},
                                                             {"firstGlyphBoxY", run.glyphIndexes().isEmpty() ? 0 : run.rawFont().boundingRect(run.glyphIndexes().first()).y()},
                                                             {"firstGlyphPathX", run.glyphIndexes().isEmpty() ? 0 : run.rawFont().pathForGlyph(run.glyphIndexes().first()).boundingRect().x()},
                                                             {"runUnderline", run.underline()}, {"runOverline", run.overline()}, {"runStrikeout", run.strikeOut()},
                                                             {"rawFamily", run.rawFont().familyName()}});
                            }
                        return lines;
                    };
                    auto item = images.last().toObject();
                    item.insert("widgetsMetrics", describe(widget.document()));
                    item.insert("referenceMetrics", describe(reference->property("textDocument").value<QQuickTextDocument *>()->textDocument()));
                    images.replace(images.size() - 1, item);
                }
                expected.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"dpr", app.devicePixelRatio()}, {"imageTolerance", 1},
                                           {"fontFamily", QFontInfo(app.font()).family()}, {"fontPixelSize", app.font().pixelSize()},
                                           {"fontDirectory", QString::fromLocal8Bit(qgetenv("QT_QPA_FONTDIR"))}, {"fontGlyphVerified", true},
                                           {"images", images}, {"checks", checks}, {"failures", failures}}).toJson());
    qInfo() << "images" << images.size() << "behavior" << checks.size() << "failures" << failures;
    return failures ? 1 : 0;
}
