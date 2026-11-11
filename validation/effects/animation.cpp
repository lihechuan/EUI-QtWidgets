#include <QDir>
#include <QFile>
#include <QHash>
#include <QTest>
#include <cmath>
#include <limits>
#include <memory>
#include <QObject>
#include <QJSValue>
#include <QPainter>
#include <QPointer>
#include <QJsonArray>
#include <QMatrix4x4>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QStringList>
#include <QVariantMap>
#include <QApplication>
#include <QEasingCurve>
#include <QPainterPath>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QGraphicsEffect>
#include <QVariantAnimation>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "controls/basic/EBasic.h"
#include "controls/effects/EEffects.h"

#define private public
#include EUI_REFERENCE_ANIMATION_HEADER
#include EUI_REFERENCE_ANIMATION_SOURCE
#undef private

class AnimationPattern : public QWidget
{
public:
    explicit AnimationPattern(QWidget *parent) : QWidget(parent) { setAttribute(Qt::WA_NoSystemBackground); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor(property("alpha").toBool() ? "#996080c0" : "#6080c0"));
        if (!property("child").toBool())
            painter.fillRect(QRect(7, 5, qMax(0, qMin(12, width() - 7)), qMax(0, qMin(10, height() - 5))),
                             QColor("#ffd060"));
    }
};

class AnimationSpot : public QWidget
{
public:
    explicit AnimationSpot(QWidget *parent) : QWidget(parent) { setAttribute(Qt::WA_NoSystemBackground); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#ffd060"));
    }
};

class AnimationCanvas : public QWidget
{
public:
    explicit AnimationCanvas(QWidget *parent) : QWidget(parent) { setAttribute(Qt::WA_NoSystemBackground); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setPen(QPen(QColor("#6080c0"), 2));
        painter.setBrush(QColor("#80ffd060"));
        if (kind == "primitives")
        {
            painter.drawEllipse(QRect(5, 5, 30, 20));
            painter.drawEllipse(QRectF(40.5, 5.5, 30, 20));
            const QLine lines[]{QLine(5, 35, 35, 45), QLine(5, 45, 35, 35)};
            const QLineF fractional[]{QLineF(40.5, 35.5, 70.5, 45.5)};
            const QPoint points[]{QPoint(80, 5), QPoint(85, 10)};
            const QPointF pointFs[]{QPointF(90.5, 5.5), QPointF(95.5, 10.5)};
            painter.drawLines(lines, 2);
            painter.drawLines(fractional, 1);
            painter.drawPoints(points, 2);
            painter.drawPoints(pointFs, 2);
            const QPoint polygon[]{QPoint(100, 5), QPoint(125, 25), QPoint(95, 25)};
            const QPointF polygonF[]{QPointF(130.5, 5.5), QPointF(155.5, 25.5), QPointF(125.5, 25.5)};
            painter.drawPolygon(polygon, 3);
            painter.drawPolygon(polygonF, 3, Qt::WindingFill);
            painter.drawPolyline(polygon, 3);
            painter.drawPolyline(polygonF, 3);
            painter.drawConvexPolygon(polygon, 3);
            painter.drawConvexPolygon(polygonF, 3);
            painter.drawRect(QRectF(5.5, 55.5, 35, 20));
        }
        else if (kind == "clips")
        {
            painter.save();
            painter.setClipRegion(QRegion(5, 5, 80, 60).subtracted(QRegion(20, 20, 20, 20)));
            painter.fillRect(rect(), QColor("#6080c0"));
            painter.restore();
            painter.translate(100, 0);
            QPainterPath path;
            path.addEllipse(QRectF(5, 5, 70, 60));
            painter.setClipPath(path);
            painter.fillRect(rect(), QColor("#ffd060"));
            painter.setClipping(false);
            painter.fillRect(QRectF(5, 70, 70, 10), QColor("#f56c6c"));
        }
        else if (kind == "text")
        {
            QFont font = painter.font();
            font.setPixelSize(17);
            painter.setFont(font);
            painter.drawText(QPointF(5.5, 25.5), QString::fromUtf8("EUI 中文 abc"));
            font.setBold(true);
            font.setUnderline(true);
            painter.setFont(font);
            painter.drawText(QPointF(5, 60), QString::fromUtf8("状态 Text 123"));
        }
        else if (kind == "images")
        {
            QImage image(8, 8, QImage::Format_ARGB32_Premultiplied);
            image.fill(QColor("#806080c0"));
            for (int y = 0; y < 8; ++y)
                for (int x = 0; x < 8; ++x)
                    if ((x + y) % 3 == 0)
                        image.setPixelColor(x, y, QColor("#ffd060"));
            const auto pixmap = QPixmap::fromImage(image);
            painter.drawImage(QRectF(5.5, 5.5, 35, 35), image, QRectF(0, 0, 8, 8));
            painter.drawPixmap(QRectF(50.5, 5.5, 35, 35), pixmap, QRectF(0, 0, 8, 8));
            painter.drawTiledPixmap(QRectF(95.5, 5.5, 70, 35), pixmap, QPointF(2.5, 1.5));
        }
        else
        {
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setBrushOrigin(QPointF(3, 4));
            painter.setBackground(QColor("#6080c0"));
            painter.setBackgroundMode(Qt::OpaqueMode);
            painter.setBrush(QBrush(QColor("#ffd060"), Qt::Dense4Pattern));
            painter.drawRect(QRectF(5.5, 5.5, 70, 60));
            painter.save();
            painter.translate(90.5, 15.5);
            painter.rotate(17);
            painter.setOpacity(.4);
            painter.setCompositionMode(QPainter::CompositionMode_Multiply);
            QPainterPath path;
            path.moveTo(0, 0);
            path.cubicTo(20, 50, 40, -10, 60, 40);
            path.closeSubpath();
            painter.drawPath(path);
            painter.restore();
            painter.setRenderHint(QPainter::Antialiasing, false);
            painter.setCompositionMode(QPainter::CompositionMode_Source);
            painter.fillRect(QRectF(5, 75, 70, 15), QColor("#8067c23a"));
        }
    }

public:
    QString kind;
};

int painterChecks(const QDir &output)
{
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString kind : {"primitives", "clips", "text", "images", "state"})
        {
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(260, 160);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            AnimationCanvas canvas(&owner);
            canvas.kind = kind;
            canvas.setGeometry(30, 20, 200, 120);
            owner.show();
            QTest::qWait(10);
            const auto expected                    = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            QPointer<QAbstractAnimation> animation = EUI::EAnimation::play(&canvas, "pulse", 1000);
            if (!animation)
                qFatal("Painter animation rejected");
            animation->pause();
            animation->setCurrentTime(0);
            const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int difference = 0, largest = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y), b = expected.pixelColor(x, y);
                    const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                           qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                    difference += delta > 1;
                    largest = qMax(largest, delta);
                }
            EUI::EAnimation::stop(&canvas);
            const auto name     = QString("%1-%2").arg(dark ? "dark" : "light", kind);
            const bool restored = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32) == expected;
            const bool matched  = actual.size() == expected.size() && difference == 0 && restored;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"restored", restored},
                                       {"difference", difference},
                                       {"largestDelta", largest}});
            failures += !matched;
            if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
            {
                actual.save(output.filePath(name + "-widgets.png"));
                expected.save(output.filePath(name + "-reference.png"));
            }
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write painter animation report");
    report.write(QJsonDocument(QJsonObject{{"reference", "native-unanimated"},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    return failures ? 1 : 0;
}

int stateChecks(const QDir &output)
{
    EAnimation reference;
    QQuickItem referenceTarget;
    referenceTarget.setSize(QSizeF(80, 40));
    QWidget target;
    target.setAttribute(Qt::WA_DontShowOnScreen);
    target.resize(80, 40);
    QJsonArray samples;
    int failures      = 0;
    const auto record = [&](const QString &name, bool matched)
    {
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
        failures += !matched;
    };
    record("effects", reference.effects() == EUI::EAnimation::effects());
    const auto check =
        [&](const QString &name, const QString &effect, const QVariantMap &options, bool overload = false)
    {
        const bool expected = reference.play(&referenceTarget, effect, options);
        QPointer<QAbstractAnimation> actual =
            overload ? EUI::EAnimation::play(&target, effect) : EUI::EAnimation::play(&target, effect, options);
        record(name + "-accepted", expected == bool(actual));
        if (expected && actual)
        {
            const auto &animation = reference.m_controllers.value(&referenceTarget)->m_animation;
            record(name + "-duration", actual->duration() == animation.duration());
            record(name + "-easing",
                   static_cast<QVariantAnimation *>(actual.data())->easingCurve() == animation.easingCurve());
        }
        reference.stop(&referenceTarget);
        EUI::EAnimation::stop(&target);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    };
    check("default-options", "fadeIn", {});
    check("default-overload", "fadeIn", {}, true);
    check("zero-duration", "fadeIn", {{"duration", 0}});
    check("maximum-duration", "fadeIn", {{"duration", std::numeric_limits<int>::max()}});
    check("negative-duration", "fadeIn", {{"duration", -1}});
    check("fractional-duration", "fadeIn", {{"duration", 1.5}});
    check("string-duration", "fadeIn", {{"duration", "100"}});
    check("boolean-duration", "fadeIn", {{"duration", true}});
    check("null-duration", "fadeIn", {{"duration", QVariant()}});
    check("infinite-duration", "fadeIn", {{"duration", qInf()}});
    check("zero-distance", "slideInLeft", {{"distance", 0}});
    check("fractional-distance", "slideInLeft", {{"distance", 12.25}});
    check("maximum-distance", "slideInLeft", {{"distance", 1000000}});
    check("excessive-distance", "slideInLeft", {{"distance", 1000001}});
    check("negative-distance", "slideInLeft", {{"distance", -1}});
    check("nan-distance", "slideInLeft", {{"distance", qQNaN()}});
    check("linear-easing", "fadeIn", {{"easing", QEasingCurve::Linear}});
    check("last-easing", "fadeIn", {{"easing", QEasingCurve::OutInBounce}});
    check("excessive-easing", "fadeIn", {{"easing", QEasingCurve::OutInBounce + 1}});
    check("fractional-easing", "fadeIn", {{"easing", 1.5}});
    check("unknown-option", "fadeIn", {{"speed", 1}});
    check("unknown-effect", "missing", {});
    check("empty-effect", "", {});
    record("null-target", !reference.play(nullptr, "fadeIn") && !EUI::EAnimation::play(nullptr, "fadeIn"));
    reference.play(&referenceTarget, "fadeOut", {{"duration", 0}});
    EUI::EAnimation::play(&target, "fadeOut", 0);
    record("out-retained", referenceTarget.opacity() == 0 && target.graphicsEffect());
    reference.stop(&referenceTarget);
    EUI::EAnimation::stop(&target);
    record("stop-restored", referenceTarget.opacity() == 1 && !target.graphicsEffect());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write animation state report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}

int scrollFrames(const QDir &output, const QString &imports)
{
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString effect : {"fadeIn", "fadeOut", "slideInUp", "slideOutDown", "scaleIn", "scaleOut", "pulse"})
        {
            const QColor background(dark ? "#141414" : "white");
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(imports);
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:360;height:240;color:'%1';"
                                      "property var animator:EAnimation;EAnimateOnScroll{objectName:'tested';"
                                      "x:120;y:80;width:80;height:40;duration:1000;enterEffect:'%2';leaveEffect:'%2';"
                                      "Rectangle{anchors.fill:parent;color:'#6080c0'}"
                                      "Rectangle{x:7;y:5;width:12;height:10;color:'#ffd060'}}}")
                                  .arg(background.name(), effect)
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(360, 240);
            view.show();
            auto *tested         = root->findChild<QQuickItem *>("tested");
            auto *target         = qobject_cast<QQuickItem *>(tested->property("target").value<QObject *>());
            const auto singleton = root->property("animator");
            auto *referenceObject =
                singleton.value<QObject *>() ? singleton.value<QObject *>() : singleton.value<QJSValue>().toQObject();
            auto *reference = referenceObject && referenceObject->inherits("EAnimation")
                                  ? static_cast<EAnimation *>(referenceObject)
                                  : nullptr;
            if (!target || !reference)
                qFatal("Missing scroll animation target or singleton");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(360, 240);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, background);
            owner.setPalette(palette);
            AnimationPattern pattern(&owner);
            pattern.setGeometry(120, 80, 80, 40);
            EUI::EAnimateOnScroll control(&owner);
            control.setTarget(&pattern);
            control.setDuration(1000);
            control.setEnterEffect(effect);
            control.setLeaveEffect(effect);
            owner.show();
            QTest::qWait(30);
            reference->stop(target);
            EUI::EAnimation::stop(&pattern);
            const bool inside = !effect.contains("Out");
            QVariant result;
            if (!QMetaObject::invokeMethod(tested, "animate", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, inside)))
                qFatal("Cannot invoke scroll animation");
            const bool actualResult = control.animate(inside);
            auto *controller        = reference->m_controllers.value(target);
            QPointer<QAbstractAnimation> animation;
            for (auto *child : pattern.findChildren<QAbstractAnimation *>(QString(), Qt::FindDirectChildrenOnly))
                if (child->state() == QAbstractAnimation::Running)
                    animation = child;
            if (!result.toBool() || !actualResult || !controller || !animation)
                qFatal("Scroll animation unexpectedly rejected");
            controller->m_animation.pause();
            animation->pause();
            for (int time : {0, 125, 250, 500, 750, 1000})
            {
                controller->m_animation.setCurrentTime(time);
                animation->setCurrentTime(time);
                QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(360, 240);
                    auto *item = static_cast<QQuickItem *>(root);
                    item->setParentItem(capture.contentItem());
                    rendering.initialize(nullptr);
                    referenceImage = rendering.grab();
                    item->setParentItem(view.contentItem());
                    rendering.invalidate();
                }
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Scroll animation capture failed");
                referenceImage = grab->image();
#endif
                referenceImage    = referenceImage.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != referenceImage.size())
                    qFatal("Scroll animation capture size mismatch");
                int difference = 0, largest = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = referenceImage.pixelColor(x, y);
                        const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                               qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                        difference += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const auto name    = QString("%1-%2-%3").arg(dark ? "dark" : "light", effect).arg(time);
                const bool matched = difference == 0;
                failures += !matched;
                samples.append(QJsonObject{
                    {"case", name}, {"matched", matched}, {"difference", difference}, {"largestDelta", largest}});
                if (!matched)
                {
                    actual.save(output.filePath(name + "-widgets.png"));
                    referenceImage.save(output.filePath(name + "-reference.png"));
                }
            }
            EUI::EAnimation::stop(&pattern);
            reference->stop(target);
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write scroll animation frame report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 2)
        qFatal("animation_parity output [effect|state] [variant]");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    if (argc == 3 && QString::fromLocal8Bit(argv[2]) == "state")
        return stateChecks(output);
    if (argc == 3 && QString::fromLocal8Bit(argv[2]) == "painter")
        return painterChecks(output);
    if (argc == 4 && QString::fromLocal8Bit(argv[2]) == "scroll")
        return scrollFrames(output, QString::fromLocal8Bit(argv[3]));
    EAnimation referenceAnimation;
    if (referenceAnimation.effects() != EUI::EAnimation::effects())
        qFatal("Animation effect inventories differ");
    QJsonArray samples;
    int failures          = 0;
    const QString variant = argc >= 4 ? QString::fromLocal8Bit(argv[3]) : "default";
    const int width       = variant == "odd" ? 81 : variant == "tiny" ? 1 : variant == "wide" ? 160 : 80;
    const int height      = variant == "odd" ? 41 : variant == "tiny" ? 1 : variant == "wide" ? 20 : 40;
    const bool rectangle  = variant.startsWith("rectangle");
    const bool nested     = variant == "rectangle-nested";
    const bool overflow   = variant == "rectangle-overflow" || nested;
    const QPoint spot     = overflow ? QPoint(70, 30) : QPoint(7, 5);
    const QSize spotSize =
        overflow ? QSize(40, 30) : QSize(qMax(0, qMin(12, width - 7)), qMax(0, qMin(10, height - 5)));
    for (bool dark : {false, true})
        for (const auto &effect : referenceAnimation.effects())
        {
            if (argc >= 3 && QString::fromLocal8Bit(argv[2]) != "*" && effect != QString::fromLocal8Bit(argv[2]))
                continue;
            const QColor background(dark ? "#141414" : "white");
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            QQmlComponent component(view.engine());
            component.setData(QString("import QtQuick 2.15\nRectangle{width:360;height:240;color:'%1';"
                                      "Item{objectName:'target';x:120;y:80;width:%2;height:%3;"
                                      "Rectangle{anchors.fill:parent;color:'%4'}"
                                      "%5Rectangle{x:%6;y:%7;width:%8;height:%9;color:'#ffd060'}%10}}")
                                  .arg(background.name())
                                  .arg(width)
                                  .arg(height)
                                  .arg(variant == "alpha" ? "#996080c0" : "#6080c0")
                                  .arg(nested ? "Rectangle{x:60;y:20;width:20;height:10;color:'transparent';" : "")
                                  .arg(spot.x() - (nested ? 60 : 0))
                                  .arg(spot.y() - (nested ? 20 : 0))
                                  .arg(spotSize.width())
                                  .arg(spotSize.height())
                                  .arg(nested ? "}" : "")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(360, 240);
            view.show();
            auto *target = root->findChild<QQuickItem *>("target");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(360, 240);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, background);
            owner.setPalette(palette);
            std::unique_ptr<QWidget> ownedPattern(rectangle ? static_cast<QWidget *>(new EUI::ERectangle(&owner))
                                                            : new AnimationPattern(&owner));
            auto &pattern = *ownedPattern;
            pattern.setGeometry(120, 80, width, height);
            pattern.setProperty("alpha", variant == "alpha");
            pattern.setProperty("child", variant == "child");
            if (rectangle)
            {
                static_cast<EUI::ERectangle &>(pattern).setColor(QColor("#6080c0"));
                QWidget *parent = &pattern;
                if (nested)
                {
                    auto *middle = new EUI::ERectangle(parent);
                    middle->setColor(Qt::transparent);
                    middle->setGeometry(60, 20, 20, 10);
                    parent = middle;
                }
                auto *child = new EUI::ERectangle(parent);
                child->setColor(QColor("#ffd060"));
                child->setGeometry(QRect(spot - (nested ? QPoint(60, 20) : QPoint()), spotSize));
            }
            if (variant == "child")
            {
                auto *spot = new AnimationSpot(&pattern);
                spot->setGeometry(7, 5, 12, 10);
            }
            owner.show();
            QTest::qWait(10);
            const QVariantMap options{{"duration", 1000}, {"distance", 24}};
            const bool accepted                    = referenceAnimation.play(target, effect, options);
            QPointer<QAbstractAnimation> animation = EUI::EAnimation::play(&pattern, effect, options);
            if (!accepted || !animation)
                qFatal("Animation unexpectedly rejected");
            auto *controller = referenceAnimation.m_controllers.value(target);
            controller->m_animation.pause();
            animation->pause();
            for (int time : {0, 125, 250, 500, 750, 1000})
            {
                controller->m_animation.setCurrentTime(time);
                animation->setCurrentTime(time);
                const bool clockMatched = controller->m_animation.currentTime() == animation->currentTime();
                const QRectF source(pattern.geometry());
                const QRectF local     = QRectF(QPointF(), QSizeF(pattern.size())).united(QRectF(spot, spotSize));
                const auto mapped      = target->itemTransform(static_cast<QQuickItem *>(root), nullptr).mapRect(local);
                const auto *render     = pattern.graphicsEffect();
                const bool transformed = render && (time < animation->duration() || target->opacity() < 1);
                const auto expectedBounds  = transformed ? source.united(mapped).adjusted(-1, -1, 1, 1) : mapped;
                const auto actualBounds    = render ? render->boundingRectFor(source) : source;
                const bool geometryMatched = qAbs(expectedBounds.x() - actualBounds.x()) < .001 &&
                                             qAbs(expectedBounds.y() - actualBounds.y()) < .001 &&
                                             qAbs(expectedBounds.width() - actualBounds.width()) < .001 &&
                                             qAbs(expectedBounds.height() - actualBounds.height()) < .001;
                QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(360, 240);
                    auto *item = static_cast<QQuickItem *>(root);
                    item->setParentItem(capture.contentItem());
                    rendering.initialize(nullptr);
                    reference = rendering.grab();
                    item->setParentItem(view.contentItem());
                    rendering.invalidate();
                }
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Animation capture failed");
                reference = grab->image();
#endif
                reference         = reference.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != reference.size())
                    qFatal("Animation capture size mismatch");
                int difference = 0, largest = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = reference.pixelColor(x, y);
                        const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                               qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                        difference += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const auto name    = QString("%1-%2-%3").arg(dark ? "dark" : "light", effect).arg(time);
                const bool matched = difference == 0 && clockMatched && geometryMatched;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"difference", difference},
                                           {"largestDelta", largest},
                                           {"clockMatched", clockMatched},
                                           {"geometryMatched", geometryMatched}});
                if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
                {
                    actual.save(output.filePath(name + "-widgets.png"));
                    reference.save(output.filePath(name + "-reference.png"));
                }
            }
            EUI::EAnimation::stop(&pattern);
            referenceAnimation.stop(target);
        }
    if (samples.isEmpty())
        qFatal("No animation cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write animation report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
