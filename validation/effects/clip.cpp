#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EClip.h"
#include "EText.h"
#include "ERectangle.h"
#include "style/ETheme.h"

class ImageWidget : public QWidget
{
public:
    explicit ImageWidget(const QImage &image, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QPixmap m_image;
};
ImageWidget::ImageWidget(const QImage &image, QWidget *parent) : QWidget(parent), m_image(QPixmap::fromImage(image))
{
    setAttribute(Qt::WA_NoSystemBackground);
}
void ImageWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.drawPixmap(rect(), m_image, m_image.rect());
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("clip_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    for (bool alpha : {false, true})
    {
        QImage image(240, 160, QImage::Format_ARGB32_Premultiplied);
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
            {
                QColor color = x < 48 ? QColor("#ef5350") : x < 120 ? QColor("#4caf50") : QColor("#42a5f5");
                if (y % 37 < 9)
                    color = QColor("#f9d34d");
                if (alpha)
                    color.setAlpha((x + y) % 3 == 0 ? 0 : 100);
                image.setPixelColor(x, y, color);
            }
        image.save(output.filePath(alpha ? "alpha.png" : "pattern.png"));
    }
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString mode :
             {"square",        "default",  "round",          "circle",     "fraction",    "negative",
              "over",          "odd",      "tiny",           "zero-width", "zero-height", "wide",
              "alpha",         "overflow", "text",           "empty",      "disabled",    "hidden",
              "radius-change", "resize",   "content-change", "move",       "nested",      "rounded-content"})
        {
            if (argc == 4 && mode != QString::fromLocal8Bit(argv[3]))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const QString name = (dark ? "dark-" : "light-") + mode;
            const int width    = mode == "wide"         ? 600
                                 : mode == "odd"        ? 121
                                 : mode == "tiny"       ? 1
                                 : mode == "zero-width" ? 0
                                                        : 160;
            const int height   = mode == "odd" ? 61 : mode == "tiny" ? 1 : mode == "zero-height" ? 0 : 100;
            const qreal radius = mode == "square" || mode == "resize" ? 0
                                 : mode == "round"                    ? 24
                                 : mode == "circle"                   ? 50
                                 : mode == "fraction"                 ? 12.75
                                 : mode == "negative"                 ? -2
                                 : mode == "over"                     ? 200
                                                                      : 8;
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            const QString url = QUrl::fromLocalFile(output.filePath(mode == "alpha" ? "alpha.png" : "pattern.png"))
                                    .toString(QUrl::FullyEncoded);
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\n"
                        "Rectangle{width:680;height:200;color:ETheme.dark?'#141414':'white';"
                        "Component.onCompleted:ETheme.setDark(%1)\n"
                        "EClip{objectName:'tested';x:20;y:20;width:%2;height:%3;radius:%4;"
                        "Image{objectName:'image';x:%5;y:%5;width:%6;height:%7;smooth:false;source:'%8';visible:%9}"
                        "%10%11}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(radius)
                    .arg(mode == "overflow" ? -20 : 0)
                    .arg(width + (mode == "overflow" ? 40 : 0))
                    .arg(height + (mode == "overflow" ? 40 : 0))
                    .arg(url)
                    .arg(mode == "empty" || mode == "rounded-content" ? "false" : "true")
                    .arg(mode == "text" ? "EText{x:5;y:10;width:150;height:30;text:'Clip "
                                          "文本';color:'white';font.family:'Microsoft YaHei UI';font.pixelSize:14}"
                                        : "")
                    .arg(mode == "nested" ? "EClip{x:10;y:10;width:80;height:60;radius:16;Rectangle{width:100;"
                                            "height:80;color:'#a04060'}}"
                         : mode == "rounded-content" ? "Rectangle{x:7;y:9;width:87;height:73;radius:12;"
                                                       "color:'#173958';border.width:2;border.color:'#90c070'}"
                                                     : "")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(680, 200);
            view.show();
            auto *tested         = root->findChild<QQuickItem *>("tested");
            auto *referenceImage = root->findChild<QQuickItem *>("image");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(680, 200);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            EUI::EClip clip(&owner);
            clip.setGeometry(20, 20, width, height);
            clip.setRadius(radius);
            ImageWidget image(QImage(output.filePath(mode == "alpha" ? "alpha.png" : "pattern.png")), &clip);
            image.setGeometry(mode == "overflow" ? -20 : 0,
                              mode == "overflow" ? -20 : 0,
                              width + (mode == "overflow" ? 40 : 0),
                              height + (mode == "overflow" ? 40 : 0));
            image.setVisible(mode != "empty" && mode != "rounded-content");
            if (mode == "rounded-content")
            {
                auto *surface = new EUI::ERectangle(&clip);
                surface->setGeometry(7, 9, 87, 73);
                surface->setRadius(12);
                surface->setColor(QColor("#173958"));
                surface->setBorderWidth(2);
                surface->setBorderColor(QColor("#90c070"));
            }
            if (mode == "text")
            {
                auto *text = new EUI::EText(QString::fromUtf8("Clip 文本"), &clip);
                text->setColor(Qt::white);
                auto font = text->font();
                font.setPixelSize(14);
                font.setFamily("Microsoft YaHei UI");
                text->setFont(font);
                text->setGeometry(5, 10, 150, 30);
            }
            if (mode == "nested")
            {
                auto *inner = new EUI::EClip(&clip);
                inner->setGeometry(10, 10, 80, 60);
                inner->setRadius(16);
                auto *fill = new QWidget(inner);
                fill->setGeometry(0, 0, 100, 80);
                fill->setAutoFillBackground(true);
                auto color = fill->palette();
                color.setColor(QPalette::Window, QColor("#a04060"));
                fill->setPalette(color);
            }
            owner.show();
            QTest::qWait(120);
            if (mode == "radius-change")
            {
                tested->setProperty("radius", 24);
                clip.setRadius(24);
            }
            if (mode == "resize")
            {
                tested->setWidth(123);
                tested->setHeight(73);
                clip.resize(123, 73);
            }
            if (mode == "content-change")
            {
                referenceImage->setWidth(100);
                referenceImage->setHeight(70);
                image.resize(100, 70);
            }
            if (mode == "move")
            {
                tested->setX(23);
                clip.move(23, 20);
            }
            if (mode == "hidden")
            {
                tested->setVisible(false);
                clip.hide();
            }
            if (mode == "disabled")
            {
                tested->setEnabled(false);
                clip.setEnabled(false);
            }
            QTest::qWait(100);
            if (referenceImage->property("status").toInt() != 1)
                qFatal("Clip source image not ready");
            if (mode != "hidden" && width > 0 && height > 0)
            {
                const int expected = mode == "nested" ? 2 : 1;
                auto readyCount    = [root]
                {
                    int count = 0;
                    for (auto *object : root->findChildren<QObject *>())
                        if (object->metaObject()->indexOfProperty("blurRadius") >= 0 &&
                            object->metaObject()->indexOfProperty("ready") >= 0 &&
                            object->property("width").toReal() > 0 && object->property("height").toReal() > 0 &&
                            object->property("ready").toBool())
                            ++count;
                    return count;
                };
                QElapsedTimer timer;
                timer.start();
                while (readyCount() != expected && timer.elapsed() < 2000)
                    QTest::qWait(5);
                if (readyCount() != expected)
                    qFatal("Clip reference capture not ready");
            }
            QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(680, 200);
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
                qFatal("Clip capture failed");
            reference = grab->image();
#endif
            reference         = reference.convertToFormat(QImage::Format_ARGB32);
            const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (reference.size() != actual.size())
                qFatal("Clip capture size mismatch");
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
            bool referenceContinuous = true, widgetsContinuous = true;
            if (mode == "rounded-content")
            {
                const qreal ratio = owner.devicePixelRatioF();
                const int center  = qRound((20 + 7 + 87 / 2.) * ratio);
                // Interior colors stay between fill and border; the theme background indicates a gap.
                for (int y = qCeil((20 + 9) * ratio + 1.5); y < qFloor((20 + 9 + 73) * ratio - 1.5); ++y)
                {
                    const int expected  = reference.pixelColor(center, y).blue();
                    const int observed  = actual.pixelColor(center, y).blue();
                    referenceContinuous = referenceContinuous && expected >= 87 && expected <= 113;
                    widgetsContinuous   = widgetsContinuous && observed >= 87 && observed <= 113;
                }
            }
            const bool matched = difference == 0;
            failures += !matched || !widgetsContinuous;
            samples.append(QJsonObject{{"case", name},
                                       {"difference", difference},
                                       {"largestDelta", largest},
                                       {"matched", matched},
                                       {"referenceContinuous", referenceContinuous},
                                       {"widgetsContinuous", widgetsContinuous}});
            actual.save(output.filePath(name + "-widgets.png"));
            reference.save(output.filePath(name + "-reference.png"));
        }
    if (samples.isEmpty())
        qFatal("No clip cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write clip report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
