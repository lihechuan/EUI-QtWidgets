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
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EAcrylic.h"
#include "style/ETheme.h"

class SourceWidget : public QWidget
{
public:
    explicit SourceWidget(QWidget *parent);
    void setImage(const QImage &image);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QPixmap m_image;
};

SourceWidget::SourceWidget(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_NoSystemBackground);
}
void SourceWidget::setImage(const QImage &image)
{
    m_image = QPixmap::fromImage(image);
    update();
}
void SourceWidget::paintEvent(QPaintEvent *)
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
        qFatal("acrylic_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    for (const QString kind : {"pattern", "second", "gradient", "alpha"})
    {
        QImage image(240, 160, QImage::Format_ARGB32_Premultiplied);
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
            {
                QColor color = x < 48 ? QColor("#ef5350") : x < 120 ? QColor("#4caf50") : QColor("#42a5f5");
                if (y % 37 < 9)
                    color = QColor("#f9d34d");
                if (kind == "second")
                    color = QColor(255 - color.red(), 255 - color.green(), 255 - color.blue());
                if (kind == "gradient")
                    color = QColor(x, y, (x + y) % 256);
                if (kind == "alpha")
                    color.setAlpha((x + y) % 3 == 0 ? 0 : 100);
                image.setPixelColor(x, y, color);
            }
        image.save(output.filePath(kind + ".png"));
    }
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString mode : {"default",
                                   "no-source",
                                   "blur0",
                                   "blur1",
                                   "blur64",
                                   "blur128",
                                   "blur-negative",
                                   "blur-over",
                                   "tint0",
                                   "tint1",
                                   "tint-alpha",
                                   "tint-color",
                                   "noise0",
                                   "noise1",
                                   "radius0",
                                   "radius16",
                                   "radius-over",
                                   "radius-negative",
                                   "odd",
                                   "tiny",
                                   "zero-width",
                                   "zero-height",
                                   "source-limited",
                                   "source-small",
                                   "outside",
                                   "transparent-source",
                                   "gradient-source",
                                   "disabled",
                                   "hidden",
                                   "move",
                                   "resize",
                                   "source-refresh",
                                   "color-change",
                                   "source-live",
                                   "source-frozen",
                                   "source-move",
                                   "source-resize",
                                   "source-hidden",
                                   "source-parent-move",
                                   "panel-parent-move"})
        {
            if (argc == 4 && mode != QString::fromLocal8Bit(argv[3]))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const QString name     = (dark ? "dark-" : "light-") + mode;
            const int width        = mode == "odd" ? 121 : mode == "tiny" ? 1 : mode == "zero-width" ? 0 : 160;
            const int height       = mode == "odd" ? 61 : mode == "tiny" ? 1 : mode == "zero-height" ? 0 : 100;
            const int sourceWidth  = mode == "source-limited" ? 800 : mode == "source-small" ? 40 : 240;
            const int sourceHeight = mode == "source-small" ? 40 : 160;
            const int left         = mode == "outside" ? 200 : mode == "source-limited" ? 160 : 30;
            const int blur         = mode == "blur0"           ? 0
                                     : mode == "blur1"         ? 1
                                     : mode == "blur64"        ? 64
                                     : mode == "blur128"       ? 128
                                     : mode == "blur-negative" ? -2
                                     : mode == "blur-over"     ? 200
                                                               : 32;
            const qreal radius     = mode == "radius0"           ? 0
                                     : mode == "radius16"        ? 16
                                     : mode == "radius-over"     ? 100
                                     : mode == "radius-negative" ? -2
                                                                 : 8;
            const qreal tint       = mode == "tint0" ? 0 : mode == "tint1" ? 1 : .7;
            const qreal noise      = mode == "noise0" ? 0 : mode == "noise1" ? 1 : .025;
            const QString color    = mode == "tint-alpha" ? "#804090d0" : mode == "tint-color" ? "#709040" : QString();
            const QString kind     = mode == "transparent-source" ? "alpha"
                                     : mode == "gradient-source"  ? "gradient"
                                                                  : "pattern";
            const QString imageUrl = QUrl::fromLocalFile(output.filePath(kind + ".png")).toString(QUrl::FullyEncoded);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\n"
                        "Rectangle{width:400;height:240;color:ETheme.dark?'#141414':'white';"
                        "Component.onCompleted:ETheme.setDark(%1)\n"
                        "Item{objectName:'sourceParent';width:400;height:240;"
                        "Image{id:backdrop;objectName:'source';source:'%2';width:%3;height:%4;smooth:false}}"
                        "Item{objectName:'panelParent';width:400;height:240;"
                        "EAcrylic{objectName:'tested';x:%5;y:20;width:%6;height:%7;sourceItem:%8;"
                        "blurRadius:%9;radius:%10;tintOpacity:%11;noiseOpacity:%12;visible:%13;%14}}}")
                    .arg(dark ? "true" : "false")
                    .arg(imageUrl)
                    .arg(sourceWidth)
                    .arg(sourceHeight)
                    .arg(left)
                    .arg(width)
                    .arg(height)
                    .arg(mode == "no-source" ? "null" : "backdrop")
                    .arg(blur)
                    .arg(radius)
                    .arg(tint)
                    .arg(noise)
                    .arg(mode == "hidden" ? "false" : "true")
                    .arg(color.isEmpty() ? "" : "tintColor:'" + color + "';")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(400, 240);
            view.show();
            auto *tested          = root->findChild<QQuickItem *>("tested");
            auto *referenceSource = root->findChild<QQuickItem *>("source");
            if (referenceSource->property("status").toInt() != 1)
                qFatal("Acrylic source image not ready");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(400, 240);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            QWidget sourceParent(&owner), panelParent(&owner);
            sourceParent.setGeometry(0, 0, 400, 240);
            panelParent.setGeometry(0, 0, 400, 240);
            sourceParent.setAttribute(Qt::WA_NoSystemBackground);
            panelParent.setAttribute(Qt::WA_NoSystemBackground);
            SourceWidget source(&sourceParent);
            source.setGeometry(0, 0, sourceWidth, sourceHeight);
            source.setImage(QImage(output.filePath(kind + ".png")));
            EUI::EAcrylic acrylic(&panelParent);
            acrylic.setGeometry(left, 20, width, height);
            acrylic.setBlurRadius(blur);
            acrylic.setRadius(radius);
            acrylic.setTintOpacity(tint);
            acrylic.setNoiseOpacity(noise);
            if (!color.isEmpty())
                acrylic.setTintColor(QColor(color));
            if (mode != "no-source")
                acrylic.setSourceItem(&source);
            if (mode == "source-hidden")
            {
                referenceSource->setVisible(false);
                source.hide();
            }
            acrylic.setVisible(mode != "hidden");
            QSignalSpy referenceReady(tested, SIGNAL(readyChanged()));
            QSignalSpy nativeReady(&acrylic, &EUI::EAcrylic::readyChanged);
            owner.show();
            const bool expectedReady = mode != "no-source" && mode != "hidden" && width > 0 && height > 0;
            if (expectedReady)
            {
                QElapsedTimer timer;
                timer.start();
                while (timer.elapsed() < 2000 && (!tested->property("ready").toBool() || !acrylic.ready()))
                    QTest::qWait(10);
            }
            else
                QTest::qWait(40);
            bool refreshed = true;
            if (mode == "source-live")
            {
                tested->setProperty("live", true);
                acrylic.setLive(true);
                QTest::qWait(100);
            }
            const int referenceCount = referenceReady.size(), nativeCount = nativeReady.size();
            if (mode == "move" || mode == "resize" || mode == "source-refresh" || mode == "source-live" ||
                mode == "source-frozen" || mode == "color-change" || mode == "source-move" || mode == "source-resize" ||
                mode == "source-parent-move" || mode == "panel-parent-move")
            {
                if (mode == "move")
                {
                    tested->setX(60);
                    acrylic.move(60, 20);
                }
                if (mode == "resize")
                {
                    tested->setWidth(123);
                    tested->setHeight(73);
                    acrylic.resize(123, 73);
                }
                if (mode == "source-move")
                {
                    referenceSource->setX(15);
                    referenceSource->setY(5);
                    source.move(15, 5);
                }
                if (mode == "source-parent-move")
                {
                    root->findChild<QQuickItem *>("sourceParent")->setX(15);
                    sourceParent.move(15, 0);
                }
                if (mode == "panel-parent-move")
                {
                    root->findChild<QQuickItem *>("panelParent")->setX(15);
                    panelParent.move(15, 0);
                }
                if (mode == "source-resize")
                {
                    referenceSource->setWidth(200);
                    referenceSource->setHeight(140);
                    source.resize(200, 140);
                }
                if (mode == "color-change")
                {
                    tested->setProperty("tintColor", QColor("#709040"));
                    acrylic.setTintColor(QColor("#709040"));
                }
                if (mode == "source-refresh" || mode == "source-live" || mode == "source-frozen")
                {
                    referenceSource->setProperty("source", QUrl::fromLocalFile(output.filePath("second.png")));
                    source.setImage(QImage(output.filePath("second.png")));
                    if (mode == "source-refresh")
                    {
                        QMetaObject::invokeMethod(tested, "refresh");
                        acrylic.refresh();
                    }
                }
                QElapsedTimer timer;
                timer.start();
                const int completions = mode == "source-live" ? 3 : 1;
                while (mode != "source-frozen" && timer.elapsed() < 2000 &&
                       (referenceReady.size() < referenceCount + completions ||
                        nativeReady.size() < nativeCount + completions))
                    QTest::qWait(10);
                if (mode == "source-frozen")
                {
                    QTest::qWait(100);
                    refreshed = referenceReady.size() == referenceCount && nativeReady.size() == nativeCount;
                }
                else
                    refreshed = referenceReady.size() > referenceCount && nativeReady.size() > nativeCount;
                if (mode == "source-live")
                {
                    tested->setProperty("live", false);
                    acrylic.setLive(false);
                }
            }
            if (mode == "disabled")
            {
                tested->setEnabled(false);
                acrylic.setEnabled(false);
            }
            QTest::qWait(20);
            QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(400, 240);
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
                qFatal("Acrylic capture failed");
            reference = grab->image();
#endif
            reference         = reference.convertToFormat(QImage::Format_ARGB32);
            const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (reference.size() != actual.size())
                qFatal("Acrylic capture size mismatch");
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
            const bool state = acrylic.ready() == expectedReady &&
                               tested->property("ready").toBool() == expectedReady &&
                               acrylic.size() == QSize(qRound(tested->width()), qRound(tested->height())) &&
                               acrylic.tintColor() == tested->property("tintColor").value<QColor>() &&
                               acrylic.radius() == tested->property("radius").toDouble() &&
                               acrylic.blurRadius() == tested->property("blurRadius").toInt() &&
                               acrylic.tintOpacity() == tested->property("tintOpacity").toDouble() &&
                               acrylic.noiseOpacity() == tested->property("noiseOpacity").toDouble() && refreshed;
            const bool matched = !difference && state;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"difference", difference},
                                       {"largestDelta", largest},
                                       {"state", state},
                                       {"referenceReady", tested->property("ready").toBool()},
                                       {"widgetsReady", acrylic.ready()},
                                       {"refreshed", refreshed},
                                       {"widgetsWidth", acrylic.width()},
                                       {"referenceWidth", tested->width()},
                                       {"matched", matched}});
            actual.save(output.filePath(name + "-widgets.png"));
            reference.save(output.filePath(name + "-reference.png"));
        }
    if (samples.isEmpty())
        qFatal("No acrylic cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write acrylic report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
