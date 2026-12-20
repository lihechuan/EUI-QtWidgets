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
#include <QScrollArea>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EIcons.h"
#include "EAnchor.h"
#include "style/ETheme.h"

class AnchorContent : public QWidget
{
public:
    explicit AnchorContent(QWidget *parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;
};
AnchorContent::AnchorContent(QWidget *parent) : QWidget(parent)
{
    setAutoFillBackground(true);
    auto colors = palette();
    colors.setColor(QPalette::Window, QColor("#20b080"));
    setPalette(colors);
}
void AnchorContent::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#20b080"));
}
QSize AnchorContent::sizeHint() const
{
    return QSize(70, qMax(48, property("contentHeightHint").toInt()));
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: anchor_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures            = 0;
    const bool interaction  = qEnvironmentVariableIsSet("EUI_ANCHOR_INTERACTION");
    const bool longText     = qEnvironmentVariableIsSet("EUI_ANCHOR_LONG");
    const bool custom       = qEnvironmentVariableIsSet("EUI_ANCHOR_CUSTOM");
    const bool empty        = qEnvironmentVariableIsSet("EUI_ANCHOR_EMPTY");
    const int verticalWidth = qEnvironmentVariableIsSet("EUI_ANCHOR_NARROW") ? 60 : 160;
    const int extraHeight   = qEnvironmentVariableIsSet("EUI_ANCHOR_TALL") ? 80 : 0;
    const QString firstText = longText ? QStringLiteral("A very long anchor label with combining é and 中文文字")
                                       : QStringLiteral("Overview");
    for (bool dark : {false, true})
        for (int mode : {0, 1, 2})
            for (int variant : {0, 1, 2, 3})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(mode).arg(variant);
                if (interaction && variant != 0)
                    continue;
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);Flickable{id:scroll;objectName:'scroll';x:300;y:100;width:"
                            "300;height:200;contentHeight:900;Item{id:first;y:20}Item{id:second;y:300}Item{id:third;y:"
                            "600}}Component{id:slot;Rectangle{objectName:'anchorCustom';implicitWidth:70;"
                            "implicitHeight:48;color:'#20b080'}}"
                            "EAnchor{objectName:'reference';x:100;y:100;width:%2;height:%3;direction:%4;type:'%5';"
                            "target:scroll;model:%7[{text:'%6',href:'#first',target:first%8},{text:'Disabled',disabled:"
                            "true,target:"
                            "second},{text:'Finish',target:third}]}}")
                        .arg(dark ? "true" : "false")
                        .arg(mode == 2 ? 420 : verticalWidth)
                        .arg((mode == 2 ? 34 : 102) + extraHeight)
                        .arg(mode == 2 ? 0 : 1)
                        .arg(mode == 1 ? "underline" : "default")
                        .arg(firstText)
                        .arg(empty ? "[];property var unused:" : "")
                        .arg(custom ? ",contentComponent:slot" : "")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(800, 600);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(800, 600);
                owner.show();
                QScrollArea scroll(&owner);
                scroll.setFrameShape(QFrame::NoFrame);
                scroll.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                scroll.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                scroll.setGeometry(300, 100, 300, 200);
                auto *content = new QWidget;
                content->resize(300, 900);
                scroll.setWidget(content);
                scroll.show();
                QVariantList model;
                for (int index = 0; index < 3; ++index)
                {
                    auto *target = new QWidget(content);
                    target->move(0, index == 0 ? 20 : index == 1 ? 300 : 600);
                    target->resize(10, 10);
                    model.append(QVariantMap{{"text",
                                              index == 0   ? firstText
                                              : index == 1 ? QStringLiteral("Disabled")
                                                           : QStringLiteral("Finish")},
                                             {"target", QVariant::fromValue<QObject *>(target)},
                                             {"disabled", index == 1},
                                             {"href", index == 0 ? "#first" : ""}});
                }
                EUI::EAnchor menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setTarget(&scroll);
                menu.setDirection(mode == 2 ? Qt::Horizontal : Qt::Vertical);
                menu.setType(mode == 1 ? "underline" : "default");
                menu.setModel(empty ? QVariantList() : model);
                auto *customSlot = custom && !empty ? new AnchorContent : nullptr;
                if (customSlot)
                    menu.setItemWidget(0, customSlot);
                menu.move(100, 100);
                menu.resize(mode == 2 ? 420 : verticalWidth, (mode == 2 ? 34 : 102) + extraHeight);
                menu.show();
                auto *reference                         = root->findChild<QQuickItem *>("reference");
                auto *referenceScroll                   = root->findChild<QQuickItem *>("scroll");
                std::function<void(QQuickItem *)> hover = [&](QQuickItem *item)
                {
                    if (item->property("hovered").isValid())
                        item->setProperty("hoverEnabled", true);
                    for (auto *child : item->childItems())
                        hover(child);
                };
                hover(reference);
                QTest::qWait(100);
                if (customSlot && qEnvironmentVariableIsSet("EUI_ANCHOR_CUSTOM_RESIZE"))
                {
                    QQuickItem *originalSlot = nullptr;
                    QList<QQuickItem *> items{reference};
                    for (int index = 0; index < items.size(); ++index)
                    {
                        auto *item = items[index];
                        if (item->objectName() == "anchorCustom")
                            originalSlot = item;
                        items.append(item->childItems());
                    }
                    if (!originalSlot)
                        qFatal("Reference custom content missing");
                    originalSlot->setImplicitHeight(80);
                    customSlot->setProperty("contentHeightHint", 80);
                    customSlot->updateGeometry();
                    QTest::qWait(50);
                }
                if (variant == 1 || variant == 2)
                {
                    const int top = variant == 1 ? 50 : 600;
                    referenceScroll->setProperty("contentY", top);
                    scroll.verticalScrollBar()->setValue(top);
                }
                if (variant == 3 && !empty)
                {
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(20);
                    QTest::mouseMove(&view, QPoint(120, 116));
                    auto *button = menu.findChildren<EUI::ETextButton *>().first();
                    button->setAttribute(Qt::WA_UnderMouse);
                }
                if (qEnvironmentVariableIsSet("EUI_ANCHOR_NO_MARKER"))
                {
                    menu.setMarker(false);
                    reference->setProperty("marker", false);
                }
                QTest::qWait(100);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference menu capture timed out");
                QImage original =
                    capture->image()
                        .copy(QRect(reference->mapToScene(QPointF()).toPoint(), reference->size().toSize()))
                        .convertToFormat(QImage::Format_ARGB32);
                QImage actual = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                const QSize size(qMax(original.width(), actual.width()), qMax(original.height(), actual.height()));
                const auto flatten = [&](const QImage &image)
                {
                    QImage canvas(size, QImage::Format_ARGB32);
                    canvas.fill(EUI::ETheme::instance()->background());
                    QPainter painter(&canvas);
                    painter.drawImage(0, 0, image);
                    return canvas;
                };
                original      = flatten(original);
                actual        = flatten(actual);
                int different = 0;
                int largest   = 0;
                for (int y = 0; y < size.height(); ++y)
                    for (int x = 0; x < size.width(); ++x)
                    {
                        const auto before = original.pixel(x, y);
                        const auto after  = actual.pixel(x, y);
                        const int delta =
                            qMax(qAbs(qRed(before) - qRed(after)),
                                 qMax(qAbs(qGreen(before) - qGreen(after)), qAbs(qBlue(before) - qBlue(after))));
                        different += delta > 0;
                        largest = qMax(largest, delta);
                    }
                const bool matched = different == 0 && reference->width() == menu.width() &&
                                     reference->height() == menu.height() &&
                                     qRound(reference->implicitWidth()) == menu.sizeHint().width() &&
                                     qRound(reference->implicitHeight()) == menu.sizeHint().height();
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"differentPixels", different},
                                           {"largestDelta", largest},
                                           {"referenceWidth", reference->width()},
                                           {"referenceHeight", reference->height()},
                                           {"widgetsWidth", menu.width()},
                                           {"widgetsHeight", menu.height()},
                                           {"referenceNaturalWidth", reference->implicitWidth()},
                                           {"referenceNaturalHeight", reference->implicitHeight()},
                                           {"widgetsNaturalWidth", menu.sizeHint().width()},
                                           {"widgetsNaturalHeight", menu.sizeHint().height()},
                                           {"matched", matched}});
                if (interaction)
                {
                    QSignalSpy referenceClicked(reference, SIGNAL(clicked(int, QVariant)));
                    QSignalSpy widgetsClicked(&menu, &EUI::EAnchor::clicked);
                    const auto invoke = [&](const QVariant &index)
                    {
                        QVariant result;
                        const bool invoked = QMetaObject::invokeMethod(
                            reference, "scrollTo", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, index));
                        return invoked && result.toBool();
                    };
                    const auto check = [&](const QString &phase, bool condition)
                    {
                        failures += !condition;
                        samples.append(QJsonObject{{"case", name + "-" + phase}, {"matched", condition}});
                    };
                    QList<QQuickItem *> referenceButtons;
                    std::function<void(QQuickItem *)> findButtons = [&](QQuickItem *item)
                    {
                        if (item->property("pressed").isValid() && item->property("text").isValid())
                            referenceButtons.append(item);
                        for (auto *child : item->childItems())
                            findButtons(child);
                    };
                    findButtons(reference);
                    const auto buttons = menu.findChildren<EUI::ETextButton *>();
                    if (empty)
                    {
                        check("empty-model",
                              referenceButtons.isEmpty() && buttons.isEmpty() &&
                                  reference->property("currentIndex").toInt() == -1 && menu.currentIndex() == -1);
                        check("empty-scroll",
                              !invoke(0) && !menu.scrollTo(0) && !invoke("#first") &&
                                  !menu.scrollTo(QStringLiteral("#first")) && referenceClicked.isEmpty() &&
                                  widgetsClicked.isEmpty());
                        continue;
                    }
                    if (referenceButtons.size() != 3 || buttons.size() != 3)
                        qFatal("Anchor buttons missing");
                    const auto click = [&](int index)
                    {
                        auto *originalButton = referenceButtons[index];
                        const auto point =
                            originalButton
                                ->mapToScene(QPointF(originalButton->width() / 2, originalButton->height() / 2))
                                .toPoint();
                        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mouseClick(buttons[index], Qt::LeftButton);
                    };
                    click(2);
                    check("click",
                          menu.currentIndex() == 2 && reference->property("currentIndex").toInt() == 2 &&
                              referenceClicked.size() == 1 && widgetsClicked.size() == 1 &&
                              scroll.verticalScrollBar()->value() == 600 &&
                              referenceScroll->property("contentY").toInt() == 600);
                    click(1);
                    check("disabled-item",
                          menu.currentIndex() == 2 && reference->property("currentIndex").toInt() == 2 &&
                              referenceClicked.size() == 1 && widgetsClicked.size() == 1);
                    for (int index : {-1, 1, 3})
                        check(QString("invalid-%1").arg(index), !invoke(index) && !menu.scrollTo(index));
                    check("href",
                          invoke("#first") && menu.scrollTo(QStringLiteral("#first")) &&
                              scroll.verticalScrollBar()->value() == 20 &&
                              referenceScroll->property("contentY").toInt() == 20 && referenceClicked.size() == 2 &&
                              widgetsClicked.size() == 2);
                    reference->setEnabled(false);
                    menu.setEnabled(false);
                    check("disabled-control", !invoke(2) && !menu.scrollTo(2));
                    reference->setEnabled(true);
                    menu.setEnabled(true);
                    reference->setProperty("offset", 12);
                    menu.setOffset(12);
                    reference->setProperty("duration", 180);
                    menu.setDuration(180);
                    const auto animated = [&](int index, const QString &label)
                    {
                        check(label + "-start", invoke(index) && menu.scrollTo(index));
                        for (int wait : {0, 40, 60, 100})
                        {
                            QTest::qWait(wait);
                            const qreal expected = referenceScroll->property("contentY").toDouble();
                            const int actual     = scroll.verticalScrollBar()->value();
                            const bool same      = qAbs(expected - actual) <= 1;
                            failures += !same;
                            samples.append(QJsonObject{{"case", name + "-" + label + "-" + QString::number(wait)},
                                                       {"referenceScroll", expected},
                                                       {"widgetsScroll", actual},
                                                       {"matched", same}});
                        }
                    };
                    animated(2, "animate-forward");
                    animated(0, "animate-backward");
                    check("interrupt-start", invoke(2) && menu.scrollTo(2));
                    QTest::qWait(60);
                    animated(0, "interrupt-reverse");
                    check("offset",
                          scroll.verticalScrollBar()->value() == 8 &&
                              referenceScroll->property("contentY").toInt() == 8);
                    reference->setProperty("target", QVariant::fromValue<QQuickItem *>(nullptr));
                    menu.setTarget(nullptr);
                    app.processEvents();
                    check("unset-target",
                          menu.currentIndex() == -1 && reference->property("currentIndex").toInt() == -1 &&
                              !invoke(0) && !menu.scrollTo(0));
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "anchor failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
