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

#include "EClip.h"
#include "EDeferred.h"
#include "EContainer.h"
#include "style/ETheme.h"

class DeferredContent : public QWidget
{
public:
    explicit DeferredContent(QSize size = QSize(80, 30), QWidget *parent = nullptr) : QWidget(parent), m_size(size) {}
    mutable std::function<void()> measured;
    QSize sizeHint() const override
    {
        const auto size=m_size;
        const auto callback=measured;
        if(callback)callback();
        return size;
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#6080c0"));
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
        qFatal("Usage: deferred_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("inside"),
                                       QString("outside"),
                                       QString("edge"),
                                       QString("margin"),
                                       QString("negative-margin"),
                                       QString("hidden"),
                                       QString("zero-width"),
                                       QString("zero-height"),
                                       QString("async"),
                                       QString("once-out"),
                                       QString("repeat-out"),
                                       QString("repeat-in"),
                                       QString("reset"),
                                       QString("update-twice"),
                                       QString("plain-parent"),
                                       QString("viewport-parent"),
                                       QString("no-content"),
                                       QString("factory-change"),
                                       QString("disabled"),
                                       QString("resize"),
                                       QString("explicit-active"),
                                       QString("placeholder"),
                                       QString("clip-parent"),
                                       QString("margin-edge"),
                                       QString("partial-out"),
                                       QString("viewport-change"),
                                       QString("viewport-ancestor-enter"),
                                       QString("viewport-ancestor-exit"),
                                       QString("once-change"),
                                       QString("zero-placeholder"),
                                       QString("parent-resize")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const bool plain = variant == "plain-parent" || variant == "viewport-parent" || variant == "clip-parent" ||
                               variant == "viewport-change" || variant == "parent-resize";
            const bool moveViewport = variant.startsWith("viewport-ancestor-");
            const bool once         = !variant.startsWith("repeat") && !moveViewport;
            const bool content = variant != "no-content";
            const int width = variant == "zero-width" ? 0 : 100, height = variant == "zero-height"   ? 0
                                                                          : variant == "placeholder" ? 150
                                                                                                     : 120;
            const int x      = variant == "outside" || variant == "placeholder" ? 500
                               : variant == "margin-edge"                       ? 430
                               : variant == "partial-out"                       ? -50
                               : variant == "edge"                              ? 400
                               : variant == "margin"                            ? 410
                               : variant == "negative-margin"                   ? 0
                               : plain                                          ? 120
                                                                                : 20;
            const int y      = 20;
            const int margin = variant == "margin" || variant == "margin-edge" ? 30
                               : variant == "negative-margin"                  ? -30
                                                                               : 0;
            QString properties =
                content ? "content:Component{Rectangle{implicitWidth:80;implicitHeight:30;color:'#6080c0'}}" : "";
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            const auto viewport = moveViewport ? "sibling" : variant == "viewport-parent" ? "panel" : "null";
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15\nimport EUI "
                        "1.0\nRectangle{id:host;width:400;height:300;color:ETheme.dark?'#141414':'#ffffff';Component."
                        "onCompleted:ETheme.setDark(%1);Component{id:newContent;Rectangle{implicitWidth:100;"
                        "implicitHeight:55;color:'#6080c0'}}Item{id:group;x:%16;Item{id:sibling;width:120;height:180}}"
                        "Item{id:panel;x:0;y:0;width:%2;height:%3;clip:%15;"
                        "EDeferred{objectName:'reference';x:%4;y:%5;width:%6;height:%7;once:%8;asynchronous:%9;visible:"
                        "%10;enabled:%11;margin:%12;placeholderHeight:150;viewport:%13;%14}}}")
                    .arg(dark ? "true" : "false")
                    .arg(plain ? 100 : 400)
                    .arg(plain ? 100 : 300)
                    .arg(x)
                    .arg(y)
                    .arg(width)
                    .arg(height)
                    .arg(once ? "true" : "false",
                         variant == "async" ? "true" : "false",
                         variant == "hidden" ? "false" : "true",
                         variant == "disabled" ? "false" : "true")
                    .arg(margin)
                    .arg(viewport, properties)
                    .arg(variant == "clip-parent" ? "true" : "false")
                    .arg(variant == "viewport-ancestor-enter" ? 200 : 0)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(400, 300);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(400, 300);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EContainer *panel = variant == "clip-parent" ? new EUI::EClip(&owner) : new EUI::EContainer(&owner);
            delete panel->contentLayout();
            panel->setGeometry(0, 0, plain ? 100 : 400, plain ? 100 : 300);
            QWidget group(&owner);
            QWidget sibling(&group);
            group.setGeometry(variant == "viewport-ancestor-enter" ? 200 : 0, 0, 120, 180);
            sibling.setGeometry(group.rect());
            EUI::EDeferred widget(panel);
            widget.setPlaceholderHeight(150);
            widget.setOnce(once);
            widget.setMargin(margin);
            widget.setAsynchronous(variant == "async");
            widget.setEnabled(variant != "disabled");
            widget.setGeometry(x, y, width, height);
            if (content)
                widget.setFactory([] { return new DeferredContent; });
            if (variant == "viewport-parent")
                widget.setViewport(panel);
            if (moveViewport)
                widget.setViewport(&sibling);
            owner.show();
            panel->show();
            widget.setVisible(variant != "hidden");
            QTest::qWait(60);
            const auto eval = [&](QString code)
            {
                QQmlExpression e(qmlContext(reference), reference, code);
                auto result = e.evaluate();
                if (e.hasError())
                    qFatal("%s", qPrintable(e.error().toString()));
                return result;
            };
            QSignalSpy originalEntered(reference, SIGNAL(entered())), originalExited(reference, SIGNAL(exited())),
                originalLoaded(reference, SIGNAL(loaded())), actualEntered(&widget, &EUI::EDeferred::entered),
                actualExited(&widget, &EUI::EDeferred::exited), actualLoaded(&widget, &EUI::EDeferred::contentLoaded);
            if (variant == "once-out" || variant == "repeat-out" || variant == "repeat-in")
            {
                reference->setX(500);
                widget.move(500, y);
                QTest::qWait(30);
                if (variant == "repeat-in")
                {
                    reference->setX(20);
                    widget.move(20, y);
                }
            }
            if (variant == "reset")
            {
                eval("reset()");
                widget.reset();
            }
            if (variant == "update-twice")
            {
                eval("updateActivation();updateActivation()");
                widget.updateActivation();
                widget.updateActivation();
            }
            if (variant == "factory-change")
            {
                eval("content=newContent");
                widget.setFactory([] { return new DeferredContent(QSize(100, 55)); });
            }
            if (variant == "resize")
            {
                reference->setWidth(61);
                widget.resize(61, height);
            }
            if (variant == "explicit-active")
            {
                reference->setProperty("activated", true);
                widget.setActivated(true);
            }
            if (variant == "viewport-change")
            {
                eval("viewport=parent");
                widget.setViewport(panel);
            }
            if (moveViewport)
            {
                const int left = variant == "viewport-ancestor-enter" ? 0 : 200;
                eval(QString("group.x=%1").arg(left));
                group.move(left, 0);
            }
            if (variant == "once-change")
            {
                reference->setX(500);
                widget.move(500, y);
                QTest::qWait(30);
                reference->setProperty("once", false);
                widget.setOnce(false);
            }
            if (variant == "zero-placeholder")
            {
                reference->setX(500);
                widget.move(500, y);
                reference->setProperty("activated", false);
                widget.setActivated(false);
                reference->setProperty("placeholderHeight", 0);
                widget.setPlaceholderHeight(0);
            }
            if (variant == "parent-resize")
            {
                reference->parentItem()->setWidth(250);
                panel->resize(250, 100);
            }
            QTest::qWait(50);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maximum = 0;
            for (int py = 0; py < 300; ++py)
                for (int px = 0; px < 400; ++px)
                {
                    auto a = original.pixelColor(px, py), b = actual.pixelColor(px, py);
                    int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            const bool matched =
                !different && widget.activated() == reference->property("activated").toBool() &&
                widget.inViewport() == reference->property("inViewport").toBool() &&
                int(widget.status()) == reference->property("status").toInt() &&
                widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                originalEntered.size() == actualEntered.size() && originalExited.size() == actualExited.size() &&
                originalLoaded.size() == actualLoaded.size();
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"differentPixels", different},
                                       {"maxDelta", maximum},
                                       {"referenceActive", reference->property("activated").toBool()},
                                       {"widgetsActive", widget.activated()},
                                       {"referenceInside", reference->property("inViewport").toBool()},
                                       {"widgetsInside", widget.inViewport()},
                                       {"referenceStatus", reference->property("status").toInt()},
                                       {"widgetsStatus", int(widget.status())},
                                       {"referenceWidth", reference->implicitWidth()},
                                       {"widgetsWidth", widget.sizeHint().width()},
                                       {"referenceHeight", reference->implicitHeight()},
                                       {"widgetsHeight", widget.sizeHint().height()},
                                       {"referenceEntered", originalEntered.size()},
                                       {"widgetsEntered", actualEntered.size()},
                                       {"referenceExited", originalExited.size()},
                                       {"widgetsExited", actualExited.size()},
                                       {"referenceLoaded", originalLoaded.size()},
                                       {"widgetsLoaded", actualLoaded.size()}});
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
            auto *widget = new EUI::EDeferred(&owner);
            QPointer<EUI::EDeferred> safe(widget);
            QPointer<QWidget> cancelled;
            widget->setFactory(
                [&]() -> QWidget *
                {
                    delete safe.data();
                    cancelled = new DeferredContent;
                    return cancelled;
                });
            widget->setActivated(true);
            check("factory-deletes-owner", !safe && !cancelled);
        }
        {
            auto *widget = new EUI::EDeferred(&owner);
            QPointer<EUI::EDeferred> safe(widget);
            widget->setFactory([] { return new DeferredContent; });
            QObject::connect(widget,
                             &EUI::EDeferred::statusChanged,
                             &owner,
                             [&](EUI::EDeferred::Status status)
                             {
                                 if (status == EUI::EDeferred::Loading)
                                     delete safe.data();
                             });
            widget->setActivated(true);
            check("loading-notification-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::EDeferred(&owner);
            QPointer<EUI::EDeferred> safe(widget);
            widget->setFactory([] { return new DeferredContent; });
            QObject::connect(widget, &EUI::EDeferred::contentLoaded, &owner, [&] { delete safe.data(); });
            widget->setActivated(true);
            check("loaded-notification-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::EDeferred(&owner);
            QPointer<EUI::EDeferred> safe(widget);
            widget->setFactory([] { return new DeferredContent; });
            widget->setActivated(true);
            QObject::connect(widget->item(), &QObject::destroyed, &owner, [&] { delete safe.data(); });
            widget->setActivated(false);
            check("destroy-content-deletes-owner", !safe);
        }
        {
            EUI::EDeferred widget(&owner);
            widget.setFactory([] { return new DeferredContent; });
            widget.setActivated(true);
            bool reentered = false;
            QObject::connect(widget.item(),
                             &QObject::destroyed,
                             &owner,
                             [&]
                             {
                                 if (!reentered)
                                 {
                                     reentered = true;
                                     widget.setActivated(true);
                                 }
                             });
            widget.setActivated(false);
            check("destroy-content-reactivates",
                  reentered && widget.activated() && widget.item() && widget.status() == EUI::EDeferred::Ready);
        }
        {
            EUI::EDeferred widget(&owner);
            QPointer<QWidget> cancelled;
            widget.setFactory(
                [&]() -> QWidget *
                {
                    widget.setActivated(false);
                    cancelled = new DeferredContent;
                    return cancelled;
                });
            widget.setActivated(true);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("factory-cancels-creation", !cancelled && !widget.activated() && !widget.item());
            widget.setFactory([&] { return &owner; });
            widget.setActivated(true);
            check("ancestor-rejected", widget.status() == EUI::EDeferred::Error && widget.parentWidget() == &owner);
        }
        {
            auto *widget = new EUI::EDeferred(&owner);
            QPointer<EUI::EDeferred> safe(widget);
            DeferredContent *content = nullptr;
            widget->setFactory(
                [&]
                {
                    content = new DeferredContent;
                    return content;
                });
            widget->setActivated(true);
            content->measured = [&] { delete safe.data(); };
            QEvent request(QEvent::LayoutRequest);
            QApplication::sendEvent(widget, &request);
            check("measurement-deletes-owner", !safe);
        }
        {
            EUI::EDeferred widget(&owner);
            int count = 0;
            widget.setAsynchronous(true);
            widget.setFactory(
                [&]
                {
                    ++count;
                    return new DeferredContent;
                });
            widget.setActivated(true);
            widget.setActivated(false);
            QCoreApplication::processEvents();
            check("async-cancelled-before-factory", count == 0 && !widget.item());
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("Deferred %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
