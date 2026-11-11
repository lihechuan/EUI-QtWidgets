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

#include "EStaggeredLayout.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    Block(QSize size, QColor color, QWidget *parent) : QWidget(parent), m_size(size), m_color(color) {}

    QSize sizeHint() const override { return m_size; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
    void setColor(const QColor &color)
    {
        m_color = color;
        update();
    }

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
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("masonry_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("two-columns"),
                                       QString("one-column"),
                                       QString("zero-gap"),
                                       QString("hidden"),
                                       QString("zero-height"),
                                       QString("odd-width"),
                                       QString("tiny-width"),
                                       QString("dynamic-hide"),
                                       QString("dynamic-height"),
                                       QString("dynamic-columns"),
                                       QString("dynamic-color")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const int columns = variant == "two-columns" ? 2 : variant == "one-column" ? 1 : 3;
            const int gap     = variant == "zero-gap" ? 0 : 12;
            const int width   = variant == "odd-width" ? 301 : variant == "tiny-width" ? 12 : 300;
            const QList<QSize> sizes{QSize(80, 40),
                                     QSize(80, 60),
                                     QSize(80, variant == "zero-height" ? 0 : 25),
                                     QSize(80, 55),
                                     QSize(80, 30)};
            const QStringList colors{"#d1495b", "#278c78", "#4a78b8", "#bc7849", "#9463a5"};
            QString children;
            for (int index = 0; index < sizes.size(); ++index)
                children += QString("Rectangle{objectName:'tile%1';height:%2;color:'%3';visible:%4}")
                                .arg(index)
                                .arg(sizes[index].height())
                                .arg(colors[index], variant == "hidden" && index == 1 ? "false" : "true");
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:360;height:360;"
                        "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1)\n"
                        "EStaggeredLayout{objectName:'tested';x:20;y:20;width:%2;columns:%3;spacing:%4;%5}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(columns)
                    .arg(gap)
                    .arg(children)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(360, 360);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(360, 360);
            QWidget panel(&owner);
            auto *layout = new EUI::EStaggeredLayout(&panel);
            layout->setSizeConstraint(QLayout::SetNoConstraint);
            layout->setColumns(columns);
            layout->setSpacing(gap);
            QList<Block *> blocks;
            for (int index = 0; index < sizes.size(); ++index)
            {
                auto *block = new Block(sizes[index], QColor(colors[index]), &panel);
                layout->addWidget(block);
                block->setVisible(!(variant == "hidden" && index == 1));
                blocks.append(block);
            }
            panel.setGeometry(20, 20, width, 300);
            owner.show();
            panel.show();
            QTest::qWait(20);
            auto *reference = root->findChild<QQuickItem *>("tested");
            if (variant == "dynamic-hide")
            {
                root->findChild<QQuickItem *>("tile1")->setVisible(false);
                blocks[1]->hide();
            }
            if (variant == "dynamic-height")
            {
                root->findChild<QQuickItem *>("tile1")->setHeight(85);
                blocks[1]->setFixedHeight(85);
            }
            if (variant == "dynamic-columns")
            {
                reference->setProperty("columns", 2);
                layout->setColumns(2);
            }
            if (variant == "dynamic-color")
            {
                root->findChild<QQuickItem *>("tile0")->setProperty("color", QColor("#459b92"));
                blocks[0]->setColor(QColor("#459b92"));
            }
            QTest::qWait(20);
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(360, 360);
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
                qFatal("Masonry capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Masonry capture size mismatch");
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
        qFatal("Cannot write masonry images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
