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

#include "EScrollbar.h"
#include "style/ETheme.h"

class Content : public QWidget
{
public:
    explicit Content(QWidget *parent) : QWidget(parent) {}

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#d9ecff"));
        for (int row = 0; row < 6; ++row)
            painter.fillRect(QRect(0, row * 50, 320, 24), QColor(row % 2 ? "#278c78" : "#4a78b8"));
    }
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
        qFatal("scrollbar_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("tiny"),
                                       QString("vertical"),
                                       QString("horizontal"),
                                       QString("small"),
                                       QString("equal"),
                                       QString("middle"),
                                       QString("bottom"),
                                       QString("mask"),
                                       QString("mask-small"),
                                       QString("mask-zero"),
                                       QString("always"),
                                       QString("disabled")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const QSize size = variant == "small"        ? QSize(40, 30)
                               : variant == "equal"      ? QSize(180, 120)
                               : variant == "vertical"   ? QSize(140, 300)
                               : variant == "horizontal" ? QSize(320, 80)
                                                         : QSize(320, 300);
            QString children;
            for (int row = 0; row < 6; ++row)
                children += QString("Rectangle{x:0;y:%1;width:320;height:24;color:'%2';}")
                                .arg(row * 50)
                                .arg(row % 2 ? "#278c78" : "#4a78b8");
            const QSize viewport = variant == "tiny" ? QSize(32, 28) : QSize(180, 120);
            const bool mask      = variant.startsWith("mask");
            const int maskSize   = variant == "mask-small" ? 7 : variant == "mask-zero" ? 0 : 40;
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
                        "EScrollbar{objectName:'tested';x:20;y:20;width:180;height:120;mask:%2;maskSize:%3;always:%4;"
                        "enabled:%5;"
                        "Rectangle{width:%6;height:%7;implicitWidth:width;implicitHeight:height;color:'#d9ecff';clip:"
                        "true;%8}}}")
                    .arg(dark ? "true" : "false", mask ? "true" : "false")
                    .arg(maskSize)
                    .arg(variant == "always" ? "true" : "false", variant == "disabled" ? "false" : "true")
                    .arg(size.width())
                    .arg(size.height())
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
            reference->setWidth(viewport.width());
            reference->setHeight(viewport.height());
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(400, 280);
            EUI::EScrollbar scroll(&owner);
            scroll.setGeometry(QRect(QPoint(20, 20), viewport));
            scroll.setAlways(variant == "always");
            scroll.setEnabled(variant != "disabled");
            auto *body = new Content(nullptr);
            body->setFixedSize(size);
            scroll.setWidget(body);
            scroll.setEdgeMask(mask);
            scroll.setMaskSize(maskSize);
            owner.show();
            scroll.show();
            QTest::qWait(30);
            const int left = variant == "middle" ? 60 : variant == "bottom" ? 9999 : 0;
            const int top  = variant == "middle" ? 70 : variant == "bottom" ? 9999 : 0;
            if (left || top)
            {
                QMetaObject::invokeMethod(reference, "setScrollTop", Q_ARG(QVariant, top));
                QMetaObject::invokeMethod(reference, "setScrollLeft", Q_ARG(QVariant, left));
                scroll.setScrollTop(top);
                scroll.setScrollLeft(left);
            }
            QTest::qWait(180);
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(400, 280);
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
                qFatal("Scrollbar capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Scrollbar capture size mismatch");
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
        qFatal("Cannot write scrollbar images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
