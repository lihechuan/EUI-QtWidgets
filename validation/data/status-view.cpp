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
#include <QQmlListReference>
#include <QVariantAnimation>
#include <QQuickItemGrabResult>

#include "EClip.h"
#include "EEmpty.h"
#include "EButton.h"
#include "EResult.h"
#include "ELoading.h"
#include "EContainer.h"
#include "EStatusView.h"
#include "style/ETheme.h"
#include "EConfigProvider.h"

class StatusContent : public QWidget
{
public:
    explicit StatusContent(QWidget *parent = nullptr) : QWidget(parent) { setFixedHeight(30); }
    QSize sizeHint() const override { return QSize(80, 30); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#6080c0"));
    }
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: status_view_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &state :
             {QString("normal"), QString("loading"), QString("empty"), QString("error"), QString("unknown")})
            for (const QString &variant : {QString("default"),
                                           QString("odd"),
                                           QString("narrow"),
                                           QString("tall"),
                                           QString("short"),
                                           QString("long"),
                                           QString("rich"),
                                           QString("content"),
                                           QString("cycle"),
                                           QString("retry"),
                                           QString("disabled"),
                                           QString("locale"),
                                           QString("locale-custom"),
                                           QString("loading-125"),
                                           QString("loading-375"),
                                           QString("loading-750"),QString("clipped")})
            {
                if (variant == "retry" && state != "error" || variant.startsWith("loading-") && state != "loading")
                    continue;
                QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light", state, variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const int width    = variant == "odd" ? 241 : variant == "narrow" ? 121 : 360;
                QString properties = "emptyText:'No data';errorTitle:'Failed to load';retryText:'Retry';";
                if (variant == "long")
                    properties += "emptyText:'A long message 中文内容 spanning several lines of text';errorTitle:'A "
                                  "very long error title 中文标题';errorText:'Detailed error message with many words "
                                  "wrapping across several lines of text';";
                if (variant == "rich")
                    properties +=
                        "emptyText:'<b>No data</b>';errorTitle:'<b>Failure</b>';errorText:'<i>Detailed</i> message';";
                const bool localized = variant.startsWith("locale");
                if (variant == "locale")
                    properties.clear();
                const bool content = variant == "content";
                if (content)
                    properties += "Rectangle{objectName:'normalContent';width:parent.width;height:30;color:'#6080c0'}";
                // Remove initial text properties when overridden to avoid duplicate declarations.
                if (variant == "long" || variant == "rich")
                    properties =
                        properties.mid(
                            QString("emptyText:'No data';errorTitle:'Failed to load';retryText:'Retry';").size()) +
                        "retryText:'Retry';";
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import QtQuick 2.15\nimport EUI "
                                          "1.0\nRectangle{width:620;height:760;color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:ETheme.setDark(%1);EStatusView{objectName:'reference';"
                                          "x:40;y:40;width:%2;state:'%3';enabled:%4;%5}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(width)
                                      .arg(state, variant == "disabled" ? "false" : "true", properties)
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
                QWidget *parent                = &owner;
                EUI::EConfigProvider *provider = nullptr;
                QQuickItem *originalProvider   = nullptr;
                if (localized)
                {
                    provider = new EUI::EConfigProvider(&owner);
                    delete provider->contentLayout();
                    provider->setGeometry(owner.rect());
                    provider->setLocale(QVariantMap{{"name", "en_US"}});
                    parent = provider;
                    QQmlComponent builder(view.engine());
                    builder.setData("import EUI 1.0;EConfigProvider{width:620;height:760;locale:({name:'en_US'})}",
                                    QUrl());
                    originalProvider = qobject_cast<QQuickItem *>(builder.create());
                    if (!originalProvider)
                        qFatal("Provider failed");
                    originalProvider->setParent(root);
                    originalProvider->setParentItem(view.contentItem());
                    reference->setParentItem(originalProvider);
                }
                EUI::EStatusView widget(parent);
                if (variant != "locale")
                {
                    widget.setEmptyText("No data");
                    widget.setErrorTitle("Failed to load");
                    widget.setRetryText("Retry");
                }
                widget.setEnabled(variant != "disabled");
                if (content)
                    widget.setContent(new StatusContent);
                if (variant == "long")
                {
                    widget.setEmptyText("A long message 中文内容 spanning several lines of text");
                    widget.setErrorTitle("A very long error title 中文标题");
                    widget.setErrorText("Detailed error message with many words wrapping across several lines of text");
                }
                if (variant == "rich")
                {
                    widget.setEmptyText("<b>No data</b>");
                    widget.setErrorTitle("<b>Failure</b>");
                    widget.setErrorText("<i>Detailed</i> message");
                }
                widget.setStateName(state);
                int height = variant == "tall"    ? 420
                             : variant == "short" || variant == "clipped" ? 80
                             : variant == "odd"   ? 241
                                                  : qRound(reference->height());
                if (variant == "tall" || variant == "short" || variant == "clipped" || variant == "odd")
                    reference->setHeight(height);
                widget.setGeometry(40, 40, width, height);
                owner.show();
                widget.show();
                const auto eval = [&](QString code)
                {
                    QQmlExpression e(qmlContext(reference), reference, code);
                    auto result = e.evaluate();
                    if (e.hasError())
                        qFatal("%s", qPrintable(e.error().toString()));
                    return result;
                };
                if (variant == "cycle")
                {
                    for (const QString &next :
                         {QString("normal"), QString("error"), QString("empty"), QString("loading"), state})
                    {
                        reference->setProperty("state", next);
                        widget.setStateName(next);
                    }
                }
                if (localized)
                {
                    const QVariantMap locale{{"name", "en_US"},
                                             {"texts",
                                              QVariantMap{{"NoData", "New empty"},
                                                          {"FailedToLoad", "New failure"},
                                                          {"Retry", "Try again"},
                                                          {"Loading3", "Working now"}}}};
                    provider->setLocale(locale);
                    originalProvider->setProperty("locale", locale);
                }
                auto *spinner = widget.findChild<EUI::ELoading *>();
                if (!spinner)
                    qFatal("No spinner");
                for (auto *object : reference->findChildren<QObject *>())
                {
                    if (object->inherits("QQuickNumberAnimation"))
                        object->setProperty("running", false);
                    if (object->metaObject()->indexOfProperty("cycleOffsetDeg") >= 0)
                    {
                        object->setProperty("angle", 0);
                        object->setProperty("animPhase", 0);
                        object->setProperty("cycleOffsetDeg", 0);
                    }
                }
                for (auto *animation : spinner->findChildren<QVariantAnimation *>())
                {
                    if (animation->state() == QAbstractAnimation::Running)
                        animation->pause();
                    animation->setCurrentTime(0);
                }
                const int elapsed = variant.startsWith("loading-") ? variant.mid(8).toInt() : 0;
                if (elapsed)
                {
                    for (auto *animation : spinner->findChildren<QVariantAnimation *>())
                        animation->setCurrentTime(elapsed);
                    for (auto *object : reference->findChildren<QObject *>())
                        if (object->metaObject()->indexOfProperty("cycleOffsetDeg") >= 0)
                        {
                            object->setProperty("angle", spinner->angle());
                            object->setProperty("animPhase",
                                                QEasingCurve(QEasingCurve::OutQuad).valueForProgress(elapsed / 1000.));
                            object->setProperty("cycleOffsetDeg", 0);
                        }
                }
                QTest::qWait(40);
                QSignalSpy originalRetry(reference, SIGNAL(retry())), actualRetry(&widget, &EUI::EStatusView::retry);
                if (variant == "retry")
                {
                    std::function<QQuickItem *(QQuickItem *)> find = [&](QQuickItem *node) -> QQuickItem *
                    {
                        if (node->property("text").toString() == "Retry" &&
                            node->metaObject()->indexOfProperty("pressed") >= 0)
                            return node;
                        for (auto *child : node->childItems())
                            if (auto *result = find(child))
                                return result;
                        return nullptr;
                    };
                    auto *target = find(reference);
                    if (!target)
                        qFatal("No retry");
                    QTest::mouseClick(&view,
                                      Qt::LeftButton,
                                      {},
                                      target->mapToScene(QPointF(target->width() / 2, target->height() / 2)).toPoint());
                    for (auto *button : widget.findChildren<EUI::EButton *>())
                        if (button->text() == "Retry")
                        {
                            QTest::mouseClick(button, Qt::LeftButton);
                            QEvent leave(QEvent::Leave);
                            QApplication::sendEvent(button, &leave);
                        }
                    QTest::mouseMove(&view, QPoint(2, 2));
                }
                QTest::qWait(10);
                if (variant != "tall" && variant != "short" && variant != "clipped" && variant != "odd")
                    widget.resize(width, qRound(reference->height()));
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
                    for (auto *animation : spinner->findChildren<QVariantAnimation *>())
                    {
                        if (animation->state() == QAbstractAnimation::Running)
                            animation->pause();
                        animation->setCurrentTime(0);
                    }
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
                for (int y = 0; y < 760; ++y)
                    for (int x = 0; x < 620; ++x)
                    {
                        auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool matched = !different && widget.sizeHint().height() == qRound(reference->implicitHeight()) &&
                                     widget.activeView() != nullptr &&
                                     reference->property("state").toString() == widget.stateName() &&
                                     originalRetry.size() == (variant == "retry" ? 1 : 0) &&
                                     originalRetry.size() == actualRetry.size();
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"referenceHeight", reference->implicitHeight()},
                                           {"widgetsHeight", widget.sizeHint().height()},
                                           {"activeView", widget.activeView() != nullptr},
                                           {"referenceRetry", originalRetry.size()},
                                           {"widgetsRetry", actualRetry.size()}});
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
            EUI::EStatusView widget(&owner);
            auto *first = new StatusContent(&widget);
            widget.setContent(first);
            auto *normal = widget.activeView();
            check("direct-content-adopted", first->parentWidget() == normal);
            for (const auto state : {EUI::EStatusView::Loading, EUI::EStatusView::Empty, EUI::EStatusView::Error})
            {
                widget.setState(state);
                auto *internal = widget.activeView();
                widget.setContent(internal);
                if (auto *child = internal->findChild<QWidget *>())
                    widget.setContent(child);
                check("internal-" + QString::number(int(state)),
                      widget.activeView() == internal && normal->isHidden() && internal->parentWidget() == &widget);
            }
            auto *next = new StatusContent(&widget);
            widget.setContent(next);
            check("direct-content-replaced", widget.activeView() == normal && next->parentWidget() == normal);
        }
        {
            EUI::EStatusView widget(&owner);
            auto *first = new StatusContent;
            widget.setContent(first);
            bool reentered = false;
            QPointer<QWidget> nested;
            QObject::connect(first,
                             &QObject::destroyed,
                             &owner,
                             [&]
                             {
                                 if (!reentered)
                                 {
                                     reentered = true;
                                     nested    = new StatusContent;
                                     widget.setContent(nested);
                                 }
                             });
            widget.setContent(new StatusContent);
            check("content-reentry", reentered && nested && nested->parentWidget() == widget.activeView());
        }
        {
            auto *widget = new EUI::EStatusView(&owner);
            auto *first  = new StatusContent;
            widget->setContent(first);
            QPointer<EUI::EStatusView> safe(widget);
            QObject::connect(first, &QObject::destroyed, &owner, [&] { delete safe.data(); });
            widget->setContent(new StatusContent);
            check("destroy-callback-deletes-owner", !safe);
        }
        {
            EUI::EStatusView widget(&owner);
            auto *first  = new QWidget;
            auto *nested = new StatusContent(first);
            widget.setContent(first);
            widget.setContent(nested);
            check("nested-content-retained", nested->parentWidget() == widget.activeView());
            widget.setContent(&owner);
            check("ancestor-rejected",
                  widget.parentWidget() == &owner && nested->parentWidget() == widget.activeView());
            auto *active = widget.activeView();
            widget.setContent(active);
            check("internal-view-rejected", widget.activeView() == active);
            delete nested;
            widget.setContent(new StatusContent);
            check("external-content-deleted", widget.activeView() != nullptr);
        }
        {
            auto *widget = new EUI::EStatusView(&owner);
            widget->setStateName("error");
            QPointer<EUI::EStatusView> safe(widget);
            EUI::EButton *retry = nullptr;
            for (auto *button : widget->findChildren<EUI::EButton *>())
                retry = button;
            QObject::connect(widget, &EUI::EStatusView::retry, &owner, [&] { delete safe.data(); });
            retry->click();
            check("retry-deletes-owner", !safe);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("StatusView %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
