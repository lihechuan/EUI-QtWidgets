#include <QDir>
#include <QFile>
#include <QTest>
#include <memory>
#include <QScrollBar>
#include <QScrollArea>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QPropertyAnimation>

#include "EText.h"
#include "ETour.h"
#include "EButton.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("tour_safety mode report");
    EUI::ETheme::instance()->apply();
    const QString mode      = QString::fromLocal8Bit(argv[1]);
    QPointer<QWidget> owner = new QWidget;
    owner->setAttribute(Qt::WA_DontShowOnScreen);
    owner->setWindowFlag(Qt::WindowDoesNotAcceptFocus);
    owner->resize(800, 600);
    auto *target = new EUI::EButton("Action", owner);
    target->setGeometry(320, 200, 120, 32);
    QPointer<EUI::ETour> tour = new EUI::ETour(owner);
    QVariantMap first{
        {"target", QVariant::fromValue<QObject *>(target)}, {"title", "First"}, {"description", "Description"}};
    if (mode.startsWith("button-size-"))
        first.insert("nextButtonProps", QVariantMap{{"size", 0}});
    if (mode.startsWith("button-style-"))
        first.insert("nextButtonProps", QVariantMap{{"styleType", 2}});
    const QVariantMap second{{"title", "Second"}, {"description", "Replacement"}};
    tour->setSteps({first, second});
    owner->show();
    QApplication::processEvents();
    bool armed          = false;
    bool fired          = false;
    bool passed         = false;
    bool callableAlive  = true;
    const auto callback = [&]
    {
        if (!armed || fired)
            return;
        fired = true;
        if (mode.endsWith("owner"))
            delete owner.data();
        else if (mode.endsWith("delete"))
            delete tour.data();
        else if (mode.endsWith("reenter"))
            tour->setSteps({second});
        else if (mode.endsWith("throw"))
            throw 1;
    };
    if (mode.endsWith("-swap"))
    {
        auto sentinel                     = std::make_shared<int>(0);
        const std::weak_ptr<int> lifetime = sentinel;
        const auto swap                   = [&]
        {
            if (!armed || fired)
                return;
            fired = true;
            if (mode.startsWith("resolver-"))
                tour->setTargetResolver([](const QVariantMap &) -> QWidget * { return nullptr; });
            else if (mode.startsWith("header-"))
                tour->setHeaderFactory({});
            else if (mode.startsWith("description-"))
                tour->setDescriptionFactory({});
            else
                tour->setIndicatorsFactory({});
            callableAlive = !lifetime.expired();
        };
        if (mode.startsWith("resolver-"))
            tour->setTargetResolver(
                [&, keep = std::move(sentinel)](const QVariantMap &) -> QWidget *
                {
                    swap();
                    return target;
                });
        else if (mode.startsWith("header-"))
            tour->setHeaderFactory(
                [&, keep = std::move(sentinel)](const QVariantMap &, QWidget *parent) -> QWidget *
                {
                    swap();
                    return new EUI::EText("Header", parent);
                });
        else if (mode.startsWith("description-"))
            tour->setDescriptionFactory(
                [&, keep = std::move(sentinel)](const QVariantMap &, QWidget *parent) -> QWidget *
                {
                    swap();
                    return new EUI::EText("Description", parent);
                });
        else
            tour->setIndicatorsFactory(
                [&, keep = std::move(sentinel)](int, int, QWidget *parent) -> QWidget *
                {
                    swap();
                    return new EUI::EText("Count", parent);
                });
        armed = true;
        tour->start();
        if (tour)
            tour->goTo(1);
        QApplication::processEvents();
        passed = fired && callableAlive && tour;
    }
    else if (mode.startsWith("resolver-"))
        tour->setTargetResolver(
            [&](const QVariantMap &) -> QWidget *
            {
                callback();
                return target;
            });
    else if (mode.startsWith("header-"))
        tour->setHeaderFactory(
            [&](const QVariantMap &, QWidget *parent) -> QWidget *
            {
                if (!mode.contains("-destroy-"))
                    callback();
                auto *label = tour ? new EUI::EText("Header", parent) : nullptr;
                if (label && mode.contains("-destroy-"))
                    QObject::connect(label, &QObject::destroyed, callback);
                return label;
            });
    else if (mode.startsWith("description-"))
        tour->setDescriptionFactory(
            [&](const QVariantMap &, QWidget *parent) -> QWidget *
            {
                if (!mode.contains("-destroy-"))
                    callback();
                auto *label = tour ? new EUI::EText("Description", parent) : nullptr;
                if (label && mode.contains("-destroy-"))
                    QObject::connect(label, &QObject::destroyed, callback);
                return label;
            });
    else if (mode.startsWith("indicator-"))
        tour->setIndicatorsFactory(
            [&](int, int, QWidget *parent) -> QWidget *
            {
                if (!mode.contains("-destroy-"))
                    callback();
                auto *label = tour ? new EUI::EText("Count", parent) : nullptr;
                if (label && mode.contains("-destroy-"))
                    QObject::connect(label, &QObject::destroyed, callback);
                return label;
            });
    armed = true;
    if (mode.startsWith("button-"))
    {
#ifdef EUI_TOUR_OLD_BUTTON_API
        qFatal("Frozen Button API has no property notifiers");
#else
        tour->start();
        auto *button = tour->findChild<EUI::EButton *>("tourNext");
        if (mode.startsWith("button-text-"))
            QObject::connect(button, &EUI::EButton::textChanged, callback);
        if (mode.startsWith("button-size-"))
            QObject::connect(button, &EUI::EButton::sizeChanged, callback);
        if (mode.startsWith("button-style-"))
            QObject::connect(button, &EUI::EButton::styleTypeChanged, callback);
        tour->goTo(1);
#endif
    }
    else if (mode.startsWith("changed-"))
    {
        QObject::connect(tour, &EUI::ETour::changed, [&](int) { callback(); });
        tour->start();
        tour->goTo(1);
    }
    else if (mode.startsWith("finished-"))
    {
        QObject::connect(tour, &EUI::ETour::finished, [&] { callback(); });
        tour->start();
        tour->goTo(1);
        tour->next();
    }
    else if (mode == "close-delete")
    {
        QObject::connect(tour, &QDialog::finished, [&](int) { callback(); });
        tour->start();
        tour->close();
    }
    else if (mode.startsWith("scroll-"))
    {
        auto *scroll = new QScrollArea(owner);
        scroll->setGeometry(80, 60, 320, 200);
        auto *content = new QWidget;
        content->resize(900, 1000);
        target->setParent(content);
        target->move(600, 750);
        scroll->setWidget(content);
        scroll->show();
        tour->setScrollIntoViewOptions({{"behavior", "smooth"}, {"block", "center"}, {"inline", "nearest"}});
        QObject::connect(scroll->verticalScrollBar(), &QScrollBar::valueChanged, [&](int) { callback(); });
        tour->start();
        const auto animations = tour->findChildren<QPropertyAnimation *>();
        for (auto *animation : animations)
        {
            QPointer<QPropertyAnimation> guard(animation);
            if (guard)
                guard->setCurrentTime(96);
            if (!tour)
                break;
        }
    }
    else if (!mode.endsWith("-swap"))
    {
        tour->start();
        if (tour && (mode.startsWith("header-") || mode.startsWith("description-") || mode.startsWith("indicator-")))
            tour->goTo(1);
    }
    QApplication::processEvents();
    if (mode.contains("-destroy-"))
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    if (mode.endsWith("-swap"))
        passed = passed && tour;
    else if (mode.endsWith("owner"))
        passed = fired && !owner && !tour;
    else if (mode.endsWith("delete"))
        passed = fired && !tour;
    else if (mode.endsWith("reenter"))
        passed = fired && tour && tour->stepCount() == 1 && tour->steps().first().toMap().value("title") == "Second";
    else if (mode.endsWith("throw"))
        passed = fired && tour && tour->isVisible();
    delete owner.data();
    QFile report(QString::fromLocal8Bit(argv[2]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write safety report");
    report.write(
        QJsonDocument(
            QJsonObject{{"mode", mode}, {"fired", fired}, {"callableAlive", callableAlive}, {"passed", passed}})
            .toJson());
    return passed ? 0 : 1;
}
