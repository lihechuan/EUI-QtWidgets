#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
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

#include "ECollapse.h"
#include "EContainer.h"
#include "style/ETheme.h"

class CollapseContent : public QWidget
{
public:
    explicit CollapseContent(int height, QWidget *parent) : QWidget(parent), m_height(height) {}
    QSize sizeHint() const override { return QSize(40, m_height); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#6080c0"));
    }

private:
    int m_height;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QUICK_CONTROLS_HOVER_ENABLED", "1");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: collapse_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("default"),
                                       QString("empty"),
                                       QString("open"),
                                       QString("multi"),
                                       QString("left"),
                                       QString("narrow"),
                                       QString("long"),
                                       QString("rich"),
                                       QString("newline"),
                                       QString("disabled"),
                                       QString("item-disabled"),
                                       QString("accordion"),
                                       QString("normalize"),
                                       QString("missing-name"),
                                       QString("title-slot"),
                                       QString("icon-slot"),
                                       QString("content-slot"),
                                       QString("zero-slot"),
                                       QString("fixed-tall"),
                                       QString("toggle"),
                                       QString("click"),
                                       QString("deny"),
                                       QString("allow"),
                                       QString("throw"),
                                       QString("async-allow"),
                                       QString("async-deny"),
                                       QString("async-replace"),
                                       QString("model-replace"),
                                       QString("position-change"),
                                       QString("title-empty"),
                                       QString("title-false"),
                                       QString("title-zero"),
                                       QString("content-false"),
                                       QString("null-name"),
                                       QString("null-entry"),
                                       QString("slot-toggle"),
                                       QString("slot-left"),
                                       QString("slot-theme"),
                                       QString("slot-reset"),
                                       QString("hover"),
                                       QString("pressed"),
                                       QString("keyboard"),
                                       QString("async-pending"),
                                       QString("title-slot-disabled"),
                                       QString("icon-slot-disabled"),
                                       QString("content-slot-disabled")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            QVariantList model{QVariantMap{{"name", "a"}, {"title", "First"}, {"content", "First body"}},
                               QVariantMap{{"name", "b"}, {"title", "Second"}, {"content", "Second body"}},
                               QVariantMap{{"name", "c"}, {"title", "Third"}, {"content", "Third body"}}};
            if (variant == "empty")
                model.clear();
            if (variant == "long" || variant == "narrow")
                model[0] = QVariantMap{
                    {"name", "a"},
                    {"title", "Long title with more text 中文标题"},
                    {"content", "Longwordwithnobreaksandmanycharacters First body 中文内容 second line of the body"}};
            if (variant == "rich")
                model[0] = QVariantMap{
                    {"name", "a"}, {"title", "<b>Rich</b> title"}, {"content", "<b>Bold</b> and <i>italic</i> body"}};
            if (variant == "newline")
                model[0] = QVariantMap{{"name", "a"}, {"title", "First\nSecond"}, {"content", "One\nTwo\nThree"}};
            if (variant == "missing-name")
                model = {QVariantMap{{"title", "First"}, {"content", "Body"}},
                         QVariantMap{{"name", 0}, {"title", "Second"}}};
            if (variant.startsWith("title-") && !variant.startsWith("title-slot"))
            {
                auto entry     = model[0].toMap();
                entry["title"] = variant == "title-empty"   ? QVariant("")
                                 : variant == "title-false" ? QVariant(false)
                                                            : QVariant(0);
                model[0]       = entry;
            }
            if (variant == "content-false")
            {
                auto entry       = model[0].toMap();
                entry["content"] = false;
                model[0]         = entry;
            }
            if (variant == "null-name")
                model = {QVariantMap{{"name", QVariant()}, {"title", "Null"}, {"content", "Body"}}};
            if (variant == "null-entry")
                model = {QVariant(), QVariantMap{{"title", "Second"}}};
            if (variant == "item-disabled")
            {
                auto entry        = model[0].toMap();
                entry["disabled"] = true;
                model[0]          = entry;
            }
            QStringList active = QStringList{"a"};
            if (variant == "default" || variant == "empty" || variant == "toggle" || variant == "click" ||
                variant == "deny" || variant == "allow" || variant == "throw" || variant.startsWith("async"))
                active.clear();
            if (variant == "multi" || variant == "accordion")
                active = QStringList{"a", "c"};
            if (variant == "normalize")
                active = QStringList{"invalid", "a", "a", "b"};
            if (variant == "missing-name" || variant == "null-entry")
                active = QStringList{"0"};
            if (variant == "null-name")
                active = QStringList{"null"};
            const int width      = variant == "narrow" ? 121 : 480;
            const bool accordion = variant == "accordion";
            const bool enabled   = variant != "disabled" && !variant.endsWith("slot-disabled");
            const bool left      = variant == "left";
            QString properties;
            if (variant.startsWith("title-slot"))
                properties += "titleDelegate:Component{Rectangle{color:'#6080c0'}}\n";
            if (variant.startsWith("icon-slot"))
                properties += "iconDelegate:Component{Rectangle{color:'#6080c0'}}\n";
            if (variant.startsWith("content-slot") || variant == "zero-slot" || variant.startsWith("slot-"))
                properties += QString("contentDelegate:Component{Rectangle{implicitHeight:%1;color:'#6080c0'}}\n")
                                  .arg(variant == "zero-slot" ? 0 : 30);
            if (variant == "deny")
                properties += "beforeCollapse:function(){return false}\n";
            if (variant == "allow")
                properties += "beforeCollapse:function(){return true}\n";
            if (variant == "throw")
                properties += "beforeCollapse:function(){throw new Error('test')}\n";
            if (variant.startsWith("async"))
                properties += "property var done:null\nproperty var fail:null\nbeforeCollapse:function(){return "
                              "{then:function(ok,no){done=ok;fail=no}}}\n";
            const auto encoded       = QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact);
            const auto encodedActive = QJsonDocument(QJsonArray::fromStringList(active)).toJson(QJsonDocument::Compact);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15\nimport EUI "
                        "1.0\nRectangle{width:620;height:700;color:ETheme.dark?'#141414':'#ffffff';Component."
                        "onCompleted:ETheme.setDark(%1);ECollapse{objectName:'reference';x:40;y:40;width:%2;enabled:%3;"
                        "accordion:%4;expandIconPosition:'%5';model:%6;activeNames:%7;%8}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(enabled ? "true" : "false",
                         accordion ? "true" : "false",
                         left ? "left" : "right",
                         QString::fromUtf8(encoded),
                         QString::fromUtf8(encodedActive),
                         properties)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(620, 700);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(620, 700);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::ECollapse widget(&owner);
            widget.setEnabled(enabled);
            widget.setAccordion(accordion);
            widget.setModel(model);
            widget.setActiveNames(active);
            widget.setExpandIconPosition(left ? "left" : "right");
            if (variant.startsWith("title-slot"))
                widget.setTitleFactory([](const QVariantMap &, QWidget *parent)
                                       { return new CollapseContent(48, parent); });
            if (variant.startsWith("icon-slot"))
                widget.setIconFactory([](const QVariantMap &, bool, QWidget *parent)
                                      { return new CollapseContent(16, parent); });
            if (variant.startsWith("content-slot") || variant == "zero-slot" || variant.startsWith("slot-"))
                widget.setContentFactory([&](const QVariantMap &, QWidget *parent)
                                         { return new CollapseContent(variant == "zero-slot" ? 0 : 30, parent); });
            if (variant == "deny")
                widget.setBeforeCollapse([](const QString &, bool) { return false; });
            if (variant == "allow")
                widget.setBeforeCollapse([](const QString &, bool) { return true; });
            if (variant == "throw")
                widget.setBeforeCollapse([](const QString &, bool) -> bool { throw 1; });
            std::function<void(bool)> done;
            if (variant.startsWith("async"))
                widget.setBeforeCollapseAsync([&](const QString &, bool, std::function<void(bool)> callback)
                                              { done = callback; });
            widget.setGeometry(40, 40, width, qRound(reference->height()));
            owner.show();
            widget.show();
            QTest::qWait(30);
            QSignalSpy expectedChanged(reference, SIGNAL(changed(QVariant))),
                actualChanged(&widget, &EUI::ECollapse::changed);
            bool expectedResult = true, actualResult = true;
            const auto eval = [&](const QString &code)
            {
                QQmlExpression e(qmlContext(reference), reference, code);
                auto value = e.evaluate();
                if (e.hasError())
                    qFatal("%s", qPrintable(e.error().toString()));
                return value;
            };
            if (variant == "toggle" || variant == "deny" || variant == "allow" || variant == "throw" ||
                variant.startsWith("async"))
            {
                expectedResult = eval("toggle('a')").toBool();
                actualResult   = widget.toggle("a");
                if (variant == "async-replace")
                {
                    eval("model=[{name:'new',title:'New',content:'New body'}]");
                    widget.setModel({QVariantMap{{"name", "new"}, {"title", "New"}, {"content", "New body"}}});
                }
                if (variant.startsWith("async") && variant != "async-pending")
                {
                    eval(variant == "async-deny" ? "fail()" : "done()");
                    done(variant != "async-deny");
                }
            }
            if (variant == "click")
            {
                QTest::mouseClick(&view, Qt::LeftButton, {}, QPoint(200, 65));
                for (auto *button : widget.findChildren<EUI::ETextButton *>())
                    if (!button->isHidden() && button->text() == "First")
                        QTest::mouseClick(button, Qt::LeftButton, {}, QPoint(150, 24));
            }
            if (variant == "model-replace")
            {
                eval("model=[{name:'a',title:'New',content:'New body'}]");
                widget.setModel({QVariantMap{{"name", "a"}, {"title", "New"}, {"content", "New body"}}});
            }
            if (variant == "position-change")
            {
                reference->setProperty("expandIconPosition", "left");
                widget.setExpandIconPosition("left");
            }
            if (variant == "slot-toggle")
            {
                eval("toggle('a');toggle('a')");
                widget.toggle("a");
                widget.toggle("a");
            }
            if (variant == "slot-left")
            {
                reference->setProperty("expandIconPosition", "left");
                widget.setExpandIconPosition("left");
            }
            if (variant == "slot-theme")
            {
                eval("ETheme.setDark(!ETheme.dark)");
                EUI::ETheme::instance()->setDark(!dark);
                auto next = owner.palette();
                next.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(next);
            }
            if (variant == "slot-reset")
            {
                reference->setProperty("contentDelegate", QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                widget.setContentFactory({});
            }
            if (variant == "hover" || variant == "pressed" || variant == "keyboard")
            {
                QQuickItem *heading                    = nullptr;
                std::function<void(QQuickItem *)> find = [&](QQuickItem *node)
                {
                    if (node->property("text").toString() == "First" &&
                        node->metaObject()->indexOfProperty("pressed") >= 0)
                        heading = node;
                    for (auto *child : node->childItems())
                        find(child);
                };
                find(reference);
                EUI::ETextButton *button = nullptr;
                for (auto *child : widget.findChildren<EUI::ETextButton *>())
                    if (child->text() == "First" && !child->isHidden())
                        button = child;
                if (!heading || !button)
                    qFatal("No heading");
                if (variant == "keyboard")
                {
                    heading->forceActiveFocus();
                    QTest::keyClick(&view, Qt::Key_Space);
                    QTest::keyClick(button, Qt::Key_Space);
                }
                else if (variant == "pressed")
                {
                    QTest::mousePress(&view, Qt::LeftButton, {}, QPoint(200, 65));
                    QTest::mousePress(button, Qt::LeftButton, {}, QPoint(150, 24));
                }
                else
                {
                    QTest::mouseMove(&view, QPoint(600, 600));
                    QTest::mouseMove(&view, QPoint(200, 65));
                    QEvent enter(QEvent::Enter);
                    QApplication::sendEvent(button, &enter);
                    button->setAttribute(Qt::WA_UnderMouse, true);
                }
            }
            QTest::qWait(30);
            const int height = variant == "fixed-tall" ? 420 : qRound(reference->height());
            if (variant == "fixed-tall")
                reference->setHeight(height);
            widget.resize(width, height);
            QTest::qWait(20);
            QJsonArray hoverStates;
            std::function<void(QQuickItem *)> matchHover = [&](QQuickItem *node)
            {
                if (node->metaObject()->indexOfProperty("pressed") >= 0 && !node->property("text").toString().isEmpty())
                    for (auto *button : widget.findChildren<EUI::ETextButton *>())
                        if (!button->isHidden() && button->text() == node->property("text").toString())
                        {
                            button->setAttribute(Qt::WA_UnderMouse, node->property("hovered").toBool());
                            hoverStates.append(node->property("hovered").toBool());
                        }
                for (auto *child : node->childItems())
                    matchHover(child);
            };
            matchHover(reference);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            const auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                       actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maximum = 0;
            for (int y = 0; y < 700; ++y)
                for (int x = 0; x < 620; ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            auto expectedNames = eval("JSON.stringify(activeNames)").toString();
            auto actualNames   = QString::fromUtf8(
                QJsonDocument(QJsonArray::fromStringList(widget.activeNames())).toJson(QJsonDocument::Compact));
            const bool geometry = widget.sizeHint().height() == qRound(reference->implicitHeight());
            const bool matched  = !different && geometry &&
                                 eval("JSON.stringify(pendingNames)").toString() ==
                                     QString::fromUtf8(QJsonDocument(QJsonArray::fromStringList(widget.pendingNames()))
                                                           .toJson(QJsonDocument::Compact)) &&
                                 expectedNames == actualNames && expectedResult == actualResult &&
                                 expectedChanged.size() == actualChanged.size();
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"differentPixels", different},
                                       {"maxDelta", maximum},
                                       {"referenceHeight", reference->implicitHeight()},
                                       {"widgetsHeight", widget.sizeHint().height()},
                                       {"referenceNames", expectedNames},
                                       {"widgetsNames", actualNames},
                                       {"referenceSignals", expectedChanged.size()},
                                       {"widgetsSignals", actualChanged.size()},
                                       {"referenceResult", expectedResult},
                                       {"widgetsResult", actualResult},
                                       {"hoverStates", hoverStates}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
            if (variant == "pressed")
            {
                QTest::mouseRelease(&view, Qt::LeftButton, {}, QPoint(600, 600));
                for (auto *button : widget.findChildren<EUI::ETextButton *>())
                    if (button->isDown())
                        QTest::mouseRelease(button, Qt::LeftButton, {}, QPoint(-10, -10));
            }
        }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]).startsWith("guards"))
    {
        const auto check = [&](QString name, bool pass)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", pass}});
            failures += !pass;
            qInfo() << name << pass;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        const QVariantList model{QVariantMap{{"name", "a"}, {"title", "First"}, {"content", "Body"}}};
        const QString kind = QString::fromLocal8Bit(argv[3]);
        if (kind == "guards-persistence" || kind == "guards")
        {
            EUI::ECollapse widget(&owner);
            widget.setModel(model);
            int count = 0;
            QPointer<QWidget> content;
            widget.setContentFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    ++count;
                    content = new CollapseContent(30, parent);
                    content->setProperty("value", 42);
                    return content.data();
                });
            auto first = content;
            widget.toggle("a");
            widget.toggle("a");
            widget.setExpandIconPosition("left");
            check("content-retained",
                  count == 1 && content == first && content && content->property("value").toInt() == 42);
        }
        if (kind == "guards-slots" || kind == "guards")
        {
            EUI::ECollapse widget(&owner);
            widget.setModel(model);
            int titleCount = 0, iconCount = 0, contentCount = 0;
            widget.setTitleFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    ++titleCount;
                    return new CollapseContent(48, parent);
                });
            widget.setIconFactory(
                [&](const QVariantMap &, bool, QWidget *parent)
                {
                    ++iconCount;
                    return new CollapseContent(16, parent);
                });
            widget.setContentFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    ++contentCount;
                    return new CollapseContent(30, parent);
                });
            check("factories-retain-other-slots", titleCount == 1 && iconCount == 1 && contentCount == 1);
        }
        if (kind == "guards-model" || kind == "guards")
        {
            EUI::ECollapse widget(&owner);
            widget.setModel(model);
            bool first = true;
            QPointer<QWidget> rejected;
            widget.setContentFactory(
                [&](const QVariantMap &, QWidget *parent) -> QWidget *
                {
                    if (first)
                    {
                        first = false;
                        widget.setModel({QVariantMap{{"name", "b"}, {"title", "New"}}});
                        rejected = new CollapseContent(30, nullptr);
                        return rejected;
                    }
                    return new CollapseContent(30, parent);
                });
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("factory-replaces-model",
                  !rejected && widget.toggle("b") && widget.activeNames() == QStringList{"b"});
        }
        if (kind == "guards-async" || kind == "guards")
        {
            auto *widget = new EUI::ECollapse(&owner);
            widget->setModel(model);
            QPointer<EUI::ECollapse> safe(widget);
            widget->setBeforeCollapseAsync(
                [&](const QString &, bool, std::function<void(bool)>)
                {
                    delete safe.data();
                    throw 1;
                });
            widget->toggle("a");
            check("async-throw-deletes-owner", !safe);
        }
        if (kind == "guards-expanded" || kind == "guards")
        {
            auto *widget = new EUI::ECollapse(&owner);
            widget->setModel(model);
            QPointer<EUI::ECollapse> safe(widget);
            QWidget *icon = nullptr;
            widget->setIconFactory(
                [&](const QVariantMap &, bool, QWidget *parent)
                {
                    icon = new CollapseContent(16, parent);
                    return icon;
                });
            class Watch : public QObject
            {
            public:
                std::function<void()> callback;
                bool eventFilter(QObject *, QEvent *event) override
                {
                    if (event->type() == QEvent::DynamicPropertyChange)
                        callback();
                    return false;
                }
            } watcher;
            watcher.callback = [&] { delete safe.data(); };
            icon->installEventFilter(&watcher);
            widget->toggle("a");
            check("expanded-property-deletes-owner", !safe);
        }
        if (kind == "guards-changed" || kind == "guards")
        {
            auto *widget = new EUI::ECollapse(&owner);
            widget->setModel(model);
            QPointer<EUI::ECollapse> safe(widget);
            QObject::connect(widget, &EUI::ECollapse::changed, &owner, [&] { delete safe.data(); });
            widget->toggle("a");
            check("changed-deletes-owner", !safe);
        }
        if (kind == "guards-add-panel" || kind == "guards")
        {
            EUI::ECollapse widget(&owner);
            widget.addPanel("Invalid", &owner);
            check("ancestor-panel-rejected", widget.sizeHint().height() == 1 && widget.parentWidget() == &owner);
        }
        if (kind == "guards-alias" || kind == "guards")
        {
            EUI::ECollapse widget(&owner);
            widget.setModel(model);
            QPointer<QWidget> title;
            widget.setTitleFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    title = new CollapseContent(48, parent);
                    return title.data();
                });
            widget.setIconFactory([&](const QVariantMap &, bool, QWidget *) { return title.data(); });
            check("factory-alias-rejected", title && title->height() == 48);
        }
        if (kind == "guards-delete" || kind == "guards")
        {
            auto *widget = new EUI::ECollapse(&owner);
            widget->setModel(model);
            QPointer<EUI::ECollapse> safe(widget);
            widget->setBeforeCollapse(
                [&](const QString &, bool)
                {
                    delete safe.data();
                    return true;
                });
            widget->toggle("a");
            check("guard-deletes-owner", !safe);
        }
        if (kind == "guards-factory" || kind == "guards")
        {
            auto *widget = new EUI::ECollapse(&owner);
            widget->setModel(model);
            QPointer<EUI::ECollapse> safe(widget);
            widget->setContentFactory(
                [&](const QVariantMap &, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    return nullptr;
                });
            check("factory-deletes-owner", !safe);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}, {"total", samples.size()}}).toJson());
    qInfo("Collapse %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
