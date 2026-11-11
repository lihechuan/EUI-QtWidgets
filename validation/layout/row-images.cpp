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

#include "ECol.h"
#include "ERow.h"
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
        qFatal("row_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("wrap"),
                                       QString("gutter"),
                                       QString("offset"),
                                       QString("push-pull"),
                                       QString("middle"),
                                       QString("bottom"),
                                       QString("center"),
                                       QString("end"),
                                       QString("space-between"),
                                       QString("space-around"),
                                       QString("space-evenly"),
                                       QString("zero"),
                                       QString("odd")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const int width        = variant == "odd" ? 221 : 300;
            const int gap          = variant == "gutter" || variant == "wrap" ? 12 : 0;
            const QList<int> spans = variant == "wrap"   ? QList<int>{12, 12, 12}
                                     : variant == "zero" ? QList<int>{0, 6, 8}
                                                         : QList<int>{4, 6, 8};
            const QString justify =
                variant == "center" || variant == "end" || variant.startsWith("space-") ? variant : "start";
            const QString align = variant == "middle" || variant == "bottom" ? variant : "top";
            const QStringList colors{"#d1495b", "#278c78", "#4a78b8"};
            QString children;
            for (int i = 0; i < 3; ++i)
                children +=
                    QString(
                        "ECol{span:%1;height:%2;offset:%3;push:%4;pull:%5;Rectangle{anchors.fill:parent;color:'%6';}}")
                        .arg(spans[i])
                        .arg(20 + i * 12)
                        .arg(variant == "offset" ? i + 1 : 0)
                        .arg(variant == "push-pull" ? i + 2 : 0)
                        .arg(variant == "push-pull" ? i : 0)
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
                                      "ERow{x:20;y:20;width:%2;gutter:%3;justify:'%4';align:'%5';%6}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(width)
                                  .arg(gap)
                                  .arg(justify, align, children)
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
            EUI::ERow space(&owner);
            space.setGutter(gap);
            space.setJustify(justify);
            space.setAlign(align == "middle" ? Qt::AlignVCenter : align == "bottom" ? Qt::AlignBottom : Qt::AlignTop);
            for (int i = 0; i < 3; ++i)
            {
                auto *column = new EUI::ECol(&space);
                column->setSpan(spans[i]);
                if (variant == "offset")
                    column->setOffset(i + 1);
                if (variant == "push-pull")
                {
                    column->setPush(i + 2);
                    column->setPull(i);
                }
                column->addWidget(new Block(QSize(40, 20 + i * 12), QColor(colors[i]), column));
                space.addWidget(column);
            }
            space.setGeometry(20, 20, width, 200);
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
                qFatal("Row capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Row capture size mismatch");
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
        qFatal("Cannot write row images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
