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

#include "ECard.h"
#include "style/ETheme.h"

class CardContent : public QWidget
{
public:
    CardContent(int height, QColor color) : m_color(color)
    {
        setFixedHeight(height);
        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    }

    QSize sizeHint() const override { return QSize(80, height()); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), m_color);
    }

private:
    QColor m_color;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: card_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures         = 0;
    const QString shadow = qEnvironmentVariable("EUI_CARD_SHADOW", "never");
    const bool hovered   = qEnvironmentVariableIntValue("EUI_CARD_HOVER");
    for (bool dark : {false, true})
        for (int width : {320, 200, 101})
            for (int mode : {0, 1, 2, 3, 4, 5})
            {
                if (mode == 5 && !qEnvironmentVariableIntValue("EUI_CARD_REMOVAL"))
                    continue;
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(width).arg(mode);
                EUI::ETheme::instance()->setDark(dark);
                const QString header =
                    mode == 1 ? QStringLiteral("A long title with Chinese 中文内容 and several words that wrap")
                              : "Title";
                const QString footer =
                    mode == 1 ? QStringLiteral("Long footer words 中文描述 with enough text to wrap onto several lines")
                              : "Footer";
                const int headerHeight  = mode == 3 ? 0 : 30;
                const int footerHeight  = mode == 3 ? 0 : 22;
                const bool customHeader = mode >= 2;
                const bool customFooter = mode >= 2;
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:500;height:700;"
                            "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                            "ECard{id:card;objectName:'reference';x:40;y:30;width:%2;"
                            "header:'%3';footer:'%4';%5"
                            "property int headerSize:%8;property int footerSize:%9;"
                            "headerDelegate:%6\nfooterDelegate:%7\n"
                            "Rectangle{objectName:'body';width:parent.width;height:60;color:'#f0b060'}"
                            "}}")
                        .arg(dark ? "true" : "false")
                        .arg(width)
                        .arg(header, footer)
                        .arg(mode == 4 ? "height:340;" : "")
                        .arg(customHeader ? QString("Component{Rectangle{height:card.headerSize;color:'#60b080'}}")
                                          : "null")
                        .arg(customFooter ? QString("Component{Rectangle{height:card.footerSize;color:'#6080b0'}}")
                                          : "null")
                        .arg(headerHeight)
                        .arg(footerHeight)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(500, 700);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                reference->setProperty("shadow", shadow);
                QTest::mouseMove(&view, QPoint(450, 650));
                if (hovered)
                    QTest::mouseMove(&view, QPoint(50, 40));
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(500, 700);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                EUI::ECard widget(&owner);
                widget.setShadow(shadow);
                widget.setHeader(header);
                widget.setFooter(footer);
                auto *body = new CardContent(60, QColor("#f0b060"));
                widget.addWidget(body);
                auto *headerSlot = customHeader ? new CardContent(headerHeight, QColor("#60b080")) : nullptr;
                auto *footerSlot = customFooter ? new CardContent(footerHeight, QColor("#6080b0")) : nullptr;
                if (headerSlot)
                    widget.setHeaderWidget(headerSlot);
                if (footerSlot)
                    widget.setFooterWidget(footerSlot);
                widget.setFixedWidth(width);
                widget.move(40, 30);
                owner.show();
                widget.resize(width,
                              mode == 4 ? 340
                                        : (widget.hasHeightForWidth() ? widget.heightForWidth(width)
                                                                      : widget.sizeHint().height()));
                widget.setAttribute(Qt::WA_UnderMouse, hovered);
                QEvent hoverEvent(hovered ? QEvent::Enter : QEvent::Leave);
                QApplication::sendEvent(&widget, &hoverEvent);
                QTest::qWait(50);
                const auto sample = [&](const QString &phase)
                {
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    const int height = qRound(reference->height());
                    const QImage original =
                        capture->image().copy(32, 22, width + 16, height + 16).convertToFormat(QImage::Format_ARGB32);
                    const QImage actual = owner.grab(QRect(32, 22, width + 16, height + 16))
                                              .toImage()
                                              .convertToFormat(QImage::Format_ARGB32);
                    int different = 0;
                    for (int y = 0; y < original.height(); ++y)
                        for (int x = 0; x < original.width(); ++x)
                            different += original.pixel(x, y) != actual.pixel(x, y);
                    const int naturalHeight =
                        widget.hasHeightForWidth() ? widget.heightForWidth(width) : widget.sizeHint().height();
                    const bool matched = different == 0 && widget.height() == height &&
                                         naturalHeight == qRound(reference->implicitHeight()) &&
                                         widget.sizeHint().width() == qRound(reference->implicitWidth()) &&
                                         reference->property("hovered").toBool() == widget.underMouse();
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name + '-' + phase},
                                               {"differentPixels", different},
                                               {"referenceHeight", height},
                                               {"widgetsHeight", widget.height()},
                                               {"referenceImplicitHeight", reference->implicitHeight()},
                                               {"widgetsHeightForWidth", widget.heightForWidth(width)},
                                               {"matched", matched}});
                    original.save(output.filePath(name + '-' + phase + "-reference.png"));
                    actual.save(output.filePath(name + '-' + phase + "-widgets.png"));
                };
                sample("initial");
                if (mode == 2)
                {
                    widget.setHeaderWidget(&widget);
                    widget.setFooterWidget(&owner);
                    for (int slotHeight : {0, 48, 15})
                    {
                        reference->setProperty("headerSize", slotHeight);
                        reference->setProperty("footerSize", slotHeight + (slotHeight ? 7 : 0));
                        headerSlot->setFixedHeight(slotHeight);
                        footerSlot->setFixedHeight(slotHeight + (slotHeight ? 7 : 0));
                        QTest::qWait(30);
                        widget.resize(width,
                                      widget.hasHeightForWidth() ? widget.heightForWidth(width)
                                                                 : widget.sizeHint().height());
                        QTest::qWait(30);
                        sample(QString("resize-%1").arg(slotHeight));
                    }
                    const QPointer<QWidget> oldHeader(headerSlot);
                    const QPointer<QWidget> oldFooter(footerSlot);
                    headerSlot = new CardContent(25, QColor("#60b080"));
                    footerSlot = new CardContent(18, QColor("#6080b0"));
                    widget.setHeaderWidget(headerSlot);
                    widget.setFooterWidget(footerSlot);
                    widget.setHeaderWidget(headerSlot);
                    widget.setFooterWidget(footerSlot);
                    if (oldHeader || oldFooter)
                        qFatal("Replacing card slots must destroy old content");
                    reference->setProperty("headerSize", 25);
                    reference->setProperty("footerSize", 18);
                    QTest::qWait(30);
                    widget.resize(
                        width, widget.hasHeightForWidth() ? widget.heightForWidth(width) : widget.sizeHint().height());
                    QTest::qWait(30);
                    sample("replaced");
                    delete root->findChild<QQuickItem *>("body");
                    delete body;
                    QTest::qWait(30);
                    widget.resize(
                        width, widget.hasHeightForWidth() ? widget.heightForWidth(width) : widget.sizeHint().height());
                    QTest::qWait(30);
                    sample("body-destroyed");
                }
                if (mode == 5)
                {
                    reference->setProperty("headerDelegate", QVariant::fromValue<QQmlComponent *>(nullptr));
                    reference->setProperty("footerDelegate", QVariant::fromValue<QQmlComponent *>(nullptr));
                    widget.setHeaderWidget(nullptr);
                    widget.setFooterWidget(nullptr);
                    widget.resize(
                        width,
                        (widget.hasHeightForWidth() ? widget.heightForWidth(width) : widget.sizeHint().height()));
                    QTest::qWait(30);
                    sample("removed");
                }
                view.hide();
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Card: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
