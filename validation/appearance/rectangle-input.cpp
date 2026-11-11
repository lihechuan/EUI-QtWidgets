#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <functional>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EUI.h"

class InputArea : public EUI::ERectangle
{
public:
    explicit InputArea(QWidget *parent);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    void enterEvent(QEnterEvent *event) override;
#else
    void enterEvent(QEvent *event) override;
#endif

public:
    QPoint press;
    int clicks = 0;
    int wheels = 0;
    bool m_pressed = false;
    std::function<void()> onEnter;
    std::function<void()> onPress;
    std::function<void()> onWheel;
};
InputArea::InputArea(QWidget *parent) : EUI::ERectangle(parent)
{
    setMouseTracking(true);
}
void InputArea::wheelEvent(QWheelEvent *event)
{
    ++wheels;
    event->accept();
    const auto callback = onWheel;
    if (callback)
        callback();
}
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
void InputArea::enterEvent(QEnterEvent *)
#else
void InputArea::enterEvent(QEvent *)
#endif
{
    const auto callback = onEnter;
    if (callback)
        callback();
}
void InputArea::mousePressEvent(QMouseEvent *event)
{
    m_pressed = true;
    press     = event->pos();
    event->accept();
    const auto callback = onPress;
    if (callback)
        callback();
}
void InputArea::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_pressed && rect().contains(event->pos()))
        ++clicks;
    m_pressed = false;
    event->accept();
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("eui_rectangle_input imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool advanced : {false, true})
        for (const QString variant :
             {"inside", "right",       "negative",        "nested",       "nested-inside", "covered",
              "behind", "disabled",    "parent-disabled", "hidden",       "parent-hidden", "clipped",
              "moved",  "child-moved", "drag-in",         "drag-out",     "delete-click",  "wheel",
              "hover",  "hover-leave", "delete-press",    "delete-wheel", "delete-hover"})
        {
            const bool nested     = variant.startsWith("nested");
            const QPoint childPos = variant == "negative"        ? QPoint(-30, -10)
                                    : variant == "inside"        ? QPoint(10, 5)
                                    : variant == "nested-inside" ? QPoint(-20, -10)
                                    : nested                     ? QPoint(20, 10)
                                                                 : QPoint(60, 20);
            const QPoint nestedPos(50, 10);
            const QPoint rootPos(40, 40);
            const QPoint targetPos = rootPos + (nested ? nestedPos : QPoint()) + childPos;
            const QPoint point =
                targetPos + (variant == "negative" || variant == "nested-inside" ? QPoint(5, 5) : QPoint(30, 15));
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            QString cover =
                QString("Rectangle{x:%1;y:%2;width:50;height:40;color:'red';MouseArea{anchors.fill:parent}}")
                    .arg(targetPos.x())
                    .arg(targetPos.y());
            component.setData(
                QString(
                    "import EUI 1.0\nimport QtQuick 2.15\nItem{id:root;width:300;height:180;property int clicks:0;"
                    "property point press:Qt.point(0,0);property int wheels:0;property bool hovered:false;%1%2"
                    "%10{id:tested;objectName:'tested';x:40;y:40;width:80;height:40;"
                    "%3ERectangle{objectName:'area';x:%4;y:%5;width:50;height:40;"
                    "MouseArea{anchors.fill:parent;hoverEnabled:true;onContainsMouseChanged:root.hovered=containsMouse;"
                    "onEntered:{%11}onWheel:{%12root.wheels++}onPressed:function(mouse){%13root.press=Qt.point(mouse.x,"
                    "mouse.y)}"
                    "onClicked:{%6root.clicks++}}}%7}"
                    "%8%9}")
                    .arg(variant == "behind" ? cover : "")
                    .arg(variant == "clipped" ? "Item{x:0;y:0;width:120;height:180;clip:true;" : "")
                    .arg(nested ? "ERectangle{x:50;y:10;width:30;height:20;" : "")
                    .arg(childPos.x())
                    .arg(childPos.y())
                    .arg(variant == "delete-click" ? "tested.destroy();" : "")
                    .arg(nested ? "}" : "")
                    .arg(variant == "clipped" ? "}" : "")
                    .arg(variant == "covered" ? cover : "")
                    .arg(advanced ? "EAdvancedRectangle" : "ERectangle")
                    .arg(variant == "delete-hover" ? "tested.destroy();" : "")
                    .arg(variant == "delete-wheel" ? "tested.destroy();" : "")
                    .arg(variant == "delete-press" ? "tested.destroy();" : "")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(300, 180);
            view.show();
            auto *tested        = root->findChild<QQuickItem *>("tested");
            auto *referenceArea = root->findChild<QQuickItem *>("area");
            QWidget owner;
            owner.resize(300, 180);
            QWidget *host = &owner;
            if (variant == "clipped")
            {
                host = new QWidget(&owner);
                host->setGeometry(0, 0, 120, 180);
            }
            if (variant == "behind")
            {
                auto *coverWidget = new InputArea(&owner);
                coverWidget->setGeometry(QRect(targetPos, QSize(50, 40)));
            }
            QPointer<EUI::ERectangle> rectangle =
                advanced ? new EUI::EAdvancedRectangle(host) : new EUI::ERectangle(host);
            rectangle->setGeometry(QRect(rootPos, QSize(80, 40)));
            QWidget *parent = rectangle;
            if (nested)
            {
                parent = new EUI::ERectangle(rectangle);
                parent->setGeometry(QRect(nestedPos, QSize(30, 20)));
            }
            QPointer<InputArea> area = new InputArea(parent);
            area->setGeometry(QRect(childPos, QSize(50, 40)));
            if (variant == "delete-press")
                area->onPress = [&] { delete rectangle.data(); };
            if (variant == "delete-wheel")
                area->onWheel = [&] { delete rectangle.data(); };
            if (variant == "delete-hover")
                area->onEnter = [&] { delete rectangle.data(); };
            if (variant == "covered")
            {
                auto *coverWidget = new InputArea(&owner);
                coverWidget->setGeometry(QRect(targetPos, QSize(50, 40)));
            }
            if (variant == "delete-click")
            {
                auto *button = new EUI::EButton(area);
                button->setGeometry(area->rect());
                QObject::connect(button, &QPushButton::clicked, &owner, [&] { delete rectangle.data(); });
            }
            owner.show();
            if (variant == "disabled")
            {
                referenceArea->setEnabled(false);
                area->setEnabled(false);
            }
            if (variant == "hidden")
            {
                referenceArea->setVisible(false);
                area->hide();
            }
            if (variant == "parent-disabled")
            {
                tested->setEnabled(false);
                rectangle->setEnabled(false);
            }
            if (variant == "parent-hidden")
            {
                tested->setVisible(false);
                rectangle->hide();
            }
            QPoint input = point;
            if (variant == "moved" || variant == "child-moved")
            {
                input += QPoint(15, 5);
                if (variant == "moved")
                {
                    tested->setPosition(rootPos + QPoint(15, 5));
                    rectangle->move(rootPos + QPoint(15, 5));
                }
                else
                {
                    referenceArea->setPosition(childPos + QPoint(15, 5));
                    area->move(childPos + QPoint(15, 5));
                }
            }
            QTest::qWait(30);
            const auto move = [&](QWindow *window)
            {
                QTest::mouseMove(window, QPoint(290, 170), 5);
                QTest::mouseMove(window, input, 5);
                if (variant == "hover-leave")
                    QTest::mouseMove(window, QPoint(290, 170), 5);
            };
            if (variant.startsWith("hover") || variant == "delete-hover")
                move(&view);
            if (variant == "wheel" || variant == "delete-wheel")
            {
                QWheelEvent wheel(input,
                                  view.mapToGlobal(input),
                                  QPoint(),
                                  QPoint(0, 120),
                                  Qt::NoButton,
                                  Qt::NoModifier,
                                  Qt::NoScrollPhase,
                                  false);
                QApplication::sendEvent(&view, &wheel);
            }
            const QPoint release = variant == "drag-out"  ? QPoint(250, 150)
                                   : variant == "drag-in" ? input - QPoint(20, 10)
                                                          : input;
            if (!variant.startsWith("hover") && variant != "delete-hover" && variant != "delete-wheel")
            {
                QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, input);
                if (release != input)
                    QTest::mouseMove(&view, release, 20);
                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, release);
            }
            QTest::qWait(20);
            if (variant.startsWith("hover") || variant == "delete-hover")
                move(owner.windowHandle());
            if (variant == "wheel" || variant == "delete-wheel")
            {
                QWheelEvent wheel(input,
                                  owner.mapToGlobal(input),
                                  QPoint(),
                                  QPoint(0, 120),
                                  Qt::NoButton,
                                  Qt::NoModifier,
                                  Qt::NoScrollPhase,
                                  false);
                QApplication::sendEvent(owner.windowHandle(), &wheel);
            }
            if (!variant.startsWith("hover") && variant != "delete-hover" && variant != "delete-wheel")
            {
                QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, input);
                if (release != input)
                    QTest::mouseMove(owner.windowHandle(), release, 20);
                QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, release);
            }
            QTest::qWait(20);
            const int referenceClicks = root->property("clicks").toInt();
            const bool hover =
                !variant.startsWith("hover") || (area && area->underMouse() == root->property("hovered").toBool());
            const bool matched = variant.startsWith("delete-")
                                     ? !rectangle && !root->findChild<QQuickItem *>("tested")
                                     : area && area->clicks == referenceClicks &&
                                           area->wheels == root->property("wheels").toInt() && hover &&
                                           (!referenceClicks || area->press == root->property("press").toPoint());
            failures += !matched;
            samples.append(QJsonObject{{"case", QString(advanced ? "advanced-" : "rectangle-") + variant},
                                       {"matched", matched},
                                       {"hover", hover},
                                       {"referenceHover", root->property("hovered").toBool()},
                                       {"widgetsHover", area ? area->underMouse() : false},
                                       {"referenceWheels", root->property("wheels").toInt()},
                                       {"widgetsWheels", area ? area->wheels : -1},
                                       {"referenceClicks", referenceClicks},
                                       {"widgetsClicks", area ? area->clicks : -1}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rectangle input report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
