#include <QTest>
#include <QLocale>
#include <QSignalSpy>
#include <QListWidget>
#include <QApplication>

#include "EScheduler.h"
#include "ETaskBoard.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    const QDate chosen(2024, 2, 14);
    EUI::EScheduler calendar;
    calendar.setAttribute(Qt::WA_DontShowOnScreen);
    calendar.setLocale(QLocale(QLocale::English));
    calendar.setDate(chosen);
    calendar.resize(calendar.sizeHint());
    calendar.show();
    QApplication::processEvents();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QSignalSpy selected(&calendar, &EUI::EScheduler::slotClicked);
    for (auto *day : calendar.findChildren<QFrame *>("schedulerDay"))
    {
        if (day->property("date").toDate() != chosen)
            continue;
        auto *label = day->findChild<EUI::ETextButton *>("schedulerDayLabel");
        if (!label || label->height() != 24 || label->text() != "14")
            qFatal("Unexpected day label");
        QTest::mouseClick(label, Qt::LeftButton);
        QTest::keyClick(label, Qt::Key_Space);
        QTest::mouseClick(day, Qt::LeftButton, Qt::NoModifier, QPoint(2, 2));
        QTest::mousePress(day, Qt::LeftButton, Qt::NoModifier, QPoint(2, 2));
        QTest::mouseRelease(day, Qt::LeftButton, Qt::NoModifier, QPoint(-2, -2));
    }
    if (selected.size() != 3)
        qFatal("Only completed day clicks or keyboard activation may select a date");
    for (const auto &activation : selected)
        if (activation.at(0).toDate() != chosen)
            qFatal("Pointer and keyboard must select the same day");
    auto *day   = calendar.findChild<EUI::ETextButton *>("schedulerView-day");
    auto *week  = calendar.findChild<EUI::ETextButton *>("schedulerView-week");
    auto *month = calendar.findChild<EUI::ETextButton *>("schedulerView-month");
    if (!day || !week || !month || week->isChecked() || !month->isChecked())
        qFatal("The initial view must be indicated in the toolbar");
    calendar.resize(338, 460);
    QApplication::processEvents();
    if (day->y() != week->y() || week->y() != month->y() || day->geometry().intersects(week->geometry()) ||
        week->geometry().intersects(month->geometry()))
        qFatal("Narrow toolbars must keep the three view buttons on one line without overlap");
    QTest::mouseClick(week, Qt::LeftButton);
    if (!week->isChecked() || month->isChecked())
        qFatal("Switching views must move the selection to the clicked button");
    QTest::mouseClick(week, Qt::LeftButton);
    if (!week->isChecked())
        qFatal("Clicking the active view must keep it selected");
    if (calendar.visibleDays().size() != 7 || !calendar.visibleDays().contains(chosen))
        qFatal("Unexpected week after switching views");
    const QDateTime start(chosen, QTime(8, 0));
    const QVariantMap meeting{{"key", "meeting"}, {"title", "Meeting"}, {"start", start}, {"end", start.addSecs(3600)}};
    if (!calendar.setEvents({meeting}) || calendar.eventsFor(chosen).size() != 1)
        qFatal("A valid meeting must be displayed");
    if (calendar.setEvents({meeting, meeting}) || calendar.errorString() != "invalid-event")
        qFatal("Duplicate event keys must be rejected");
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    if (!calendar.findChildren<EUI::ETextButton *>("schedulerEvent").isEmpty() || !calendar.eventsFor(chosen).isEmpty())
        qFatal("Rejected event data must clear stale interactive cards");
    if (!calendar.setEvents({meeting}) || !calendar.errorString().isEmpty() || calendar.eventsFor(chosen).size() != 1 ||
        !calendar.findChild<EUI::ETextButton *>("schedulerEvent"))
        qFatal("Valid event data must restore the cards");

    QApplication::processEvents();
    auto *event = calendar.findChild<EUI::ETextButton *>("schedulerEvent");
    if (!event || event->width() > event->parentWidget()->parentWidget()->width() ||
        event->toolTip() != "08:00 Meeting")
        qFatal("Narrow events must fit the viewport and retain their full title in the tooltip");
    QTest::qWait(10);
    const auto narrow = event->parentWidget()->grab().toImage();
    if (narrow.pixelColor(1, event->height() / 2).rgb() != EUI::ETheme::instance()->primary().rgb())
        qFatal("Long titles must not replace the event accent with a standard button");
    calendar.resize(980, 500);
    QApplication::processEvents();
    if (!event || event->height() != 28 || event->width() != event->parentWidget()->width() ||
        event->font().pixelSize() != 12 || event->font().bold())
        qFatal("Events must fill the day column with 12 px regular text in a 28 px row");
    QSignalSpy clicked(&calendar, &EUI::EScheduler::eventClicked);
    QTest::mouseClick(event, Qt::LeftButton, Qt::NoModifier, QPoint(event->width() - 2, 14));
    if (clicked.size() != 1 || clicked.first().first().toMap().value("key") != "meeting")
        qFatal("The trailing edge must activate the same event as its title");

    calendar.setEventFactory([](const QVariantMap &, QWidget *parent)
                             {
                                 auto *content = new QWidget(parent);
                                 content->setMinimumHeight(42);
                                 return content;
                             });
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QApplication::processEvents();
    event = calendar.findChild<EUI::ETextButton *>("schedulerEvent");
    if (!event || event->height() < 42 || event->width() != event->parentWidget()->width())
        qFatal("A custom event must respect its content height and fill the day column");

    EUI::ETaskBoard board;
    QSignalSpy moved(&board, &EUI::ETaskBoard::taskMoved);
    if (!board.setTasks({QVariantMap{{"key", "a"}, {"title", "Alpha"}, {"status", "todo"}}}) ||
        board.moveTask("a", "missing") || !board.moveTask("a", "done") || moved.size() != 1 ||
        !board.tasksFor("todo").isEmpty() || board.tasksFor("done").size() != 1)
        qFatal("Moving a task must update both columns exactly once");
    board.setFilter("missing");
    if (!board.tasksFor("done").isEmpty())
        qFatal("The filtered column must be empty");
    board.setFilter("");
    if (board.tasksFor("done").size() != 1)
        qFatal("Clearing the filter must restore the moved task");
    board.setAttribute(Qt::WA_DontShowOnScreen);
    board.resize(840, 320);
    board.show();
    QApplication::processEvents();
    QSignalSpy activated(&board, &EUI::ETaskBoard::taskClicked);
    for (auto *column : board.findChildren<QListWidget *>("taskBoardColumn"))
        if (column->property("columnKey") == "done" && column->count() == 1)
        {
            if (!column->wordWrap())
                qFatal("Long task titles must wrap inside the card");
            QTest::mouseClick(column->viewport(), Qt::LeftButton, Qt::NoModifier,
                              column->visualItemRect(column->item(0)).center());
        }
    if (activated.size() != 1 || activated.first().first().toMap().value("key") != "a")
        qFatal("Clicking a card after filtering must activate its task");
    qInfo("Scheduler day input and task board movement passed");
    return 0;
}
