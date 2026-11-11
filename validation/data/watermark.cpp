#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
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
#include <QQuickItemGrabResult>

#include "EImage.h"
#include "EWatermark.h"
#include "EContainer.h"
#include "style/ETheme.h"

class WatermarkContent : public QWidget
{
public:
    using QWidget::QWidget;
    int clicks = 0;

protected:
    void mouseReleaseEvent(QMouseEvent *) override { ++clicks; }
};
class WatermarkFilter : public QObject
{
public:
    std::function<void(QObject *, QEvent *)> callback;
    bool eventFilter(QObject *object, QEvent *event) override
    {
        QPointer<QObject> guard(object);
        if (callback)
            callback(object, event);
        return !guard;
    }
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("Usage: watermark_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    QImage fixture(24, 16, QImage::Format_ARGB32);
    fixture.fill(QColor("#6080c0"));
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 12; ++x)
            fixture.setPixelColor(x, y, QColor("#c06080"));
    const QString fixturePath = output.absoluteFilePath("fixture.png");
    fixture.save(fixturePath);
    for (bool dark : {false, true})
        for (const QString &variant : {QString("default"),
                                       QString("text"),
                                       QString("lines"),
                                       QString("numbers"),
                                       QString("array"),
                                       QString("color"),
                                       QString("no-rotate"),
                                       QString("rotate"),
                                       QString("offset"),
                                       QString("gap"),
                                       QString("negative-gap"),
                                       QString("tile"),
                                       QString("zero-tile"),
                                       QString("font-gap"),
                                       QString("negative-font-gap"),
                                       QString("left"),
                                       QString("right"),
                                       QString("top"),
                                       QString("bottom"),
                                       QString("hanging"),
                                       QString("alphabetic"),
                                       QString("ideographic"),
                                       QString("image"),
                                       QString("image-cleared"),
                                       QString("image-flat"),
                                       QString("replace"),
                                       QString("resize"),
                                       QString("theme-change"),
                                       QString("content"),
                                       QString("opacity"),
                                       QString("custom-font"),
                                       QString("image-offset"),
                                       QString("image-gap"),
                                       QString("image-tile"),
                                       QString("null-array"),
                                       QString("false"),
                                       QString("long"),
                                       QString("host-removed"),
                                       QString("host-click"),
                                       QString("invalid-align"),
                                       QString("invalid-baseline"),
                                       QString("start-align"),
                                       QString("image-resize"),
                                       QString("odd"),
                                       QString("image-odd")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            QVariant content = QString("Watermark");
            if (variant == "default")
                content = QVariant();
            if (variant == "lines" || variant == "font-gap" || variant == "negative-font-gap")
                content = QStringLiteral("EUI 水印\nSecond line");
            if (variant == "numbers")
                content = 123.5;
            if (variant == "false")
                content = false;
            if (variant == "long")
                content = "A long watermark line spanning across tile width and wrapping to several lines";
            if (variant == "null-array")
                content = QVariantList{QVariant(), QString("Second"), QVariantMap{{"value", 1}}};
            if (variant == "array")
                content = QVariantList{QString("Line one"), QString("Line two"), 123};
            QString props;
            if (variant == "color")
                props = "color:'#c06080'";
            if (variant == "no-rotate")
                props = "rotate:0";
            if (variant == "rotate")
                props = "rotate:35";
            if (variant == "offset")
                props = "offset:Qt.point(-17,29)";
            if (variant == "gap")
                props = "gap:Qt.point(30,15)";
            if (variant == "negative-gap")
                props = "gap:Qt.point(-30,-15)";
            if (variant == "tile")
                props = "tileWidth:110;tileHeight:70";
            if (variant == "zero-tile")
                props = "tileWidth:0;tileHeight:0";
            if (variant == "font-gap")
                props = "fontGap:8";
            if (variant == "negative-font-gap")
                props = "fontGap:-8";
            if (variant == "left" || variant == "right")
                props = "textAlign:'" + variant + "'";
            if (variant == "top" || variant == "bottom" || variant == "hanging" || variant == "alphabetic" ||
                variant == "ideographic")
                props = "textBaseline:'" + variant + "'";
            if (variant == "image" || variant == "image-cleared" || variant == "image-flat" ||
                variant == "image-offset" || variant == "image-gap" || variant == "image-tile" ||
                variant == "image-resize" || variant == "image-odd")
                props = "image:'" + QUrl::fromLocalFile(fixturePath).toString() + "'";
            if (variant == "invalid-align")
                props = "textAlign:'invalid'";
            if (variant == "invalid-baseline")
                props = "textBaseline:'invalid'";
            if (variant == "start-align")
                props = "textAlign:'start'";
            if (variant == "opacity")
                props = "opacity:0.6";
            if (variant == "custom-font")
                props = "font.pixelSize:22;font.bold:true";
            if ((variant == "content" || variant == "host-removed" || variant == "host-click"))
                props = "contentComponent:Component{Rectangle{color:'#6080c0';MouseArea{anchors.fill:parent;onClicked:"
                        "host.clicks++}}}";
            if (variant == "image-flat")
                props += ";rotate:0";
            if (variant == "image-offset")
                props += ";offset:Qt.point(17,23)";
            if (variant == "image-gap")
                props += ";gap:Qt.point(23,17)";
            if (variant == "image-tile")
                props += ";tileWidth:101;tileHeight:73";
            const QString data = QString::fromUtf8(
                QJsonDocument(QJsonArray{QJsonValue::fromVariant(content)}).toJson(QJsonDocument::Compact));
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString(
                    "import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:host;property int "
                    "clicks:0;width:560;height:400;color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme."
                    "setDark(%1);EWatermark{objectName:'reference';x:20;y:20;width:360;height:220;content:(%2)[0];%3}}")
                    .arg(dark ? "true" : "false", data, props)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(560, 400);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(560, 400);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EWatermark widget(&owner);
            widget.setGeometry(20, 20, 360, 220);
            widget.setContent(content);
            if (variant == "color")
                widget.setColor(QColor("#c06080"));
            if (variant == "no-rotate")
                widget.setRotate(0);
            if (variant == "rotate")
                widget.setRotate(35);
            if (variant == "offset")
                widget.setOffset(QPointF(-17, 29));
            if (variant == "gap")
                widget.setGap(QPointF(30, 15));
            if (variant == "negative-gap")
                widget.setGap(QPointF(-30, -15));
            if (variant == "tile")
                widget.setTileSize(QSize(110, 70));
            if (variant == "zero-tile")
                widget.setTileSize(QSize(0, 0));
            if (variant == "font-gap")
                widget.setFontGap(8);
            if (variant == "negative-font-gap")
                widget.setFontGap(-8);
            if (variant == "left" || variant == "right")
                widget.setTextAlign(variant);
            if (variant == "top" || variant == "bottom" || variant == "hanging" || variant == "alphabetic" ||
                variant == "ideographic")
                widget.setTextBaseline(variant);
            if (variant == "image" || variant == "image-cleared" || variant == "image-flat" ||
                variant == "image-offset" || variant == "image-gap" || variant == "image-tile" ||
                variant == "image-resize" || variant == "image-odd")
                widget.setImage(QUrl::fromLocalFile(fixturePath));
            if (variant == "image-flat")
                widget.setRotate(0);
            if (variant == "image-offset")
                widget.setOffset(QPointF(17, 23));
            if (variant == "image-gap")
                widget.setGap(QPointF(23, 17));
            if (variant == "image-tile")
                widget.setTileSize(QSize(101, 73));
            if (variant == "invalid-align")
                widget.setTextAlign("invalid");
            if (variant == "invalid-baseline")
                widget.setTextBaseline("invalid");
            if (variant == "start-align")
                widget.setTextAlign("start");
            if (variant == "opacity")
                widget.setOpacity(0.6);
            if (variant == "custom-font")
            {
                auto f = widget.font();
                f.setPixelSize(22);
                f.setBold(true);
                widget.setFont(f);
            }
            if ((variant == "content" || variant == "host-removed" || variant == "host-click"))
            {
                auto *w = new WatermarkContent;
                w->setAutoFillBackground(true);
                auto p = w->palette();
                p.setColor(QPalette::Window, QColor("#6080c0"));
                w->setPalette(p);
                widget.setContentWidget(w);
            }
            owner.show();
            widget.show();
            QTest::qWait(120);
            if (view.size() != QSize(560, 400))
            {
                view.resize(560, 400);
                QTest::qWait(30);
            }
            if (variant == "host-removed")
            {
                QQmlExpression e(qmlContext(reference), reference, "contentComponent=null");
                e.evaluate();
                widget.setContentWidget(nullptr);
            }
            if (variant == "host-click")
            {
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(70, 70));
                QTest::mouseClick(widget.contentWidget(), Qt::LeftButton, Qt::NoModifier, QPoint(50, 50));
            }
            if (variant == "resize" || variant == "image-resize" || variant == "odd" || variant == "image-odd")
            {
                reference->setWidth(241);
                widget.resize(241, 220);
                if (variant.endsWith("odd"))
                {
                    reference->setHeight(157);
                    widget.resize(241, 157);
                }
            }
            if (variant == "replace")
            {
                reference->setProperty("content", "Changed");
                widget.setText("Changed");
            }
            if (variant == "image-cleared")
            {
                reference->setProperty("image", QUrl());
                widget.setImage(QUrl());
            }
            if (variant == "theme-change")
            {
                QQmlExpression e(
                    qmlContext(reference), reference, QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                e.evaluate();
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            QTest::qWait(70);
            const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
            auto capture =
                view.contentItem()->grabToImage(QSize(qRound(560 * captureScale), qRound(400 * captureScale)));
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (original.size() != actual.size())
                qFatal("Capture size mismatch");
            int different = 0, maxDelta = 0;
            for (int y = 0; y < original.height(); ++y)
                for (int x = 0; x < original.width(); ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int d = qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += d > 1;
                    maxDelta = qMax(maxDelta, d);
                }
            const bool state =
                widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                (variant != "host-click" || (root->property("clicks").toInt() == 1 &&
                                             static_cast<WatermarkContent *>(widget.contentWidget())->clicks == 1)) &&
                widget.gap() == reference->property("gap").toPointF() &&
                widget.rotate() == reference->property("rotate").toDouble();
            const bool matched = state && !different;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", different},
                                       {"maxDelta", maxDelta}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](QString name, bool ok)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", ok}});
            failures += !ok;
            qInfo() << name << ok;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(560, 400);
        owner.show();
        {
            auto *watermark = new EUI::EWatermark(&owner);
            QPointer<EUI::EWatermark> safe(watermark);
            auto *loader = watermark->findChild<EUI::EImage *>();
            QObject::connect(loader, &EUI::EImage::statusChanged, &owner, [&] { delete safe.data(); });
            watermark->setImage(QUrl::fromLocalFile(fixturePath));
            check("image-state-deletes-owner", !safe);
        }
        {
            auto *watermark = new EUI::EWatermark(&owner);
            QPointer<EUI::EWatermark> safe(watermark);
            WatermarkFilter filter;
            auto *content = new QWidget;
            content->installEventFilter(&filter);
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::ParentChange && safe)
                    safe->deleteLater();
            };
            watermark->setContentWidget(content);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("content-parent-defers-owner-deletion", !safe);
        }
        {
            EUI::EWatermark watermark(&owner);
            QPointer<QWidget> first = new QWidget;
            watermark.setContentWidget(first);
            watermark.setContentWidget(new QWidget);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("content-replaced", !first && watermark.contentWidget());
            delete watermark.contentWidget();
            watermark.resize(260, 160);
            check("content-destroyed", !watermark.contentWidget());
        }
    }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
