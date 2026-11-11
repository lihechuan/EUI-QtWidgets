#include <QDir>
#include <QFile>
#include <QTest>
#include <memory>
#include <QLocale>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickItemGrabResult>

#include "EContainer.h"
#include "style/ETheme.h"
#include "EConfigProvider.h"
#include "EInfiniteScroll.h"

class MouseRecorder : public QObject
{
public:
    std::unique_ptr<QMouseEvent> last;
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseMove ||
            event->type() == QEvent::MouseButtonRelease)
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            last.reset(static_cast<QMouseEvent *>(event)->clone());
#else
            last.reset(new QMouseEvent(*static_cast<QMouseEvent *>(event)));
#endif
        return false;
    }
};
class InfiniteItem : public QWidget
{
public:
    explicit InfiniteItem(QWidget *parent, int height = 35) : QWidget(parent), m_height(height) {}
    QSize sizeHint() const override { return QSize(80, m_height); }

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
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: infinite_scroll_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("empty"),
                                       QString("few"),
                                       QString("many"),
                                       QString("loading"),
                                       QString("finished"),
                                       QString("rich"),
                                       QString("mixed"),
                                       QString("narrow"),
                                       QString("scroll-end"),
                                       QString("scroll-middle"),
                                       QString("distance-edge"),
                                       QString("append-loading"),
                                       QString("replace-loading"),
                                       QString("finish"),
                                       QString("immediate-false"),
                                       QString("hidden"),
                                       QString("disabled"),
                                       QString("zero-height"),
                                       QString("custom"),
                                       QString("resize"),
                                       QString("throttle"),
                                       QString("negative"),
                                       QString("theme-change"),
                                       QString("click-no-movement"),
                                       QString("wheel-no-movement"),
                                       QString("factory-change"),
                                       QString("model-reset"),
                                       QString("map-label"),
                                       QString("locale"),
                                       QString("drag"),
                                       QString("flick"),
                                       QString("drag-disabled"),
                                       QString("drag-up"),
                                       QString("drag-edge"),
                                       QString("flick-stop")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            QTest::lastMouseTimestamp += 1000;
            EUI::ETheme::instance()->setDark(dark);
            const bool custom   = variant == "custom" || variant == "factory-change";
            const int count     = variant == "empty" ? 0
                                  : variant == "few" || variant == "rich" || variant == "mixed" || variant == "loading" ||
                                      variant == "finish" || variant == "immediate-false" ||
                                      variant.endsWith("no-movement") || variant == "locale" || variant == "throttle"
                                      ? 2
                                      : 12;
            const int width     = variant == "narrow" ? 81 : 241;
            const int height    = variant == "zero-height" ? 0 : 161;
            const bool loading  = variant == "loading";
            const bool finished = variant == "finished";
            QVariantList model;
            for (int i = 0; i < count; ++i)
                model.append(variant == "rich" ? QVariant("<b>Item</b> 中文")
                                               : QVariant(QString("Item %1").arg(i + 1)));
            if (variant == "mixed")
                model = {QVariantMap{{"label", "Label"}}, QVariant()};
            if (variant == "map-label")
                model = {QVariantMap{{"label", 0}}, QVariantMap{{"label", false}}, QVariantMap{{"label", true}}};
            const auto data =
                QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact));
            QQuickView view;
            MouseRecorder recorder;
            view.installEventFilter(&recorder);
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15\nimport EUI 1.0\nRectangle {width:320;height:260;"
                        "Component{id:nextDelegate;Rectangle{width:241;height:50;color:'#6080c0'}}"
                        "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                        "EInfiniteScroll {id:list;objectName:'reference';x:20;y:20;width:%2;height:%3;model:%4;"
                        "loading:%5;finished:%6;immediate:%7;delay:200;enabled:%8;visible:%9;%10}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(data)
                    .arg(loading ? "true" : "false",
                         finished ? "true" : "false",
                         variant == "immediate-false" || variant.endsWith("no-movement") ? "false" : "true",
                         variant == "disabled" || variant == "drag-disabled" ? "false" : "true",
                         variant == "hidden" ? "false" : "true",
                         custom ? "delegate:Rectangle{width:list.width;height:35;color:'#6080c0'}" : "")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QQuickItem *>("reference");
            QSignalSpy originalLoads(reference, SIGNAL(loadMore()));
            view.setContent(QUrl(), &component, root);
            view.resize(320, 260);
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(320, 260);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            QWidget *parent                = &owner;
            EUI::EConfigProvider *provider = nullptr;
            QQuickItem *originalProvider   = nullptr;
            if (variant == "locale")
            {
                provider = new EUI::EConfigProvider(&owner);
                delete provider->contentLayout();
                provider->setGeometry(owner.rect());
                provider->setLocale(QVariantMap{{"name", "en_US"}});
                parent = provider;
                QQmlComponent builder(view.engine());
                builder.setData("import EUI 1.0;EConfigProvider{width:320;height:260;locale:({name:'en_US'})}", QUrl());
                originalProvider = qobject_cast<QQuickItem *>(builder.create());
                if (!originalProvider)
                    qFatal("Provider failed");
                originalProvider->setParent(root);
                originalProvider->setParentItem(view.contentItem());
                reference->setParentItem(originalProvider);
            }
            EUI::EInfiniteScroll widget(parent);
            widget.setGeometry(20, 20, width, height);
            widget.setImmediate(variant != "immediate-false" && !variant.endsWith("no-movement"));
            widget.setEnabled(variant != "disabled" && variant != "drag-disabled");
            widget.setLoading(loading);
            widget.setFinished(finished);
            if (custom)
                widget.setItemFactory([](const QVariant &, int, QWidget *parent) { return new InfiniteItem(parent); });
            widget.setModel(model);
            QSignalSpy actualLoads(&widget, &EUI::EInfiniteScroll::loadMore);
            owner.show();
            widget.setVisible(variant != "hidden");
            view.show();
            const auto eval = [&](const QString &code)
            {
                QQmlExpression expression(qmlContext(reference), reference, code);
                auto value = expression.evaluate();
                if (expression.hasError())
                    qFatal("%s", qPrintable(expression.error().toString()));
                return value;
            };
            QTest::qWait(60);
            eval("forceLayout()");
            if (variant.startsWith("scroll") || variant == "append-loading" || variant == "replace-loading" ||
                variant == "distance-edge")
            {
                const int position = variant == "scroll-middle" ? 60
                                     : variant == "distance-edge"
                                         ? qRound(eval("contentHeight-height-distance").toDouble())
                                         : qRound(eval("contentHeight-height").toDouble());
                reference->setProperty("contentY", position);
                widget.setScrollTop(position);
            }
            if (variant == "factory-change" || variant == "model-reset")
            {
                reference->setProperty("contentY", 60);
                widget.setScrollTop(60);
            }
            QTest::qWait(30);
            if (variant == "factory-change")
            {
                eval("delegate=nextDelegate");
                widget.setItemFactory([](const QVariant &, int, QWidget *parent)
                                      { return new InfiniteItem(parent, 50); });
            }
            if (variant == "model-reset")
            {
                reference->setProperty("model", model);
                widget.setModel(model);
            }
            if (variant == "negative")
            {
                reference->setProperty("delay", -1);
                reference->setProperty("distance", -5);
                widget.setDelay(-1);
                widget.setDistance(-5);
            }
            if (variant == "theme-change")
            {
                eval(QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            if (variant == "locale")
            {
                const QVariantMap locale{
                    {"name", "en_US"},
                    {"texts", QVariantMap{{"Loading3", "Fetching custom"}, {"NoMoreData", "Nothing else"}}}};
                provider->setLocale(locale);
                originalProvider->setProperty("locale", locale);
            }
            if (variant == "click-no-movement")
            {
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 100));
                QTest::mouseClick(widget.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(80, 80));
                eval("finishLoad(false)");
                widget.finishLoad(false);
            }
            if (variant == "wheel-no-movement")
            {
                QWheelEvent originalWheel(QPointF(100, 100),
                                          QPointF(view.mapToGlobal(QPoint(100, 100))),
                                          QPoint(),
                                          QPoint(0, -120),
                                          Qt::NoButton,
                                          Qt::NoModifier,
                                          Qt::NoScrollPhase,
                                          false);
                QWheelEvent actualWheel(QPointF(80, 80),
                                        QPointF(widget.viewport()->mapToGlobal(QPoint(80, 80))),
                                        QPoint(),
                                        QPoint(0, -120),
                                        Qt::NoButton,
                                        Qt::NoModifier,
                                        Qt::NoScrollPhase,
                                        false);
                QApplication::sendEvent(&view, &originalWheel);
                QApplication::sendEvent(widget.viewport(), &actualWheel);
                eval("finishLoad(false)");
                widget.finishLoad(false);
            }
            if (variant == "append-loading" || variant == "replace-loading")
            {
                if (variant == "replace-loading")
                    model = {QString("Replaced")};
                else
                    for (int i = 0; i < 5; ++i)
                        model.append(QString("New %1").arg(i));
                reference->setProperty("model", model);
                widget.setModel(model);
            }
            if (variant == "finish" || variant == "throttle")
            {
                eval(variant == "finish" ? "finishLoad(true)" : "finishLoad(false);checkLoad();checkLoad()");
                widget.finishLoad(variant == "finish");
                if (variant == "throttle")
                {
                    widget.checkLoad();
                    widget.checkLoad();
                }
            }
            if (variant == "resize")
            {
                reference->setWidth(181);
                widget.resize(181, height);
            }
            int originalStoppedPosition = -1, actualStoppedPosition = -1;
            if (variant.startsWith("drag") || variant.startsWith("flick"))
            {
                const bool upward = variant == "drag-up";
                if (upward)
                {
                    reference->setProperty("contentY", 200);
                    widget.setScrollTop(200);
                }
                if (variant == "drag-edge")
                {
                    reference->setProperty("contentY", 380);
                    widget.setScrollTop(380);
                }
                const auto map  = [&](QPoint p) { return upward ? QPoint(p.x(), 190 - p.y()) : p; };
                const auto send = [&](QEvent::Type type, QPoint point, Qt::MouseButton button, Qt::MouseButtons buttons)
                {
                    point               = map(point);
                    const QPoint native = point - QPoint(20, 20);
                    QMouseEvent nativeEvent(type,
                                            QPointF(native),
                                            QPointF(native),
                                            QPointF(widget.viewport()->mapToGlobal(native)),
                                            button,
                                            buttons,
                                            Qt::NoModifier);
                    nativeEvent.setTimestamp(QTest::lastMouseTimestamp
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                                             -
                                             (type == QEvent::MouseButtonRelease ? QTest::mouseDoubleClickInterval : 0)
#endif
                    );
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                    if (recorder.last)
                    {
                        std::unique_ptr<QMouseEvent> copied(recorder.last->clone());
                        QApplication::sendEvent(widget.viewport(), copied.get());
                    }
#else
                    QApplication::sendEvent(widget.viewport(), &nativeEvent);
#endif
                };
                QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, map(QPoint(100, 150)), 0);
                send(QEvent::MouseButtonPress, QPoint(100, 150), Qt::LeftButton, Qt::LeftButton);
                for (auto point : {QPoint(100, 125), QPoint(100, 80), QPoint(100, 40)})
                {
                    QTest::mouseMove(&view, map(point), 60);
                    send(QEvent::MouseMove, point, Qt::NoButton, Qt::LeftButton);
                    QTest::qWait(60);
                }
                QTest::mouseRelease(&view,
                                    Qt::LeftButton,
                                    Qt::NoModifier,
                                    map(QPoint(100, 40)),
                                    variant.startsWith("flick") ? 10 : 200);
                send(QEvent::MouseButtonRelease, QPoint(100, 40), Qt::LeftButton, Qt::NoButton);
                if (variant == "flick-stop")
                {
                    QTest::qWait(30);
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 100), 30);
                    send(QEvent::MouseButtonPress, QPoint(100, 100), Qt::LeftButton, Qt::LeftButton);
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 100), 200);
                    send(QEvent::MouseButtonRelease, QPoint(100, 100), Qt::LeftButton, Qt::NoButton);
                    originalStoppedPosition = qRound(eval("contentY-originY").toDouble());
                    actualStoppedPosition   = widget.scrollTop();
                }
            }
            QTest::qWait(variant == "throttle"                                       ? 240
                         : variant.startsWith("drag") || variant.startsWith("flick") ? 1000
                                                                                     : 50);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            const auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maximum = 0;
            for (int y = 0; y < 260; ++y)
                for (int x = 0; x < 320; ++x)
                {
                    const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    const int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            const bool matched =
                (variant != "drag" && variant != "flick" || eval("contentY-originY").toDouble() > 0) &&
                (variant == "flick-stop" || !different) &&
                widget.loading() == reference->property("loading").toBool() &&
                widget.finished() == reference->property("finished").toBool() &&
                widget.delay() == reference->property("delay").toInt() &&
                widget.distance() == reference->property("distance").toInt() &&
                widget.nearEnd() == reference->property("nearEnd").toBool() &&
                originalLoads.size() == actualLoads.size() &&
                (variant == "flick-stop" ? widget.scrollTop() == actualStoppedPosition &&
                                               qRound(eval("contentY-originY").toDouble()) == originalStoppedPosition
                                         : widget.scrollTop() == qRound(eval("contentY-originY").toDouble()));
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"differentPixels", different},
                                       {"visualComparison", variant != "flick-stop"},
                                       {"maxDelta", maximum},
                                       {"referenceLoading", reference->property("loading").toBool()},
                                       {"widgetsLoading", widget.loading()},
                                       {"referenceNear", reference->property("nearEnd").toBool()},
                                       {"widgetsNear", widget.nearEnd()},
                                       {"referenceLoads", originalLoads.size()},
                                       {"widgetsLoads", actualLoads.size()},
                                       {"referencePosition", eval("contentY-originY").toDouble()},
                                       {"widgetsPosition", widget.scrollTop()},
                                       {"referenceDelay", reference->property("delay").toInt()},
                                       {"widgetsDelay", widget.delay()},
                                       {"referenceDistance", reference->property("distance").toInt()},
                                       {"widgetsDistance", widget.distance()},
                                       {"referenceContent", eval("contentHeight").toDouble()},
                                       {"widgetsContent", widget.widget()->height()},
                                       {"referenceFooter", eval("footerItem.height").toDouble()}});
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
            auto *widget = new EUI::EInfiniteScroll(&owner);
            QPointer<EUI::EInfiniteScroll> safe(widget);
            QPointer<QWidget> returned;
            widget->setItemFactory(
                [&](const QVariant &, int, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    returned = new InfiniteItem(nullptr);
                    return returned;
                });
            widget->setModel({"First"});
            check("factory-deletes-owner", !safe && !returned);
        }
        {
            EUI::EInfiniteScroll widget(&owner);
            bool reentered = false;
            widget.setItemFactory(
                [&](const QVariant &, int, QWidget *parent) -> QWidget *
                {
                    if (!reentered)
                    {
                        reentered = true;
                        widget.setModel({});
                    }
                    return new InfiniteItem(parent);
                });
            widget.setModel({"Stale", "Other"});
            check("factory-replaces-model",widget.model().isEmpty() && ([&]{for(auto *child:widget.widget()->findChildren<QWidget*>())if(dynamic_cast<InfiniteItem*>(child))return false;return true;}()));
        }
        {
            auto *widget = new EUI::EInfiniteScroll(&owner);
            QPointer<EUI::EInfiniteScroll> safe(widget);
            bool armed = false;
            widget->setItemFactory(
                [&](const QVariant &, int, QWidget *parent) -> QWidget *
                {
                    auto *item = new InfiniteItem(parent);
                    QObject::connect(item,
                                     &QObject::destroyed,
                                     &owner,
                                     [&]
                                     {
                                         if (armed)
                                             delete safe.data();
                                     });
                    return item;
                });
            widget->setModel({"First"});
            armed = true;
            widget->setModel({});
            check("old-content-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::EInfiniteScroll(&owner);
            QPointer<EUI::EInfiniteScroll> safe(widget);
            widget->setItemFactory([&](const QVariant &, int, QWidget *) -> QWidget * { return &owner; });
            widget->setModel({"First"});
            check("ancestor-rejected", safe && owner.parentWidget() == nullptr && widget->widget() != &owner);
            delete safe.data();
        }
        {
            auto *widget = new EUI::EInfiniteScroll(&owner);
            QPointer<EUI::EInfiniteScroll> safe(widget);
            widget->resize(240, 160);
            widget->setDelay(0);
            owner.show();
            widget->show();
            QObject::connect(widget, &EUI::EInfiniteScroll::loadMore, &owner, [&] { delete safe.data(); });
            widget->checkLoad();
            check("load-callback-deletes-owner", !safe);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("InfiniteScroll %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
