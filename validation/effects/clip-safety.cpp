#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsOpacityEffect>

#include "EClip.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("clip_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(240, 160);
    QPointer<EUI::EClip> clip = new EUI::EClip(&owner);
    clip->setGeometry(20, 20, 160, 100);
    clip->setRadius(16);
    QPointer<QWidget> child = new QWidget(clip);
    child->setGeometry(0, 0, 160, 100);
    child->setAutoFillBackground(true);
    owner.show();
    QTest::qWait(20);
    bool matched                     = false;
    QPointer<QGraphicsEffect> effect = clip->graphicsEffect();
    if (mode == "repeat")
    {
        clip->setRadius(16);
        clip->setRadius(0);
        clip->setRadius(32);
        matched = effect && clip->graphicsEffect() == effect && clip->mask().isEmpty();
    }
    else if (mode == "invalid")
    {
        clip->setRadius(qQNaN());
        matched = clip->radius() == 0;
        clip->setRadius(-5);
        matched = matched && clip->radius() == 0;
        clip->setRadius(qInf());
        matched = matched && clip->radius() == 0;
    }
    else if (mode == "delete")
    {
        delete clip.data();
        QTest::qWait(30);
        matched = !clip && !child && !effect;
    }
    else if (mode == "internal-delete" || mode == "internal-delete-owner")
    {
        delete effect.data();
        if (mode == "internal-delete-owner")
        {
            delete clip.data();
            QTest::qWait(30);
            matched = !clip && !child;
        }
        else
        {
            QTest::qWait(30);
            matched = clip->graphicsEffect() && clip->mask().isEmpty();
        }
    }
    else if (mode == "foreign")
    {
        QPointer<QGraphicsOpacityEffect> foreign = new QGraphicsOpacityEffect(clip);
        foreign->setOpacity(.7);
        clip->setGraphicsEffect(foreign);
        QTest::qWait(30);
        matched = !effect && clip->graphicsEffect() == foreign && !clip->mask().contains(QPoint(0, 0)) &&
                  clip->mask().contains(QPoint(80, 50));
        clip->setRadius(0);
        matched = matched && clip->graphicsEffect() == foreign && clip->mask().isEmpty();
        clip->setRadius(12.5);
        matched = matched && clip->graphicsEffect() == foreign && !clip->mask().isEmpty();
    }
    else if (mode == "reparent")
    {
        QWidget second(&owner);
        second.setGeometry(0, 0, 220, 140);
        second.show();
        clip->setParent(&second);
        clip->setGeometry(10, 10, 121, 61);
        clip->show();
        owner.grab();
        matched = clip->parentWidget() == &second && clip->graphicsEffect() == effect && clip->radius() == 16;
        clip->setParent(&owner);
    }
    else if (mode == "child-delete")
    {
        child->deleteLater();
        QTest::qWait(30);
        owner.grab();
        matched = !child && clip && effect;
    }
    else
        qFatal("Unknown clip safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write clip safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
