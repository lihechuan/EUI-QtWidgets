#include <QDir>
#include <QFile>
#include <QTest>
#include <limits>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QHoverEvent>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQmlListReference>
#include <QQuickItemGrabResult>

#include "EClip.h"
#include "EImage.h"
#include "ECompare.h"
#include "EContainer.h"
#include "style/ETheme.h"

class CompareContent : public QWidget
{
public:
    explicit CompareContent(QColor color, QWidget *parent = nullptr) : QWidget(parent), m_color(color) {}

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), m_color);
    }

private:
    QColor m_color;
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: compare_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QImage before(150, 90, QImage::Format_ARGB32);
    before.fill(QColor("#80c060"));
    {
        QPainter p(&before);
        p.fillRect(0, 0, 70, 45, QColor("#d0a050"));
        p.fillRect(70, 45, 80, 45, QColor("#6090c0"));
    }
    before.save(output.filePath("before.png"));
    QImage after(90, 150, QImage::Format_ARGB32);
    after.fill(QColor("#b060a0"));
    {
        QPainter p(&after);
        p.fillRect(0, 0, 40, 100, QColor("#306090"));
        p.fillRect(40, 100, 50, 50, QColor("#d0b060"));
    }
    after.save(output.filePath("after.png"));
    before.fill(QColor("#8070a0d0"));
    before.save(output.filePath("before-alpha.png"));
    after.fill(QColor("#70d09050"));
    after.save(output.filePath("after-alpha.png"));
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool vertical : {false, true})
            for (const QString &variant : {QString("default"),
                                           QString("odd"),
                                           QString("zero"),
                                           QString("full"),
                                           QString("fraction"),
                                           QString("narrow"),
                                           QString("images"),
                                           QString("missing"),
                                           QString("before-slot"),
                                           QString("after-slot"),
                                           QString("both-slots"),
                                           QString("handle-slot"),
                                           QString("disabled"),
                                           QString("focus"),
                                           QString("key"),
                                           QString("home"),
                                           QString("end"),
                                           QString("click"),
                                           QString("drag"),
                                           QString("hover"),
                                           QString("set-low"),
                                           QString("set-high"),
                                           QString("repeat"),
                                           QString("infinite"),
                                           QString("reset-slots"),
                                           QString("both-slots-fraction"),
                                           QString("both-slots-odd"),
                                           QString("handle-zero"),
                                           QString("handle-full"),
                                           QString("alpha-images"),
                                           QString("disabled-click"),
                                           QString("disabled-key"),
                                           QString("thin"),
                                           QString("zero-width"),
                                           QString("zero-height"),
                                           QString("handle-thin"),QString("clipped")})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(vertical).arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const int width    = variant == "zero-width"                             ? 0
                                     : (variant == "thin" || variant == "handle-thin")   ? 1
                                     : (variant == "odd" || variant == "both-slots-odd") ? 241
                                     : variant == "narrow"                               ? 61
                                                                                         : 480,
                          height   = variant == "zero-height"                            ? 0
                                     : (variant == "odd" || variant == "both-slots-odd") ? 161
                                     : variant == "narrow"                               ? 51
                                                                                         : 280;
                const double value = (variant == "zero" || variant == "handle-zero" || variant == "hover" || variant == "clipped") ? 0
                                     : (variant == "full" || variant == "handle-full")                     ? 100
                                     : (variant == "fraction" || variant == "both-slots-fraction")         ? 33.33
                                                                                                           : 50;
                const bool beforeSlot =
                               variant == "before-slot" || variant.startsWith("both-slots") || variant == "reset-slots",
                           afterSlot =
                               variant == "after-slot" || variant.startsWith("both-slots") || variant == "reset-slots",
                           handleSlot = variant.startsWith("handle-");
                QString properties;
                if (beforeSlot)
                    properties += "beforeComponent:Component{Rectangle{color:'#6080c0'}}\n";
                if (afterSlot)
                    properties += "afterComponent:Component{Rectangle{color:'#d0a050'}}\n";
                if (handleSlot)
                    properties += "handleComponent:Component{Rectangle{color:'#80c060'}}\n";
                if (variant == "images" || variant == "alpha-images")
                    properties +=
                        QString("beforeSource:'%1';afterSource:'%2';")
                            .arg(QUrl::fromLocalFile(output.absoluteFilePath(
                                                         variant == "alpha-images" ? "before-alpha.png" : "before.png"))
                                     .toString(),
                                 QUrl::fromLocalFile(output.absoluteFilePath(
                                                         variant == "alpha-images" ? "after-alpha.png" : "after.png"))
                                     .toString());
                if (variant == "missing")
                    properties +=
                        "beforeSource:'file:///missing-compare.png';afterSource:'file:///missing-compare.png';";
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import QtQuick 2.15\nimport EUI "
                                          "1.0\nRectangle{width:620;height:460;color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:ETheme.setDark(%1);ECompare{objectName:'reference';x:"
                                          "40;y:40;width:%2;height:%3;vertical:%4;value:%5;hover:%6;enabled:%7;%8}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(width)
                                      .arg(height)
                                      .arg(vertical ? "true" : "false")
                                      .arg(value)
                                      .arg(variant == "hover" ? "true" : "false",
                                           variant.startsWith("disabled") ? "false" : "true",
                                           properties)
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(620, 460);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(620, 460);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                EUI::ECompare widget(&owner);
                widget.setVertical(vertical);
                widget.setValue(value);
                widget.setHover(variant == "hover");
                widget.setEnabled(!variant.startsWith("disabled"));
                if (beforeSlot)
                    widget.setBeforeWidget(new CompareContent(QColor("#6080c0")));
                if (afterSlot)
                    widget.setAfterWidget(new CompareContent(QColor("#d0a050")));
                if (handleSlot)
                    widget.setHandleWidget(new CompareContent(QColor("#80c060")));
                if (variant == "images" || variant == "alpha-images")
                {
                    widget.setBeforeSource(
                        QUrl::fromLocalFile(
                            output.absoluteFilePath(variant == "alpha-images" ? "before-alpha.png" : "before.png"))
                            .toString());
                    widget.setAfterSource(
                        QUrl::fromLocalFile(
                            output.absoluteFilePath(variant == "alpha-images" ? "after-alpha.png" : "after.png"))
                            .toString());
                }
                if (variant == "missing")
                {
                    widget.setBeforeSource("file:///missing-compare.png");
                    widget.setAfterSource("file:///missing-compare.png");
                }
                widget.setGeometry(40, 40, width, height);
                owner.show();
                widget.show();
                QTest::qWait(60);
                for (int i = 0; i < 100; ++i)
                {
                    bool loading = false;
                    for (auto *image : widget.findChildren<EUI::EImage *>())
                        loading |= image->status() == EUI::EImage::Loading;
                    if (!loading)
                        break;
                    QTest::qWait(10);
                }
                QSignalSpy expectedMoved(reference, SIGNAL(moved(double))), actualMoved(&widget, &EUI::ECompare::moved);
                const auto eval = [&](QString code)
                {
                    QQmlExpression e(qmlContext(reference), reference, code);
                    auto result = e.evaluate();
                    if (e.hasError())
                        qFatal("%s", qPrintable(e.error().toString()));
                    return result;
                };
                bool expectedResult = true, actualResult = true;
                if (variant == "set-low" || variant == "set-high" || variant == "repeat" || variant == "infinite")
                {
                    double next = variant == "set-low"    ? -10
                                  : variant == "set-high" ? 110
                                  : variant == "repeat"   ? 50
                                                          : std::numeric_limits<double>::infinity();
                    expectedResult =
                        eval(variant == "infinite" ? "setValue(Infinity)" : QString("setValue(%1)").arg(next)).toBool();
                    actualResult = widget.setValue(next);
                }
                if (variant == "focus" || variant == "key" || variant == "disabled-key" || variant == "home" ||
                    variant == "end")
                {
                    reference->forceActiveFocus();
                    widget.setFocus();
                    if (variant != "focus")
                    {
                        auto key = (variant == "key" || variant == "disabled-key") ? Qt::Key_Right
                                   : variant == "home"                             ? Qt::Key_Home
                                                                                   : Qt::Key_End;
                        QTest::keyClick(&view, key);
                        QTest::keyClick(&widget, key);
                    }
                }
                if (variant == "click" || variant == "disabled-click" || variant == "drag" || variant == "hover")
                {
                    const auto send =
                        [&](QEvent::Type type, QPoint point, Qt::MouseButton button, Qt::MouseButtons buttons)
                    {
                        const QPoint originalPoint = QPoint(40, 40) + point;
                        QMouseEvent original(type,
                                             QPointF(originalPoint),
                                             QPointF(originalPoint),
                                             QPointF(view.mapToGlobal(originalPoint)),
                                             button,
                                             buttons,
                                             {});
                        QMouseEvent actual(type,
                                           QPointF(point),
                                           QPointF(widget.mapTo(&owner, point)),
                                           QPointF(widget.mapToGlobal(point)),
                                           button,
                                           buttons,
                                           {});
                        QApplication::sendEvent(&view, &original);
                        QApplication::sendEvent(&widget, &actual);
                    };
                    QPoint point(width / 4, height / 4);
                    if (variant == "hover")
                    {
                        QObject *area = nullptr;
                        for (auto *child : reference->findChildren<QObject *>())
                            if (child->inherits("QQuickMouseArea"))
                                area = child;
                        if (!area)
                            qFatal("No hover area");
                        QHoverEvent enter(QEvent::HoverEnter, QPointF(0, 0), QPointF(-1, -1));
                        QHoverEvent move(QEvent::HoverMove, QPointF(point), QPointF(-1, -1));
                        QApplication::sendEvent(area, &enter);
                        QApplication::sendEvent(area, &move);
                        QMouseEvent actual(QEvent::MouseMove, QPointF(point), Qt::NoButton, Qt::NoButton, {});
                        QApplication::sendEvent(&widget, &actual);
                    }
                    else
                    {
                        send(QEvent::MouseButtonPress, point, Qt::LeftButton, Qt::LeftButton);
                        if (variant == "drag")
                        {
                            point = QPoint(width * 3 / 4, height * 3 / 4);
                            send(QEvent::MouseMove, point, Qt::NoButton, Qt::LeftButton);
                        }
                        send(QEvent::MouseButtonRelease, point, Qt::LeftButton, {});
                    }
                }
                if (variant == "reset-slots")
                {
                    reference->setProperty("beforeComponent",
                                           QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                    reference->setProperty("afterComponent",
                                           QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                    widget.setBeforeWidget(nullptr);
                    widget.setAfterWidget(nullptr);
                }
                if (reference->hasActiveFocus())
                {
                    QApplication::setActiveWindow(&owner);
                    widget.setFocus();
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
                QTest::qWait(30);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timed out");
                auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                     actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maximum = 0;
                for (int y = 0; y < 460; ++y)
                    for (int x = 0; x < 620; ++x)
                    {
                        auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool matched = !different &&
                                     qAbs(reference->property("value").toDouble() - widget.value()) < .0001 &&
                                     expectedMoved.size() == actualMoved.size() && expectedResult == actualResult;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"referenceValue", reference->property("value").toDouble()},
                                           {"widgetsValue", widget.value()},
                                           {"referenceMoved", expectedMoved.size()},
                                           {"widgetsMoved", actualMoved.size()},
                                           {"referenceResult", expectedResult},
                                           {"widgetsResult", actualResult},
                                           {"referenceFocus", reference->hasActiveFocus()},
                                           {"widgetsFocus", widget.hasFocus()}});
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
            auto *widget = new EUI::ECompare(&owner);
            auto *first  = new CompareContent(Qt::red);
            widget->setAfterWidget(first);
            QPointer<EUI::ECompare> safe(widget);
            QObject::connect(first, &QObject::destroyed, &owner, [&] { delete safe.data(); });
            widget->setAfterWidget(new CompareContent(Qt::green));
            check("destroy-callback-deletes-owner", !safe);
        }
        {
            EUI::ECompare widget(&owner);
            auto *first = new CompareContent(Qt::red);
            widget.setBeforeWidget(first);
            bool entered = false;
            QPointer<QWidget> nested;
            QObject::connect(first,
                             &QObject::destroyed,
                             &owner,
                             [&]
                             {
                                 if (!entered)
                                 {
                                     entered = true;
                                     nested  = new CompareContent(Qt::blue);
                                     widget.setBeforeWidget(nested);
                                 }
                             });
            widget.setBeforeWidget(new CompareContent(Qt::green));
            check("replacement-reentry", entered && nested && widget.isAncestorOf(nested));
        }
        {
            EUI::ECompare widget(&owner);
            auto *parent = new CompareContent(Qt::red);
            auto *nested = new CompareContent(Qt::green, parent);
            widget.setAfterWidget(parent);
            widget.setAfterWidget(nested);
            check("nested-replacement-retained", widget.isAncestorOf(nested));
            widget.setBeforeWidget(nested);
            check("cross-slot-rejected", nested->parentWidget() == &widget);
            widget.setAfterWidget(&owner);
            check("ancestor-rejected", widget.parentWidget() == &owner);
            delete nested;
            QCoreApplication::processEvents();
            widget.setValue(75);
            widget.grab();
            check("external-content-deleted", widget.value() == 75);
        }
        {
            auto *widget = new EUI::ECompare(&owner);
            QPointer<EUI::ECompare> safe(widget);
            QObject::connect(widget, &EUI::ECompare::moved, &owner, [&] { delete safe.data(); });
            widget->setValue(75);
            check("moved-deletes-owner", !safe);
        }
        {
            auto *widget = new EUI::ECompare(&owner);
            QPointer<EUI::ECompare> safe(widget);
            auto *handle = new CompareContent(Qt::green);
            QObject::connect(handle, &QObject::objectNameChanged, &owner, [&] { delete safe.data(); });
            widget->setHandleWidget(handle);
            check("handle-name-deletes-owner", !safe);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("Compare %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
