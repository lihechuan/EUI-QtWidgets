#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsEffect>
#include <QAbstractAnimation>
#include <QGraphicsOpacityEffect>

#include "EAnimation.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("animation_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(320, 180);
    QPointer<QWidget> target = new QWidget(&owner);
    target->setGeometry(20, 20, 80, 40);
    owner.show();
    QTest::qWait(10);
    bool matched = false;
    if (mode == "foreign-effect")
    {
        auto *effect = new QGraphicsOpacityEffect(target);
        effect->setOpacity(.7);
        target->setGraphicsEffect(effect);
        matched =
            !EUI::EAnimation::play(target, "fadeIn") && target->graphicsEffect() == effect && effect->opacity() == .7;
    }
    else
    {
        QPointer<QAbstractAnimation> animation = EUI::EAnimation::play(target, "fadeIn", 1000);
        if (!animation)
            qFatal("Cannot create native animation");
        animation->pause();
        QPointer<QGraphicsEffect> effect = target->graphicsEffect();
        if (mode == "target-delete")
        {
            delete target.data();
            matched = !target && !animation && !effect;
        }
        else if (mode == "effect-delete")
        {
            delete effect.data();
            EUI::EAnimation::stop(target);
            matched = target && !target->graphicsEffect();
        }
        else if (mode == "stop-target-delete" || mode == "finish-target-delete")
        {
            QObject::connect(effect, &QObject::destroyed, &owner, [&] { delete target.data(); });
            if (mode == "stop-target-delete")
                EUI::EAnimation::stop(target);
            else
                animation->setCurrentTime(1000);
            matched = !target && !animation && !effect;
        }
        else if (mode == "stop-controller-delete")
        {
            QObject::connect(effect, &QObject::destroyed, &owner, [&] { delete animation.data(); });
            EUI::EAnimation::stop(target);
            matched = target && !animation && !target->graphicsEffect();
        }
        else if (mode == "destructor-reenter")
        {
            QObject::connect(effect, &QObject::destroyed, &owner, [&] { EUI::EAnimation::stop(target); });
            delete animation.data();
            matched = target && !animation && !target->graphicsEffect();
        }
        else if (mode == "replace")
        {
            QPointer<QAbstractAnimation> replacement = EUI::EAnimation::play(target, "pulse", 500);
            matched = replacement && replacement != animation && target->graphicsEffect();
            EUI::EAnimation::stop(target);
        }
        else if (mode == "invalid-preserves")
        {
            matched = !EUI::EAnimation::play(target, "missing") && animation && target->graphicsEffect() == effect;
            EUI::EAnimation::stop(target);
        }
        else
            qFatal("Unknown animation safety mode");
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write animation safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
