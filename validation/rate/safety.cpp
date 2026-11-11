#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QAccessible>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsEffect>
#include <QDynamicPropertyChangeEvent>

#include "ERate.h"
#include "style/ETheme.h"

alignas(EUI::ERate) unsigned char rateStorage[sizeof(EUI::ERate)];

class ReusedRate : public EUI::ERate
{
public:
    void *operator new(size_t) { return rateStorage; }
    void operator delete(void *) noexcept {}
};

class SizeWatcher : public QObject
{
public:
    bool handled = false;
    bool replace = false;
    QPointer<EUI::ERate> owner;
    QPointer<EUI::ERate> replacement;

protected:
    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (!handled && object == owner && event->type() == QEvent::DynamicPropertyChange &&
            static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "euiOwnSize")
        {
            handled = true;
            delete owner;
            if (replace)
            {
                replacement = new ReusedRate;
                replacement->setSize(EUI::ESize::Large);
            }
            return true;
        }
        return false;
    }
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("rate_safety output mode");
    const auto mode           = QString::fromLocal8Bit(argv[2]);
    QPointer<EUI::ERate> rate = mode.endsWith("replace") ? new ReusedRate : new EUI::ERate;
    bool matched              = false;
    bool reused               = false;
    int values = 0, rated = 0;
    if (mode == "mouse-delete" || mode == "mouse-parent-delete")
    {
        QPointer<QWidget> owner = new QWidget;
        owner->setAttribute(Qt::WA_ShowWithoutActivating);
        owner->setWindowFlag(Qt::Tool);
        owner->setWindowOpacity(0);
        owner->resize(320, 120);
        rate->setParent(owner);
        rate->setGeometry(20, 20, 0, 32);
        owner->show();
        rate->show();
        QTest::qWait(2);
        QObject::connect(rate,
                         &EUI::ERate::valueChanged,
                         rate,
                         [&]
                         {
                             ++values;
                             if (mode == "mouse-delete")
                                 delete rate;
                             else
                                 delete owner;
                         });
        QTest::mouseClick(owner->windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(24, 36));
        matched = !rate && values == 1;
        delete owner;
    }
    else if (mode.startsWith("accessible-"))
    {
        rate->setValue(2);
        auto *accessible = QAccessible::queryAccessibleInterface(rate);
        if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
            matched = !accessible->valueInterface() && !accessible->actionInterface()->actionNames().contains(
                                                           QAccessibleActionInterface::increaseAction());
        else
        {
            QObject::connect(rate,
                             &EUI::ERate::valueChanged,
                             rate,
                             [&]
                             {
                                 if (++values != 1)
                                     return;
                                 if (mode.endsWith("delete"))
                                     delete rate;
                                 else
                                     rate->setValue(4);
                             });
            if (mode.contains("increase"))
                accessible->actionInterface()->doAction(QAccessibleActionInterface::increaseAction());
            else
                accessible->valueInterface()->setCurrentValue(3);
            matched = mode.endsWith("delete") ? !rate && values == 1 : rate && rate->value() == 4 && values == 2;
        }
    }
    else if (mode == "overflow-delete")
    {
        rate->resize(rate->sizeHint());
        auto *effect = rate->graphicsEffect();
        if (!effect)
            qFatal("Missing rate overflow effect");
        QObject::connect(effect,
                         &QGraphicsEffect::enabledChanged,
                         rate,
                         [&]
                         {
                             ++values;
                             delete rate;
                         });
        rate->setShowScore(true);
        matched = !rate && values == 1;
    }
    else if (mode == "size-delete" || mode == "size-replace")
    {
        const auto previous = rate.data();
        SizeWatcher watcher;
        watcher.owner   = rate;
        watcher.replace = mode == "size-replace";
        rate->installEventFilter(&watcher);
        rate->setSize(EUI::ESize::Small);
        matched = !rate && watcher.handled;
        if (watcher.replace)
        {
            reused  = watcher.replacement.data() == previous;
            matched = matched && reused && watcher.replacement->sizeHint().height() == 40;
            delete watcher.replacement;
        }
    }
    else if (mode == "max-delete" || mode == "max-replace")
    {
        const auto previous = rate.data();
        QPointer<EUI::ERate> replacement;
        rate->setValue(5);
        QObject::connect(rate,
                         &EUI::ERate::valueChanged,
                         rate,
                         [&]
                         {
                             ++values;
                             delete rate;
                             if (mode == "max-replace")
                             {
                                 replacement = new ReusedRate;
                                 replacement->setCurrentValue(4);
                             }
                         });
        rate->setMaximum(2);
        matched = !rate && values == 1;
        if (mode == "max-replace")
        {
            reused  = replacement.data() == previous;
            matched = matched && reused && replacement->currentScore() == 4;
            delete replacement;
        }
    }
    else if (mode == "value-delete" || mode == "rating-delete" || mode == "rated-delete" || mode == "normalize-delete")
    {
        QObject::connect(rate, &EUI::ERate::rated, [&] { ++rated; });
        if (mode == "rated-delete")
            QObject::connect(rate, &EUI::ERate::rated, rate, [&] { delete rate; });
        else
            QObject::connect(rate,
                             &EUI::ERate::valueChanged,
                             rate,
                             [&]
                             {
                                 ++values;
                                 delete rate;
                             });
        if (mode == "value-delete" || mode == "normalize-delete")
            rate->setValue(mode == "normalize-delete" ? -2 : 2);
        else
            rate->setRating(2);
        matched = !rate && (mode == "rated-delete" ? rated == 1 : values == 1 && rated == 0);
    }
    else if (mode == "value-reenter" || mode == "rating-reenter")
    {
        QObject::connect(rate,
                         &EUI::ERate::valueChanged,
                         rate,
                         [&]
                         {
                             ++values;
                             if (values == 1)
                                 rate->setValue(4);
                         });
        QObject::connect(rate, &EUI::ERate::rated, rate, [&](qreal value) { rated += value == 4; });
        if (mode == "value-reenter")
            rate->setValue(2);
        else
            rate->setRating(2);
        matched = rate && rate->value() == 4 && values == 2 && rated == (mode == "rating-reenter" ? 1 : 0);
    }
    else if (mode == "normal")
        matched = rate->setRating(2) && rate->value() == 2;
    else
        qFatal("Unknown rate safety mode");
    delete rate;
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rate safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode},
                                           {"total", 1},
                                           {"failures", matched ? 0 : 1},
                                           {"matched", matched},
                                           {"reusedAddress", reused},
                                           {"values", values},
                                           {"rated", rated}})
                     .toJson());
    return matched ? 0 : 1;
}
