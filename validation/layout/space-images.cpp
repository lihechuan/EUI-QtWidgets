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

#include "ESpace.h"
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
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("space_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("wrap"),
                                       QString("vertical"),
                                       QString("vertical-wrap"),
                                       QString("stretch"),
                                       QString("vertical-stretch"),
                                       QString("spacer"),
                                       QString("vertical-spacer"),
                                       QString("fill"),
                                       QString("odd"),
                                       QString("vertical-end"),
                                       QString("narrow-spacer")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const bool vertical = variant.startsWith("vertical");
            const bool spacer   = variant.contains("spacer");
            const bool fill     = variant == "fill";
            const bool stretch  = variant.endsWith("stretch");
            const bool end      = variant.endsWith("end");
            const int width     = variant == "wrap" || variant == "narrow-spacer" || fill ? 110 : 220;
            const int height    = variant == "vertical-wrap" ? 65 : vertical ? 120 : width == 110 ? 120 : 44;
            const QList<QSize> sizes{QSize(40, variant == "odd" ? 21 : 20), QSize(60, 32), QSize(50, 44)};
            const QStringList colors{"#d1495b", "#278c78", "#4a78b8"};
            QString children;
            for (int i = 0; i < sizes.size(); ++i)
                children += QString("Rectangle{width:%1;height:%2;color:'%3';}")
                                .arg(sizes[i].width())
                                .arg(sizes[i].height())
                                .arg(colors[i]);
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:360;height:240;"
                                      "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1)\n"
                                      "ESpace{x:20;y:20;width:%2;height:%3;direction:%4;alignment:'%5';fill:%6;"
                                      "fillRatio:50;spacer:'%7';%8}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(width)
                                  .arg(height)
                                  .arg(vertical ? "Qt.Vertical" : "Qt.Horizontal",
                                       stretch ? "stretch"
                                       : end   ? "end"
                                               : "center",
                                       fill ? "true" : "false",
                                       spacer ? "|" : "",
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
            EUI::ESpace space(&owner);
            space.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
            space.setAlignment(stretch ? Qt::Alignment() : end ? Qt::AlignRight : Qt::AlignCenter);
            space.setFill(fill);
            space.setFillRatio(50);
            if (spacer)
                space.setSpacer("|");
            for (int i = 0; i < sizes.size(); ++i)
                space.addWidget(new Block(sizes[i], QColor(colors[i]), &space));
            space.setGeometry(20, 20, width, height);
            owner.show();
            space.show();
            QTest::qWait(20);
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
                qFatal("Space capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Space capture size mismatch");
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
        qFatal("Cannot write space images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
