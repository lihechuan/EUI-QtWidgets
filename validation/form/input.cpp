#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QTextCharFormat>
#include <QInputMethodEvent>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EInput.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("input_parity imports output [filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("text"),
                                           QString("placeholder"),
                                           QString("placeholder-narrow"),
                                           QString("placeholder-tiny"),
                                           QString("password"),
                                           QString("disabled"),
                                           QString("disabled-placeholder"),
                                           QString("selection"),
                                           QString("long-start"),
                                           QString("long-end"),
                                           QString("rtl"),
                                           QString("mixed"),
                                           QString("focused"),
                                           QString("preedit"),
                                           QString("readonly"),
                                           QString("natural-end"),
                                           QString("natural-start"),
                                           QString("natural-symbol"),
                                           QString("preedit-empty"),
                                           QString("preedit-clear"),
                                           QString("preedit-commit"),
                                           QString("preedit-set-text"),
                                           QString("preedit-hidden"),
                                           QString("preedit-format"),
                                           QString("focused-selection"),
                                           QString("selected-mixed"),
                                           QString("selected-rtl"),
                                           QString("align-left-rtl"),
                                           QString("align-right"),
                                           QString("align-center")})
            {
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                const bool placeholder = variant.contains("placeholder");
                const bool disabled    = variant.startsWith("disabled");
                const bool focus       = variant.startsWith("focused") || variant.startsWith("preedit");
                QString text           = placeholder ? "" : "Hello EUI";
                if (variant.startsWith("long-"))
                    text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789 abcdefghijklmnopqrstuvwxyz";
                if (variant.startsWith("natural-"))
                    text = variant == "natural-symbol" ? "W" : "EUI";
                if (variant.endsWith("rtl"))
                    text = QString::fromUtf8("مرحبا بالعالم");
                if (variant.endsWith("mixed"))
                    text = QString::fromUtf8("Hello 中文 é 🙂");
                if (variant == "preedit-empty")
                    text.clear();
                const auto data = QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact));
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:300;height:120;"
                                          "property alias inputControl:input;focus:true;"
                                          "color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:{ETheme.setDark(%1);ELocale.language='en'}"
                                          "EInput{id:input;objectName:'reference';x:20;y:20;width:220;size:%2;"
                                          "text:(%3)[0];placeholderText:'Hello EUI';enabled:%4;showPassword:%5;"
                                          "readOnly:%6;persistentSelection:true}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(size)
                                      .arg(data,
                                           disabled ? "false" : "true",
                                           variant == "password" ? "true" : "false",
                                           variant == "readonly" ? "true" : "false")
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(300, 120);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                const QString hint = variant.startsWith("placeholder-") ? QString("Press Enter to add")
                                     : variant.startsWith("natural-")   ? QString()
                                                                       : QString("Hello EUI");
                if (variant.startsWith("placeholder-"))
                {
                    reference->setWidth(variant == "placeholder-tiny" ? 41 : 120);
                    reference->setProperty("placeholderText", hint);
                }
                if (variant.startsWith("natural-"))
                {
                    reference->setProperty("placeholderText", QString());
                    reference->setWidth(reference->implicitWidth());
                }
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                owner.resize(300, 120);
                EUI::EInput input(&owner);
                input.setSize(EUI::ESize(size));
                input.setText(text);
                input.setPlaceholderText(hint);
                input.setPassword(variant == "password");
                input.setReadOnly(variant == "readonly");
                input.setEnabled(!disabled);
                input.setGeometry(20, 20, qRound(reference->width()), qRound(reference->height()));
                owner.show();
                input.show();
                const auto evaluate = [&](const QString &expression)
                {
                    QQmlExpression value(qmlContext(root), root, expression);
                    value.evaluate();
                    if (value.hasError())
                        qFatal("%s", qPrintable(value.error().toString()));
                };
                QTest::qWait(35);
                if (view.size() != QSize(300, 120))
                {
                    view.resize(300, 120);
                    QTest::qWait(20);
                }
                if (focus)
                {
                    QApplication::setActiveWindow(&owner);
                    input.setFocus();
                    evaluate("inputControl.forceActiveFocus()");
                }
                else
                {
                    input.clearFocus();
                    evaluate("forceActiveFocus()");
                }
                if (variant.startsWith("align-"))
                {
                    const auto alignment = variant == "align-right"    ? Qt::AlignRight
                                           : variant == "align-center" ? Qt::AlignHCenter
                                                                       : Qt::AlignLeft;
                    input.setAlignment(alignment | Qt::AlignVCenter);
                    reference->setProperty("horizontalAlignment", int(alignment));
                }
                if (variant == "selection" || variant == "focused-selection" || variant.startsWith("selected-"))
                {
                    input.setSelection(1, 5);
                    evaluate("inputControl.select(1,6)");
                }
                if (variant == "long-start" || variant == "natural-start")
                {
                    input.setCursorPosition(0);
                    reference->setProperty("cursorPosition", 0);
                }
                if (variant.startsWith("preedit"))
                {
                    QList<QInputMethodEvent::Attribute> attributes{
                        {QInputMethodEvent::Cursor, 2, variant == "preedit-hidden" ? 0 : 1, QVariant()}};
                    if (variant == "preedit-format")
                    {
                        QTextCharFormat format;
                        format.setForeground(QColor("#c54e16"));
                        format.setFontUnderline(true);
                        attributes.append({QInputMethodEvent::TextFormat, 0, 2, format});
                    }
                    QInputMethodEvent native(QString::fromUtf8("拼音"), attributes);
                    QInputMethodEvent quick(QString::fromUtf8("拼音"), attributes);
                    QApplication::sendEvent(&input, &native);
                    QApplication::sendEvent(reference, &quick);
                    if (variant == "preedit-set-text")
                    {
                        input.setText("Updated");
                        reference->setProperty("text", "Updated");
                    }
                    else if (variant == "preedit-clear" || variant == "preedit-commit")
                    {
                        QInputMethodEvent nativeEnd, quickEnd;
                        if (variant == "preedit-commit")
                        {
                            nativeEnd.setCommitString(QString::fromUtf8("拼音"));
                            quickEnd.setCommitString(QString::fromUtf8("拼音"));
                        }
                        QApplication::sendEvent(&input, &nativeEnd);
                        QApplication::sendEvent(reference, &quickEnd);
                    }
                }
                QTest::qWait(10);
                QImage original;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                auto *window = QQuickWindowPrivate::get(&view);
                window->polishItems();
                window->syncSceneGraph();
                auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
                if (!renderer)
                    qFatal("Input software renderer unavailable");
                original = QImage(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
                original.setDevicePixelRatio(view.devicePixelRatio());
                original.fill(Qt::transparent);
                auto *previous = renderer->currentPaintDevice();
                renderer->setCurrentPaintDevice(&original);
                renderer->markDirty();
                window->context->endSync();
                window->renderSceneGraph(view.size());
                renderer->setCurrentPaintDevice(previous);
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Input capture failed");
                original = grab->image();
#endif
                original          = original.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (original.size() != actual.size())
                    qFatal("Input capture size mismatch");
                int difference   = 0;
                int largestDelta = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = original.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.alpha() - b.alpha()),
                                               qMax(qAbs(a.red() - b.red()),
                                                    qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                        difference += delta > 1;
                        largestDelta = qMax(largestDelta, delta);
                    }
                const auto referenceRect  = reference->property("cursorRectangle").toRectF();
                const auto widgetsRect    = input.inputMethodQuery(Qt::ImCursorRectangle).toRectF();
                const bool cursorGeometry = qAbs(referenceRect.x() - widgetsRect.x()) < .01 &&
                                            qAbs(referenceRect.y() - widgetsRect.y()) < .01 &&
                                            qAbs(referenceRect.width() - widgetsRect.width()) < .01 &&
                                            qAbs(referenceRect.height() - widgetsRect.height()) < .01;
                const bool state = input.text() == reference->property("text").toString() &&
                                   input.cursorPosition() == reference->property("cursorPosition").toInt() &&
                                   input.selectedText() == reference->property("selectedText").toString() &&
                                   input.hasFocus() == focus && reference->property("activeFocus").toBool() == focus;
                const bool matched = state && !difference && cursorGeometry;
                failures += !matched;
                samples.append(QJsonObject{
                    {"case", name},
                    {"matched", matched},
                    {"stateMatched", state},
                    {"cursorGeometryMatched", cursorGeometry},
                    {"referenceCursorRect",
                     QJsonArray{referenceRect.x(), referenceRect.y(), referenceRect.width(), referenceRect.height()}},
                    {"widgetsCursorRect",
                     QJsonArray{widgetsRect.x(), widgetsRect.y(), widgetsRect.width(), widgetsRect.height()}},
                    {"differentPixels", difference},
                    {"largestDelta", largestDelta},
                    {"widgetsCursor", input.cursorPosition()},
                    {"referenceCursor", reference->property("cursorPosition").toInt()},
                    {"widgetsFocus", input.hasFocus()},
                    {"referenceFocus", reference->property("activeFocus").toBool()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    const QJsonObject report{
        {"total", samples.size()}, {"failures", failures}, {"imageTolerance", 1}, {"samples", samples}};
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("Cannot write input report");
    file.write(QJsonDocument(report).toJson(QJsonDocument::Indented));
    return failures ? 1 : 0;
}
