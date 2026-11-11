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
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EFlex.h"
#include "EFlexItem.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    Block(QSize size, QColor color, QWidget *parent) : QWidget(parent), m_size(size), m_color(color) {}

    QSize sizeHint() const override { return m_size; }
    void setColor(const QColor &color)
    {
        m_color = color;
        update();
    }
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
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("flex_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("wrap"),
                                       QString("vertical"),
                                       QString("vertical-wrap"),
                                       QString("dynamic-color"),
                                       QString("reverse"),
                                       QString("grow"),
                                       QString("shrink"),
                                       QString("max"),
                                       QString("order"),
                                       QString("self"),
                                       QString("justify"),
                                       QString("content-stretch"),
                                       QString("padding"),
                                       QString("odd")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const bool vertical = variant.startsWith("vertical") || variant == "dynamic-color";
            const bool elastic =
                variant == "grow" || variant == "shrink" || variant == "max" || variant == "order" || variant == "self";
            const bool wrap   = variant.contains("wrap") || variant == "content-stretch" || variant == "dynamic-color";
            const int width   = wrap || variant == "shrink" ? 110 : 240;
            const int height  = vertical && wrap ? 65 : 180;
            const int padding = variant == "padding" ? 9 : 0;
            const QString align = variant == "odd" ? "center" : "stretch";
            const QStringList colors{"#d1495b", "#278c78", "#4a78b8"};
            const QList<QSize> sizes{QSize(40, variant == "odd" ? 21 : 20), QSize(60, 32), QSize(50, 44)};
            QString children;
            for (int i = 0; i < 3; ++i)
            {
                if (elastic)
                    children += QString("EFlexItem{grow:%1;maxSize:%2;order:%3;alignSelf:'%4';Rectangle{implicitWidth:%"
                                        "5;implicitHeight:%6;anchors.fill:parent;color:'%7';}}")
                                    .arg(variant == "grow" || variant == "max" ? i + 1 : 0)
                                    .arg(variant == "max" && i == 0 ? 45 : QWIDGETSIZE_MAX)
                                    .arg(variant == "order" ? 2 - i : 0)
                                    .arg(variant == "self" && i == 0 ? "end" : "auto")
                                    .arg(sizes[i].width())
                                    .arg(sizes[i].height())
                                    .arg(colors[i]);
                else
                    children += QString("Rectangle{width:%1;height:%2;implicitWidth:%1;implicitHeight:%2;color:'%3';"
                                        "objectName:'block%4';}")
                                    .arg(sizes[i].width())
                                    .arg(sizes[i].height())
                                    .arg(colors[i])
                                    .arg(i);
            }
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:360;height:240;"
                                      "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1)\n"
                                      "EFlex{x:20;y:20;width:%2;height:%3;orientation:'%4';wrap:%5;reverse:%6;padding:%"
                                      "7;align:'%8';justify:'%9';alignContent:'%10';%11}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(width)
                                  .arg(height)
                                  .arg(vertical ? "vertical" : "horizontal",
                                       wrap ? "true" : "false",
                                       variant == "reverse" ? "true" : "false")
                                  .arg(padding)
                                  .arg(align,
                                       variant == "justify" ? "space-evenly" : "start",
                                       variant == "content-stretch" ? "stretch" : "start",
                                       children)
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(360, 240);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(360, 240);
            EUI::EFlex space(&owner);
            space.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
            space.setWrap(wrap);
            space.setReverse(variant == "reverse");
            space.setAlign(align);
            space.setJustify(variant == "justify" ? "space-evenly" : "start");
            space.setAlignContent(variant == "content-stretch" ? "stretch" : "start");
            space.contentLayout()->setContentsMargins(padding, padding, padding, padding);
            QList<Block *> blocks;
            for (int i = 0; i < 3; ++i)
            {
                auto *block = new Block(sizes[i], QColor(colors[i]), &space);
                blocks.append(block);
                if (elastic)
                {
                    auto *item = new EUI::EFlexItem(&space);
                    item->addWidget(block);
                    item->setGrow(variant == "grow" || variant == "max" ? i + 1 : 0);
                    item->setMaxSize(variant == "max" && i == 0 ? 45 : QWIDGETSIZE_MAX);
                    item->setOrder(variant == "order" ? 2 - i : 0);
                    item->setAlignSelf(variant == "self" && i == 0 ? "end" : "auto");
                    space.addWidget(item);
                }
                else
                    space.addWidget(block);
            }
            space.setGeometry(20, 20, width, height);
            owner.show();
            space.show();
            QTest::qWait(20);
            if (variant == "dynamic-color")
            {
                root->findChild<QObject *>("block2")->setProperty("color", QColor("#d9a529"));
                blocks[2]->setColor(QColor("#d9a529"));
                QTest::qWait(20);
            }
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
                qFatal("Flex capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Flex capture size mismatch");
            int difference = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y);
                    const auto b = original.pixelColor(x, y);
                    if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                        ++difference;
                }
            const bool matched = !difference;
            failures += !matched;
            actual.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
            samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"difference", difference}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write flex images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
