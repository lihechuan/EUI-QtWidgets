#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QVariantAnimation>
#include <QQuickItemGrabResult>

#include "ESkeleton.h"
#include "style/ETheme.h"
#include "ESkeletonItem.h"

class SkeletonContent : public QWidget
{
public:
    explicit SkeletonContent(QSize size, QWidget *parent = nullptr);
    void setSize(QSize size);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QSize m_size;
};
SkeletonContent::SkeletonContent(QSize size, QWidget *parent) : QWidget(parent), m_size(size)
{
}
QSize SkeletonContent::sizeHint() const
{
    return m_size;
}
void SkeletonContent::setSize(QSize size)
{
    m_size = size;
    updateGeometry();
}
void SkeletonContent::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#6080c0"));
}
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: skeleton_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool enabled : {true, false})
            for (const QString &variant : {QString("text"),
                                           QString("circle"),
                                           QString("image"),
                                           QString("button"),
                                           QString("caption"),
                                           QString("h1"),
                                           QString("h3"),
                                           QString("unknown"),
                                           QString("image-odd"),
                                           QString("circle-wide"),
                                           QString("default"),
                                           QString("zero-rows"),
                                           QString("zero-count"),
                                           QString("negative-rows"),
                                           QString("two-groups"),
                                           QString("narrow"),
                                           QString("loaded"),
                                           QString("template"),
                                           QString("zero-template"),
                                           QString("template-count"),
                                           QString("remove-template"),
                                           QString("zero-template-count"),
                                           QString("animated"),
                                           QString("animated-stop"),
                                           QString("image-animated"),
                                           QString("image-animated-stop"),
                                           QString("template-resize")})
            {
                const bool item = variant == "text" || variant == "circle" || variant.startsWith("image") ||
                                  variant == "button" || variant == "caption" || variant == "h1" || variant == "h3" ||
                                  variant == "unknown" || variant == "circle-wide";
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(enabled).arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const QString itemVariant = variant.startsWith("image-") ? "image"
                                            : variant == "circle-wide"   ? "circle"
                                                                         : variant;
                const bool animated       = variant.contains("animated");
                const bool custom         = variant.contains("template");
                const int count           = variant == "two-groups" || variant.endsWith("template-count") ? 2
                                            : variant == "zero-count"                                     ? 0
                                                                                                          : 1;
                const int rows            = variant == "zero-rows" ? 0 : variant == "negative-rows" ? -2 : 3;
                const int slotHeight      = variant.startsWith("zero-template") ? 0 : 35;
                QString properties        = item ? QString("variant:'%1';").arg(itemVariant)
                                                 : QString("rows:%1;count:%2;").arg(rows).arg(count);
                if (variant == "image-odd")
                    properties += "width:121;height:61;";
                if (variant == "circle-wide")
                    properties += "width:101;height:41;";
                if (variant == "narrow")
                    properties += "width:121;";
                if (variant == "template-resize")
                    properties += "height:100;";
                if (variant == "loaded")
                    properties += "loading:false;Rectangle{width:80;height:35;color:'#6080c0'}";
                if (custom)
                    properties += QString("templateDelegate:Component{Rectangle{objectName:'templateContent';height:%1;"
                                          "color:'#6080c0'}}")
                                      .arg(slotHeight);
                if (animated)
                    properties += "animated:true;";
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:400;height:360;"
                            "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                            "%2{objectName:'reference';x:30;y:20;enabled:%3;%4}}")
                        .arg(dark ? "true" : "false",
                             item ? "ESkeletonItem" : "ESkeleton",
                             enabled ? "true" : "false",
                             properties)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(400, 360);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(400, 360);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                QWidget *widget;
                if (item)
                {
                    auto *skeleton = new EUI::ESkeletonItem(&owner);
                    skeleton->setVariant(itemVariant);
                    skeleton->setAnimated(animated);
                    widget = skeleton;
                }
                else
                {
                    auto *skeleton = new EUI::ESkeleton(&owner);
                    skeleton->setRows(rows);
                    skeleton->setCount(count);
                    skeleton->setAnimated(animated);
                    if (variant == "loaded")
                    {
                        auto *content = new SkeletonContent(QSize(80, 35));
                        content->setFixedWidth(80);
                        skeleton->setContent(content);
                        skeleton->setLoading(false);
                    }
                    if (custom)
                        skeleton->setTemplate([slotHeight](int, QWidget *parent)
                                              { return new SkeletonContent(QSize(320, slotHeight), parent); });
                    widget = skeleton;
                }
                widget->setEnabled(enabled);
                widget->setGeometry(30, 20, qRound(reference->width()), qRound(reference->height()));
                owner.show();
                widget->show();
                QTest::qWait(20);
                if (variant == "remove-template")
                {
                    reference->setProperty("templateDelegate",
                                           QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                    static_cast<EUI::ESkeleton *>(widget)->setTemplate({});
                }
                if (variant == "template-count")
                {
                    reference->setProperty("count", 3);
                    static_cast<EUI::ESkeleton *>(widget)->setCount(3);
                }
                if (variant == "template-resize")
                {
                    std::function<void(QQuickItem *)> resize = [&](QQuickItem *node)
                    {
                        if (node->objectName() == "templateContent")
                            node->setHeight(50);
                        for (auto *child : node->childItems())
                            resize(child);
                    };
                    resize(reference);
                    auto children = widget->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
                    if (children.isEmpty())
                        qFatal("No template content");
                    static_cast<SkeletonContent *>(children.first())->setSize(QSize(320, 50));
                }
                QTest::qWait(20);
                if (animated)
                {
                    QTest::qWait(100);
                    QQuickItem *bar                          = item ? reference : nullptr;
                    std::function<void(QQuickItem *)> freeze = [&](QQuickItem *node)
                    {
                        if (node->objectName() == "skeletonBar")
                            bar = node;
                        for (auto *object : node->findChildren<QObject *>())
                            if (QByteArray(object->metaObject()->className()) == "QQuickSequentialAnimation" &&
                                object->property("running").toBool())
                                object->setProperty("paused", true);
                        for (auto *child : node->childItems())
                            freeze(child);
                    };
                    freeze(reference);
                    if (!bar)
                        qFatal("No skeleton animation target");
                    auto *animation = widget->findChild<QVariantAnimation *>("skeletonOpacity");
                    if (!animation)
                        qFatal("No native skeleton animation");
                    if (animation->state() == QAbstractAnimation::Running)
                        animation->pause();
                    animation->setCurrentTime(qRound((1 - bar->opacity()) * 700 / .6));
                    if (variant.endsWith("-stop"))
                    {
                        reference->setProperty("animated", false);
                        if (item)
                            static_cast<EUI::ESkeletonItem *>(widget)->setAnimated(false);
                        else
                            static_cast<EUI::ESkeleton *>(widget)->setAnimated(false);
                    }
                }
                widget->resize(qRound(reference->width()), qRound(reference->height()));
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timed out");
                const auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maximum = 0;
                for (int y = 0; y < 360; ++y)
                    for (int x = 0; x < 400; ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool geometry = widget->sizeHint() ==
                                      QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
                const bool matched = !different && geometry;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"referenceHeight", reference->implicitHeight()},
                                           {"widgetsHeight", widget->sizeHint().height()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Skeleton guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::ESkeleton widget(&owner);
        auto *first = new SkeletonContent(QSize(80, 20));
        widget.setContent(first);
        auto *replacement = new SkeletonContent(QSize(90, 30));
        QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setContent(replacement); });
        QPointer<QWidget> candidate(new SkeletonContent(QSize(40, 10)));
        widget.setContent(candidate);
        check("content-reentrant-replacement", !candidate && replacement->parentWidget() == &widget);
        if (!failures)
        {
            auto *nested = new SkeletonContent(QSize(20, 15), replacement);
            widget.setContent(nested);
            check("nested-content-preserved", nested->parentWidget() == &widget);
            widget.setContent(&widget);
            widget.setContent(&owner);
            check("self-and-ancestor-rejected", nested->parentWidget() == &widget && !owner.parentWidget());
            delete nested;
            app.processEvents();
            widget.setLoading(false);
            check("external-content-destruction", widget.sizeHint().height() == 0);
            auto *doomed = new EUI::ESkeleton(&owner);
            auto *old    = new SkeletonContent(QSize(80, 20));
            doomed->setContent(old);
            QPointer<EUI::ESkeleton> guard(doomed);
            QObject::connect(old, &QObject::destroyed, &owner, [&] { delete guard.data(); });
            doomed->setContent(new SkeletonContent(QSize(40, 10)));
            check("content-destruction-deletes-owner", !guard);
            doomed = new EUI::ESkeleton(&owner);
            guard  = doomed;
            doomed->setTemplate(
                [&](int, QWidget *) -> QWidget *
                {
                    delete guard.data();
                    return nullptr;
                });
            check("factory-deletes-owner", !guard);
            int created = 0;
            widget.setLoading(true);
            widget.setTemplate(
                [&](int, QWidget *parent)
                {
                    ++created;
                    widget.setCount(2);
                    return new SkeletonContent(QSize(40, 20), parent);
                });
            check("factory-changes-count", created == 3 && widget.sizeHint().height() == 64);
            auto children = widget.findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
            for (auto *child : children)
                delete child;
            app.processEvents();
            check("external-template-destruction", widget.sizeHint().height() == 0);
            widget.setTemplate({});
            widget.setCount(1);
            widget.setTemplate([](int, QWidget *) -> QWidget * { return nullptr; });
            check("null-template-is-empty", widget.sizeHint().height() == 0);
            widget.setTemplate([&](int, QWidget *) -> QWidget * { return &owner; });
            check("factory-ancestor-rejected", !owner.parentWidget());
            widget.setTemplate([](int, QWidget *parent) { return new SkeletonContent(QSize(40, 20), parent); });
            auto *oldTemplate = widget.findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly).first();
            QObject::connect(oldTemplate,
                             &QObject::destroyed,
                             &widget,
                             [&] {
                                 widget.setTemplate([](int, QWidget *parent)
                                                    { return new SkeletonContent(QSize(40, 30), parent); });
                             });
            widget.setTemplate([](int, QWidget *parent) { return new SkeletonContent(QSize(40, 10), parent); });
            check("template-destruction-replaces-factory", widget.sizeHint().height() == 30);
            doomed = new EUI::ESkeleton(&owner);
            guard  = doomed;
            QObject::connect(doomed, &EUI::ESkeleton::displayedLoadingChanged, &owner, [&] { delete guard.data(); });
            doomed->setLoading(false);
            check("notification-deletes-owner", !guard);
        }
    }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "timing")
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import QtQuick 2.15;import EUI 1.0;Item{width:400;height:360;"
                          "ESkeleton{objectName:'reference';throttle:({leading:200,trailing:200,initVal:false})}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(400, 360);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("reference");
        EUI::ESkeleton widget;
        widget.setAttribute(Qt::WA_DontShowOnScreen);
        widget.setThrottle(200, 200, false);
        widget.show();
        const auto check = [&](const QString &name, bool expected)
        {
            const bool matched =
                reference->property("displayedLoading").toBool() == expected && widget.displayedLoading() == expected;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"reference", reference->property("displayedLoading").toBool()},
                                       {"widgets", widget.displayedLoading()}});
            failures += !matched;
        };
        check("initial-value", false);
        QTest::qWait(100);
        check("leading-delay", false);
        reference->setProperty("loading", true);
        widget.setLoading(true);
        QTest::qWait(150);
        check("same-loading-does-not-restart-delay", true);
        QTest::qWait(90);
        reference->setProperty("loading", false);
        widget.setLoading(false);
        QTest::qWait(80);
        check("trailing-delay", true);
        QTest::qWait(160);
        check("trailing-completed", false);
        QQmlExpression throttleExpression(
            qmlContext(reference), reference, "throttle = ({leading:200,trailing:200,initVal:true})");
        throttleExpression.evaluate();
        if (throttleExpression.hasError())
            qFatal("Cannot update throttle");
        widget.setThrottle(200, 200, true);
        check("runtime-throttle-preserves-displayed-value", false);
        reference->setProperty("loading", true);
        widget.setLoading(true);
        QTest::qWait(30);
        reference->setProperty("loading", false);
        widget.setLoading(false);
        QTest::qWait(65);
        check("quick-toggle-cancels-leading", false);
        QTest::qWait(50);
        check("quick-toggle-remains-loaded", false);
    }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "animation")
        for (bool item : {true, false})
        {
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import QtQuick 2.15;import EUI "
                                      "1.0;Item{width:300;height:150;%1{objectName:'reference';animated:true}}")
                                  .arg(item ? "ESkeletonItem" : "ESkeleton")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(300, 150);
            view.show();
            auto *reference    = root->findChild<QQuickItem *>("reference");
            QQuickItem *target = reference;
            if (!item)
            {
                std::function<void(QQuickItem *)> find = [&](QQuickItem *node)
                {
                    if (node->objectName() == "skeletonBar")
                        target = node;
                    for (auto *child : node->childItems())
                        find(child);
                };
                find(reference);
                if (target == reference)
                    qFatal("No skeleton bar");
            }
            QWidget *widget        = item ? static_cast<QWidget *>(new EUI::ESkeletonItem) : new EUI::ESkeleton;
            const auto setAnimated = [&](bool animated)
            {
                if (item)
                    static_cast<EUI::ESkeletonItem *>(widget)->setAnimated(animated);
                else
                    static_cast<EUI::ESkeleton *>(widget)->setAnimated(animated);
            };
            widget->setAttribute(Qt::WA_DontShowOnScreen);
            setAnimated(true);
            widget->show();
            auto *animation  = widget->findChild<QVariantAnimation *>("skeletonOpacity");
            const auto check = [&](const QString &name)
            {
                const qreal original = target->opacity(), actual = animation->currentValue().toReal();
                const bool matched = qAbs(original - actual) < .035;
                samples.append(QJsonObject{{"case", (item ? "item-" : "root-") + name},
                                           {"matched", matched},
                                           {"reference", original},
                                           {"widgets", actual}});
                failures += !matched;
            };
            QTest::qWait(150);
            check("initial-animation");
            reference->setProperty("animated", false);
            setAnimated(false);
            check("stop-holds-value");
            reference->setProperty("animated", true);
            setAnimated(true);
            check("restart-starts-at-current-value");
            QTest::qWait(150);
            check("restart-progress");
            QTest::qWait(1450);
            check("next-loop-restores-full-opacity-start");
            delete widget;
        }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Skeleton: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
