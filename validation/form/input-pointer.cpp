#include <QDir>
#include <QFile>
#include <QTest>
#include <QWindow>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QInputMethodEvent>

#include "EInput.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("input_pointer imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QApplication::setDoubleClickInterval(1);
    const bool queries = qEnvironmentVariableIsSet("EUI_INPUT_POSITION_QUERY");
    const QList<QPoint> positions{
        {-8, -4}, {0, 0}, {15, 16}, {16, 16}, {27, 16}, {48, 16}, {85, 16}, {120, 16}, {203, 16}, {219, 16}, {240, 48}};
    const QStringList actions =
        queries ? QStringList{"query-0",
                              "query-1",
                              "query-2",
                              "query-3",
                              "query-4",
                              "query-5",
                              "query-6",
                              "query-7",
                              "query-8",
                              "query-9",
                              "query-10"}
                : QStringList{"click-start", "click-middle", "click-end", "drag", "reverse-drag", "shift", "double"};
    const QStringList types =
        queries
            ? QStringList{"plain", "long", "mixed", "rtl", "empty", "password", "noecho", "preedit", "preedit-empty"}
            : QStringList{"plain", "long", "mixed", "rtl"};
    QJsonArray samples;
    int failures = 0;
    for (const QString type : types)
        for (const QString align : {"default", "left", "center", "right"})
            for (const QString action : actions)
            {
                const auto name = type + "-" + align + "-" + action;
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                const QString text = type == "empty" || type == "preedit-empty" ? QString()
                                     : type == "long"
                                         ? QString("ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789 abcdefghijklmnopqrstuvwxyz")
                                     : type == "mixed" ? QString::fromUtf8("Hello 中文 é 🙂")
                                     : type == "rtl"   ? QString::fromUtf8("مرحبا بالعالم")
                                                       : QString("Hello EUI test");
                const QString serialized =
                    QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact));
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick "
                            "2.15\nItem{width:300;height:120;function positionAtTest(x,y){return input.positionAt(x,y)}"
                            "EInput{id:input;objectName:'input';x:20;y:20;width:"
                            "220;text:(%1)[0];persistentSelection:true;}}")
                        .arg(serialized)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(300, 120);
                view.show();
                view.resize(300, 120);
                auto *reference = root->findChild<QQuickItem *>("input");
                QWidget owner;
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.setWindowFlag(Qt::Tool);
                owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
                owner.setWindowOpacity(0);
                owner.resize(300, 120);
                EUI::EInput input(&owner);
                input.setGeometry(20, 20, 220, 32);
                input.setText(text);
                owner.show();
                input.show();
                QApplication::setActiveWindow(&owner);
                input.setFocus();
                reference->forceActiveFocus();
                QTest::qWait(25);
                owner.grab();
                if (align != "default")
                {
                    const Qt::Alignment alignment = align == "right"    ? Qt::AlignRight
                                                    : align == "center" ? Qt::AlignHCenter
                                                                        : Qt::AlignLeft;
                    input.setAlignment(alignment);
                    reference->setProperty("horizontalAlignment", int(alignment));
                }
                QTest::qWait(5);
                if (type == "password" || type == "noecho")
                {
                    const auto mode = type == "password" ? QLineEdit::Password : QLineEdit::NoEcho;
                    input.setEchoMode(mode);
                    reference->setProperty("echoMode", int(mode));
                }
                if (type.startsWith("preedit"))
                {
                    input.setCursorPosition(qMin(3, text.size()));
                    reference->setProperty("cursorPosition", qMin(3, text.size()));
                    QInputMethodEvent native(QString::fromUtf8("拼音"), {});
                    QInputMethodEvent quick(QString::fromUtf8("拼音"), {});
                    QApplication::sendEvent(&input, &native);
                    QApplication::sendEvent(reference, &quick);
                }
                owner.grab();
                QTest::qWait(3);
                const QPoint start(action == "reverse-drag" ? 120 : 48, 36);
                const QPoint end(action == "reverse-drag" ? 48 : 120, 36);
                for (QWindow *window : {static_cast<QWindow *>(&view), owner.windowHandle()})
                    if (queries)
                        break;
                    else if (action == "drag" || action == "reverse-drag")
                    {
                        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start, 5);
                        QTest::mouseMove(window, end, 5);
                        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, end, 5);
                    }
                    else if (action == "double")
                        QTest::mouseDClick(window, Qt::LeftButton, Qt::NoModifier, start, 5);
                    else
                    {
                        const QPoint point(action == "click-start" ? 35 : action == "click-end" ? 223 : 85, 36);
                        QTest::mouseClick(
                            window, Qt::LeftButton, action == "shift" ? Qt::ShiftModifier : Qt::NoModifier, point, 5);
                    }
                QJsonObject original{{"cursor", reference->property("cursorPosition").toInt()},
                                     {"selected", reference->property("selectedText").toString()}};
                QJsonObject native{{"cursor", input.cursorPosition()}, {"selected", input.selectedText()}};
                if (queries)
                {
                    const auto point = positions.at(action.mid(6).toInt());
                    QVariant expected;
                    if (!QMetaObject::invokeMethod(root,
                                                   "positionAtTest",
                                                   Q_RETURN_ARG(QVariant, expected),
                                                   Q_ARG(QVariant, QVariant(point.x())),
                                                   Q_ARG(QVariant, QVariant(point.y()))))
                        qFatal("Cannot query reference position");
                    original.insert("position", expected.toInt());
                    native.insert("position", input.cursorPositionAt(point));
                }
                const bool matched = original == native;
                failures += !matched;
                samples.append(
                    QJsonObject{{"case", name}, {"matched", matched}, {"reference", original}, {"widgets", native}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write input pointer report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
