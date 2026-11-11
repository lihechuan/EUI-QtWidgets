#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QScrollBar>
#include <QQmlEngine>
#include <QJsonArray>
#include <QQuickView>
#include <QQuickItem>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EScrollbar.h"
#include "style/ETheme.h"
#include "style/EControlStyle.h"

namespace
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
class ReferenceRenderControl : public QQuickRenderControl
{
public:
    explicit ReferenceRenderControl(QWindow *window) : m_window(window) {}

    QWindow *renderWindow(QPoint *offset) override
    {
        if (offset)
            *offset = QPoint();
        return m_window;
    }

private:
    QWindow *m_window;
};
#endif
QJsonObject compareImages(const QImage &reference, const QImage &native)
{
    if (reference.size() != native.size())
        qFatal("Capture dimensions differ");
    int difference = 0, maximum = 0;
    QJsonArray examples;
    for (int y = 0; y < reference.height(); ++y)
        for (int x = 0; x < reference.width(); ++x)
        {
            const auto a = reference.pixelColor(x, y), b = native.pixelColor(x, y);
            if (a != b)
            {
                ++difference;
                maximum = qMax(maximum, qMax(qAbs(a.alpha() - b.alpha()), qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())))));
                if (examples.size() < 12)
                    examples.append(QJsonObject{{"x", x}, {"y", y}, {"reference", a.name(QColor::HexArgb)}, {"native", b.name(QColor::HexArgb)}});
            }
        }
    return {{"differentPixels", difference}, {"maxDelta", maximum}, {"examples", examples}};
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("org_chart_scroll_overlap imports output");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const bool opaque = argc > 3 && QString::fromLocal8Bit(argv[3]) == "opaque";
    for (const QString mode : {"ordinary", "shared"})
        for (bool dark : {false, true})
        {
            EUI::ETheme::instance()->setDark(dark);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            QQmlEngine engine;
            QWindow host;
            host.setFlag(Qt::Tool);
            host.setFlag(Qt::WindowDoesNotAcceptFocus);
            host.setScreen(QGuiApplication::primaryScreen());
            host.resize(800, 448);
            host.show();
            ReferenceRenderControl rendering(&host);
            QQuickWindow view(&rendering);
            auto *qmlEngine = &engine;
#else
            QQuickView view;
            view.setOpacity(0);
            auto *qmlEngine = view.engine();
#endif
            view.setColor(Qt::transparent);
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            qmlEngine->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(qmlEngine);
            component.setData(QString("import EUI 1.0\nimport EUI.Private 1.0\nimport QtQuick 2.15\nimport QtQuick.Controls 2.15\n"
                "Rectangle{width:800;height:448;color:%2;Component.onCompleted:ETheme.setDark(%1);"
                "Flickable{x:24;y:24;width:220;height:110;clip:true;contentWidth:1364;contentHeight:192;contentX:1144;contentY:82;"
                "ScrollBar.horizontal:ScrollHandle{objectName:'horizontal'} ScrollBar.vertical:ScrollHandle{objectName:'vertical'}}}")
                .arg(dark ? "true" : "false", opaque ? (dark ? "'#141414'" : "'white'") : "'transparent'").toUtf8(), QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            auto *rootItem = qobject_cast<QQuickItem *>(root);
            rootItem->setParent(view.contentItem());
            rootItem->setParentItem(view.contentItem());
            rendering.initialize(nullptr);
#else
            view.setContent(QUrl(), &component, root);
#endif
            view.resize(800, 448);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAttribute(Qt::WA_TranslucentBackground, !opaque);
            if (opaque)
            {
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, dark ? QColor("#141414") : QColor(Qt::white));
                owner.setPalette(palette);
            }
            owner.resize(800, 448);
            QAbstractScrollArea ordinary(&owner);
            EUI::EScrollbar shared(&owner);
            ordinary.hide();
            shared.hide();
            auto *area = mode == "ordinary" ? &ordinary : static_cast<QAbstractScrollArea *>(&shared);
            area->setGeometry(24, 24, 220, 110);
            area->setFrameShape(QFrame::NoFrame);
            area->setStyleSheet("QAbstractScrollArea{border:0;background:transparent;}");
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            if (mode == "ordinary")
                EUI::EControlStyle::installScrollHandles(area);
            area->horizontalScrollBar()->setPageStep(220);
            area->verticalScrollBar()->setPageStep(110);
            area->horizontalScrollBar()->setRange(0, 1144);
            area->verticalScrollBar()->setRange(0, 82);
            area->horizontalScrollBar()->setValue(1144);
            area->verticalScrollBar()->setValue(82);
            area->show();
            owner.show();
            QTest::qWait(150);
            if (view.size() != QSize(800, 448))
                view.resize(800, 448);
            const auto captureOriginal = [&]()
            {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                return rendering.grab().convertToFormat(QImage::Format_ARGB32);
#else
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timeout");
                return capture->image().convertToFormat(QImage::Format_ARGB32);
#endif
            };
            auto *originalH = root->findChild<QQuickItem *>("horizontal");
            auto *originalV = root->findChild<QQuickItem *>("vertical");
            QList<QScrollBar *> nativeBars;
            for (auto *bar : area->findChildren<QScrollBar *>())
                if (bar->isVisible())
                    nativeBars.append(bar);
            if (nativeBars.size() != 2 || !originalH || !originalV)
                qFatal("Missing scrollbar layers");
            for (auto *bar : nativeBars)
            {
                area->removeEventFilter(bar);
                area->viewport()->removeEventFilter(bar);
                bar->removeEventFilter(bar);
            }
            QJsonArray layers;
            for (const QString layer : {"both", "horizontal", "vertical"})
            {
                originalH->setVisible(layer != "vertical");
                originalV->setVisible(layer != "horizontal");
                for (auto *bar : nativeBars)
                    bar->setVisible(layer == "both" || (bar->orientation() == Qt::Horizontal ? layer == "horizontal" : layer == "vertical"));
                QTest::qWait(150);
                const auto original = captureOriginal();
                const auto native = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (!opaque && (original.pixelColor(0, 0).alpha() || native.pixelColor(0, 0).alpha()))
                    qFatal("Probe root is not transparent");
                const QString stem = QString("%1-%2-%3").arg(mode, dark ? "dark" : "light", layer);
                original.save(output.filePath(stem + "-reference.png"));
                native.save(output.filePath(stem + "-widgets.png"));
                auto result = compareImages(original, native);
                result.insert("layer", layer);
                result.insert("referenceIntersection", original.pixelColor(236, 125).name(QColor::HexArgb));
                result.insert("nativeIntersection", native.pixelColor(236, 125).name(QColor::HexArgb));
                result.insert("referenceOpacity", qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(originalV->property("contentItem")))->opacity());
                layers.append(result);
                failures += result.value("differentPixels").toInt() != 0;
            }
            samples.append(QJsonObject{{"mode", mode}, {"dark", dark}, {"layers", layers}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"total", samples.size() * 3}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
