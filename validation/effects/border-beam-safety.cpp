#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EText.h"
#include "EBorderBeam.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("border_beam_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(320, 200);
    QWidget second(&owner);
    second.setGeometry(0, 0, 320, 200);
    QPointer<EUI::EBorderBeam> beam = new EUI::EBorderBeam(&owner);
    beam->setRunning(false);
    beam->setGeometry(40, 40, 160, 80);
    owner.show();
    QTest::qWait(20);
    QPointer<QWidget> surface = owner.findChild<QWidget *>("borderBeamCanvas");
    if (!surface)
        qFatal("Missing beam surface");
    const auto surfaces = [&owner] { return owner.findChildren<QWidget *>("borderBeamCanvas"); };
    bool matched        = false;
    if (mode == "delete")
    {
        delete beam.data();
        matched = !beam && !surface && surfaces().isEmpty();
    }
    else if (mode == "surface-delete")
    {
        delete surface.data();
        beam->setPhase(.5);
        matched = beam && surfaces().size() == 1;
    }
    else if (mode == "surface-owner-delete" || mode == "surface-reenter" || mode == "surface-reparent")
    {
        surface->setParent(&second);
        QObject::connect(surface,
                         &QObject::destroyed,
                         &owner,
                         [&]
                         {
                             if (mode == "surface-owner-delete")
                                 delete beam.data();
                             else if (mode == "surface-reenter")
                                 beam->setPhase(.25);
                             else
                                 beam->setParent(&second);
                         });
        beam->setPhase(.5);
        matched = mode == "surface-owner-delete" ? !beam && surfaces().isEmpty()
                  : mode == "surface-reenter"    ? beam && beam->phase() == .25 && surfaces().size() == 1
                                                 : beam && beam->parentWidget() == &second && surfaces().size() == 1 &&
                                                    surfaces().first()->parentWidget() == &second;
    }
    else if (mode == "destructor-reenter")
    {
        QObject::connect(surface, &QObject::destroyed, &owner, [&] { beam->setOutset(1); });
        delete beam.data();
        matched = !beam && surfaces().isEmpty();
    }
    else if (mode == "parent-delete")
    {
        auto *parent = new QWidget(&owner);
        parent->resize(240, 160);
        beam->setParent(parent);
        surface = parent->findChild<QWidget *>("borderBeamCanvas");
        delete parent;
        matched = !beam && !surface && surfaces().isEmpty();
    }
    else if (mode == "child-delete")
    {
        auto *child = new QWidget(beam);
        child->setGeometry(0, 0, 120, 40);
        matched = beam->sizeHint() == QSize(120, 40);
        delete child;
        matched = matched && beam->sizeHint() == QSize(0, 0);
    }
    else if (mode == "layout-hint")
    {
        beam->addWidget(new EUI::EText("Beam content", beam));
        beam->contentLayout()->activate();
        matched = beam->sizeHint() == beam->contentLayout()->sizeHint();
    }
    else if (mode == "layout-remove")
    {
        auto *content = new EUI::EText("Beam content", beam);
        beam->addWidget(content);
        beam->contentLayout()->activate();
        const QSize expected = content->size();
        delete beam->layout();
        matched = beam->sizeHint() == expected;
    }
    else if (mode == "invalid")
    {
        beam->setPhase(.25);
        beam->setPhase(qQNaN());
        beam->setOutset(qInf());
        beam->setSize(qQNaN());
        beam->setDuration(qInf());
        beam->setLineWidth(qQNaN());
        matched = beam->phase() == .25 && beam->outset() == 0 && beam->beamSize() == 100 && beam->duration() == 6 &&
                  beam->lineWidth() == 2;
    }
    else if (mode == "sibling-order")
    {
        QWidget cover(&owner);
        cover.setGeometry(40, 40, 80, 80);
        cover.show();
        beam->setPhase(.5);
        const auto under = [&]
        {
            const auto siblings = owner.children();
            return siblings.indexOf(beam) < siblings.indexOf(surface) &&
                   siblings.indexOf(surface) < siblings.indexOf(&cover);
        };
        matched = under();
        beam->raise();
        auto siblings = owner.children();
        matched       = matched && siblings.indexOf(&cover) < siblings.indexOf(beam) &&
                  siblings.indexOf(beam) < siblings.indexOf(surface);
        beam->lower();
        matched = matched && under();
    }
    else
        qFatal("Unknown beam safety mode");
    if (beam)
        beam->setParent(&owner);
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write border beam safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
