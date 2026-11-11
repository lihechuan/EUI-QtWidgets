#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QAbstractAnimation>

#include "EDeferred.h"
#include "EAnimation.h"
#include "EAnimateOnScroll.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("animate_scroll_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(320, 180);
    QWidget first(&owner), second(&owner);
    first.setGeometry(20, 220, 80, 40);
    second.setGeometry(120, 220, 80, 40);
    QPointer<EUI::EAnimateOnScroll> animation = new EUI::EAnimateOnScroll(&owner);
    animation->setTarget(&first);
    animation->setEnterEffect("");
    animation->setLeaveEffect("");
    owner.show();
    QTest::qWait(20);
    auto observers                    = [&] { return owner.findChildren<EUI::EDeferred *>("euiAnimationObserver"); };
    QPointer<EUI::EDeferred> observer = observers().value(0);
    if (!observer)
        qFatal("Missing scroll animation observer");
    bool matched = false;
    if (mode == "target-clear")
    {
        animation->setTarget(nullptr);
        matched = !animation->target() && !observer && observers().isEmpty();
    }
    else if (mode == "observer-delete")
    {
        delete observer.data();
        animation->setViewport(&owner);
        matched = animation->target() == &first && !animation->inViewport();
    }
    else if (mode == "observer-owner-delete" || mode == "observer-reenter")
    {
        QObject::connect(observer,
                         &QObject::destroyed,
                         &owner,
                         [&]
                         {
                             if (mode == "observer-owner-delete")
                                 delete animation.data();
                             else
                                 animation->setTarget(&second);
                         });
        animation->setTarget(nullptr);
        matched = mode == "observer-owner-delete"
                      ? !animation && observers().isEmpty()
                      : animation && animation->target() == &second && observers().size() == 1 &&
                            observers().first()->parentWidget() == &second;
    }
    else if (mode == "destructor-reenter")
    {
        QObject::connect(observer, &QObject::destroyed, &owner, [&] { animation->setTarget(&second); });
        delete animation.data();
        matched = !animation && observers().isEmpty();
    }
    else if (mode == "entered-delete")
    {
        QObject::connect(animation, &EUI::EAnimateOnScroll::entered, &owner, [&] { delete animation.data(); });
        const bool result = animation->animate(true);
        matched           = !result && !animation;
    }
    else if (mode == "entered-clear" || mode == "entered-switch")
    {
        animation->setEnterEffect("fadeIn");
        QObject::connect(animation,
                         &EUI::EAnimateOnScroll::entered,
                         &owner,
                         [&] { animation->setTarget(mode == "entered-clear" ? nullptr : &second); });
        const bool result = animation->animate(true);
        matched = mode == "entered-clear" ? !result && !animation->target() && first.graphicsEffect() == nullptr
                                          : result && animation->target() == &second &&
                                                first.graphicsEffect() == nullptr && second.graphicsEffect() != nullptr;
        EUI::EAnimation::stop(&first);
        EUI::EAnimation::stop(&second);
    }
    else if (mode == "target-destroy")
    {
        auto *target = new QWidget(&owner);
        animation->setTarget(target);
        delete target;
        matched = !animation->target() && !animation->inViewport();
    }
    else
        qFatal("Unknown scroll animation safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write scroll animation safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
