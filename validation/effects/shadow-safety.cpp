#include <QDir>
#include <QFile>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsOpacityEffect>
#include <QGraphicsDropShadowEffect>

#include "EShadow.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("shadow_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(240, 160);
    QPointer<QWidget> first = new QWidget(&owner);
    first->setGeometry(20, 20, 100, 80);
    QWidget second(&owner), third(&owner);
    second.setGeometry(130, 20, 40, 80);
    third.setGeometry(180, 20, 40, 80);
    QPointer<EUI::EShadow> shadow = new EUI::EShadow(&owner);
    shadow->attach(first);
    QPointer<QGraphicsEffect> effect = first->graphicsEffect();
    bool matched                     = false;
    if (mode == "repeat")
    {
        shadow->attach(first);
        matched = effect && first->graphicsEffect() == effect;
    }
    else if (mode == "detach")
    {
        shadow->attach(nullptr);
        matched = !shadow->target() && !first->graphicsEffect() && !effect;
    }
    else if (mode == "target-destroy")
    {
        delete first.data();
        shadow->setColor(Qt::red);
        shadow->setRadius(12);
        matched = !shadow->target() && !effect;
        shadow->attach(&second);
        matched = matched && second.graphicsEffect() && shadow->target() == &second;
    }
    else if (mode == "delete")
    {
        delete shadow.data();
        matched = !effect && !first->graphicsEffect();
    }
    else if (mode == "delete-during-detach")
    {
        QObject::connect(effect, &QObject::destroyed, &owner, [&] { delete shadow.data(); });
        shadow->attach(&second);
        matched = !shadow && !effect && !first->graphicsEffect() && !second.graphicsEffect();
    }
    else if (mode == "reenter-detach")
    {
        QObject::connect(effect, &QObject::destroyed, &owner, [&] { shadow->attach(&third); });
        shadow->attach(&second);
        matched = shadow->target() == &third && third.graphicsEffect() && !second.graphicsEffect();
    }
    else if (mode == "destructor-reenter")
    {
        QObject::connect(effect,
                         &QObject::destroyed,
                         &owner,
                         [&]
                         {
                             if (shadow)
                                 shadow->attach(&second);
                         });
        delete shadow.data();
        matched = !first->graphicsEffect() && !second.graphicsEffect();
    }
    else if (mode == "replace")
    {
        auto *foreign = new QGraphicsOpacityEffect(first);
        first->setGraphicsEffect(foreign);
        shadow->setColor(Qt::red);
        delete shadow.data();
        matched = !effect && first->graphicsEffect() == foreign;
    }
    else if (mode == "restore")
    {
        QPointer<QGraphicsEffect> foreign = new QGraphicsOpacityEffect(first);
        first->setGraphicsEffect(foreign);
        shadow->attach(first);
        matched = !effect && !foreign && first->graphicsEffect() && shadow->target() == first;
    }
    else if (mode == "replace-delete" || mode == "replace-reenter")
    {
        QPointer<QGraphicsEffect> foreign = new QGraphicsOpacityEffect(first);
        first->setGraphicsEffect(foreign);
        QObject::connect(foreign,
                         &QObject::destroyed,
                         &owner,
                         [&]
                         {
                             if (mode == "replace-delete")
                                 delete shadow.data();
                             else
                                 shadow->attach(&second);
                         });
        shadow->attach(first);
        matched = !first->graphicsEffect() &&
                  (mode == "replace-delete" ? !shadow : shadow->target() == &second && second.graphicsEffect());
    }
    else if (mode == "share-remove" || mode == "share-delete" || mode == "share-target-destroy")
    {
        QPointer<EUI::EShadow> other = new EUI::EShadow(&owner);
        other->attach(first);
        matched = first->graphicsEffect() == effect && effect;
        if (mode == "share-remove")
        {
            shadow->attach(nullptr);
            matched = matched && effect && first->graphicsEffect() == effect && other->target() == first;
            other->attach(nullptr);
            matched = matched && !effect && !first->graphicsEffect();
        }
        else if (mode == "share-delete")
        {
            delete shadow.data();
            matched = matched && effect && first->graphicsEffect() == effect;
            delete other.data();
            matched = matched && !effect && !first->graphicsEffect();
        }
        else
        {
            delete first.data();
            matched = matched && !effect && !shadow->target() && !other->target();
            shadow->attach(&second);
            other->attach(&second);
            matched = matched && second.graphicsEffect();
        }
    }
    else if (mode == "native-apply")
    {
        EUI::EShadow::apply(nullptr);
        EUI::EShadow::apply(first, 500, QColor("#80404040"));
        auto *drop = qobject_cast<QGraphicsDropShadowEffect *>(first->graphicsEffect());
        matched    = drop && drop->blurRadius() == 128 && drop->offset() == QPointF(0, 4) &&
                  drop->color() == QColor("#80404040");
        delete shadow.data();
        matched = matched && first->graphicsEffect() == drop;
    }
    else
        qFatal("Unknown shadow safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write shadow safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
