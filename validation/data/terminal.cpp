#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <stdexcept>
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
#include <QQuickItemGrabResult>

#include "ETerminal.h"
#include "EContainer.h"
#include "style/ETheme.h"

class TerminalCallback : public QObject
{
public:
    std::function<void(QObject *, QEvent *)> callback;
    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (callback)
            callback(object, event);
        return false;
    }
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: terminal_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("default"),
                                       QString("welcome"),
                                       QString("welcome-wrap"),
                                       QString("write"),
                                       QString("error"),
                                       QString("rich"),
                                       QString("help"),
                                       QString("echo"),
                                       QString("unknown"),
                                       QString("prompt"),
                                       QString("narrow"),
                                       QString("short"),
                                       QString("many"),
                                       QString("disabled"),
                                       QString("history"),
                                       QString("limit-change"),
                                       QString("write-history"),
                                       QString("clear"),
                                       QString("clear-command"),
                                       QString("async"),
                                       QString("resolve"),
                                       QString("reject"),
                                       QString("async-cleared"),
                                       QString("handler-change"),
                                       QString("input-timing"),
                                       QString("plain-wrap"),
                                       QString("resize"),
                                       QString("theme-change"),
                                       QString("negative-limit"),
                                       QString("keyboard"),
                                       QString("handler-throw"),
                                       QString("evicted-record"),
                                       QString("reentrant-clear"),
                                       QString("evicted-duplicate"),
                                       QString("odd"),
                                       QString("empty-output"),
                                       QString("long-command"),
                                       QString("async-null"),
                                       QString("short-welcome"),
                                       QString("input-enter"),
                                       QString("input-resize"),
                                       QString("welcome-rich")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const int width  = variant == "narrow" ? 181
                               : variant == "odd"  ? 241
                                                   : 480,
                      height = variant == "short"           ? 80
                               : variant == "short-welcome" ? 80
                               : variant == "odd"           ? 161
                                                            : 280;
            QString properties;
            if (variant == "welcome" || variant == "short-welcome")
                properties = "welcome:'Welcome to terminal'";
            if (variant == "welcome-wrap")
                properties = "welcome:'A long welcome message 中文内容 wrapping across several lines of the panel. A "
                             "long welcome message 中文内容 wrapping across several lines of the panel.'";
            if (variant == "welcome-rich")
                properties = "welcome:'<b>WelcomeVeryLongWordWithoutSpacesWelcomeVeryLongWordWithoutSpaces</b>'";
            if (variant == "prompt")
                properties = "prompt:'<b>cmd</b> >'";
            const bool async = variant == "async" || variant == "resolve" || variant == "reject" ||
                               variant == "async-cleared" || variant == "async-null";
            if (async)
                properties += "commandHandler:function(command){return "
                              "{then:function(resolve,reject){host.resolve=resolve;host.reject=reject}}}";
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15\nimport EUI 1.0\nRectangle{id:host;width:560;height:400;"
                        "property var resolve:null;property var reject:null;color:ETheme.dark?'#141414':'#ffffff';"
                        "Component.onCompleted:ETheme.setDark(%1);ETerminal{objectName:'reference';x:20;y:20;width:%2;"
                        "height:%3;enabled:%4;%5}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(variant == "disabled" ? "false" : "true", properties)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(560, 400);
            view.show();
            auto *reference      = root->findChild<QQuickItem *>("reference");
            auto *referenceInput = reference->property("input").value<QObject *>();
            if (!referenceInput)
                qFatal("No input");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(560, 400);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::ETerminal widget(&owner);
            widget.setGeometry(20, 20, width, height);
            widget.setEnabled(variant != "disabled");
            if (variant == "welcome" || variant == "short-welcome")
                widget.setWelcome("Welcome to terminal");
            if (variant == "welcome-wrap")
                widget.setWelcome("A long welcome message 中文内容 wrapping across several lines of the panel. A long "
                                  "welcome message 中文内容 wrapping across several lines of the panel.");
            if (variant == "welcome-rich")
                widget.setWelcome("<b>WelcomeVeryLongWordWithoutSpacesWelcomeVeryLongWordWithoutSpaces</b>");
            if (variant == "prompt")
                widget.setPrompt("<b>cmd</b> >");
            std::function<void(const QString &, bool)> complete;
            if (async)
                widget.setAsyncCommandHandler([&](const QString &, auto finish) { complete = finish; });
            owner.show();
            widget.show();
            QTest::qWait(50);
            QSignalSpy originalSubmitted(reference, SIGNAL(submitted(QString))),
                originalCompleted(reference, SIGNAL(completed(QString, QString, bool)));
            QSignalSpy actualSubmitted(&widget, &EUI::ETerminal::submitted),
                actualCompleted(&widget, &EUI::ETerminal::completed);
            const auto eval = [&](QString code)
            {
                QQmlExpression e(qmlContext(reference), reference, code);
                auto value = e.evaluate();
                if (e.hasError())
                    qFatal("%s", qPrintable(e.error().toString()));
                return value;
            };
            bool originalReturn = true, actualReturn = true;
            const auto execute = [&](QString command)
            {
                auto encoded   = QString::fromUtf8(QJsonDocument(QJsonArray{command}).toJson(QJsonDocument::Compact));
                originalReturn = eval(QString("execute((%1)[0])").arg(encoded)).toBool();
                actualReturn   = widget.execute(command);
            };
            const auto write = [&](QString text, bool error)
            {
                auto encoded = QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact));
                eval(QString("write((%1)[0],%2)").arg(encoded, error ? "true" : "false"));
                widget.write(text, error);
            };
            if (variant == "empty-output")
                write("", false);
            if (variant == "long-command")
                execute("echo A very long command 中文内容 that wraps across the terminal output area because it "
                        "contains many words and characters. A very long command 中文内容 that wraps across the "
                        "terminal output area because it contains many words and characters.");
            if (variant == "write" || variant == "narrow" || variant == "short" || variant == "prompt")
                write("First line\nSecond line 中文内容", false);
            if (variant == "plain-wrap")
                write("A long line of output without markup <b>text</b> 中文内容 spanning across several lines. A long "
                      "line of output without markup <b>text</b> 中文内容 spanning across several lines.",
                      false);
            if (variant == "error")
                write("Failed to connect", true);
            if (variant == "rich")
                write("<b>This stays plain</b>", false);
            if (variant == "help")
                execute("help");
            if (variant == "echo" || variant == "disabled")
                execute("  echo Hello 中文  ");
            if (variant == "unknown")
                execute("missing");
            if (variant == "many")
                for (int i = 0; i < 18; ++i)
                    write(QString("Line %1").arg(i), i % 3 == 0);
            if (variant == "history" || variant == "limit-change" || variant == "write-history")
            {
                execute("echo First");
                execute("echo Second");
                execute("echo Third");
                if (variant != "history")
                {
                    reference->setProperty("historyLimit", 1);
                    widget.setHistoryLimit(1);
                }
                if (variant == "write-history")
                    write("Notice", false);
                originalReturn = eval("historyAt(-1);historyAt(-1)").toBool();
                actualReturn   = widget.historyAt(-1) && widget.historyAt(-1);
            }
            if (variant == "clear" || variant == "clear-command")
            {
                execute("help");
                referenceInput->setProperty("text", "Pending input");
                widget.input()->setText("Pending input");
                if (variant == "clear")
                {
                    eval("clear()");
                    widget.clear();
                }
                else
                    execute("clear");
            }
            if (async)
            {
                execute("pending");
                if (variant == "async-cleared")
                {
                    eval("clear();host.resolve('Stale')");
                    widget.clear();
                    complete("Stale", false);
                }
                else if (variant == "async-null")
                {
                    eval("host.resolve(null)");
                    complete(QString(), false);
                }
                else if (variant == "resolve" || variant == "reject")
                {
                    eval(variant == "reject" ? "host.reject('Failure')" : "host.resolve('Resolved')");
                    complete(variant == "reject" ? "Failure" : "Resolved", variant == "reject");
                }
            }
            if (variant == "handler-change")
            {
                eval("submitted.connect(function(){commandHandler=function(){return 'New handler'}})");
                widget.setCommandHandler([](const QString &) { return QVariant("Old handler"); });
                QObject::connect(
                    &widget,
                    &EUI::ETerminal::submitted,
                    &widget,
                    [&] { widget.setCommandHandler([](const QString &) { return QVariant("New handler"); }); });
                execute("change");
            }
            if (variant == "resize")
            {
                write("A long line of output 中文内容 that should wrap after resizing the terminal panel.", false);
                reference->setWidth(241);
                widget.resize(241, height);
            }
            if (variant == "theme-change")
            {
                execute("echo Test");
                eval(QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            if (variant == "negative-limit")
            {
                reference->setProperty("historyLimit", -1);
                widget.setHistoryLimit(-1);
                execute("help");
                execute("echo Last");
            }
            if (variant == "keyboard")
            {
                execute("echo One");
                execute("echo Two");
                QMetaObject::invokeMethod(referenceInput, "forceActiveFocus");
                QTest::keyClick(&view, Qt::Key_Up);
                QTest::keyClick(widget.input(), Qt::Key_Up);
            }
            if (variant == "handler-throw")
            {
                eval("commandHandler=function(){throw 'Failure'}");
                widget.setCommandHandler([](const QString &) -> QVariant { throw std::runtime_error("Failure"); });
                execute("broken");
            }
            if (variant == "evicted-record" || variant == "evicted-duplicate")
            {
                eval("historyLimit=1;commandHandler=function(){return "
                     "{then:function(resolve,reject){host.resolve=resolve}}}");
                widget.setHistoryLimit(1);
                widget.setAsyncCommandHandler([&](const QString &, auto finish) { complete = finish; });
                if (variant == "evicted-duplicate")
                {
                    eval("commandHandler=function(){return 'Older'}");
                    widget.setCommandHandler([](const QString &) { return QVariant("Older"); });
                    execute("pending");
                    eval("commandHandler=function(){return {then:function(resolve,reject){host.resolve=resolve}}}");
                    widget.setAsyncCommandHandler([&](const QString &, auto finish) { complete = finish; });
                }
                execute("pending");
                write("Evicts record", false);
                eval("host.resolve('Done')");
                complete("Done", false);
            }
            if (variant == "reentrant-clear")
            {
                eval("submitted.connect(function(){clear()});commandHandler=function(){return 'Result'}");
                QObject::connect(&widget, &EUI::ETerminal::submitted, &widget, &EUI::ETerminal::clear);
                execute("cleared");
            }
            if (variant == "input-enter")
            {
                referenceInput->setProperty("text", "echo From input");
                widget.input()->setText("echo From input");
                QMetaObject::invokeMethod(referenceInput, "forceActiveFocus");
                widget.input()->setFocus();
                QTest::keyClick(&view, Qt::Key_Return);
                QTest::keyClick(widget.input(), Qt::Key_Return);
            }
            if (variant == "input-resize")
            {
                referenceInput->setProperty("text", "Still here");
                widget.input()->setText("Still here");
                reference->setWidth(241);
                widget.resize(241, height);
            }
            if (variant == "input-timing")
            {
                referenceInput->setProperty("text", "Before");
                widget.input()->setText("Before");
                eval("commandHandler=function(){return input.text}");
                widget.setCommandHandler([&](const QString &) { return widget.input()->text(); });
                execute("timing");
            }
            QTest::qWait(70);
            owner.clearFocus();
            widget.input()->clearFocus();
            referenceInput->setProperty("focus", false);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maximum = 0;
            for (int y = 0; y < 400; ++y)
                for (int x = 0; x < 560; ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            const auto originalEntries = eval("JSON.stringify(entries)").toString();
            const auto actualEntries   = QString::fromUtf8(
                QJsonDocument(QJsonArray::fromVariantList(widget.entries())).toJson(QJsonDocument::Compact));
            const bool state =
                originalReturn == actualReturn &&
                QJsonDocument::fromJson(originalEntries.toUtf8()) == QJsonDocument::fromJson(actualEntries.toUtf8()) &&
                widget.busy() == reference->property("busy").toBool() &&
                widget.input()->text() == referenceInput->property("text").toString() &&
                widget.input()->isEnabled() == referenceInput->property("enabled").toBool() &&
                originalSubmitted.size() == actualSubmitted.size() &&
                originalCompleted.size() == actualCompleted.size();
            const bool matched = state && !different;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", different},
                                       {"maxDelta", maximum},
                                       {"referenceEntries", originalEntries},
                                       {"widgetsEntries", actualEntries},
                                       {"referenceInput", referenceInput->property("text").toString()},
                                       {"widgetsInput", widget.input()->text()},
                                       {"referenceBusy", reference->property("busy").toBool()},
                                       {"widgetsBusy", widget.busy()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](QString name, bool pass)
        {
            qInfo() << name << pass;
            samples.append(QJsonObject{{"case", name}, {"matched", pass}});
            failures += !pass;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            QObject::connect(widget, &EUI::ETerminal::submitted, &owner, [&] { delete safe.data(); });
            widget->execute("help");
            check("submitted-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            QObject::connect(widget, &EUI::ETerminal::completed, &owner, [&] { delete safe.data(); });
            widget->execute("help");
            check("completed-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            widget->setCommandHandler(
                [&](const QString &) -> QVariant
                {
                    delete safe.data();
                    return "Done";
                });
            widget->execute("help");
            check("handler-deletes-owner", !safe);
        }
        {
            EUI::ETerminal widget(&owner);
            std::function<void(const QString &, bool)> complete;
            int count = 0;
            widget.setAsyncCommandHandler([&](const QString &, auto finish) { complete = finish; });
            QObject::connect(&widget, &EUI::ETerminal::completed, &widget, [&] { ++count; });
            widget.execute("pending");
            complete("First", false);
            complete("Second", true);
            check("completion-once", count == 1 && widget.entries().last().toMap().value("output") == "First");
        }
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            std::function<void(const QString &, bool)> complete;
            widget->setAsyncCommandHandler([&](const QString &, auto finish) { complete = finish; });
            widget->execute("pending");
            delete widget;
            complete("Late", false);
            check("late-completion-after-destroy", !safe);
        }
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            widget->input()->setText("Before");
            QObject::connect(widget->input(), &QLineEdit::textChanged, &owner, [&] { delete safe.data(); });
            widget->execute("help");
            check("input-clear-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            TerminalCallback filter;
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::EnabledChange)
                    delete safe.data();
            };
            widget->input()->installEventFilter(&filter);
            widget->execute("help");
            check("disable-input-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::ETerminal(&owner);
            QPointer<EUI::ETerminal> safe(widget);
            std::function<void(const QString &, bool)> complete;
            widget->setAsyncCommandHandler([&](const QString &, auto finish) { complete = finish; });
            widget->execute("pending");
            TerminalCallback filter;
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::EnabledChange)
                    delete safe.data();
            };
            widget->input()->installEventFilter(&filter);
            complete("Done", false);
            check("enable-input-deletes-owner", !safe);
        }
        {
            EUI::ETerminal widget(&owner);
            widget.write("Old");
            EUI::EText *old = nullptr;
            for (auto *line : widget.findChildren<EUI::EText *>())
                if (line->text() == "Old")
                    old = line;
            if (!old)
                qFatal("Old output missing");
            QObject::connect(old, &QObject::destroyed, &widget, [&] { widget.write("Nested"); });
            widget.write("Outer");
            int count = 0;
            for (auto *line : widget.findChildren<EUI::EText *>())
                if (line->text() == "Nested")
                    ++count;
            check("render-reentry", count == 1 && widget.entries().last().toMap().value("output") == "Nested");
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("Terminal %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
