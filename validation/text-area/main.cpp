#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QFontInfo>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QTextBlock>
#include <QJsonObject>
#include <QTextCursor>
#include <QApplication>
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QTextDocument>
#include <QQmlExpression>
#include <QTextCharFormat>
#include <QInputMethodEvent>
#include <QQuickTextDocument>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "style/ETheme.h"
#ifdef EUI_TEXT_AREA_BASELINE
#include "../../build/text-area-before/BaselineFormControls.h"
#else
#include "ETextArea.h"
#endif

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto value = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return value;
}

static QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Text area software renderer unavailable");
    QImage image(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(view.devicePixelRatio());
    image.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&image);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return image;
#else
    auto grab = view.contentItem()->grabToImage();
    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
    if (grab->image().isNull() && !ready.wait(1500))
        qFatal("Text area capture failed");
    return grab->image();
#endif
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("text_area_parity imports output [filter]; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("default"),
                                           QString("empty"),
                                           QString("placeholder"),
                                           QString("multiline"),
                                           QString("wrap"),
                                           QString("narrow"),
                                           QString("zero-width"),
                                           QString("zero-height"),
                                           QString("short"),
                                           QString("spaces"),
                                           QString("unicode"),
                                           QString("rtl"),
                                           QString("mixed"),
                                           QString("selection"),
                                           QString("selection-multiline"),
                                           QString("selection-wrap"),
                                           QString("selection-rtl"),
                                           QString("disabled"),
                                           QString("disabled-placeholder"),
                                           QString("readonly"),
                                           QString("focused"),
                                           QString("hover"),
                                           QString("style-primary"),
                                           QString("style-success"),
                                           QString("style-warning"),
                                           QString("style-danger"),
                                           QString("state-success"),
                                           QString("state-warning"),
                                           QString("state-error"),
                                           QString("state-error-disabled"),
                                           QString("color"),
                                           QString("alpha-color"),
                                           QString("transparent-color"),
                                           QString("word-limit"),
                                           QString("limit-zero"),
                                           QString("limit-unicode"),
                                           QString("rows"),
                                           QString("autosize-bounded"),
                                           QString("autosize-false"),
                                           QString("adaptive-false"),
                                           QString("resize-vertical"),
                                           QString("resize-horizontal"),
                                           QString("resize-both"),
                                           QString("theme-change"),
                                           QString("font-large"),
                                           QString("font-family"),
                                           QString("focused-placeholder"),
                                           QString("placeholder-wrap"),
                                           QString("placeholder-multiline"),
                                           QString("preedit"),
                                           QString("preedit-empty"),
                                           QString("preedit-hidden"),
                                           QString("preedit-format"),
                                           QString("preedit-commit"),
                                           QString("overflow"),
                                           QString("selection-overflow")})
            {
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const bool placeholder = variant == "placeholder" || variant == "disabled-placeholder" ||
                                         variant == "focused-placeholder" || variant == "placeholder-wrap" ||
                                         variant == "placeholder-multiline";
                const bool focus = variant.startsWith("focused") || variant.startsWith("preedit");
                const bool disabled =
                    variant == "disabled" || variant == "disabled-placeholder" || variant == "state-error-disabled";
                QString value = variant == "empty" || placeholder ? QString() : QString("Hello EUI");
                if (variant == "multiline" || variant == "selection-multiline" || variant == "autosize-bounded")
                    value = "First line\nSecond line\nThird line\nFourth line";
                if (variant == "wrap" || variant == "selection-wrap")
                    value = "Wrap this long text ABCDEFGHIJKLMNOPQRSTUVWXYZ without spaces";
                if (variant == "spaces")
                    value = "  A  B  ";
                if (variant == "unicode" || variant == "limit-unicode")
                    value = QString::fromUtf8("A😀é中文🚀");
                if (variant == "rtl" || variant == "selection-rtl")
                    value = QString::fromUtf8("مرحبا بالعالم");
                if (variant == "mixed")
                    value = QString::fromUtf8("Hello 中文 é 🙂");
                if (variant == "preedit-empty")
                    value.clear();
                if (variant == "overflow" || variant == "selection-overflow")
                    value = "First\nSecond\nThird\nFourth\nFifth\nSixth\nSeventh\nEighth";
                const QString hint = variant == "placeholder-wrap"
                                         ? "Placeholder wraps across several lines in this text area"
                                     : variant == "placeholder-multiline" ? "First\n\nThird"
                                     : placeholder ? "Hello EUI"
                                                   : QString();
                const auto hintEncoded =
                    QString::fromUtf8(QJsonDocument(QJsonArray{hint}).toJson(QJsonDocument::Compact));
                const int width    = variant == "zero-width"                            ? 0
                                     : variant == "narrow"                              ? 8
                                     : variant == "wrap" || variant == "selection-wrap" ? 95
                                                                                        : 220;
                const auto encoded = QString::fromUtf8(QJsonDocument(QJsonArray{value}).toJson(QJsonDocument::Compact));
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:300;height:260;focus:true;"
                            "color:ETheme.dark?'#141414':'white';Component.onCompleted:{ETheme.setDark(%1);ELocale."
                            "language='en'}"
                            "ETextArea{objectName:'reference';x:20;y:20;width:%2;size:%3;text:(%4)[0];"
                            "placeholderText:(%5)[0];enabled:%6;readOnly:%7;persistentSelection:true}}")
                        .arg(dark ? "true" : "false")
                        .arg(width)
                        .arg(size)
                        .arg(
                            encoded, hintEncoded, disabled ? "false" : "true", variant == "readonly" ? "true" : "false")
                        .toUtf8(),
                    QUrl());
                auto *scene = component.create();
                if (!scene)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, scene);
                view.resize(300, 260);
                view.show();
                auto *reference = scene->findChild<QQuickItem *>("reference");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.setAutoFillBackground(true);
                owner.resize(300, 260);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::ETextArea area(&owner);
                area.setSize(EUI::ESize(size));
                area.setGeometry(20, 20, width, area.sizeHint().height());
                area.setPlainText(value);
                area.setPlaceholderText(hint);
                area.setReadOnly(variant == "readonly");
                area.setEnabled(!disabled);
                if (variant == "rows" || variant == "placeholder-multiline")
                {
                    reference->setProperty("rows", 3);
                    area.setRows(3);
                }
                if (variant == "autosize-bounded")
                {
                    evaluate(reference, "autosize=({minRows:2,maxRows:3})");
                    area.setAutosize(2, 3);
                }
                if (variant == "autosize-false")
                {
                    reference->setProperty("autosize", false);
                    area.setAutosize(false);
                    reference->setHeight(80);
                    area.resize(width, 80);
                }
                if (variant == "adaptive-false" || variant == "short" || variant == "zero-height" ||
                    variant == "overflow" || variant == "selection-overflow")
                {
                    reference->setProperty("adaptiveHeight", false);
                    area.setAdaptiveHeight(false);
                    const int height = variant == "zero-height" ? 0 : variant == "short" ? 8 : 80;
                    reference->setHeight(height);
                    area.resize(width, height);
                }
                if (variant.startsWith("resize-"))
                {
                    const auto mode = variant.mid(7);
                    reference->setProperty("resize", mode);
                    area.setResizeMode(mode);
                }
                if (variant == "word-limit" || variant.startsWith("limit-"))
                {
                    reference->setProperty("showWordLimit", true);
                    area.setShowWordLimit(true);
                    const int limit = variant == "limit-zero" ? 0 : variant == "limit-unicode" ? 3 : 20;
                    reference->setProperty("maximumLength", limit);
                    area.setMaximumLength(limit);
                }
                if (variant.startsWith("style-"))
                {
                    const int style = variant == "style-primary"   ? 1
                                      : variant == "style-success" ? 2
                                      : variant == "style-warning" ? 4
                                                                   : 5;
                    reference->setProperty("styleType", style);
                    area.setStyleType(EUI::EStyle(style));
                }
                if (variant.startsWith("state-"))
                {
                    const int state = variant == "state-success" ? 1 : variant == "state-warning" ? 2 : 3;
                    reference->setProperty("validationState", state);
                    area.setValidationState(state);
                }
                if (variant.contains("color"))
                {
                    const QColor color = variant == "alpha-color"         ? QColor("#806080c0")
                                         : variant == "transparent-color" ? QColor(Qt::transparent)
                                                                          : QColor("#d1495b");
                    reference->setProperty("textColor", color);
                    area.setTextColor(color);
                }
                if (variant == "font-large" || variant == "font-family")
                {
                    auto font = area.font();
                    if (variant == "font-large")
                        font.setPixelSize(26);
                    if (variant == "font-family")
                        font.setFamily("Arial");
                    area.setFont(font);
                    QQmlProperty::write(reference, "font", font);
                }
                owner.show();
                area.show();
                QTest::qWait(35);
                if (view.size() != QSize(300, 260))
                {
                    view.resize(300, 260);
                    QTest::qWait(20);
                }
                if (focus)
                {
                    QApplication::setActiveWindow(&owner);
                    area.setFocus();
                    evaluate(reference, "forceActiveFocus()");
                }
                else
                {
                    area.clearFocus();
                    evaluate(scene, "forceActiveFocus()");
                }
                if (variant == "hover")
                {
                    QTest::mouseMove(&view, QPoint(2, 2));
                    QTest::mouseMove(&view, QPoint(30, 30));
                    QEvent enter(QEvent::Enter);
                    QApplication::sendEvent(&area, &enter);
                }
                if (variant.startsWith("selection"))
                {
                    const int end = qMax(1, area.toPlainText().size() - 1);
                    evaluate(reference, QString("select(1,%1)").arg(end));
                    auto cursor = area.textCursor();
                    cursor.setPosition(1);
                    cursor.setPosition(end, QTextCursor::KeepAnchor);
                    area.setTextCursor(cursor);
                }
                if (variant.startsWith("preedit"))
                {
                    reference->setProperty("cursorPosition", value.size());
                    auto cursor = area.textCursor();
                    cursor.movePosition(QTextCursor::End);
                    area.setTextCursor(cursor);
                    QList<QInputMethodEvent::Attribute> attributes{
                        {QInputMethodEvent::Cursor, 1, variant == "preedit-hidden" ? 0 : 1, QVariant()}};
                    if (variant == "preedit-format")
                    {
                        QTextCharFormat format;
                        format.setForeground(QColor("#c54e16"));
                        format.setFontUnderline(true);
                        attributes.append({QInputMethodEvent::TextFormat, 0, 2, format});
                    }
                    QInputMethodEvent quick(QString::fromUtf8("拼音"), attributes);
                    QInputMethodEvent native(QString::fromUtf8("拼音"), attributes);
                    QApplication::sendEvent(reference, &quick);
                    QApplication::sendEvent(&area, &native);
                    if (variant == "preedit-commit")
                    {
                        QInputMethodEvent quickEnd, nativeEnd;
                        quickEnd.setCommitString(QString::fromUtf8("拼音"));
                        nativeEnd.setCommitString(QString::fromUtf8("拼音"));
                        QApplication::sendEvent(reference, &quickEnd);
                        QApplication::sendEvent(&area, &nativeEnd);
                    }
                }
                if (variant == "theme-change")
                {
                    EUI::ETheme::instance()->setDark(!dark);
                    evaluate(reference, QString("ETheme.setDark(%1)").arg(!dark ? "true" : "false"));
                    palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "white"));
                    owner.setPalette(palette);
                }
                QTest::qWait(20);
                const auto expected = capture(view).convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (expected.size() != actual.size() || expected.devicePixelRatio() != actual.devicePixelRatio())
                    qFatal("Text area physical capture dimensions/DPR differ");
                int different = 0, maximum = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.alpha() - b.alpha()),
                                               qMax(qAbs(a.red() - b.red()),
                                                    qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                auto selection = area.textCursor().selectedText();
                selection.replace(QChar::ParagraphSeparator, '\n');
                const bool hovered = variant != "hover" || (reference->property("hovered").toBool() &&
                                                             area.testAttribute(Qt::WA_Hover) && area.underMouse());
                const bool state = hovered && area.toPlainText() == reference->property("text").toString() &&
                                   selection == reference->property("selectedText").toString() &&
                                   area.wordCount() == reference->property("wordCount").toInt() &&
                                   qRound(reference->height()) == area.height() &&
                                   qRound(reference->implicitWidth()) == area.sizeHint().width() &&
                                   qRound(reference->implicitHeight()) == area.sizeHint().height();
                const bool passed = state && !different;
                failures += !passed;
                QJsonArray formatRanges;
                for (auto block = area.document()->begin(); block.isValid(); block = block.next())
                    for (const auto &range : block.layout()->formats())
                        formatRanges.append(
                            QJsonObject{{"block", block.position()},
                                        {"start", range.start},
                                        {"length", range.length},
                                        {"foreground", range.format.foreground().color().name(QColor::HexArgb)},
                                        {"foregroundStyle", int(range.format.foreground().style())},
                                        {"underline", range.format.fontUnderline()},
                                        {"underlineStyle", int(range.format.underlineStyle())}});
                QJsonArray icons;
                for (auto *child : reference->findChildren<QQuickItem *>())
                    if (child->property("iconSource").isValid())
                        icons.append(QJsonObject{{"source", child->property("iconSource").toInt()},
                                                 {"x", child->x()},
                                                 {"y", child->y()},
                                                 {"width", child->width()},
                                                 {"height", child->height()},
                                                 {"implicitWidth", child->implicitWidth()},
                                                 {"implicitHeight", child->implicitHeight()},
                                                 {"baselineOffset", child->baselineOffset()},
                                                 {"rotation", child->rotation()}});
                const auto referenceFont = QQmlProperty::read(reference, "font").value<QFont>();
                samples.append(QJsonObject{{"case", name},
                                           {"passed", passed},
                                           {"statePassed", state},
                                           {"differentPixels", different},
                                           {"maxRgbaDelta", maximum},
                                           {"referenceHeight", reference->height()},
                                           {"widgetsHeight", area.height()},
                                           {"referenceImplicitHeight", reference->implicitHeight()},
                                           {"widgetsHintHeight", area.sizeHint().height()},
                                           {"referenceImplicitWidth", reference->implicitWidth()},
                                           {"widgetsHintWidth", area.sizeHint().width()},
                                           {"referenceLineHeight", reference->property("lineHeight").toReal()},
                                           {"referenceContentHeight", reference->property("contentHeight").toReal()},
                                           {"referenceWordCount", reference->property("wordCount").toInt()},
                                           {"widgetsWordCount", area.wordCount()},
                                           {"referenceText", reference->property("text").toString()},
                                           {"widgetsText", area.toPlainText()},
                                           {"referenceSelection", reference->property("selectedText").toString()},
                                           {"widgetsSelection", selection},
                                           {"referenceFocus", reference->hasActiveFocus()},
                                           {"widgetsFocus", area.hasFocus()},
                                           {"referenceHovered", reference->property("hovered").toBool()},
                                           {"widgetsHovered", area.underMouse()},
                                           {"referenceHoverEnabled", reference->property("hoverEnabled").toBool()},
                                           {"referenceFont", QFontInfo(referenceFont).family()},
                                           {"referencePixelSize", referenceFont.pixelSize()},
                                           {"widgetsDocumentHeight", area.document()->size().height()},
                                           {"widgetsDocumentWidth", area.document()->textWidth()},
                                           {"referenceIcons", icons},
                                           {"widgetsCursorWidth", area.cursorWidth()},
                                           {"widgetsFormats", formatRanges},
                                           {"widgetsFont", QFontInfo(area.font()).family()},
                                           {"widgetsPixelSize", area.font().pixelSize()}});
                expected.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"imageTolerance", 1},
                                           {"fontDirectory", QString::fromLocal8Bit(qgetenv("QT_QPA_FONTDIR"))},
                                           {"fontGlyphVerified", true},
                                           {"samples", samples},
                                           {"total", samples.size()},
                                           {"failures", failures}})
                     .toJson());
    qInfo() << "samples" << samples.size() << "failures" << failures;
    return failures ? 1 : 0;
}
