#include <QDebug>
#include <QEvent>
#include <QPointer>
#include <QApplication>

#include "EMessage.h"
#include "ENotification.h"

template <class Queue> bool checkFactoryTarget(QWidget *owner)
{
    QWidget target;
    target.setAttribute(Qt::WA_DontShowOnScreen);
    target.resize(480, 320);
    target.show();
    Queue queue(owner);
    const QVariantMap options{{"duration", 0}, {"animationDuration", 0}, {"placement", "top"}};
    const auto first = queue.open(options);

    const auto useChildAsHost = [&](QWidget *card)
    {
        auto *content = new QWidget(card);
        queue.setAppendTo(content);
        return content;
    };
    const auto second = queue.open(options, {}, {}, useChildAsHost);
    if (queue.appendTo() != owner || !queue.widgetFor(first) || !queue.widgetFor(second))
    {
        qWarning() << queue.metaObject()->className() << "invalid host displaced existing cards";
        return false;
    }

    queue.clear();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);

    const auto returnHostAsContent = [&](QWidget *)
    {
        queue.setAppendTo(&target);
        return &target;
    };
    const auto invalid = queue.open(options, {}, {}, returnHostAsContent);
    if (!invalid.isEmpty() || queue.count() != 0)
        return false;
    queue.setAppendTo(owner);

    const auto moveToTarget = [&](QWidget *card)
    {
        queue.setAppendTo(&target);
        return new QWidget(card);
    };
    const auto key = queue.open(options, {}, {}, moveToTarget);
    auto *card     = queue.widgetFor(key);
    if (!card || card->parentWidget() != &target || !card->isVisible() || card->y() != 10)
    {
        qWarning() << queue.metaObject()->className() << "stale host after content factory";
        return false;
    }
    queue.setAppendTo(card);
    return queue.appendTo() == &target;
}

template <class Queue> bool checkPlacement(QWidget *owner, bool reparent)
{
    QWidget alternate;
    Queue remaining(owner);
    const QVariantMap options{{"duration", 0}, {"animationDuration", 0}, {"placement", "top"}};
    QString key;
    {
        Queue first(owner);
        first.open(options);
        key = remaining.open(options);
        if (!remaining.widgetFor(key) || remaining.widgetFor(key)->y() <= 10)
            return false;
        if (reparent)
        {
            first.setAppendTo(&alternate);
            if (remaining.widgetFor(key)->y() != 10)
                return false;
        }
    }
    QCoreApplication::processEvents();
    const bool passed = remaining.widgetFor(key) && remaining.widgetFor(key)->y() == 10;
    if (!passed)
        qWarning() << remaining.metaObject()->className() << "stale placement after removing the first queue";
    return passed;
}

template <class Queue> bool checkFactory(QWidget *owner, int maximum, bool samePlacement)
{
    Queue queue(owner);
    QString nested;
    QPointer<QWidget> custom;
    const QVariantMap options{
        {"key", "shared"}, {"duration", 0}, {"animationDuration", 0}, {"placement", "top"}, {"max", maximum}};

    const auto openNested = [&](QWidget *card)
    {
        auto inner = options;
        if (!samePlacement)
            inner["placement"] = "bottom";
        nested = queue.open(inner);
        custom = new QWidget(card);
        return custom.data();
    };
    const auto outer = queue.open(options, {}, {}, openNested);
    const bool full  = maximum == 1 && samePlacement;
    bool passed      = nested == "shared" && queue.widgetFor(nested) && queue.count() == (full ? 1 : 2);
    if (full)
        passed &= outer.isEmpty() && !custom;
    else
        passed &= !outer.isEmpty() && outer != nested && custom && queue.widgetFor(outer) == custom->parentWidget() &&
                  queue.optionsFor(outer).value("key").toString() == outer;
    const auto cleared = queue.clear();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    passed &= cleared == (full ? 1 : 2) && !custom && queue.count() == 0;
    if (!passed)
        qWarning() << queue.metaObject()->className() << maximum << samePlacement << nested << outer << cleared;
    return passed;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(640, 480);
    owner.show();
    bool passed = checkFactoryTarget<EUI::EMessage>(&owner);
    passed &= checkFactoryTarget<EUI::ENotification>(&owner);
    for (bool reparent : {false, true})
    {
        passed &= checkPlacement<EUI::EMessage>(&owner, reparent);
        passed &= checkPlacement<EUI::ENotification>(&owner, reparent);
    }
    for (int maximum : {0, 1})
        for (bool samePlacement : {false, true})
        {
            passed &= checkFactory<EUI::EMessage>(&owner, maximum, samePlacement);
            passed &= checkFactory<EUI::ENotification>(&owner, maximum, samePlacement);
        }
    return passed ? 0 : 1;
}
