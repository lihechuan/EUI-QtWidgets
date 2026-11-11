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
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#include <QGraphicsOpacityEffect>

#include "EClip.h"
#include "EText.h"
#include "EShadow.h"
#include "EContainer.h"
#include "ERectangle.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("shadow_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString mode : {"default",
                                   "zero",
                                   "one",
                                   "four",
                                   "sixteen",
                                   "max",
                                   "negative-elevation",
                                   "over-elevation",
                                   "square",
                                   "round",
                                   "fraction-radius",
                                   "over-radius",
                                   "negative-radius",
                                   "color",
                                   "alpha",
                                   "transparent-shadow",
                                   "transparent-target",
                                   "alpha-target",
                                   "odd",
                                   "tiny",
                                   "short",
                                   "large",
                                   "disabled",
                                   "hidden",
                                   "text",
                                   "resize",
                                   "move",
                                   "theme",
                                   "color-change",
                                   "radius-change",
                                   "elevation-change",
                                   "reattach",
                                   "detach",
                                   "nested",
                                   "clip",
                                   "multiple",
                                   "multiple-remove-first",
                                   "multiple-remove-second",
                                   "multiple-delete-second",
                                   "multiple-color-first",
                                   "multiple-elevation-first",
                                   "multiple-reorder",
                                   "nested-effect-replaced",
                                   "effect-disabled",
                                   "target-reparent",
                                   "zero-width",
                                   "zero-height",
                                   "zero-size"})
        {
            if (argc == 4 && mode != QString::fromLocal8Bit(argv[3]))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const QString name  = (dark ? "dark-" : "light-") + mode;
            const bool nested   = mode == "nested" || mode == "clip" || mode == "nested-effect-replaced";
            const bool multiple = mode.startsWith("multiple");
            const int width     = mode == "zero-width" || mode == "zero-size" ? 0
                                  : mode == "odd"                             ? 121
                                  : mode == "tiny"                            ? 1
                                  : mode == "large"                           ? 220
                                                                              : 160;
            const int height    = mode == "zero-height" || mode == "zero-size" ? 0
                                  : mode == "odd"                              ? 61
                                  : mode == "tiny"                             ? 1
                                  : mode == "short"                            ? 8
                                                                               : 80;
            const int elevation = mode == "zero"                 ? 0
                                  : mode == "one"                ? 1
                                  : mode == "four"               ? 4
                                  : mode == "sixteen"            ? 16
                                  : mode == "max"                ? 32
                                  : mode == "negative-elevation" ? -4
                                  : mode == "over-elevation"     ? 48
                                                                 : 8;
            const qreal radius  = mode == "square"            ? 0
                                  : mode == "round"           ? 16
                                  : mode == "fraction-radius" ? 4.75
                                  : mode == "over-radius"     ? 100
                                  : mode == "negative-radius" ? -2
                                                              : 4;
            const QString tint  = mode == "color"                ? "#d04562"
                                  : mode == "alpha"              ? "#8045a062"
                                  : mode == "transparent-shadow" ? "transparent"
                                                                 : QString();
            const QString fill  = mode == "transparent-target" ? "transparent"
                                  : mode == "alpha-target"     ? "#80173958"
                                                               : "#173958";
            const QString content =
                mode == "text" ? "EText{x:10;y:10;width:140;height:30;text:'Shadow "
                                 "文本';color:'white';font.pixelSize:14;font.family:'Microsoft YaHei "
                                 "UI';horizontalAlignment:Text.AlignHCenter;verticalAlignment:Text.AlignVCenter}"
                               : "";
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\n"
                        "Rectangle{width:320;height:200;color:ETheme.dark?'#141414':'white';"
                        "Component.onCompleted:ETheme.setDark(%1)\n"
                        "%4{id:wrapper;objectName:'wrapper';x:%2;y:%3;width:180;height:100;"
                        "Rectangle{id:box;objectName:'target';x:%5;y:%6;width:%7;height:%8;radius:8;color:'%9';"
                        "EShadow{objectName:'tested';z:-1;radius:%10;elevation:%11;%12}%13%14}}}")
                    .arg(dark ? "true" : "false")
                    .arg(nested ? 60 : 0)
                    .arg(nested ? 50 : 0)
                    .arg(mode == "clip" ? "EClip" : "Item")
                    .arg(nested ? 5 : 50)
                    .arg(nested ? 5 : 60)
                    .arg(width)
                    .arg(height)
                    .arg(fill)
                    .arg(radius)
                    .arg(elevation)
                    .arg(tint.isEmpty() ? "" : "color:'" + tint + "';")
                    .arg(multiple ? "EShadow{objectName:'extra';z:-1;color:'#a03030';radius:12;elevation:16}" : "")
                    .arg(content)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(320, 200);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            QQuickRenderControl rendering;
            QQuickWindow capture(&rendering);
            capture.resize(320, 200);
            auto *referenceItem = static_cast<QQuickItem *>(root);
            if (mode == "clip")
                view.show();
            else
                referenceItem->setParentItem(capture.contentItem());
            rendering.initialize(nullptr);
            rendering.grab();
#else
            view.show();
#endif
            auto *tested          = root->findChild<QQuickItem *>("tested");
            auto *referenceTarget = root->findChild<QQuickItem *>("target");
            EUI::EContainer owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(320, 200);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            EUI::EContainer *wrapper = mode == "clip" ? new EUI::EClip(&owner) : new EUI::EContainer(&owner);
            wrapper->setGeometry(nested ? 60 : 0, nested ? 50 : 0, 180, 100);
            EUI::ERectangle target(nested ? wrapper : &owner);
            target.setGeometry(nested ? 5 : 50, nested ? 5 : 60, width, height);
            target.setRadius(8);
            target.setColor(QColor(fill));
            target.setBorderWidth(0);
            EUI::EShadow shadow(&owner);
            QPointer<EUI::EShadow> extra = new EUI::EShadow(&owner);
            shadow.setRadius(radius);
            shadow.setElevation(elevation);
            if (!tint.isEmpty())
                shadow.setColor(QColor(tint));
            shadow.attach(&target);
            if (multiple)
            {
                extra->setRadius(12);
                extra->setElevation(16);
                extra->setColor(QColor("#a03030"));
                extra->attach(&target);
            }
            if (mode == "text")
            {
                auto *text = new EUI::EText(QString::fromUtf8("Shadow 文本"), &target);
                text->setColor(Qt::white);
                auto font = text->font();
                font.setPixelSize(14);
                font.setFamily("Microsoft YaHei UI");
                text->setFont(font);
                text->setAlignment(Qt::AlignCenter);
                text->setGeometry(10, 10, 140, 30);
            }
            owner.show();
            QTest::qWait(30);
            if (mode == "disabled")
            {
                referenceTarget->setEnabled(false);
                target.setEnabled(false);
            }
            if (mode == "hidden")
            {
                referenceTarget->setVisible(false);
                target.hide();
            }
            if (mode == "resize")
            {
                referenceTarget->setWidth(123);
                referenceTarget->setHeight(73);
                target.resize(123, 73);
            }
            if (mode == "move")
            {
                referenceTarget->setX(80);
                referenceTarget->setY(40);
                target.move(80, 40);
            }
            if (mode == "color-change")
            {
                tested->setProperty("color", QColor("#709040"));
                shadow.setColor(QColor("#709040"));
            }
            if (mode == "radius-change")
            {
                tested->setProperty("radius", 19.5);
                shadow.setRadius(19.5);
            }
            if (mode == "elevation-change")
            {
                tested->setProperty("elevation", 20);
                shadow.setElevation(20);
            }
            if (mode == "theme")
            {
                QQmlComponent change(view.engine());
                change.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nItem{Component.onCompleted:ETheme.setDark(%1)}")
                        .arg(dark ? "false" : "true")
                        .toUtf8(),
                    QUrl());
                delete change.create();
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "white"));
                owner.setPalette(palette);
            }
            if (mode == "detach")
            {
                tested->setVisible(false);
                shadow.attach(nullptr);
            }
            if (mode == "reattach")
            {
                shadow.attach(nullptr);
                shadow.attach(&target);
            }
            if (mode == "multiple-remove-first")
            {
                tested->setVisible(false);
                shadow.attach(nullptr);
            }
            if (mode == "multiple-remove-second" || mode == "multiple-delete-second")
            {
                auto *item = root->findChild<QQuickItem *>("extra");
                if (mode == "multiple-remove-second")
                {
                    item->setVisible(false);
                    extra->attach(nullptr);
                }
                else
                {
                    delete item;
                    delete extra.data();
                }
            }
            if (mode == "multiple-color-first")
            {
                tested->setProperty("color", QColor("#2040a0"));
                shadow.setColor(QColor("#2040a0"));
            }
            if (mode == "multiple-elevation-first")
            {
                tested->setProperty("elevation", 24);
                shadow.setElevation(24);
            }
            if (mode == "multiple-reorder")
            {
                tested->setParentItem(nullptr);
                tested->setParentItem(referenceTarget);
                shadow.attach(nullptr);
                shadow.attach(&target);
            }
            if (mode == "nested-effect-replaced")
            {
                tested->setVisible(false);
                auto *effect = new QGraphicsOpacityEffect(&target);
                effect->setOpacity(1);
                target.setGraphicsEffect(effect);
            }
            if (mode == "effect-disabled")
            {
                tested->setVisible(false);
                target.graphicsEffect()->setEnabled(false);
            }
            if (mode == "target-reparent")
            {
                referenceTarget->setParentItem(root->findChild<QQuickItem *>("wrapper"));
                referenceTarget->setX(10);
                referenceTarget->setY(10);
                target.setParent(wrapper);
                target.move(10, 10);
                target.show();
            }
            QTest::qWait(20);
            if (mode == "clip")
            {
                bool clipReady = false;
                for (int attempt = 0; attempt < 200 && !clipReady; ++attempt)
                {
                    QTest::qWait(10);
                    for (auto *object : root->findChildren<QObject *>())
                        if (object->metaObject()->indexOfProperty("blurRadius") >= 0 &&
                            object->property("ready").toBool())
                            clipReady = true;
                }
                if (!clipReady)
                    qFatal("Shadow EClip reference not ready");
            }
            QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            if (mode == "clip")
                referenceItem->setParentItem(capture.contentItem());
            reference = rendering.grab();
            referenceItem->setParentItem(view.contentItem());
            rendering.invalidate();
#else
            auto grab = view.contentItem()->grabToImage();
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Shadow capture failed");
            reference = grab->image();
#endif
            reference         = reference.convertToFormat(QImage::Format_ARGB32);
            const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (mode == "clip" && target.geometry() != QRect(5, 5, width, height))
                qFatal("Shadow target layout moved unexpectedly");
            if (actual.size() != reference.size())
                qFatal("Shadow capture size mismatch: %dx%d / %dx%d (%s)",
                       reference.width(),
                       reference.height(),
                       actual.width(),
                       actual.height(),
                       qPrintable(name));
            int difference = 0, largest = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y), b = reference.pixelColor(x, y);
                    const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                           qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                    largest         = qMax(largest, delta);
                    difference += delta > 1;
                }
            auto *renderer = tested->childItems().isEmpty() ? nullptr : tested->childItems().first();
            if (!renderer)
                qFatal("Shadow renderer missing");
            const bool properties = renderer->property("color").value<QColor>() == shadow.color() &&
                                    qAbs(renderer->property("radius").toDouble() - shadow.radius()) < .00001 &&
                                    renderer->property("elevation").toInt() == shadow.elevation();
            const bool matched = !difference && properties;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"difference", difference},
                                       {"largestDelta", largest},
                                       {"properties", properties},
                                       {"matched", matched}});
            actual.save(output.filePath(name + "-widgets.png"));
            reference.save(output.filePath(name + "-reference.png"));
        }
    if (samples.isEmpty())
        qFatal("No shadow cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write shadow report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
