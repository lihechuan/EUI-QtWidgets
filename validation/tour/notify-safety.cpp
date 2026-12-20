#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "ETour.h"
#include "EButton.h"
#ifdef EUI_TOUR_NOTIFY_CANDIDATE
#include "TourNotify.h"
#endif
#include "style/ETheme.h"

#ifdef EUI_TOUR_NOTIFY_CANDIDATE
using Tour = EUI::ETourNotify;
#else
using Tour = EUI::ETour;
#endif

namespace
{
struct Property
{
    const char *name;
    void (Tour::*signal)();
};
const Property properties[] = {{"steps", &Tour::stepsChanged},
                               {"mask", &Tour::maskChanged},
                               {"currentStep", &Tour::currentStepChanged},
                               {"showArrow", &Tour::showArrowChanged},
                               {"showClose", &Tour::showCloseChanged},
                               {"type", &Tour::typeChanged},
                               {"scrollIntoView", &Tour::scrollIntoViewChanged},
                               {"placement", &Tour::placementChanged},
                               {"closeOnPressEscape", &Tour::closeOnPressEscapeChanged},
                               {"targetAreaClickable", &Tour::targetAreaClickableChanged},
                               {"gap", &Tour::gapChanged},
                               {"maskColor", &Tour::maskColorChanged},
                               {"scrollIntoViewOptions", &Tour::scrollIntoViewOptionsChanged},
                               {"target", &Tour::targetChanged},
                               {"finalStep", &Tour::finalStepChanged},
                               {"stepCount", &Tour::stepCountChanged},
                               {"effectiveType", &Tour::effectiveTypeChanged},
                               {"effectiveMask", &Tour::effectiveMaskChanged},
                               {"effectivePlacement", &Tour::effectivePlacementChanged},
                               {"nextButtonProps", &Tour::nextButtonPropsChanged},
                               {"gapOffset", &Tour::gapOffsetChanged},
                               {"gapRadius", &Tour::gapRadiusChanged},
                               {"previousButtonProps", &Tour::previousButtonPropsChanged},
                               {"step", &Tour::stepChanged},
                               {"effectiveScrollOptions", &Tour::effectiveScrollOptionsChanged},
                               {"targetPosition", &Tour::targetPositionChanged},
                               {"highlight", &Tour::highlightChanged},
                               {"cardPosition", &Tour::cardPositionChanged}};
}
int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    if (argc < 4)
        qFatal("tour_notify_safety property action report");
    EUI::ETheme::instance()->apply();
    const QString property = QString::fromLocal8Bit(argv[1]);
    const QString action = QString::fromLocal8Bit(argv[2]);
    QPointer<QWidget> owner = new QWidget;
    owner->setAttribute(Qt::WA_ShowWithoutActivating);
    owner->setWindowFlag(Qt::Tool);
    owner->setWindowFlag(Qt::WindowDoesNotAcceptFocus);
    owner->setWindowOpacity(0);
    owner->resize(800,600);
    QPointer<EUI::EButton> target = new EUI::EButton(owner);
    target->setObjectName("target");
    target->setGeometry(320,200,120,32);
    QPointer<Tour> tour = new Tour(owner);
    const QVariantList steps{QVariantMap{{"target",QVariant::fromValue(static_cast<QObject *>(target.data()))},
        {"title","First"},{"description","Description"}},QVariantMap{{"title","Second"},{"description","Description"}}};
    tour->setSteps(steps);
    owner->show();
    if (!tour->start())
        qFatal("start failed");
    QTest::qWait(40);
    int calls = 0;
    bool reentered = false;
    bool connected = false;
    for (const auto &entry : properties)
        if (property == QLatin1String(entry.name))
        {
            QObject::connect(tour.data(), entry.signal, &app, [&] {
                ++calls;
                if (action == "delete")
                    delete tour.data();
                else if (action == "owner")
                    delete owner.data();
                else if (action == "reenter" && !reentered)
                {
                    reentered = true;
                    tour->setCurrentStep(tour->current() == 0 ? 1 : 0);
                }
            });
            connected = true;
            break;
        }
    if (!connected)
        qFatal("Unknown property");
    if (property == "steps") tour->setSteps(steps);
    else if (property == "mask" || property == "effectiveMask") tour->setMask(false);
    else if (property == "showArrow") tour->setShowArrow(false);
    else if (property == "showClose") tour->setShowClose(false);
    else if (property == "type" || property == "effectiveType") tour->setType("primary");
    else if (property == "scrollIntoView") tour->setScrollIntoView(false);
    else if (property == "placement" || property == "effectivePlacement") tour->setPlacement("top-start");
    else if (property == "closeOnPressEscape") tour->setCloseOnPressEscape(false);
    else if (property == "targetAreaClickable") tour->setTargetAreaClickable(true);
    else if (property == "gap" || property == "gapOffset" || property == "gapRadius") tour->setGap({{"offset",9},{"radius",7}});
    else if (property == "maskColor") tour->setMaskColor(QColor(12,34,56,78));
    else if (property == "scrollIntoViewOptions" || property == "effectiveScrollOptions") tour->setScrollIntoViewOptions({{"block","start"}});
    else if (property == "stepCount") { auto list=steps; list.append(QVariantMap{{"title","Third"}}); tour->setSteps(list); }
    else if (property == "targetPosition" || property == "highlight" || property == "cardPosition") target->move(350,230);
    else tour->goTo(1);
    QTest::qWait(40);
    const bool matched =
        calls > 0 && (action == "reenter" ? bool(tour) && reentered : !tour) && (action != "owner" || !owner);
    QFile report(QString::fromLocal8Bit(argv[3]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"property",property},{"action",action},{"calls",calls},
        {"tourAlive",bool(tour)},{"ownerAlive",bool(owner)},{"reentered",reentered},{"matched",matched}}).toJson());
    delete owner.data();
    return matched ? 0 : 1;
}
