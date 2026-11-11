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
#include <QQmlContext>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#include <QGraphicsOpacityEffect>

#include "EDivider.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    explicit Block(QWidget *parent = nullptr) : QWidget(parent) {}
    QSize sizeHint() const override { return QSize(56, 24); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.fillRect(rect(), QColor("#4a78b8"));
    }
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
    if (argc < 3)
        qFatal("divider_images imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures               = 0;
    const QStringList variants = {"solid",
                                  "dashed",
                                  "dotted",
                                  "double",
                                  "groove",
                                  "ridge",
                                  "inset",
                                  "outset",
                                  "none",
                                  "hidden",
                                  "unknown",
                                  "dashed-thick",
                                  "dotted-thick",
                                  "double-thick",
                                  "groove-thick",
                                  "dashed-fraction",
                                  "solid-fraction",
                                  "zero-line",
                                  "vertical",
                                  "vertical-dashed",
                                  "vertical-thick",
                                  "text",
                                  "left",
                                  "right",
                                  "long-text",
                                  "narrow",
                                  "zero-content-width",
                                  "multiline",
                                  "rich",
                                  "bold",
                                  "spacing-zero",
                                  "spacing-negative",
                                  "custom-colors",
                                  "slot",
                                  "slot-text",
                                  "slot-left",
                                  "slot-right",
                                  "slot-vertical",
                                  "slot-narrow",
                                  "dynamic-text",
                                  "dynamic-font",
                                  "dynamic-spacing",
                                  "dynamic-slot",
                                  "destroy-slot",
                                  "disabled",
                                  "dashed-text",
                                  "dotted-text",
                                  "double-text",
                                  "groove-text",
                                  "dashed-text-left",
                                  "dashed-text-right",
                                  "dynamic-style",
                                  "dynamic-width",
                                  "dynamic-direction",
                                  "slot-size",
                                  "slot-font",
                                  "vertical-negative",
                                  "multiline-long",
                                  "multiline-empty",
                                  "rich-narrow",
                                  "rich-multiline",
                                  "slot-opacity",
                                  "slot-spacing-zero"};
    for (bool dark : {false, true})
        for (const auto &variant : variants)
        {
            const QString name = (dark ? "dark-" : "light-") + variant;
            if (!qEnvironmentVariableIsEmpty("EUI_DIVIDER_FILTER") &&
                variant != qEnvironmentVariable("EUI_DIVIDER_FILTER"))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const bool vertical = variant.startsWith("vertical") || variant == "slot-vertical";
            const bool slot     = variant.startsWith("slot") || variant == "dynamic-slot" || variant == "destroy-slot";
            const bool lineOnly = variants.indexOf(variant) <= 20;
            QString text        = lineOnly || slot ? QString() : QStringLiteral("Section");
            if (variant == "slot-text")
                text = "Text wider than custom content";
            if (variant == "long-text" || variant == "narrow" || variant == "zero-content-width")
                text = "This is a very long section title";
            if (variant == "multiline")
                text = "First\\nSecond";
            if (variant == "multiline-long")
                text =
                    "A very long first line to elide\\nSecond line which is even longer than the first line to measure";
            if (variant == "multiline-empty")
                text = "\\nSecond line";
            if (variant == "rich-multiline")
                text = "<b>First</b><br>Second line";
            if (variant == "rich" || variant == "rich-narrow")
                text = "<b>Rich</b> title";
            QString style = variant;
            if (variant.contains("thick") || variant.contains("fraction"))
                style = variant.section('-', 0, 0);
            if (vertical)
                style = variant == "vertical-dashed" ? "dashed" : "solid";
            if (!lineOnly)
                style = variant == "dashed-text" || variant == "dotted-text" || variant == "double-text" ||
                                variant == "groove-text" || variant.contains("text-left") ||
                                variant.contains("text-right")
                            ? variant.section('-', 0, 0)
                            : "solid";
            const qreal thickness = variant.contains("thick")      ? 3.
                                    : variant.contains("fraction") ? 2.5
                                    : variant == "zero-line"       ? 0.
                                                                   : 1.;
            if (variant == "zero-line")
                style = "solid";
            const int width   = vertical ? 20
                                : variant == "narrow" || variant == "slot-narrow" || variant == "multiline-long" ||
                                      variant == "rich-narrow"
                                    ? 60
                                : variant == "zero-content-width" ? 30
                                                                  : 301;
            const int height  = vertical ? 90 : 41;
            const int spacing = variant == "spacing-zero" || variant == "slot-spacing-zero" ? 0
                                : variant == "spacing-negative"                             ? -8
                                                                                            : 20;
            const bool left   = variant == "left" || variant == "slot-left" || variant == "dashed-text-left";
            const bool right  = variant == "right" || variant == "slot-right" || variant == "dashed-text-right";
            const bool custom = variant == "custom-colors";
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString(
                    "import EUI 1.0\nimport QtQuick "
                    "2.15\nRectangle{width:380;height:160;color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:"
                    "ETheme.setDark(%1)\nEDivider{objectName:'tested';x:20;y:20;width:%2;height:%3;text:'%4';lineWidth:"
                    "%5;contentSpacing:%6;borderStyle:'%7';direction:%8;contentPosition:%9;enabled:%10;%11%12%13}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(text)
                    .arg(thickness)
                    .arg(spacing)
                    .arg(style)
                    .arg(vertical ? "EOrientation.Vertical" : "EOrientation.Horizontal")
                    .arg(left    ? "EPlacement.Left"
                         : right ? "EPlacement.Right"
                                 : "EPlacement.Center")
                    .arg(variant == "disabled" ? "false" : "true")
                    .arg(custom ? "color:'#ad4971';textColor:'#3478b8';" : "")
                    .arg(variant == "bold" ? "font.bold:true;font.pixelSize:18;" : "")
                    .arg(slot ? "contentComponent:Component{Rectangle{objectName:'slot';implicitWidth:56;"
                                "implicitHeight:24;color:'#4a78b8'}}"
                              : "")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(380, 160);
            view.show();
            EUI::EContainer owner;
            owner.contentLayout()->setContentsMargins(0, 0, 0, 0);
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(380, 160);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EDivider divider(&owner);
            divider.setVertical(vertical);
            divider.setLineWidth(thickness);
            divider.setContentSpacing(spacing);
            divider.setBorderStyle(style);
            divider.setContentPosition(left ? Qt::AlignLeft : right ? Qt::AlignRight : Qt::AlignCenter);
            divider.setEnabled(variant != "disabled");
            divider.setText(QString(text).replace("\\n", "\n"));
            if (custom)
            {
                divider.setColor(QColor("#ad4971"));
                divider.setTextColor(QColor("#3478b8"));
            }
            if (variant == "bold")
            {
                auto font = divider.font();
                font.setBold(true);
                font.setPixelSize(18);
                divider.setFont(font);
            }
            if (slot)
                divider.setContentWidget(new Block);
            divider.setGeometry(20, 20, width, height);
            owner.show();
            divider.show();
            QTest::qWait(40);
            auto *tested = root->findChild<QQuickItem *>("tested");
            if (!tested)
                qFatal("Missing divider");
            if (variant == "dynamic-text")
            {
                tested->setProperty("text", "Changed title");
                divider.setText("Changed title");
            }
            if (variant == "dynamic-font")
            {
                auto font = divider.font();
                font.setPixelSize(22);
                font.setBold(true);
                tested->setProperty("font", font);
                divider.setFont(font);
            }
            if (variant == "dynamic-spacing")
            {
                tested->setProperty("contentSpacing", 5);
                divider.setContentSpacing(5);
            }
            if (variant == "dynamic-slot")
            {
                tested->setProperty("text", "Long text added after custom content");
                divider.setText("Long text added after custom content");
            }
            if (variant == "destroy-slot")
            {
                QQmlExpression(qmlContext(tested), tested, "contentComponent=null").evaluate();
                divider.setContentWidget(nullptr);
            }
            if (variant == "dynamic-style")
            {
                tested->setProperty("borderStyle", "ridge");
                divider.setBorderStyle("ridge");
            }
            if (variant == "dynamic-width")
            {
                tested->setWidth(180);
                divider.resize(180, height);
            }
            if (variant == "dynamic-direction")
            {
                tested->setProperty("direction", 1);
                divider.setVertical(true);
            }
            if (variant == "slot-font")
            {
                auto font = divider.font();
                font.setPixelSize(22);
                tested->setProperty("font", font);
                divider.setFont(font);
            }
            if (variant == "slot-opacity")
            {
                root->findChild<QQuickItem *>("slot")->setOpacity(.4);
                auto *effect = new QGraphicsOpacityEffect(divider.contentWidget());
                effect->setOpacity(.4);
                divider.contentWidget()->setGraphicsEffect(effect);
            }
            if (variant == "slot-size")
            {
                auto *item = root->findChild<QQuickItem *>("slot");
                item->setImplicitWidth(90);
                item->setImplicitHeight(30);
                divider.contentWidget()->setMinimumSize(90, 30);
                divider.contentWidget()->updateGeometry();
            }
            if (variant == "vertical-negative")
            {
                tested->setProperty("verticalHeight", -5);
                divider.setVerticalHeight(-5);
            }
            QTest::qWait(30);
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(380, 160);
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
                qFatal("Divider capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Divider image size mismatch");
            int difference = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y), b = original.pixelColor(x, y);
                    if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                        ++difference;
                }
            const QSize natural(qCeil(tested->implicitWidth()), qCeil(tested->implicitHeight()));
            const auto hint           = divider.sizeHint();
            const bool naturalMatches = hint == natural;
            const bool matched        = !difference && naturalMatches;
            failures += !matched;
            actual.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
            samples.append(
                QJsonObject{{"case", name},
                            {"labelImplicitWidth", root->findChild<QQuickItem *>("dividerLabel")->implicitWidth()},
                            {"leftLineY", tested->childItems().at(4)->y()},
                            {"leftLineH", tested->childItems().at(4)->height()},
                            {"matched", matched},
                            {"difference", difference},
                            {"referenceWidth", natural.width()},
                            {"referenceHeight", natural.height()},
                            {"widgetsWidth", hint.width()},
                            {"widgetsHeight", hint.height()}});
        }
    if (samples.isEmpty())
        qFatal("No divider cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write divider report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
