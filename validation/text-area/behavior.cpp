#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QKeyEvent>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QTextCursor>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QTextDocument>
#include <QQmlExpression>
#include <QInputMethodEvent>

#include "style/ETheme.h"
#ifdef EUI_TEXT_AREA_BASELINE
#include "../../build/text-area-before/BaselineFormControls.h"
#else
#include "EMention.h"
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

static void key(QObject *target, int key, Qt::KeyboardModifiers modifiers = Qt::NoModifier, const QString &text = {})
{
    QKeyEvent press(QEvent::KeyPress, key, modifiers, text);
    QKeyEvent release(QEvent::KeyRelease, key, modifiers, text);
    QCoreApplication::sendEvent(target, &press);
    QCoreApplication::sendEvent(target, &release);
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
        qFatal("text_area_behavior imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:400;height:300;focus:true;color:'white';"
                      "ETextArea{objectName:'reference';x:20;y:20;width:220;persistentSelection:true}}",
                      QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(400, 300);
    view.show();
    auto *reference = scene->findChild<QQuickItem *>("reference");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.resize(400, 300);
    EUI::ETextArea area(&owner);
    area.setGeometry(20, 20, 220, area.sizeHint().height());
    owner.show();
    QTest::qWait(30);
    if (view.size() != QSize(400, 300))
        view.resize(400, 300);
    QApplication::setActiveWindow(&owner);
    area.setFocus();
    evaluate(reference, "forceActiveFocus()");
    QJsonArray checks;
    int failures     = 0;
    const auto check = [&](const QString &name, bool passed, QJsonObject details = {})
    {
        details.insert("case", name);
        details.insert("passed", passed);
        checks.append(details);
        failures += !passed;
    };
    const auto reset = [&](const QString &text)
    {
        reference->setProperty("maximumLength", 2147483647);
        area.setMaximumLength(2147483647);
        reference->setProperty("text", text);
        area.setPlainText(text);
        reference->setProperty("cursorPosition", 0);
        auto cursor = area.textCursor();
        cursor.setPosition(0);
        area.setTextCursor(cursor);
        QTest::qWait(10);
    };
    const auto compare = [&](const QString &name)
    {
        auto selected = area.textCursor().selectedText();
        selected.replace(QChar::ParagraphSeparator, '\n');
        const auto expectedText     = reference->property("text").toString();
        const auto expectedSelected = reference->property("selectedText").toString();
        const int expectedCursor    = reference->property("cursorPosition").toInt();
        const int expectedWords     = reference->property("wordCount").toInt();
        check(name,
              expectedText == area.toPlainText() && expectedSelected == selected &&
                  expectedCursor == area.textCursor().position() && expectedWords == area.wordCount(),
              {{"referenceText", expectedText},
               {"widgetsText", area.toPlainText()},
               {"referenceSelection", expectedSelected},
               {"widgetsSelection", selected},
               {"referenceCursor", expectedCursor},
               {"widgetsCursor", area.textCursor().position()},
               {"referenceWordCount", expectedWords},
               {"widgetsWordCount", area.wordCount()}});
    };
    check("defaults",
          reference->property("rows").toInt() == area.rows() &&
              reference->property("maximumLength").toInt() == area.maximumLength() &&
              reference->property("adaptiveHeight").toBool() == area.adaptiveHeight() &&
              reference->property("showWordLimit").toBool() == area.showWordLimit() &&
              reference->property("resize").toString() == area.resizeMode() &&
              reference->property("readOnly").toBool() == area.isReadOnly());
    reset("First line\nSecond line");
    for (const auto &entry : QList<QPair<QString, int>>{{"right", Qt::Key_Right},
                                                        {"end", Qt::Key_End},
                                                        {"home", Qt::Key_Home},
                                                        {"down", Qt::Key_Down},
                                                        {"up", Qt::Key_Up}})
    {
        reset("First line\nSecond line");
        key(reference, entry.second, Qt::ShiftModifier);
        key(&area, entry.second, Qt::ShiftModifier);
        compare("selection-key-" + entry.first);
    }
    reset("First line\nSecond line");
    key(reference, Qt::Key_A, Qt::ControlModifier);
    key(&area, Qt::Key_A, Qt::ControlModifier);
    compare("select-all");
    key(reference, Qt::Key_X, Qt::NoModifier, "X");
    key(&area, Qt::Key_X, Qt::NoModifier, "X");
    compare("type-replaces-selection");
    key(reference, Qt::Key_Return, Qt::NoModifier, "\r");
    key(&area, Qt::Key_Return, Qt::NoModifier, "\r");
    compare("multiline-return");
    key(reference, Qt::Key_Z, Qt::ControlModifier);
    key(&area, Qt::Key_Z, Qt::ControlModifier);
    compare("undo");
    key(reference, Qt::Key_Z, Qt::ControlModifier | Qt::ShiftModifier);
    key(&area, Qt::Key_Z, Qt::ControlModifier | Qt::ShiftModifier);
    compare("redo");
    for (int limit : {0, 1, 2, 3, 4, -1})
    {
        reset(QString::fromUtf8("A😀é中文🚀"));
        reference->setProperty("maximumLength", limit);
        area.setMaximumLength(limit);
        compare(QString("maximum-length-%1").arg(limit));
    }
    reset("AB");
    reference->setProperty("maximumLength", 3);
    area.setMaximumLength(3);
    key(reference, Qt::Key_End);
    key(&area, Qt::Key_End);
    key(reference, Qt::Key_X, Qt::NoModifier, QString::fromUtf8("😀"));
    key(&area, Qt::Key_X, Qt::NoModifier, QString::fromUtf8("😀"));
    compare("maximum-length-typed-surrogate");
    reset("AB");
    reference->setProperty("maximumLength", 3);
    area.setMaximumLength(3);
    key(reference, Qt::Key_End);
    key(&area, Qt::Key_End);
    key(reference, Qt::Key_C, Qt::NoModifier, "C");
    key(&area, Qt::Key_C, Qt::NoModifier, "C");
    key(reference, Qt::Key_D, Qt::NoModifier, "D");
    key(&area, Qt::Key_D, Qt::NoModifier, "D");
    compare("maximum-length-typed-normal");
    check("maximum-length-undo-availability",
          reference->property("canUndo").toBool() == area.document()->isUndoAvailable(),
          {{"referenceCanUndo", reference->property("canUndo").toBool()},
           {"widgetsCanUndo", area.document()->isUndoAvailable()}});
    key(reference, Qt::Key_Z, Qt::ControlModifier);
    key(&area, Qt::Key_Z, Qt::ControlModifier);
    compare("maximum-length-undo");
    reset("Readonly");
    reference->setProperty("readOnly", true);
    area.setReadOnly(true);
    key(reference, Qt::Key_A, Qt::ControlModifier);
    key(&area, Qt::Key_A, Qt::ControlModifier);
    key(reference, Qt::Key_X, Qt::NoModifier, "X");
    key(&area, Qt::Key_X, Qt::NoModifier, "X");
    compare("readonly-typing");
    key(reference, Qt::Key_Delete);
    key(&area, Qt::Key_Delete);
    compare("readonly-delete");
    reference->setProperty("readOnly", false);
    area.setReadOnly(false);
    reset("Before");
    key(reference, Qt::Key_End);
    key(&area, Qt::Key_End);
    QList<QInputMethodEvent::Attribute> attributes{{QInputMethodEvent::Cursor, 1, 1, QVariant()}};
    QInputMethodEvent quickPreedit(QString::fromUtf8("拼音"), attributes);
    QInputMethodEvent nativePreedit(QString::fromUtf8("拼音"), attributes);
    QApplication::sendEvent(reference, &quickPreedit);
    QApplication::sendEvent(&area, &nativePreedit);
    compare("ime-preedit-does-not-commit");
    QInputMethodEvent quickCommit, nativeCommit;
    quickCommit.setCommitString(QString::fromUtf8("拼音"));
    nativeCommit.setCommitString(QString::fromUtf8("拼音"));
    QApplication::sendEvent(reference, &quickCommit);
    QApplication::sendEvent(&area, &nativeCommit);
    compare("ime-commit");
    for (const QString &spec : {QString("undefined"),
                                QString("true"),
                                QString("false"),
                                QString("({minRows:2,maxRows:3})"),
                                QString("({minRows:0,maxRows:1})"),
                                QString("({minRows:-2,maxRows:-1})"),
                                QString("({maxRows:null})"),
                                QString("({maxRows:'bad'})"),
                                QString("({minRows:2.2,maxRows:4.2})"),
                                QString("({minRows:2.5,maxRows:4.5})"),
                                QString("({minRows:2.8,maxRows:4.8})"),
                                QString("({minRows:'2.2',maxRows:'4.2'})"),
                                QString("({minRows:'2.5',maxRows:'4.5'})"),
                                QString("({minRows:'2.8',maxRows:'4.8'})"),
                                QString("({minRows:'2',maxRows:'4'})"),
                                QString("({minRows:NaN,maxRows:Infinity})")})
    {
        reference->setProperty("rows", 3);
        area.setRows(3);
        evaluate(reference, "autosize=" + spec);
        const QVariant nativeValue =
            spec == "undefined"           ? QVariant()
            : spec == "true"              ? QVariant(true)
            : spec == "false"             ? QVariant(false)
            : spec.contains("minRows:2,") ? QVariant(QVariantMap{{"minRows", 2}, {"maxRows", 3}})
            : spec.contains("minRows:0")  ? QVariant(QVariantMap{{"minRows", 0}, {"maxRows", 1}})
            : spec.contains("minRows:-2") ? QVariant(QVariantMap{{"minRows", -2}, {"maxRows", -1}})
            : spec.contains("'2.2'")      ? QVariant(QVariantMap{{"minRows", "2.2"}, {"maxRows", "4.2"}})
            : spec.contains("'2.5'")      ? QVariant(QVariantMap{{"minRows", "2.5"}, {"maxRows", "4.5"}})
            : spec.contains("'2.8'")      ? QVariant(QVariantMap{{"minRows", "2.8"}, {"maxRows", "4.8"}})
            : spec.contains("2.2")        ? QVariant(QVariantMap{{"minRows", 2.2}, {"maxRows", 4.2}})
            : spec.contains("2.5")        ? QVariant(QVariantMap{{"minRows", 2.5}, {"maxRows", 4.5}})
            : spec.contains("2.8")        ? QVariant(QVariantMap{{"minRows", 2.8}, {"maxRows", 4.8}})
            : spec.contains("'2'")        ? QVariant(QVariantMap{{"minRows", "2"}, {"maxRows", "4"}})
            : spec.contains("NaN")        ? QVariant(QVariantMap{{"minRows", qQNaN()}, {"maxRows", qInf()}})
            : spec.contains("null")       ? QVariant(QVariantMap{{"maxRows", QVariant()}})
                                          : QVariant(QVariantMap{{"maxRows", "bad"}});
        area.setProperty("autosize", nativeValue);
        QTest::qWait(10);
        check("autosize-public-" + spec,
              reference->property("minimumRows").toInt() == area.property("minimumRows").toInt() &&
                  reference->property("maximumRows").toReal() == area.property("maximumRows").toReal() &&
                  qRound(reference->height()) == area.height(),
              {{"referenceMinimumRows", reference->property("minimumRows").toInt()},
               {"widgetsMinimumRows", area.property("minimumRows").toInt()},
               {"referenceMaximumRows", reference->property("maximumRows").toReal()},
               {"widgetsMaximumRows", area.property("maximumRows").toReal()},
               {"referenceHeight", reference->height()},
               {"widgetsHeight", area.height()},
               {"referenceAutomaticHeight", reference->property("automaticHeight").toReal()},
               {"widgetsAutomaticHeight", area.property("automaticHeight").toReal()},
               {"widgetsMinimumHeight", area.minimumHeight()},
               {"widgetsMaximumHeight", area.maximumHeight()}});
    }
    reference->setProperty("autosize", true);
    area.setProperty("autosize", true);
    for (const QString &mode : {QString("none"),
                                QString("vertical"),
                                QString("horizontal"),
                                QString("both"),
                                QString(""),
                                QString("diagonal"),
                                QString("Both")})
    {
        reset("Resize");
        reference->setProperty("adaptiveHeight", false);
        area.setAdaptiveHeight(false);
        reference->setProperty("resize", mode);
        area.setResizeMode(mode);
        reference->setSize(QSizeF(220, 80));
        area.resize(220, 80);
        QTest::qWait(10);
        const QPoint from(233, 93), to(263, 118);
        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, from);
        QTest::mouseMove(&view, to);
        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, to);
        QTest::mousePress(&area, Qt::LeftButton, Qt::NoModifier, QPoint(213, 73));
        QMouseEvent move(QEvent::MouseMove,
                         QPointF(243, 98),
                         QPointF(243, 98),
                         QPointF(area.mapToGlobal(QPoint(243, 98))),
                         Qt::NoButton,
                         Qt::LeftButton,
                         Qt::NoModifier);
        QApplication::sendEvent(&area, &move);
        QTest::mouseRelease(&area, Qt::LeftButton, Qt::NoModifier, QPoint(243, 98));
        QTest::qWait(10);
        check("resize-" + mode,
              reference->size().toSize() == area.size() &&
                  reference->property("adaptiveHeight").toBool() == area.adaptiveHeight(),
              {{"referenceWidth", reference->width()},
               {"referenceHeight", reference->height()},
               {"widgetsWidth", area.width()},
               {"widgetsHeight", area.height()}});
    }
    EUI::EMention mention;
    mention.setAttribute(Qt::WA_DontShowOnScreen);
    mention.setType("textarea");
    mention.setOptions({QVariantMap{{"label", "Alice"}, {"value", "Alice"}}});
    mention.setText("@Al");
    auto cursor = mention.textCursor();
    cursor.movePosition(QTextCursor::End);
    mention.setTextCursor(cursor);
    check("mention-inherited-editing",
          mention.toPlainText() == "@Al" && mention.rows() == 3 && mention.lineWrapMode() == QTextEdit::WidgetWidth &&
              mention.adaptiveHeight());
    mention.setType("input");
    check("mention-inherited-single-line",
          mention.rows() == 1 && mention.lineWrapMode() == QTextEdit::NoWrap && !mention.adaptiveHeight());
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                         {"dpr", app.devicePixelRatio()},
                                         {"checks", checks},
                                         {"total", checks.size()},
                                         {"failures", failures}})
                   .toJson());
    qInfo() << "checks" << checks.size() << "failures" << failures;
    return failures ? 1 : 0;
}
