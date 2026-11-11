#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#include <QGraphicsOpacityEffect>

#include "style/ETheme.h"
#include "EParallaxView.h"

class Pattern : public QWidget
{
public:
    explicit Pattern(bool alternate = false, bool gradient = false, bool alpha = false)
        : m_alpha(alpha), m_gradient(gradient), m_alternate(alternate)
    {
        setAttribute(Qt::WA_NoSystemBackground);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        if (m_gradient)
        {
            QLinearGradient gradient(0, 0, 0, height());
            gradient.setColorAt(0, QColor("#ef5350"));
            gradient.setColorAt(1, QColor("#42a5f5"));
            painter.fillRect(rect(), gradient);
            return;
        }
        for (int y = 0; y < height(); y += 32)
        {
            QColor color((y / 32 % 2 != 0) != m_alternate ? "#42a5f5" : "#ef5350");
            if (m_alpha)
                color.setAlpha(179);
            painter.fillRect(QRect(0, y, width(), 32), color);
        }
    }

private:
    bool m_alpha;
    bool m_gradient;
    bool m_alternate;
};
class Content : public QWidget
{
public:
    explicit Content(int rows) : m_rows(rows) { setAttribute(Qt::WA_NoSystemBackground); }

    QSize sizeHint() const override { return size(); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        for (int row = 0; row < m_rows; ++row)
            painter.fillRect(QRect(10, row * 116 + 20, qMax(0, width() - 20), 40), QColor("#6080c0"));
    }

private:
    int m_rows;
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
        qFatal("parallax_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString mode :
             {"default", "still",   "one",        "negative",    "none",     "empty",  "small",
              "odd",     "tiny",    "zero-width", "zero-height", "disabled", "hidden", "speed-change",
              "resize",  "replace", "remove",     "opacity",     "gradient", "rgba"})
            for (int requested : {0, 1, 4, 41, 10000})
            {
                if (argc == 4 && mode != QString::fromLocal8Bit(argv[3]))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light", mode).arg(requested);
                const int width    = mode == "odd" ? 241 : mode == "tiny" ? 1 : mode == "zero-width" ? 0 : 320;
                const int height   = mode == "odd" ? 181 : mode == "tiny" ? 1 : mode == "zero-height" ? 0 : 180;
                const int rows     = mode == "empty" ? 0 : mode == "small" ? 1 : 5;
                const qreal speed  = mode == "still" ? 0 : mode == "one" ? 1 : mode == "negative" ? -.1 : .35;
                const auto factory = [&mode](const QString &id, bool alternate)
                {
                    const QString contents =
                        mode == "gradient"
                            ? "Rectangle{anchors.fill:parent;gradient:Gradient{GradientStop{position:0;color:'#ef5350'}"
                              "GradientStop{position:1;color:'#42a5f5'}}}"
                            : QString("Repeater{model:Math.max(0,Math.ceil(parent.height/32));Rectangle{y:index*32;"
                                      "width:parent.width;height:32;color:index % 2 ? '%1' : '%2'}}")
                                  .arg(alternate        ? "#ef5350"
                                       : mode == "rgba" ? "#b342a5f5"
                                                        : "#42a5f5",
                                       alternate        ? "#42a5f5"
                                       : mode == "rgba" ? "#b3ef5350"
                                                        : "#ef5350");
                    return QString("Component{id:%1;Item{objectName:'backgroundPattern';clip:true;opacity:%2;%3}}")
                        .arg(id)
                        .arg(mode == "opacity" ? .7 : 1)
                        .arg(contents);
                };
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\n"
                            "Rectangle{width:400;height:280;color:ETheme.dark?'#141414':'white';"
                            "function showAlternate(){ tested.backgroundComponent=bgB }\n"
                            "function clearBackground(){ tested.backgroundComponent=null }\n"
                            "Component.onCompleted:ETheme.setDark(%1)\n%2%3"
                            "EParallaxView{id:tested;objectName:'tested';x:20;y:20;width:%4;height:%5;speed:%6;"
                            "backgroundComponent:%7;Repeater{model:%8;Item{width:parent.width;height:100;"
                            "Rectangle{x:10;y:20;width:Math.max(0,parent.width-20);height:40;color:'#6080c0'}}}}}")
                        .arg(dark ? "true" : "false")
                        .arg(factory("bgA", false), factory("bgB", true))
                        .arg(width)
                        .arg(height)
                        .arg(speed)
                        .arg(mode == "none" ? "null" : "bgA")
                        .arg(rows)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(400, 280);
                view.show();
                auto *tested    = root->findChild<QQuickItem *>("tested");
                auto *flickable = qobject_cast<QQuickItem *>(tested->property("flickable").value<QObject *>());
                auto *loader    = qobject_cast<QQuickItem *>(tested->property("background").value<QObject *>());
                if (!flickable || !loader)
                    qFatal("Missing parallax reference");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(400, 280);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::EParallaxView parallax(&owner);
                parallax.setGeometry(20, 20, width, height);
                parallax.setSpeed(speed);
                auto *content = new Content(rows);
                content->setFixedSize(width, rows && width > 0 ? rows * 100 + (rows - 1) * 16 : 0);
                parallax.setWidget(content);
                if (mode != "none")
                {
                    auto *background = new Pattern(false, mode == "gradient", mode == "rgba");
                    if (mode == "opacity")
                    {
                        auto *opacity = new QGraphicsOpacityEffect(background);
                        opacity->setOpacity(.7);
                        background->setGraphicsEffect(opacity);
                    }
                    parallax.setBackgroundWidget(background);
                }
                owner.show();
                QTest::qWait(30);
                if (mode == "resize")
                {
                    tested->setSize(QSizeF(241, 141));
                    parallax.resize(241, 141);
                    content->setFixedWidth(241);
                }
                QTest::qWait(10);
                const qreal maxScroll =
                    qMax(qreal(0), flickable->property("contentHeight").toReal() - flickable->height());
                flickable->setProperty("contentY", qMin(qreal(requested), maxScroll));
                parallax.setScrollTop(requested);
                if (mode == "speed-change")
                {
                    tested->setProperty("speed", .65);
                    parallax.setSpeed(.65);
                }
                if (mode == "replace")
                {
                    if (!QMetaObject::invokeMethod(root, "showAlternate"))
                        qFatal("Cannot replace parallax background");
                    parallax.setBackgroundWidget(new Pattern(true));
                }
                if (mode == "remove")
                {
                    if (!QMetaObject::invokeMethod(root, "clearBackground"))
                        qFatal("Cannot clear parallax background");
                    parallax.setBackgroundWidget(nullptr);
                }
                if (mode == "disabled")
                {
                    tested->setEnabled(false);
                    parallax.setEnabled(false);
                }
                if (mode == "hidden")
                {
                    tested->setVisible(false);
                    parallax.hide();
                }
                QTest::qWait(180);
                QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(400, 280);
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
                    qFatal("Parallax capture failed");
                reference = grab->image();
#endif
                reference         = reference.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != reference.size())
                    qFatal("Parallax capture size mismatch");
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
                qreal backgroundY = 0;
                if (auto *background = parallax.backgroundWidget())
                {
                    backgroundY  = background->mapTo(parallax.viewport(), QPoint()).y();
                    auto *parent = background->parentWidget();
                    if (parent->objectName() == "parallaxBackgroundLayer" && parent->graphicsEffect())
                        backgroundY += parent->graphicsEffect()->boundingRectFor(parent->rect()).top();
                }
                const bool natural =
                    parallax.sizeHint() == QSize(qRound(tested->implicitWidth()), qRound(tested->implicitHeight()));
                const bool scroll  = parallax.scrollTop() == flickable->property("contentY").toInt();
                const bool matched = difference == 0 && natural && scroll;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"difference", difference},
                                           {"largestDelta", largest},
                                           {"natural", natural},
                                           {"scroll", scroll},
                                           {"referenceMaxScroll", maxScroll},
                                           {"widgetsMaxScroll", parallax.verticalScrollBar()->maximum()},
                                           {"referenceBackgroundY", loader->y()},
                                           {"referenceBackgroundHeight", loader->height()},
                                           {"widgetsBackgroundY", backgroundY},
                                           {"widgetsBackgroundHeight",
                                            parallax.backgroundWidget() ? parallax.backgroundWidget()->height() : 0},
                                           {"referenceWidth", tested->implicitWidth()},
                                           {"referenceHeight", tested->implicitHeight()},
                                           {"widgetsWidth", parallax.sizeHint().width()},
                                           {"widgetsHeight", parallax.sizeHint().height()}});
                actual.save(output.filePath(name + "-widgets.png"));
                reference.save(output.filePath(name + "-reference.png"));
            }
    if (samples.isEmpty())
        qFatal("No parallax cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write parallax report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
