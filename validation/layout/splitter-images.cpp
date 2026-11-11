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
#include <QMouseEvent>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "ESplitter.h"
#include "ESplitterPanel.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    Block(QSize size, QColor color, QWidget *parent) : QWidget(parent), m_size(size), m_color(color) {}

    QSize sizeHint() const override { return m_size; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), m_color);
    }

private:
    QSize m_size;
    QColor m_color;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QUICK_CONTROLS_HOVER_ENABLED", "1");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("splitter_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("vertical"),
                                       QString("handle-small"),
                                       QString("handle-large"),
                                       QString("collapsible-start"),
                                       QString("collapsible-end"),
                                       QString("collapsible-both"),
                                       QString("collapse-first"),
                                       QString("collapse-last"),
                                       QString("restore"),
                                       QString("hover"),
                                       QString("pressed"),
                                       QString("drag"),
                                       QString("lazy-drag"),
                                       QString("lazy-transparent"),
                                       QString("vertical-lazy-transparent"),
                                       QString("vertical-hover"),
                                       QString("vertical-pressed"),
                                       QString("vertical-lazy"),
                                       QString("button-hover"),
                                       QString("button-pressed"),
                                       QString("vertical-button-hover"),
                                       QString("vertical-button-pressed"),
                                       QString("minimum"),
                                       QString("maximum")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const bool vertical = variant.startsWith("vertical");
            const bool lazy     = variant.contains("lazy");
            const bool pointer  = variant == "hover" || variant == "pressed" || variant == "drag" || lazy ||
                                 variant == "vertical-hover" || variant == "vertical-pressed" ||
                                 variant.contains("button");
            const bool pressed       = pointer && !variant.endsWith("hover");
            const bool drag          = variant == "drag" || lazy;
            const int handle         = variant == "handle-small" ? 2 : variant == "handle-large" ? 12 : 6;
            const QStringList colors = variant.contains("transparent")
                                           ? QStringList{"transparent", "transparent", "transparent"}
                                           : QStringList{"#d1495b", "#278c78", "#4a78b8"};
            QString children;
            for (int i = 0; i < 3; ++i)
            {
                const bool collapsible = variant == "collapsible-both" || variant.startsWith("collapse-") ||
                                         variant == "restore" || variant == "collapsible-start" && i == 0 ||
                                         variant == "collapsible-end" && i == 1 || variant.contains("button") && i < 2;
                children += QString("ESplitterPanel{objectName:'panel%1';size:%2;implicitWidth:%3;implicitHeight:%4;"
                                    "collapsible:%5;min:%6;max:%7;"
                                    "Rectangle{anchors.fill:parent;color:'%8';}}")
                                .arg(i)
                                .arg(i == 0   ? "80"
                                     : i == 1 ? "50"
                                              : "undefined")
                                .arg(40 + i * 10)
                                .arg(20 + i * 12)
                                .arg(collapsible ? "true" : "false")
                                .arg(variant == "minimum" && i == 0 ? "100" : "0")
                                .arg(variant == "maximum" && i == 0 ? "25" : "Infinity")
                                .arg(colors[i]);
            }
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:400;height:280;"
                        "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1)\n"
                        "ESplitter{objectName:'tested';x:20;y:20;width:300;height:180;layout:'%2';lazy:%3;handleSize:%"
                        "4;%5}}")
                    .arg(dark ? "true" : "false", vertical ? "vertical" : "horizontal", lazy ? "true" : "false")
                    .arg(handle)
                    .arg(children)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(400, 280);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("tested");
            QWidget owner;
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(400, 280);
            EUI::ESplitter splitter(&owner);
            splitter.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
            splitter.setHandleWidth(handle);
            splitter.setOpaqueResize(!lazy);
            splitter.setGeometry(20, 20, 300, 180);
            QList<EUI::ESplitterPanel *> panels;
            for (int i = 0; i < 3; ++i)
            {
                auto *panel = new EUI::ESplitterPanel(&splitter);
                panel->setPanelSize(i == 0 ? QVariant(80) : i == 1 ? QVariant(50) : QVariant());
                panel->setCollapsible(variant == "collapsible-both" || variant.startsWith("collapse-") ||
                                      variant == "restore" || variant == "collapsible-start" && i == 0 ||
                                      variant == "collapsible-end" && i == 1 || variant.contains("button") && i < 2);
                panel->setMinimumExtent(variant == "minimum" && i == 0 ? 100 : 0);
                if (variant == "maximum" && i == 0)
                    panel->setMaximumExtent(25);
                panel->addWidget(new Block(QSize(40 + i * 10, 20 + i * 12), QColor(colors[i]), panel));
                splitter.addWidget(panel);
                panels.append(panel);
            }
            owner.show();
            splitter.show();
            QTest::qWait(30);
            if (variant.startsWith("collapse-") || variant == "restore")
            {
                const int index = variant == "collapse-last" ? 2 : 0;
                QMetaObject::invokeMethod(
                    root->findChild<QObject *>(QString("panel%1").arg(index)), "setCollapsed", Q_ARG(QVariant, true));
                panels[index]->setCollapsed(true);
                QTest::qWait(20);
                if (variant == "restore")
                {
                    QMetaObject::invokeMethod(
                        root->findChild<QObject *>("panel0"), "setCollapsed", Q_ARG(QVariant, false));
                    panels[0]->setCollapsed(false);
                    QTest::qWait(20);
                }
            }
            const auto *first = root->findChild<QQuickItem *>("panel0");
            QPoint expected   = QPoint(20, 20) + (vertical ? QPoint(150, qRound(first->height()) + handle / 2)
                                                           : QPoint(qRound(first->width()) + handle / 2, 90));
            QPoint actual     = splitter.pos() + splitter.handle(1)->geometry().center();
            if (variant.contains("button"))
            {
                expected += vertical ? QPoint(-11, 0) : QPoint(0, -14);
                actual += vertical ? QPoint(-10, 0) : QPoint(0, -13);
            }
            const QPoint shift      = drag ? (vertical ? QPoint(0, 30) : QPoint(30, 0)) : QPoint();
            const auto pressedState = [&]
            {
                if (reference->property("activeHandle").toInt() >= 0)
                    return true;
                QList<QQuickItem *> items{reference};
                for (int index = 0; index < items.size(); ++index)
                {
                    auto *item = items[index];
                    items.append(item->childItems());
                    if (item->property("textButton").toBool() && item->property("pressed").toBool())
                        return true;
                }
                return false;
            };
            const auto buttonHoverState = [&]
            {
                QList<QQuickItem *> items{reference};
                for (int index = 0; index < items.size(); ++index)
                {
                    auto *item = items[index];
                    items.append(item->childItems());
                    if (item->property("textButton").toBool() && item->isVisible() &&
                        item->contains(item->mapFromScene(expected)))
                    {
                        return item->property("hovered").toBool();
                    }
                }
                return false;
            };
            bool referencePressed = false;
            QVariant hover;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            if (pointer)
            {
                QEnterEvent enter(expected, expected, view.mapToGlobal(expected));
                QApplication::sendEvent(&view, &enter);
                QTest::mouseMove(&view, QPoint(390, 270));
                QTest::mouseMove(&view, expected);
                if (pressed)
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, expected);
                if (drag)
                    QTest::mouseMove(&view, expected + shift);
                QTest::qWait(20);
            }
            if (variant.contains("button") && !buttonHoverState())
                qFatal("Reference arrow did not enter hover state");
            referencePressed = pressedState();
            if (referencePressed != pressed)
                qFatal("Reference splitter pressed state differs from requested state");
            auto *collapse = root->findChild<QQuickItem *>("splitterCollapseEnd");
            if (collapse)
            {
                QQmlExpression hoverExpression(
                    qmlContext(collapse->parentItem()), collapse->parentItem(), "SplitHandle.hovered");
                hover = hoverExpression.evaluate();
                if (hoverExpression.hasError())
                    qFatal("Cannot inspect splitter hover state");
            }
#endif
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(400, 280);
                auto *item = static_cast<QQuickItem *>(root);
                item->setParentItem(capture.contentItem());
                rendering.initialize(nullptr);
                rendering.grab();
                const auto sendMouse =
                    [&](QEvent::Type type, const QPoint &position, Qt::MouseButton button, Qt::MouseButtons buttons)
                {
                    QMouseEvent event(
                        type, position, position, capture.mapToGlobal(position), button, buttons, Qt::NoModifier);
                    QApplication::sendEvent(&capture, &event);
                };
                if (pointer)
                {
                    sendMouse(QEvent::MouseMove, QPoint(390, 270), Qt::NoButton, Qt::NoButton);
                    sendMouse(QEvent::MouseMove, expected, Qt::NoButton, Qt::NoButton);
                    if (pressed)
                        sendMouse(QEvent::MouseButtonPress, expected, Qt::LeftButton, Qt::LeftButton);
                    if (drag)
                        sendMouse(QEvent::MouseMove, expected + shift, Qt::NoButton, Qt::LeftButton);
                    QTest::qWait(20);
                }
                referencePressed = pressedState();
                if (referencePressed != pressed)
                    qFatal("Qt 5 splitter replay state mismatch");
                referenceImage = rendering.grab();
                if (pressed)
                    sendMouse(QEvent::MouseButtonRelease, expected + shift, Qt::LeftButton, Qt::NoButton);
                item->setParentItem(view.contentItem());
                rendering.invalidate();
            }
#else
            auto grab = view.contentItem()->grabToImage();
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Splitter capture failed");
            referenceImage = grab->image();
#endif
            if (pointer)
            {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                if (pressed)
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, expected + shift);
#endif
                QTest::mouseMove(owner.windowHandle(), QPoint(390, 270));
                QTest::mouseMove(owner.windowHandle(), actual);
                if (pressed)
                    QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual);
                if (drag)
                    QTest::mouseMove(owner.windowHandle(), actual + shift);
                QTest::qWait(20);
            }
            const auto original    = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actualImage = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (pressed)
                QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual + shift);
            if (actualImage.size() != original.size())
                qFatal("Splitter capture size mismatch");
            int difference = 0;
            for (int y = 0; y < actualImage.height(); ++y)
                for (int x = 0; x < actualImage.width(); ++x)
                {
                    const auto a = actualImage.pixelColor(x, y);
                    const auto b = original.pixelColor(x, y);
                    if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                        ++difference;
                }
            const bool matched = !difference;
            failures += !matched;
            actualImage.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"difference", difference},
                                       {"referencePressed", referencePressed},
                                       {"referenceHover", hover.toBool()},
                                       {"hoverPropertyValid", hover.isValid()}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write splitter images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
