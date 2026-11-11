#include <QDir>
#include <QFile>
#include <QTest>
#include <QKeyEvent>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "ETag.h"
#include "EInputTag.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("input_tag imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList cases{"default",
                            "add",
                            "trim",
                            "empty",
                            "duplicate",
                            "maximum",
                            "negative-maximum",
                            "remove",
                            "remove-first-duplicate",
                            "negative-remove",
                            "past-remove",
                            "not-closable",
                            "disabled-add",
                            "disabled-remove",
                            "move",
                            "same-position",
                            "negative-move",
                            "past-move",
                            "not-draggable",
                            "disabled-move",
                            "clear",
                            "clear-empty",
                            "not-clearable",
                            "disabled-clear",
                            "delimiter",
                            "delimiter-limit",
                            "return",
                            "enter",
                            "custom-trigger",
                            "backspace",
                            "backspace-text",
                            "collapse",
                            "unicode",
                            "drag",
                            "drag-disabled",
                            "drag-outside"};
    for (const auto &name : cases)
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:150;property alias control:t;"
                          "property var trace:[];EInputTag{id:t;x:20;y:20;"
                          "onAdded:function(tag){parent.trace=parent.trace.concat(['add:'+tag])}"
                          "onRemoved:function(tag){parent.trace=parent.trace.concat(['remove:'+tag])}"
                          "onReordered:function(from,to){parent.trace=parent.trace.concat(['move:'+from+':'+to])}"
                          "onCleared:parent.trace=parent.trace.concat(['clear'])}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.show();
        const auto evaluate = [&](const QString &script)
        {
            QQmlExpression expression(qmlContext(root), root, script);
            const auto result = expression.evaluate();
            if (expression.hasError())
                qFatal("%s", qPrintable(expression.error().toString()));
            return result;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EInputTag tags(&owner);
        tags.resize(320, 100);
        owner.resize(400, 150);
        owner.show();
        tags.show();
        QStringList trace;
        QObject::connect(
            &tags, &EUI::EInputTag::added, &owner, [&](const QString &tag) { trace.append("add:" + tag); });
        QObject::connect(
            &tags, &EUI::EInputTag::removed, &owner, [&](const QString &tag) { trace.append("remove:" + tag); });
        QObject::connect(&tags,
                         &EUI::EInputTag::reordered,
                         &owner,
                         [&](int from, int to) { trace.append(QString("move:%1:%2").arg(from).arg(to)); });
        QObject::connect(&tags, &EUI::EInputTag::cleared, &owner, [&] { trace.append("clear"); });
        bool actualResult    = true;
        bool referenceResult = true;
        const auto encoded   = [](const QString &text)
        { return "(" + QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact)) + ")[0]"; };
        const auto values = [&](const QStringList &data)
        {
            evaluate("control.value=" +
                     QString::fromUtf8(QJsonDocument(QJsonArray::fromStringList(data)).toJson(QJsonDocument::Compact)));
            tags.setValues(data);
        };
        const auto add = [&](const QString &text)
        {
            referenceResult = evaluate("control.addTag(" + encoded(text) + ")").toBool();
            actualResult    = tags.addTag(text);
        };
        const auto remove = [&](int index)
        {
            referenceResult = evaluate(QString("control.removeTag(%1)").arg(index)).toBool();
            actualResult    = tags.removeTag(index);
        };
        const auto move = [&](int from, int to)
        {
            referenceResult = evaluate(QString("control.moveTag(%1,%2)").arg(from).arg(to)).toBool();
            actualResult    = tags.moveTag(from, to);
        };
        const auto enabled = [&](bool state)
        {
            evaluate(QString("control.enabled=%1").arg(state ? "true" : "false"));
            tags.setEnabled(state);
        };
        const auto maximum = [&](int number)
        {
            evaluate(QString("control.max=%1").arg(number));
            tags.setMaximum(number);
        };
        const auto clear = [&](bool allowed)
        {
            evaluate(QString("control.clearable=%1;control.clear()").arg(allowed ? "true" : "false"));
            tags.setClearable(allowed);
            referenceResult = evaluate("trace.length>0 && trace[trace.length-1]==='clear'").toBool();
            actualResult    = tags.clear();
        };
        const auto key = [&](Qt::Key code, const QString &text)
        {
            tags.editor()->setText(text);
            evaluate("var editor=control.contentItem.children[control.contentItem.children.length-1];editor.text=" +
                     encoded(text));
            auto *quick = qvariant_cast<QQuickItem *>(
                evaluate("control.contentItem.children[control.contentItem.children.length-1]"));
            if (!quick)
                qFatal("Missing tag editor");
            QKeyEvent nativeKey(QEvent::KeyPress, code, Qt::NoModifier);
            QKeyEvent quickKey(QEvent::KeyPress, code, Qt::NoModifier);
            QApplication::sendEvent(tags.editor(), &nativeKey);
            QApplication::sendEvent(quick, &quickKey);
        };
        if (name != "default" && name != "clear-empty")
            values({"one", "two", "three"});
        if (name == "add")
            add("new");
        if (name == "trim")
            add("  new  ");
        if (name == "empty")
            add(" \t\n ");
        if (name == "duplicate")
            add("two");
        if (name == "maximum")
        {
            maximum(3);
            add("new");
        }
        if (name == "negative-maximum")
        {
            maximum(-1);
            add("new");
        }
        if (name == "remove")
            remove(1);
        if (name == "remove-first-duplicate")
        {
            values({"one", "one", "two"});
            remove(0);
        }
        if (name == "negative-remove")
            remove(-1);
        if (name == "past-remove")
            remove(3);
        if (name == "not-closable")
        {
            evaluate("control.closable=false");
            tags.setClosable(false);
            remove(1);
        }
        if (name == "disabled-add")
        {
            enabled(false);
            add("new");
        }
        if (name == "disabled-remove")
        {
            enabled(false);
            remove(1);
        }
        if (name == "move")
            move(0, 2);
        if (name == "same-position")
            move(1, 1);
        if (name == "negative-move")
            move(-1, 0);
        if (name == "past-move")
            move(0, 3);
        if (name == "not-draggable")
        {
            evaluate("control.draggable=false");
            tags.setDraggable(false);
            move(0, 2);
        }
        if (name == "disabled-move")
        {
            enabled(false);
            move(0, 2);
        }
        if (name == "clear" || name == "clear-empty")
            clear(true);
        if (name == "not-clearable")
            clear(false);
        if (name == "disabled-clear")
        {
            enabled(false);
            clear(true);
        }
        if (name == "delimiter" || name == "delimiter-limit")
        {
            if (name == "delimiter-limit")
                maximum(4);
            evaluate("control.delimiter=','");
            tags.setDelimiter(",");
            tags.editor()->setText(" four, five,tail");
            QMetaObject::invokeMethod(tags.editor(), "textEdited", Q_ARG(QString, QString(" four, five,tail")));
            evaluate("var editor=control.contentItem.children[control.contentItem.children.length-1];editor.text=' "
                     "four, five,tail';editor.textEdited()");
        }
        if (name == "return")
            key(Qt::Key_Return, "new");
        if (name == "enter")
            key(Qt::Key_Enter, "new");
        if (name == "custom-trigger")
        {
            evaluate(QString("control.trigger=%1").arg(int(Qt::Key_Space)));
            tags.setTrigger(Qt::Key_Space);
            key(Qt::Key_Space, "new");
        }
        if (name == "backspace")
            key(Qt::Key_Backspace, "");
        if (name == "backspace-text")
            key(Qt::Key_Backspace, "new");
        if (name == "collapse")
        {
            evaluate("control.collapseTags=true;control.maxCollapseTags=0");
            tags.setCollapseTags(true, 0);
        }
        if (name == "unicode")
            add(QString::fromUtf8(" 中文🙂 "));
        if (name.startsWith("drag"))
        {
            if (name == "drag-disabled")
            {
                tags.setDraggable(false);
                evaluate("control.draggable=false");
            }
            QTest::qWait(25);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            auto *source = tags.findChild<EUI::ETag *>();
            auto *target = tags.findChildren<EUI::ETag *>().last();
            const QPoint start(10, source->height() / 2);
            const QPoint end = name == "drag-outside" ? QPoint(330, 80) : target->geometry().center() - source->pos();
            const auto send =
                [&](QEvent::Type type, const QPoint &point, Qt::MouseButton button, Qt::MouseButtons buttons)
            {
                QMouseEvent event(type, QPointF(point), button, buttons, Qt::NoModifier);
                QApplication::sendEvent(source, &event);
            };
            send(QEvent::MouseButtonPress, start, Qt::LeftButton, Qt::LeftButton);
            send(QEvent::MouseMove, start + QPoint(20, 0), Qt::NoButton, Qt::LeftButton);
            send(QEvent::MouseMove, end, Qt::NoButton, Qt::LeftButton);
            send(QEvent::MouseButtonRelease, end, Qt::LeftButton, Qt::NoButton);
            const auto quickPoint = [&](int index)
            {
                return evaluate(QString("(function(){var children=control.contentItem.children;for(var "
                                        "i=0;i<children.length;++i)if(children[i].objectName==='inputTagRepeater')"
                                        "return children[i].itemAt(%1).mapToItem(null,10,12)})()")
                                    .arg(index))
                    .toPointF()
                    .toPoint();
            };
            const QPoint quickStart = quickPoint(0);
            const QPoint quickEnd   = name == "drag-outside" ? QPoint(380, 130) : quickPoint(2);
            QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, quickStart);
            QTest::mouseMove(&view, quickStart + QPoint(20, 0), 5);
            QTest::mouseMove(&view, quickEnd, 5);
            QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, quickEnd);
        }
        QTest::qWait(25);
        const auto expectedValues =
            QJsonDocument::fromJson(evaluate("JSON.stringify(control.value)").toString().toUtf8()).array();
        const auto expectedTrace =
            QJsonDocument::fromJson(evaluate("JSON.stringify(trace)").toString().toUtf8()).array();
        const auto expectedText =
            evaluate("control.contentItem.children[control.contentItem.children.length-1].text").toString();
        const bool matched =
            QJsonArray::fromStringList(tags.values()) == expectedValues &&
            QJsonArray::fromStringList(trace) == expectedTrace && actualResult == referenceResult &&
            tags.editor()->text() == expectedText &&
            tags.editor()->isEnabled() ==
                evaluate("control.contentItem.children[control.contentItem.children.length-1].enabled").toBool();
        failures += !matched;
        samples.append(QJsonObject{{"case", name},
                                   {"matched", matched},
                                   {"widgetsValues", QJsonArray::fromStringList(tags.values())},
                                   {"referenceValues", expectedValues},
                                   {"widgetsTrace", QJsonArray::fromStringList(trace)},
                                   {"referenceTrace", expectedTrace},
                                   {"widgetsResult", actualResult},
                                   {"referenceResult", referenceResult},
                                   {"widgetsText", tags.editor()->text()},
                                   {"referenceText", expectedText}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write tag report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
