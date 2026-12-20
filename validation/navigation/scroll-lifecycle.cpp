#include <QPointer>
#include <QScrollBar>
#include <QScrollArea>
#include <QApplication>

#include "EAffix.h"
#include "EAnchor.h"
#include "EBacktop.h"

template <class Control> static bool checkTarget()
{
    QPointer<QScrollArea> child;
    QScrollArea external;
    {
        Control control;
        control.setAttribute(Qt::WA_DontShowOnScreen);
        child = new QScrollArea(&control);
        child->verticalScrollBar()->setRange(0, 1000);
        child->verticalScrollBar()->setValue(300);
        control.setTarget(&external);
        control.setTarget(child);
    }
    external.verticalScrollBar()->setValue(10);
    return child.isNull();
}

static bool checkAppendTo()
{
    QScrollArea target;
    EUI::EAffix affix;
    affix.setAttribute(Qt::WA_DontShowOnScreen);
    affix.setOffset(100);
    affix.setTeleported(true);
    QPointer<QWidget> content = new QWidget;
    affix.addWidget(content);
    auto *previous = new QScrollArea;
    affix.setTarget(previous);
    affix.setAppendTo(previous);
    affix.setTarget(&target);
    const bool moved = content && previous->isAncestorOf(content);
    delete previous;
    return moved && content && target.viewport()->isAncestorOf(content);
}

static bool checkSharedParent(bool targetFirst)
{
    EUI::EAffix affix;
    affix.setAttribute(Qt::WA_DontShowOnScreen);
    affix.setOffset(100);
    affix.setTeleported(true);
    QPointer<QWidget> content = new QWidget;
    affix.addWidget(content);
    auto *area = new QScrollArea;
    if (targetFirst)
        affix.setTarget(area);
    affix.setAppendTo(area);
    if (!targetFirst)
        affix.setTarget(area);
    const bool fixed = affix.fixed() && content && area->isAncestorOf(content);
    delete area;
    return fixed && content && !affix.target() && !affix.fixed() && affix.isAncestorOf(content);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (!checkTarget<EUI::EBacktop>() || !checkTarget<EUI::EAnchor>() || !checkTarget<EUI::EAffix>())
        qFatal("A child scroll area outlived its control");
    if (!checkAppendTo())
        qFatal("Changing scroll target lost the append parent connection");
    if (!checkSharedParent(true) || !checkSharedParent(false))
        qFatal("Destroying a shared scroll target and append parent lost the affixed content");
    return 0;
}
