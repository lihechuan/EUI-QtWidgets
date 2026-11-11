#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <functional>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsEffect>
#include <QVariantAnimation>
#include <QGraphicsOpacityEffect>

#include "ERotatingIcon.h"

class RotatingSafetyArea : public QWidget
{
public:
    explicit RotatingSafetyArea(QWidget *parent) : QWidget(parent) {}

protected:
    void mousePressEvent(QMouseEvent *event) override
    {
        event->accept();
        const auto callback = pressed;
        if (callback)
            callback();
    }

public:
    std::function<void()> pressed;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("rotating_icon_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QPointer<QWidget> owner = new QWidget;
    owner->setAttribute(Qt::WA_DontShowOnScreen);
    owner->resize(320, 200);
    QPointer<EUI::ERotatingIcon> icon = new EUI::ERotatingIcon(owner);
    icon->setGeometry(60, 60, 80, 50);
    icon->setText("EUI");
    icon->setDuration(1000);
    QPointer<RotatingSafetyArea> child = new RotatingSafetyArea(icon);
    child->setGeometry(70, 35, 30, 20);
    child->setAutoFillBackground(true);
    auto palette = child->palette();
    palette.setColor(QPalette::Window, QColor("#ffd060"));
    child->setPalette(palette);
    owner->show();
    icon->setRunning(true);
    QTest::qWait(30);
    QPointer<QVariantAnimation> clock     = icon->findChild<QVariantAnimation *>();
    QPointer<QGraphicsEffect> effect      = icon->graphicsEffect();
    QPointer<QGraphicsEffect> childEffect = child->graphicsEffect();
    if (!clock || !effect || !childEffect)
        qFatal("Missing rotating icon state");
    clock->pause();
    clock->setCurrentTime(125);
    bool matched = false;
    if (mode.startsWith("input-"))
    {
        bool called    = false;
        child->pressed = [&]
        {
            called = true;
            if (mode == "input-owner-delete")
                delete icon.data();
            else if (mode == "input-parent-delete")
                delete owner.data();
            else if (mode == "input-effect-delete")
                delete effect.data();
            else if (mode == "input-child-delete")
                delete child.data();
            else
                qFatal("Unknown rotating input safety mode");
        };
        const QPoint point = icon->mapTo(owner, QPoint(58, 71));
        QTest::mousePress(owner->windowHandle(), Qt::LeftButton, Qt::NoModifier, point, 5);
        if (owner)
            QTest::mouseRelease(owner->windowHandle(), Qt::LeftButton, Qt::NoModifier, point, 5);
        QTest::qWait(20);
        matched = called && (mode == "input-owner-delete"    ? !icon && !child && !clock
                             : mode == "input-parent-delete" ? !owner && !icon && !child && !clock
                             : mode == "input-effect-delete" ? icon && !effect
                                                             : icon && !child);
    }
    else if (mode == "delete-running" || mode == "parent-delete")
    {
        if (mode == "delete-running")
            delete icon.data();
        else
            delete owner.data();
        matched = !icon && !clock && !effect && !child && !childEffect;
    }
    else if (mode == "effect-delete" || mode == "effect-owner-delete")
    {
        if (mode == "effect-owner-delete")
            QObject::connect(effect, &QObject::destroyed, &app, [&] { delete icon.data(); });
        delete effect.data();
        QTest::qWait(30);
        matched = mode == "effect-owner-delete" ? !icon && !clock && !child
                                                : icon && icon->graphicsEffect() && icon->graphicsEffect() != effect;
    }
    else if (mode == "child-effect-delete" || mode == "child-effect-owner-delete")
    {
        if (mode == "child-effect-owner-delete")
            QObject::connect(childEffect, &QObject::destroyed, &app, [&] { delete icon.data(); });
        delete childEffect.data();
        QTest::qWait(30);
        matched = mode == "child-effect-owner-delete"
                      ? !icon && !clock && !child
                      : child && child->graphicsEffect() && child->graphicsEffect() != childEffect;
    }
    else if (mode == "child-reparent")
    {
        child->setParent(owner);
        child->show();
        QTest::qWait(30);
        matched = child && !child->graphicsEffect() && icon && icon->running();
    }
    else if (mode == "foreign-effect" || mode == "foreign-remove")
    {
        auto *foreign = new QGraphicsOpacityEffect(icon);
        foreign->setOpacity(.6);
        icon->setGraphicsEffect(foreign);
        clock->setCurrentTime(250);
        matched = icon->graphicsEffect() == foreign && foreign->opacity() == .6;
        if (mode == "foreign-remove")
        {
            icon->setGraphicsEffect(nullptr);
            QTest::qWait(30);
            matched = matched && icon->graphicsEffect();
        }
    }
    else if (mode == "child-foreign-effect")
    {
        auto *foreign = new QGraphicsOpacityEffect(child);
        foreign->setOpacity(.4);
        child->setGraphicsEffect(foreign);
        clock->setCurrentTime(250);
        matched = child->graphicsEffect() == foreign && foreign->opacity() == .4;
    }
    else if (mode == "hide-resize")
    {
        icon->hide();
        icon->resize(0, 0);
        clock->setCurrentTime(500);
        icon->resize(90, 70);
        icon->show();
        clock->setCurrentTime(750);
        owner->grab();
        matched = icon->running() && icon->origin() == QPointF(45, 35) && clock->currentValue().toDouble() == 270;
    }
    else
        qFatal("Unknown rotating icon safety mode");
    if (owner)
        delete owner.data();
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rotating icon safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
