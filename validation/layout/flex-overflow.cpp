#include <QDir>
#include <QFile>
#include <QTest>
#include <QHelpEvent>
#include <QJsonArray>
#include <QJsonObject>
#include <QPushButton>
#include <QWheelEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QContextMenuEvent>

#include "EFlex.h"

class Button : public QPushButton
{
public:
    Button(const QSize &hint, QWidget *parent) : QPushButton(parent), m_hint(hint) {}

    QSize sizeHint() const override { return m_hint; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }

protected:
    bool event(QEvent *event) override
    {
        if (event->type() == QEvent::Wheel || event->type() == QEvent::ContextMenu || event->type() == QEvent::ToolTip)
        {
            setProperty(event->type() == QEvent::Wheel         ? "wheels"
                        : event->type() == QEvent::ContextMenu ? "menus"
                                                               : "tips",
                        1);
            return true;
        }
        return QPushButton::event(event);
    }

private:
    QSize m_hint;
};

class PaintCounter : public QObject
{
protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        paints += event->type() == QEvent::Paint;
        return false;
    }

public:
    int paints = 0;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc < 2)
        qFatal("flex_overflow output-directory");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QWidget other;
    other.resize(360, 240);
    other.move(400, 0);
    QWidget owner;
    owner.resize(360, 240);
    Button underneath(QSize(12, 44), &owner);
    underneath.setGeometry(130, 20, 12, 44);
    EUI::EFlex flex(&owner);
    flex.setOrientation(Qt::Vertical);
    flex.setWrap(true);
    flex.setGeometry(20, 20, 110, 65);
    Button one(QSize(40, 20), &flex);
    Button two(QSize(60, 32), &flex);
    Button three(QSize(50, 44), &flex);
    flex.addWidget(&one);
    flex.addWidget(&two);
    flex.addWidget(&three);
    int clicks           = 0;
    int underneathClicks = 0;
    QObject::connect(&three, &QPushButton::clicked, [&] { ++clicks; });
    QObject::connect(&underneath, &QPushButton::clicked, [&] { ++underneathClicks; });
    owner.show();
    QTest::qWait(30);
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, bool matched)
    {
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
    };
    const QPoint outside(135, 40);
    const QPoint away(300, 210);
    QTest::mouseMove(owner.windowHandle(), outside);
    QTest::qWait(5);
    check("hover-outside", three.underMouse());
    QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    check("press-outside", three.isDown());
    QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    check("click-outside", clicks == 1 && underneathClicks == 0);
    auto *proxy = owner.findChild<QWidget *>("layoutOverflow");
    if (!proxy)
        qFatal("Overflow proxy was not created");
    PaintCounter counter;
    proxy->installEventFilter(&counter);
    QTest::qWait(20);
    const auto idle = counter.paints;
    QTest::qWait(120);
    check("idle-no-redraw-loop", counter.paints - idle <= 2);
    const auto beforeUpdate = counter.paints;
    three.update();
    QTest::qWait(20);
    check("child-update-repaints-overflow", counter.paints > beforeUpdate);
    const auto local  = proxy->mapFrom(&owner, outside);
    const auto global = owner.mapToGlobal(outside);
    QWheelEvent wheel(local, global, QPoint(), QPoint(0, 120), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    QApplication::sendEvent(proxy, &wheel);
    check("wheel-outside", three.property("wheels").toInt() == 1);
    QContextMenuEvent menu(QContextMenuEvent::Mouse, local, global);
    QApplication::sendEvent(proxy, &menu);
    check("context-outside", three.property("menus").toInt() == 1);
    QHelpEvent tip(QEvent::ToolTip, local, global);
    QApplication::sendEvent(proxy, &tip);
    check("tooltip-outside", three.property("tips").toInt() == 1);
    QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    QTest::mouseMove(owner.windowHandle(), away);
    QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, away);
    check("release-away", clicks == 1 && !three.isDown());
    QTest::mouseMove(owner.windowHandle(), away);
    check("hover-leave", !three.underMouse());
    three.hide();
    QTest::qWait(10);
    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    check("hidden-child-passthrough", underneathClicks == 1 && clicks == 1);
    three.show();
    QTest::qWait(10);
    underneath.raise();
    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    check("sibling-stacking", underneathClicks == 2 && clicks == 1);
    flex.raise();
    QTest::qWait(10);
    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    check("owner-raised", underneathClicks == 2 && clicks == 2);
    flex.hide();
    QTest::qWait(10);
    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    check("hidden-owner-passthrough", underneathClicks == 3 && clicks == 2);
    flex.show();
    flex.move(40, 20);
    QTest::qWait(10);
    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside + QPoint(20, 0));
    check("owner-move", clicks == 3);
    flex.setParent(&other);
    other.show();
    flex.show();
    QTest::qWait(10);
    QTest::mouseClick(other.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside + QPoint(20, 0));
    check("owner-reparent", clicks == 4);
    int deletedClicks = 0;
    auto *ephemeral   = new Button(QSize(50, 44), &flex);
    three.hide();
    flex.addWidget(ephemeral);
    QObject::connect(ephemeral,
                     &QPushButton::clicked,
                     [&]
                     {
                         ++deletedClicks;
                         delete ephemeral;
                     });
    QTest::qWait(10);
    QTest::mouseClick(other.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside + QPoint(20, 0));
    check("delete-clicked-child", deletedClicks == 1);
    auto *temporary = new EUI::EFlex(&owner);
    temporary->setGeometry(20, 20, 110, 65);
    temporary->setOrientation(Qt::Vertical);
    temporary->setWrap(true);
    temporary->addWidget(new Button(QSize(40, 20), temporary));
    temporary->addWidget(new Button(QSize(60, 32), temporary));
    auto *last = new Button(QSize(50, 44), temporary);
    temporary->addWidget(last);
    temporary->show();
    QTest::qWait(10);
    int destroyed = 0;
    QObject::connect(last,
                     &QPushButton::clicked,
                     [&]
                     {
                         ++destroyed;
                         delete temporary;
                     });
    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, outside);
    QTest::qWait(10);
    check("delete-clicked-owner", destroyed == 1);
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write overflow report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
