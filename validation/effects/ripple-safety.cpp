#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QVariantAnimation>

#include "ERipple.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("ripple_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(240, 160);
    auto *first = new QWidget(&owner);
    first->setGeometry(20, 20, 160, 80);
    QWidget second(&owner);
    second.setGeometry(180, 20, 40, 80);
    QPointer<EUI::ERipple> ripple = new EUI::ERipple(&owner);
    ripple->attach(first);
    owner.show();
    bool matched  = false;
    auto *surface = first->findChild<QWidget *>("euiRippleSurface");
    if (mode == "internal" || mode == "internal-child")
    {
        auto *target = mode == "internal" ? surface : new QWidget(surface);
        ripple->attach(target);
        matched = ripple->target() == first && surface->parentWidget() == first;
    }
    else if (mode == "repeat")
    {
        ripple->attach(first);
        ripple->attach(first);
        matched = first->findChildren<QWidget *>("euiRippleSurface").size() == 1 &&
                  first->findChild<QWidget *>("euiRippleSurface") == surface;
    }
    else if (mode == "surface-destroy")
    {
        delete surface;
        matched = !ripple->pulse(20, 20);
        ripple->attach(first);
        matched = matched && ripple->pulse(20, 20);
    }
    else if (mode == "detach-reenter")
    {
        QObject::connect(surface, &QObject::destroyed, &owner, [&] { ripple->attach(&second); });
        ripple->attach(nullptr);
        matched = ripple->target() == &second && ripple->pulse(10, 10);
    }
    else if (mode == "detach")
    {
        ripple->pulse(20, 20);
        ripple->attach(nullptr);
        matched =
            !ripple->target() && !ripple->pulse(20, 20) && first->findChildren<QWidget *>("euiRippleSurface").isEmpty();
    }
    else if (mode == "target-destroy")
    {
        ripple->pulse(20, 20);
        delete first;
        matched = !ripple->target() && !ripple->pulse(20, 20);
        ripple->attach(&second);
        matched = matched && ripple->pulse(10, 10) && ripple->target() == &second;
    }
    else if (mode == "delete" || mode == "click-delete")
    {
        QObject::connect(ripple, &EUI::ERipple::triggered, &owner, [&] { delete ripple.data(); });
        if (mode == "delete")
            ripple->pulse(20, 20);
        else
            QTest::mouseClick(first, Qt::LeftButton, Qt::NoModifier, QPoint(20, 20));
        matched = !ripple && first->findChildren<QWidget *>("euiRippleSurface").isEmpty();
    }
    else if (mode == "delete-target" || mode == "click-delete-target")
    {
        QPointer<QWidget> guard(first);
        QObject::connect(ripple, &EUI::ERipple::triggered, &owner, [&] { delete guard.data(); });
        if (mode == "delete-target")
            ripple->pulse(20, 20);
        else
            QTest::mouseClick(first, Qt::LeftButton, Qt::NoModifier, QPoint(20, 20));
        matched = !guard && !ripple->target() && !ripple->pulse(20, 20);
    }
    else if (mode == "reenter" || mode == "switch-target")
    {
        int count = 0;
        QObject::connect(ripple,
                         &EUI::ERipple::triggered,
                         &owner,
                         [&]
                         {
                             if (++count == 1)
                             {
                                 if (mode == "switch-target")
                                     ripple->attach(&second);
                                 ripple->pulse(10, 10);
                             }
                         });
        ripple->pulse(20, 20);
        matched = count == 2 && ripple->target() == (mode == "switch-target" ? &second : first);
    }
    else if (mode == "finish" || mode == "finish-zero")
    {
        ripple->setDuration(mode == "finish-zero" ? 0 : 20);
        ripple->pulse(20, 20);
        QTest::qWait(mode == "finish-zero" ? 0 : 100);
        matched =
            surface->isHidden() && surface->findChild<QVariantAnimation *>()->state() == QAbstractAnimation::Stopped;
    }
    else
        qFatal("Unknown ripple safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write ripple safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
