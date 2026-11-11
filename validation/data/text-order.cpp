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
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EText.h"
#include "style/ETheme.h"

QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Rate software renderer unavailable");
    QImage image(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(view.devicePixelRatio());
    image.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&image);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return image;
#else
    auto grab = view.contentItem()->grabToImage();
    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
    if (grab->image().isNull() && !ready.wait(1500))
        qFatal("Rate capture failed");
    return grab->image();
#endif
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("text_order imports output");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QStringList texts{QString::fromUtf8("Hello 中文 é 🙂"),
                            QString::fromUtf8("ééé"),
                            QString::fromUtf8("🙂 é中文"),
                            QString::fromUtf8("مرحبا é بالعالم"),
                            QString::fromUtf8("Á Ö café"),
                            QString::fromUtf8("中文 é\nمرحبا é"),
                            QString::fromUtf8("ééé é"),
                            QString::fromUtf8("🙂 é 中文 é 🙂")};
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int index = 0; index < texts.size(); ++index)
            for (int pixelSize : {12, 14, 18})
            {
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setOpacity(0);
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    "import EUI 1.0\nimport QtQuick "
                    "2.15\nRectangle{width:320;height:128;EText{objectName:'text';x:20;y:20;width:280;height:80}}",
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                auto *label = root->findChild<QQuickItem *>("text");
                const QColor background(dark ? "#141414" : "white"), color(dark ? "#c0c4cc" : "#606266");
                root->setProperty("color", background);
                label->setProperty("text", texts[index]);
                label->setProperty("color", color);
                auto font = label->property("font").value<QFont>();
                font.setPixelSize(pixelSize);
                label->setProperty("font", font);
                view.setContent(QUrl(), &component, root);
                view.resize(320, 128);
                view.show();
                view.resize(320, 128);
                QTest::qWait(10);
                const auto expected = capture(view).convertToFormat(QImage::Format_ARGB32);
                QImage actual(expected.size(), QImage::Format_ARGB32_Premultiplied);
                actual.setDevicePixelRatio(view.devicePixelRatio());
                actual.fill(background);
                EUI::EText native(texts[index]);
                native.setFont(font);
                native.setColor(color);
                native.setAlignment((texts[index].isRightToLeft() ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignTop);
                native.resize(280, 80);
                QPainter painter(&actual);
                native.render(&painter, QPoint(20, 20), QRegion(), QWidget::DrawChildren);
                painter.end();
                actual        = actual.convertToFormat(QImage::Format_ARGB32);
                int different = 0, largest = 0;
                for (int y = 0; y < expected.height(); ++y)
                    for (int x = 0; x < expected.width(); ++x)
                    {
                        const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.alpha() - b.alpha()),
                                               qMax(qAbs(a.red() - b.red()),
                                                    qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                        different += delta != 0;
                        largest = qMax(largest, delta);
                    }
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(index).arg(pixelSize);
                expected.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                failures += different != 0;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", different == 0},
                                           {"differentPixels", different},
                                           {"maxDelta", largest}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write text order report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
