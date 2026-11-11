#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QVariantAnimation>
#include <QQuickItemGrabResult>

#include "EScrollbar.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("scrollbar_opacity imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &mode : {QString("hover"), QString("press"), QString("leave"), QString("disable")})
        {
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle {width:240;height:180;"
                                      "color:ETheme.dark?'#141414':'#ffffff'; Component.onCompleted:ETheme.setDark(%1);"
                                      "EScrollbar {objectName:'tested';x:20;y:20;width:180;height:120;"
                                      "Item {width:320;height:300;implicitWidth:width;implicitHeight:height}}}")
                                  .arg(dark ? "true" : "false")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(240, 180);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("tested");
            QQuickItem *bar = nullptr;
            QList<QQuickItem *> items{reference};
            for (int index = 0; index < items.size(); ++index)
            {
                auto *item = items[index];
                items.append(item->childItems());
                if (item->property("minimumSize").isValid() && item->property("orientation").toInt() == Qt::Vertical)
                    bar = item;
            }
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(240, 180);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, EUI::ETheme::instance()->background());
            owner.setPalette(palette);
            EUI::EScrollbar scroll(&owner);
            scroll.setGeometry(20, 20, 180, 120);
            auto *body = new QWidget;
            body->setFixedSize(320, 300);
            scroll.setWidget(body);
            owner.show();
            scroll.show();
            QTest::qWait(20);
            QScrollBar *actualBar = nullptr;
            for (auto *child : scroll.findChildren<QScrollBar *>())
                if (child->parentWidget() == &scroll && child->orientation() == Qt::Vertical)
                    actualBar = child;
            if (!bar || !actualBar)
                qFatal("scroll handle missing");
            auto *content = qobject_cast<QQuickItem *>(bar->property("contentItem").value<QObject *>());
            if (!content)
                qFatal("scroll handle content missing");
            QList<QQuickItem *> contents;
            for (auto *item : items)
                if (item->property("minimumSize").isValid())
                    if (auto *part = qobject_cast<QQuickItem *>(item->property("contentItem").value<QObject *>()))
                    {
                        contents.append(part);
                        for (auto *child : part->findChildren<QObject *>())
                            if (child->inherits("QQuickBehavior"))
                                child->setProperty("enabled", false);
                    }
            QTest::mouseMove(&view, QPoint(230, 170));
            actualBar->setAttribute(Qt::WA_UnderMouse, false);
            QEvent leave(QEvent::Leave);
            QApplication::sendEvent(actualBar, &leave);
            if (mode != "hover")
            {
                QTest::mouseMove(&view, QPoint(192, 38));
                actualBar->setAttribute(Qt::WA_UnderMouse, true);
                QEvent enter(QEvent::Enter);
                QApplication::sendEvent(actualBar, &enter);
                QTest::qWait(140);
            }
            if (mode == "hover")
            {
                QTest::mouseMove(&view, QPoint(192, 38));
                actualBar->setAttribute(Qt::WA_UnderMouse, true);
                QEvent enter(QEvent::Enter);
                QApplication::sendEvent(actualBar, &enter);
            }
            if (mode == "press")
            {
                QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(192, 38));
                actualBar->setSliderDown(true);
            }
            if (mode == "leave")
            {
                QTest::mouseMove(&view, QPoint(230, 170));
                actualBar->setAttribute(Qt::WA_UnderMouse, false);
                QApplication::sendEvent(actualBar, &leave);
            }
            if (mode == "disable")
            {
                reference->setEnabled(false);
                scroll.setEnabled(false);
            }
            const qreal start = mode == "hover" ? .45 : .75;
            const qreal end   = mode == "leave" ? .45 : mode == "press" ? .9 : mode == "disable" ? .2 : .75;
            auto *animation   = actualBar->findChild<QVariantAnimation *>("euiScrollHandleOpacity");
            QList<QVariantAnimation *> animations;
            for (auto *part : scroll.findChildren<QVariantAnimation *>("euiScrollHandleOpacity"))
                if (part->state() == QAbstractAnimation::Running)
                {
                    part->pause();
                    animations.append(part);
                }
            for (int elapsed : {0, 30, 60, 90, 120})
            {
                for (auto *part : animations)
                    part->setCurrentTime(elapsed);
                const qreal progress = elapsed / 120.;
                for (auto *part : contents)
                {
                    const qreal from = part == content ? start : mode == "hover" ? .45 : .6;
                    const qreal to   = part == content ? end : mode == "leave" ? .45 : mode == "disable" ? .2 : .6;
                    part->setOpacity(from + (to - from) * progress);
                    if (qAbs(part->opacity() - (from + (to - from) * progress)) > 1e-6)
                        qFatal("Reference opacity is not fixed");
                }
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("cannot capture scroll opacity");
                const auto expected = grab->image().convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int difference      = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = expected.pixelColor(x, y);
                        difference += qMax(qAbs(a.red() - b.red()),
                                           qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))) > 1;
                    }
                const auto name    = QString("%1-%2-%3").arg(dark ? "dark" : "light", mode).arg(elapsed);
                const bool matched = animation && animation->duration() == 120 && !difference;
                failures += !matched;
                samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"difference", difference}});
                actual.save(output.filePath(name + "-widgets.png"));
                expected.save(output.filePath(name + "-reference.png"));
            }
            if (mode == "press")
                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(230, 170));
        }
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(240, 180);
        EUI::EScrollbar scroll(&owner);
        scroll.resize(180, 120);
        auto *body = new QWidget;
        body->setFixedSize(320, 300);
        scroll.setWidget(body);
        owner.show();
        scroll.show();
        QTest::qWait(20);
        for (auto *bar : scroll.findChildren<QScrollBar *>())
            if (bar->parentWidget() == &scroll)
            {
                bar->setAttribute(Qt::WA_UnderMouse, true);
                QEvent enter(QEvent::Enter);
                QApplication::sendEvent(bar, &enter);
                bar->setAttribute(Qt::WA_UnderMouse, false);
                QEvent leave(QEvent::Leave);
                QApplication::sendEvent(bar, &leave);
            }
        bool matched = true;
        for (auto *animation : scroll.findChildren<QVariantAnimation *>("euiScrollHandleOpacity"))
            matched = matched && animation->state() == QAbstractAnimation::Stopped;
        failures += !matched;
        samples.append(QJsonObject{{"case", "immediate-enter-leave"}, {"matched", matched}});
    }
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write scroll opacity report");
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
