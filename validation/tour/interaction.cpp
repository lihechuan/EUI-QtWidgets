#include <QTest>
#include <QScrollBar>
#include <QSignalSpy>
#include <QPushButton>
#include <QScrollArea>
#include <QApplication>
#include <QGraphicsOpacityEffect>

#include "ETour.h"

static bool checkInput(QWidget &owner)
{
    auto *target = new QPushButton(&owner);
    target->setGeometry(320, 200, 120, 32);
    target->show();
    QSignalSpy clicks(target, &QPushButton::clicked);
    EUI::ETour tour(&owner);
    tour.setGap({{"offset", 0}, {"radius", 9}});
    tour.addStep(target, "Title", "Description");
    tour.addStep(nullptr, "Second", "Description");
    if (!tour.start())
        return false;
    const auto click = [&](const QPoint &point, int expected)
    {
        QApplication::processEvents();
        QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point);
        return clicks.count() == expected;
    };
    const auto edge = target->pos() + QPoint(1, 1);
    if (!click(edge, 0))
        return false;
    const auto blocked = owner.grab().toImage();
    tour.setTargetAreaClickable(true);
    if (owner.grab().toImage() != blocked || !click(edge, 1))
        return false;
    tour.setMask(false);
    if (!click(edge, 2))
        return false;
    tour.setMask(true);
    QSignalSpy moved(&tour, &EUI::ETour::targetPositionChanged);
    target->move(110, 60);
    if (tour.targetPosition() != target->pos() || !moved.isEmpty())
        return false;
    if (!click(target->pos() + QPoint(1, 1), 3) || moved.count() != 1 || !tour.QWidget::mask().contains(edge))
        return false;
    if (!tour.next() || !click(target->geometry().center(), 3))
        return false;
    if (!tour.previous() || !click(target->geometry().center(), 4))
        return false;
    tour.setTargetAreaClickable(false);
    if (!click(target->geometry().center(), 4))
        return false;
    tour.setTargetAreaClickable(true);
    delete target;
    QApplication::processEvents();
    if (tour.target() || !tour.highlight().isEmpty() || !tour.QWidget::mask().isEmpty())
        return false;
    tour.close();
    return !tour.isVisible();
}

static bool checkReplacement(QWidget &owner)
{
    QScrollArea area(&owner);
    area.setGeometry(80, 60, 320, 200);
    auto *content = new QWidget;
    content->resize(1000, 1000);
    area.setWidget(content);
    auto *target = new QWidget(content);
    auto *other  = new QWidget(content);
    target->setGeometry(600, 700, 40, 40);
    other->setGeometry(20, 40, 120, 44);
    area.show();
    QApplication::processEvents();

    EUI::ETour tour(&owner);
    tour.setScrollIntoViewOptions({{"block", "start"}, {"inline", "start"}});
    tour.addStep(target, "First", "Description");
    auto *bar = area.verticalScrollBar();
    if (!tour.start() || bar->value() != 700)
        return false;
    const QVariantMap first{{"target", QVariant::fromValue(target)}};
    const QVariantMap second{{"target", QVariant::fromValue(other)}};
    tour.setSteps({second});
    tour.setSteps({QVariantMap{{"target", QVariant::fromValue(other)}, {"title", "Updated"}}});
    QApplication::processEvents();
    if (bar->value() != 40 || area.horizontalScrollBar()->value() != 20)
        return false;
    tour.setSteps({QVariantMap{{"target", QVariant::fromValue(target)}, {"scrollIntoViewOptions", false}}});
    QApplication::processEvents();
    if (bar->value() != 40)
        return false;
    tour.setSteps({second});
    QApplication::processEvents();
    tour.setSteps({first});
    tour.close();
    QApplication::processEvents();
    return bar->value() == 40;
}

static bool checkScroll(QWidget &owner, bool keepEffect)
{
    QScrollArea area(&owner);
    area.setGeometry(80, 60, 320, 200);
    auto *content = new QWidget;
    content->resize(840, 940);
    area.setWidget(content);
    auto *target = new QWidget(content);
    target->setGeometry(550, 710, 80, 31);
    if (keepEffect)
        content->setGraphicsEffect(new QGraphicsOpacityEffect(content));
    area.show();
    QApplication::processEvents();
    const QPointer<QGraphicsEffect> previous = content->graphicsEffect();
    for (int pass = 0; pass < 2; ++pass)
    {
        area.verticalScrollBar()->setValue(0);
        {
            EUI::ETour tour(&owner);
            tour.addStep(target, "Title", "Description");
            tour.setTargetAreaClickable(true);
            if (!tour.start())
                return false;
            QApplication::processEvents();
            if (area.verticalScrollBar()->value() == 0 || (keepEffect && !previous))
                return false;
            if (!pass)
            {
                tour.close();
                if (area.property("tourScrollPosition").isValid() || content->graphicsEffect() != previous)
                    return false;
            }
        }
        if (area.property("tourScrollPosition").isValid() || content->graphicsEffect() != previous)
            return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    QWidget owner;
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.setWindowOpacity(0);
    owner.resize(800, 600);
    owner.show();
    QApplication::processEvents();
    const auto initial = owner.grab().toImage();
    const bool input   = checkInput(owner);
    const bool hidden  = owner.grab().toImage() == initial;
    const bool scroll  = checkScroll(owner, false);
    const bool effect  = checkScroll(owner, true);
    const bool changed = checkReplacement(owner);
    qInfo("Target input %d, outline cleanup %d, scroll cleanup %d, existing effect %d", input, hidden, scroll, effect);
    qInfo("Replace target %d", changed);
    return input && hidden && scroll && effect && changed ? 0 : 1;
}
