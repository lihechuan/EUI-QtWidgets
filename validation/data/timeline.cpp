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

#include "EText.h"
#include "EIcons.h"
#include "ETimeline.h"
#include "EContainer.h"
#include "style/ETheme.h"

class TimelineContent : public QWidget
{
public:
    explicit TimelineContent(QSize size, QWidget *parent) : QWidget(parent), m_size(size) {}
    mutable std::function<void()> measured;
    QSize sizeHint() const override {const auto size=m_size;const auto callback=measured;if(callback)callback();return size;}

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
        qFatal("Usage: timeline_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("default"),
                                       QString("end"),
                                       QString("alternate"),
                                       QString("alternate-reverse"),
                                       QString("reverse"),
                                       QString("large"),
                                       QString("center"),
                                       QString("hollow"),
                                       QString("top"),
                                       QString("hide"),
                                       QString("rich"),
                                       QString("newline"),
                                       QString("long"),
                                       QString("narrow"),
                                       QString("odd"),
                                       QString("empty"),
                                       QString("null"),
                                       QString("false"),
                                       QString("empty-text"),
                                       QString("timestamp-multiline"),
                                       QString("timestamp-rich"),
                                       QString("font"),
                                       QString("disabled"),
                                       QString("content-slot"),
                                       QString("dot-slot"),
                                       QString("zero-content"),
                                       QString("zero-dot"),
                                       QString("slot-mode"),
                                       QString("slot-reverse"),
                                       QString("slot-theme"),
                                       QString("slot-resize"),
                                       QString("content-reset"),
                                       QString("dot-reset"),
                                       QString("model-replace"),
                                       QString("icon"),
                                       QString("large-hollow"),
                                       QString("center-long"),
                                       QString("alternate-rich"),
                                       QString("alternate-top"),
                                       QString("dot-center"),
                                       QString("dot-alternate"),
                                       QString("slot-dynamic")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            QVariantList model{QVariantMap{{"content", "First event"}, {"timestamp", "2026-11-06"}},
                               QVariantMap{{"content", "Second event"}, {"timestamp", "10:20"}},
                               QVariantMap{{"content", "Third event"}, {"timestamp", "Done"}}};
            if (variant == "empty")
                model.clear();
            if (variant == "null")
                model = {QVariant(), QVariantMap{{"content", "Second"}}};
            if (variant == "false")
                model = {QVariantMap{{"content", false}, {"timestamp", 0}},
                         QVariantMap{{"content", 0}, {"timestamp", false}}};
            for (int i = 0; i < model.size(); ++i)
            {
                auto entry = model[i].toMap();
                if ((variant == "large" || variant == "large-hollow"))
                    entry["size"] = "large";
                if ((variant == "center" || variant == "center-long" || variant == "dot-center"))
                    entry["center"] = true;
                if ((variant == "hollow" || variant == "large-hollow"))
                    entry["hollow"] = true;
                if ((variant == "top" || variant == "alternate-top"))
                    entry["placement"] = "top";
                if (variant == "hide")
                    entry["hideTimestamp"] = true;
                if ((variant == "rich" || variant == "alternate-rich"))
                    entry["content"] = "<b>Bold</b> and <i>italic</i>";
                if (variant == "newline")
                    entry["content"] = "First\nSecond\nThird";
                if (variant == "long" || variant == "center-long" || variant == "narrow" || variant == "odd")
                    entry["content"] = "Longwordwithmanycharactersandnobreaks 中文内容 across several lines of text";
                if (variant == "empty-text")
                {
                    entry["content"]   = "";
                    entry["timestamp"] = "";
                }
                if (variant == "timestamp-multiline")
                    entry["timestamp"] = "First\nSecond";
                if (variant == "timestamp-rich")
                    entry["timestamp"] = "<b>Now</b>";
                if (variant == "icon")
                    entry["icon"] = int(EUI::EIcons::IconType::CHECK);
                if (variant != "null")
                    model[i] = entry;
            }
            const bool contentSlot = variant == "content-slot" || variant == "zero-content" ||
                                     variant.startsWith("slot-") || variant == "content-reset";
            const bool dotSlot = variant == "dot-slot" || variant == "dot-center" || variant == "dot-alternate" ||
                                 variant == "zero-dot" || variant == "dot-reset";
            const int contentHeight = variant == "zero-content" ? 0 : 30, dotWidth = variant == "zero-dot" ? 0 : 17;
            QString mode    = variant == "end" ? "end"
                              : variant == "alternate" || variant == "alternate-rich" || variant == "alternate-top" ||
                                   variant == "dot-alternate" || variant == "odd"
                                  ? "alternate"
                              : variant == "alternate-reverse" ? "alternate-reverse"
                                                               : "start";
            const int width = variant == "narrow" ? 61 : variant == "odd" ? 241 : 360;
            QString properties;
            if (contentSlot)
                properties += QString("contentDelegate:Component{Rectangle{objectName:'customContent';implicitHeight:%"
                                      "1;color:'#6080c0'}}\n")
                                  .arg(contentHeight);
            if (dotSlot)
                properties +=
                    QString("dotDelegate:Component{Rectangle{implicitWidth:%1;implicitHeight:17;color:'#6080c0'}}\n")
                        .arg(dotWidth);
            if (variant == "font")
                properties += "font.pixelSize:18\n";
            const auto encoded = QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import QtQuick 2.15\nimport EUI "
                                      "1.0\nRectangle{width:620;height:760;color:ETheme.dark?'#141414':'#ffffff';"
                                      "Component.onCompleted:ETheme.setDark(%1);ETimeline{objectName:'reference';x:40;"
                                      "y:40;width:%2;mode:'%3';reverse:%4;enabled:%5;model:%6;%7}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(width)
                                  .arg(mode,
                                       variant == "reverse" ? "true" : "false",
                                       variant == "disabled" ? "false" : "true",
                                       QString::fromUtf8(encoded),
                                       properties)
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(620, 760);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(620, 760);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::ETimeline widget(&owner);
            widget.setModel(model);
            widget.setMode(mode);
            widget.setReverse(variant == "reverse");
            widget.setEnabled(variant != "disabled");
            if (variant == "font")
            {
                auto font = widget.font();
                font.setPixelSize(18);
                widget.setFont(font);
            }
            if (contentSlot)
                widget.setContentFactory([&](const QVariantMap &, QWidget *parent)
                                         { return new TimelineContent(QSize(40, contentHeight), parent); });
            if (dotSlot)
                widget.setDotFactory([&](const QVariantMap &, QWidget *parent)
                                     { return new TimelineContent(QSize(dotWidth, 17), parent); });
            widget.setGeometry(40, 40, width, qRound(reference->height()));
            owner.show();
            widget.show();
            QTest::qWait(30);
            const auto eval = [&](QString code)
            {
                QQmlExpression e(qmlContext(reference), reference, code);
                auto value = e.evaluate();
                if (e.hasError())
                    qFatal("%s", qPrintable(e.error().toString()));
                return value;
            };
            if (variant == "slot-mode")
            {
                reference->setProperty("mode", "alternate");
                widget.setMode("alternate");
            }
            if (variant == "slot-reverse")
            {
                reference->setProperty("reverse", true);
                widget.setReverse(true);
            }
            if (variant == "slot-theme")
            {
                eval("ETheme.setDark(!ETheme.dark)");
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            if (variant == "slot-resize")
            {
                reference->setWidth(121);
                widget.resize(121, widget.height());
            }
            if (variant == "content-reset")
            {
                reference->setProperty("contentDelegate", QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                widget.setContentFactory({});
            }
            if (variant == "dot-reset")
            {
                reference->setProperty("dotDelegate", QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                widget.setDotFactory({});
            }
            if (variant == "slot-dynamic")
            {
                std::function<void(QQuickItem *)> resizeContent = [&](QQuickItem *node)
                {
                    if (node->objectName() == "customContent")
                        node->setImplicitHeight(55);
                    for (auto *child : node->childItems())
                        resizeContent(child);
                };
                resizeContent(reference);
                for (auto *content : widget.findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
                    if (dynamic_cast<TimelineContent *>(content))
                    {
                        content->setFixedHeight(55);
                        content->updateGeometry();
                    }
            }
            if (variant == "model-replace")
            {
                eval("model=[{content:'New',timestamp:'Today'}]");
                widget.setModel({QVariantMap{{"content", "New"}, {"timestamp", "Today"}}});
            }
            QTest::qWait(30);
            widget.resize(qRound(reference->width()), qRound(reference->height()));
            QTest::qWait(20);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            const auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                       actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maximum = 0;
            for (int y = 0; y < 760; ++y)
                for (int x = 0; x < 620; ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            bool matched = !different && widget.sizeHint().height() == qRound(reference->implicitHeight());
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"differentPixels", different},
                                       {"maxDelta", maximum},
                                       {"referenceHeight", reference->implicitHeight()},
                                       {"widgetsHeight", widget.sizeHint().height()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]).startsWith("guards"))
    {
        const QString kind = QString::fromLocal8Bit(argv[3]);
        const auto check   = [&](QString name, bool pass)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", pass}});
            failures += !pass;
            qInfo() << name << pass;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        const QVariantList model{QVariantMap{{"content", "First"}, {"timestamp", "Now"}}};
        if (kind == "guards-factory" || kind == "guards")
        {
            auto *widget = new EUI::ETimeline(&owner);
            widget->setModel(model);
            QPointer<EUI::ETimeline> safe(widget);
            widget->setContentFactory(
                [&](const QVariantMap &, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    return nullptr;
                });
            check("factory-deletes-owner", !safe);
        }
        if (kind == "guards-retain" || kind == "guards")
        {
            EUI::ETimeline widget(&owner);
            widget.setModel(model);
            int dots = 0, contents = 0;
            widget.setDotFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    ++dots;
                    return new TimelineContent(QSize(17, 17), parent);
                });
            widget.setContentFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    ++contents;
                    return new TimelineContent(QSize(40, 30), parent);
                });
            widget.setMode("alternate");
            check("other-slot-retained", dots == 1 && contents == 1);
        }
        if (kind == "guards-reentry" || kind == "guards")
        {
            EUI::ETimeline widget(&owner);
            widget.setModel(model);
            bool first = true;
            QPointer<QWidget> cancelled;
            widget.setContentFactory(
                [&](const QVariantMap &, QWidget *parent) -> QWidget *
                {
                    if (first)
                    {
                        first = false;
                        widget.setModel({QVariantMap{{"content", "New"}}});
                        cancelled = new TimelineContent(QSize(40, 30), nullptr);
                        return cancelled;
                    }
                    return new TimelineContent(QSize(40, 30), parent);
                });
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("factory-replaces-model",
                  !cancelled && widget.displayEvents().size() == 1 &&
                      widget.displayEvents()[0].toMap().value("content") == "New");
        }
        if (kind == "guards-external" || kind == "guards")
        {
            EUI::ETimeline widget(&owner);
            widget.setModel(model);
            QPointer<QWidget> dot, content;
            widget.setDotFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    dot = new TimelineContent(QSize(17, 17), parent);
                    return dot.data();
                });
            widget.setContentFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    content = new TimelineContent(QSize(40, 30), parent);
                    return content.data();
                });
            delete dot.data();
            delete content.data();
            widget.setMode("end");
            widget.resize(241, 200);
            widget.grab();
            check("external-slots-deleted", !dot && !content);
        }
        if (kind == "guards-measure" || kind == "guards")
        {
            auto *widget = new EUI::ETimeline(&owner);
            widget->setModel(model);
            QPointer<EUI::ETimeline> safe(widget);
            TimelineContent *dot = nullptr;
            widget->setDotFactory([&](const QVariantMap &, QWidget *parent) {
                dot = new TimelineContent(QSize(17, 17), parent);
                return dot;
            });
            dot->measured = [&] { delete safe.data(); };
            widget->setMode("end");
            check("dot-measure-deletes-owner", !safe);
        }
        if (kind == "guards-alias" || kind == "guards")
        {
            EUI::ETimeline widget(&owner);
            widget.setModel(model);
            QPointer<QWidget> dot;
            const int expectedHeight = widget.sizeHint().height();
            widget.setDotFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    dot = new TimelineContent(QSize(17, 17), parent);
                    return dot.data();
                });
            widget.setContentFactory([&](const QVariantMap &, QWidget *) { return dot.data(); });
            check("slot-alias-rejected", dot && widget.sizeHint().height() == expectedHeight);
            widget.setContentFactory([&](const QVariantMap &, QWidget *) { return &owner; });
            check("ancestor-rejected", widget.parentWidget() == &owner);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}, {"total", samples.size()}}).toJson());
    qInfo("Timeline %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
