#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QKeyEvent>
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
#include <QQmlListReference>
#include <QQuickItemGrabResult>

#include "EClip.h"
#include "ELink.h"
#include "EInplace.h"
#include "EContainer.h"
#include "ETextButton.h"
#include "style/ETheme.h"

class InplaceContent : public QWidget
{
public:
    explicit InplaceContent(QSize size, QWidget *parent = nullptr) : QWidget(parent), m_size(size)
    {
        setFocusPolicy(Qt::StrongFocus);
    }
    QSize sizeHint() const override { return m_size; }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#6080c0"));
    }
    void keyPressEvent(QKeyEvent *event) override
    {
        if (property("consumeEscape").toBool() && event->key() == Qt::Key_Escape)
            event->accept();
        else
            QWidget::keyPressEvent(event);
    }

private:
    QSize m_size;
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: inplace_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("default"),
                                       QString("empty"),
                                       QString("long"),
                                       QString("rich"),
                                       QString("active"),
                                       QString("active-wide"),
                                       QString("active-tall"),
                                       QString("active-short"),
                                       QString("nonclosable"),
                                       QString("editor-zero"),
                                       QString("editor-tall"),
                                       QString("display-slot"),
                                       QString("display-slot-active"),
                                       QString("open-repeat"),
                                       QString("close"),
                                       QString("escape"),
                                       QString("button"),
                                       QString("display-click"),
                                       QString("closable-change"),
                                       QString("factory-change"),
                                       QString("disabled"),
                                       QString("disabled-open"),
                                       QString("escape-consumed"),
                                       QString("right-click"),
                                       QString("display-reset"),
                                       QString("no-editor"),
                                       QString("no-editor-nonclosable"),
                                       QString("factory-clear"),
                                       QString("disabled-active"),QString("clipped")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const QString text     = variant == "empty"  ? ""
                                     : variant == "long" ? "A long display text 中文内容"
                                     : variant == "rich" ? "<b>Editable</b> text"
                                                         : "Click to edit";
            const bool displaySlot = variant.startsWith("display-slot") || variant == "display-click" ||
                                     variant == "right-click" || variant == "display-reset";
            const bool active = variant.startsWith("active") || variant == "nonclosable" ||
                                variant.startsWith("editor-") || variant == "display-slot-active" ||
                                variant == "close" || variant.startsWith("escape") || variant == "button" ||
                                variant == "closable-change" || variant == "factory-change" ||
                                variant.startsWith("no-editor") || variant == "factory-clear" || variant == "clipped";
            const int editorHeight = variant == "editor-zero" ? 0 : variant == "editor-tall" ? 60 : 30;
            QString properties;
            if (displaySlot)
                properties +=
                    "displayComponent:Component{Rectangle{implicitWidth:90;implicitHeight:24;color:'#6080c0'}}\n";
            const auto encoded = QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact);
            properties +=
                QString("text:(%1)[0];closable:%2;editor:Component{Rectangle{objectName:'editor';implicitWidth:80;"
                        "implicitHeight:%3;color:'#6080c0';%4}}")
                    .arg(QString::fromUtf8(encoded),
                         variant == "nonclosable" || variant == "no-editor-nonclosable" ? "false" : "true")
                    .arg(editorHeight)
                    .arg(variant == "escape-consumed" ? "Keys.onEscapePressed:function(event){event.accepted=true}"
                                                      : "");
            if (variant.startsWith("no-editor"))
                properties = properties.left(properties.indexOf("editor:Component"));
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString(
                    "import QtQuick 2.15\nimport EUI "
                    "1.0\nRectangle{width:620;height:260;color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:"
                    "ETheme.setDark(%1);Component{id:newEditor;Rectangle{objectName:'editor';implicitWidth:100;"
                    "implicitHeight:42;color:'#6080c0'}}EInplace{objectName:'reference';x:40;y:40;enabled:%2;%3}}")
                    .arg(dark ? "true" : "false", variant.startsWith("disabled") ? "false" : "true", properties)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(620, 260);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(620, 260);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EInplace widget(&owner);
            widget.setText(text);
            widget.setClosable(variant != "nonclosable" && variant != "no-editor-nonclosable");
            widget.setEnabled(!variant.startsWith("disabled"));
            if (!variant.startsWith("no-editor"))
                widget.setEditorFactory(
                    [&](QWidget *parent)
                    {
                        auto *editor = new InplaceContent(QSize(80, editorHeight), parent);
                        editor->setProperty("consumeEscape", variant == "escape-consumed");
                        return editor;
                    });
            if (displaySlot)
                widget.setDisplayWidget(new InplaceContent(QSize(90, 24)));
            widget.setGeometry(40, 40, qRound(reference->width()), qRound(reference->height()));
            owner.show();
            widget.show();
            QApplication::setActiveWindow(&owner);
            const auto eval = [&](QString code)
            {
                QQmlExpression e(qmlContext(reference), reference, code);
                auto result = e.evaluate();
                if (e.hasError())
                    qFatal("%s", qPrintable(e.error().toString()));
                return result;
            };
            QSignalSpy originalOpened(reference, SIGNAL(opened())), originalClosed(reference, SIGNAL(closed())),
                actualOpened(&widget, &EUI::EInplace::opened), actualClosed(&widget, &EUI::EInplace::closed);
            bool expectedResult = true, actualResult = true;
            if (variant == "disabled-active")
            {
                reference->setProperty("active", true);
                widget.setActive(true);
            }
            if (active || variant == "open-repeat" || variant == "disabled-open")
            {
                expectedResult = eval("open()").toBool();
                actualResult   = widget.open();
            }
            if (variant == "open-repeat")
            {
                expectedResult = eval("open()").toBool();
                actualResult   = widget.open();
            }
            if (variant == "closable-change")
            {
                reference->setProperty("closable", false);
                widget.setClosable(false);
            }
            if (variant == "factory-clear")
            {
                reference->setProperty("editor", QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                widget.setEditorFactory({});
            }
            if (variant == "factory-change")
            {
                eval("editor=newEditor");
                widget.setEditorFactory([](QWidget *parent) { return new InplaceContent(QSize(100, 42), parent); });
            }
            QTest::qWait(30);
            int width = qRound(reference->width()), height = qRound(reference->height());
            if (variant == "active-wide")
                width = 200;
            if (variant == "active-tall")
                height = 80;
            if (variant == "active-short" || variant == "clipped")
                height = 20;
            reference->setWidth(width);
            reference->setHeight(height);
            widget.resize(width, height);
            QTest::qWait(10);
            if (variant == "close")
            {
                expectedResult = eval("close()").toBool();
                actualResult   = widget.close();
            }
            if (variant.startsWith("escape"))
            {
                auto *editor = qvariant_cast<QQuickItem *>(reference->property("item"));
                if (!editor)
                    qFatal("No editor");
                editor->forceActiveFocus();
                QTest::keyClick(&view, Qt::Key_Escape);
                QTest::keyClick(widget.item(), Qt::Key_Escape);
            }
            if (variant == "button" || variant == "display-click")
            {
                if (variant == "display-click")
                {
                    QTest::mouseClick(&view, Qt::LeftButton, {}, QPoint(60, 50));
                    for (auto *child : widget.findChildren<QWidget *>())
                        if (dynamic_cast<InplaceContent *>(child) && child->isVisible())
                            QTest::mouseClick(child, Qt::LeftButton);
                }
                else
                {
                    QTest::mouseClick(&view, Qt::LeftButton, {}, QPoint(40 + width - 16, 50));
                    for (auto *button : widget.findChildren<EUI::ETextButton *>())
                        if (button->iconSource())
                            QTest::mouseClick(button, Qt::LeftButton);
                }
            }
            if (variant == "right-click")
            {
                QTest::mouseClick(&view, Qt::RightButton, {}, QPoint(60, 50));
                for (auto *child : widget.findChildren<QWidget *>())
                    if (dynamic_cast<InplaceContent *>(child) && child->isVisible())
                        QTest::mouseClick(child, Qt::RightButton);
            }
            if (variant == "display-reset")
            {
                reference->setProperty("displayComponent", QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                widget.setDisplayWidget(nullptr);
            }
            QTest::qWait(30);
            if (variant != "active-wide" && variant != "active-tall" && variant != "active-short" && variant != "clipped")
            {
                reference->resetWidth();
                reference->resetHeight();
                widget.resize(qRound(reference->width()), qRound(reference->height()));
            }
            if (variant == "clipped")
            {
                QQmlComponent clipping(view.engine());
                clipping.setData("import EUI 1.0\nimport QtQuick 2.15\nEClip{}", QUrl());
                auto *clipper = qobject_cast<QQuickItem *>(clipping.create());
                if (!clipper)
                    qFatal("Cannot create EClip reference");
                clipper->setParent(view.contentItem());
                clipper->setParentItem(view.contentItem());
                clipper->setPosition(QPointF(40, 40));
                clipper->setSize(reference->size());
                QQmlListReference content(clipper, "content");
                if (!content.append(reference))
                    qFatal("Cannot append EClip content");
                reference->setPosition({});
                auto *panel = new EUI::EClip(&owner);
                delete panel->contentLayout();
                panel->setGeometry(widget.geometry());
                widget.setParent(panel);
                widget.move(0, 0);
                panel->show();
                widget.show();
                bool clipReady = false;
                for (int attempt = 0; attempt < 200 && !clipReady; ++attempt)
                {
                    QTest::qWait(10);
                    for (auto *object : clipper->findChildren<QObject *>())
                        if (object->metaObject()->indexOfProperty("blurRadius") >= 0 &&
                            object->property("ready").toBool())
                            clipReady = true;
                }
                if (!clipReady)
                    qFatal("EClip reference not ready");
            }
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maximum = 0;
            for (int y = 0; y < 260; ++y)
                for (int x = 0; x < 620; ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            bool matched =
                !different &&
                widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                widget.active() == reference->property("active").toBool() &&
                actualOpened.size() == originalOpened.size() && actualClosed.size() == originalClosed.size() &&
                expectedResult == actualResult;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"differentPixels", different},
                                       {"maxDelta", maximum},
                                       {"referenceWidth", reference->implicitWidth()},
                                       {"widgetsWidth", widget.sizeHint().width()},
                                       {"referenceHeight", reference->implicitHeight()},
                                       {"widgetsHeight", widget.sizeHint().height()},
                                       {"referenceActive", reference->property("active").toBool()},
                                       {"widgetsActive", widget.active()},
                                       {"referenceOpened", originalOpened.size()},
                                       {"widgetsOpened", actualOpened.size()},
                                       {"referenceClosed", originalClosed.size()},
                                       {"widgetsClosed", actualClosed.size()},
                                       {"referenceResult", expectedResult},
                                       {"widgetsResult", actualResult}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "buttons")
        for (bool dark : {false, true})
            for (bool enabled : {false, true})
                for (int size : {0, 1, 2})
                    for (const QString &type : {QString("EButton"), QString("ETextButton"), QString("ELink")})
                        for (const QString &text : {QString("<b>Bold</b> text"),
                                                    QString("<i>Italic text</i>"),
                                                    QString("<font color='#e06050'>Color</font>")})
                        {
                            EUI::ETheme::instance()->setDark(dark);
                            QString name = QString("button-%1-%2-%3-%4-%5")
                                               .arg(dark)
                                               .arg(enabled)
                                               .arg(size)
                                               .arg(type)
                                               .arg(samples.size());
                            const auto encoded = QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact);
                            QQuickView view;
                            view.setFlag(Qt::Tool);
                            view.setFlag(Qt::WindowDoesNotAcceptFocus);
                            view.setOpacity(0);
                            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                            QQmlComponent component(view.engine());
                            component.setData(
                                QString("import QtQuick 2.15;import EUI "
                                        "1.0;Rectangle{width:320;height:140;color:ETheme.dark?'#141414':'#ffffff';"
                                        "Component.onCompleted:ETheme.setDark(%1);%2{objectName:'reference';x:40;y:40;"
                                        "text:(%3)[0];size:%4;styleType:1;enabled:%5;%6}}")
                                    .arg(dark ? "true" : "false", type, QString::fromUtf8(encoded))
                                    .arg(size)
                                    .arg(enabled ? "true" : "false", type == "ELink" ? "underline:false;" : "")
                                    .toUtf8(),
                                QUrl());
                            auto *root = component.create();
                            if (!root)
                                qFatal("%s", qPrintable(component.errorString()));
                            view.setContent(QUrl(), &component, root);
                            view.resize(320, 140);
                            view.show();
                            auto *reference = root->findChild<QQuickItem *>("reference");
                            EUI::EContainer owner;
                            delete owner.contentLayout();
                            owner.setAttribute(Qt::WA_DontShowOnScreen);
                            owner.setAutoFillBackground(true);
                            owner.resize(320, 140);
                            auto palette = owner.palette();
                            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                            owner.setPalette(palette);
                            EUI::EButton *widget = type == "EButton" ? new EUI::EButton(&owner)
                                                   : type == "ETextButton"
                                                       ? static_cast<EUI::EButton *>(new EUI::ETextButton(&owner))
                                                       : new EUI::ELink(&owner);
                            widget->setText(text);
                            widget->setSize(EUI::ESize(size));
                            widget->setStyleType(EUI::EStyle::Primary);
                            widget->setEnabled(enabled);
                            if (auto *link = qobject_cast<EUI::ELink *>(widget))
                                link->setUnderline(false);
                            widget->setGeometry(40, 40, qRound(reference->width()), qRound(reference->height()));
                            owner.show();
                            widget->show();
                            QTest::qWait(30);
                            auto capture = view.contentItem()->grabToImage();
                            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                            if (capture->image().isNull() && !ready.wait(1000))
                                qFatal("Capture timed out");
                            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                            int different = 0;
                            for (int y = 0; y < 140; ++y)
                                for (int x = 0; x < 320; ++x)
                                {
                                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                                    different += qMax(qAbs(a.red() - b.red()),
                                                      qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))) > 1;
                                }
                            bool matched =
                                !different && widget->sizeHint() == QSize(qRound(reference->implicitWidth()),
                                                                          qRound(reference->implicitHeight()));
                            failures += !matched;
                            samples.append(QJsonObject{{"case", name},
                                                       {"matched", matched},
                                                       {"differentPixels", different},
                                                       {"referenceWidth", reference->implicitWidth()},
                                                       {"widgetsWidth", widget->sizeHint().width()}});
                            original.save(output.filePath(name + "-reference.png"));
                            actual.save(output.filePath(name + "-widgets.png"));
                        }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](QString name, bool pass)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", pass}});
            failures += !pass;
            qInfo() << name << pass;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        {
            auto *widget = new EUI::EInplace(&owner);
            QPointer<EUI::EInplace> safe(widget);
            QPointer<QWidget> cancelled;
            widget->setEditorFactory(
                [&](QWidget *) -> QWidget *
                {
                    delete safe.data();
                    cancelled = new InplaceContent(QSize(80, 30));
                    return cancelled;
                });
            widget->open();
            check("factory-deletes-owner", !safe && !cancelled);
        }
        {
            auto *widget = new EUI::EInplace(&owner);
            QPointer<EUI::EInplace> safe(widget);
            widget->setEditorFactory([](QWidget *parent) { return new InplaceContent(QSize(80, 30), parent); });
            QObject::connect(widget, &EUI::EInplace::opened, &owner, [&] { delete safe.data(); });
            widget->open();
            check("opened-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::EInplace(&owner);
            QPointer<EUI::EInplace> safe(widget);
            widget->setEditorFactory([](QWidget *parent) { return new InplaceContent(QSize(80, 30), parent); });
            widget->open();
            QObject::connect(widget, &EUI::EInplace::closed, &owner, [&] { delete safe.data(); });
            widget->close();
            check("closed-deletes-owner", !safe);
        }
        {
            EUI::EInplace widget(&owner);
            auto *first = new InplaceContent(QSize(90, 24));
            widget.setDisplayWidget(first);
            QPointer<QWidget> nested;
            bool entered = false;
            QObject::connect(first,
                             &QObject::destroyed,
                             &owner,
                             [&]
                             {
                                 if (!entered)
                                 {
                                     entered = true;
                                     nested  = new InplaceContent(QSize(100, 24));
                                     widget.setDisplayWidget(nested);
                                 }
                             });
            widget.setDisplayWidget(new InplaceContent(QSize(80, 24)));
            check("display-replacement-reentry", entered && nested && nested->parentWidget() == &widget);
        }
        {
            EUI::EInplace widget(&owner);
            bool first = true;
            QPointer<QWidget> cancelled;
            widget.setEditorFactory(
                [&](QWidget *) -> QWidget *
                {
                    if (first)
                    {
                        first = false;
                        widget.setEditorFactory([](QWidget *parent)
                                                { return new InplaceContent(QSize(100, 42), parent); });
                        cancelled = new InplaceContent(QSize(80, 30));
                        return cancelled;
                    }
                    return nullptr;
                });
            widget.open();
            check("factory-replaces-itself",
                  !cancelled && widget.item() && widget.item()->sizeHint() == QSize(100, 42));
            widget.close();
            widget.setEditorFactory([&](QWidget *) { return &owner; });
            check("ancestor-editor-rejected", !widget.open() && widget.parentWidget() == &owner);
        }
        {
            EUI::EInplace widget(&owner);
            auto *content = new InplaceContent(QSize(90, 24));
            widget.setDisplayWidget(content);
            delete content;
            widget.setText("After");
            widget.setDisplayWidget(&owner);
            check("external-display-deleted", widget.parentWidget() == &owner);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("Inplace %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
