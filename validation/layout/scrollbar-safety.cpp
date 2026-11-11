#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QScrollBar>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EScrollbar.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("scrollbar_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    if (!QStringList{"scrolled", "end", "drag-vertical", "drag-horizontal", "always"}.contains(mode))
        qFatal("unknown scrollbar safety mode");
    QPointer<QWidget> owner = new QWidget;
    owner->resize(400, 280);
    QPointer<EUI::EScrollbar> scroll = new EUI::EScrollbar(owner);
    scroll->setGeometry(20, 20, 180, 120);
    auto *body = new QWidget;
    body->setFixedSize(320, 300);
    scroll->setWidget(body);
    owner->show();
    scroll->show();
    QTest::qWait(20);
    if (mode == "end")
        QObject::connect(scroll, &EUI::EScrollbar::endReached, [&] { delete owner; });
    else if (mode != "always")
        QObject::connect(scroll, &EUI::EScrollbar::scrolled, [&] { delete owner; });
    if (mode == "always")
        for (int index = 0; index < 100; ++index)
            scroll->setAlways(index % 2 != 0);
    else if (mode.startsWith("drag"))
    {
        const bool vertical = mode.endsWith("vertical");
        const QPoint press(vertical ? 192 : 45, vertical ? 35 : 132);
        QTest::mousePress(owner->windowHandle(), Qt::LeftButton, Qt::NoModifier, press);
        if (owner)
            QTest::mouseMove(owner->windowHandle(), press + (vertical ? QPoint(0, 20) : QPoint(20, 0)));
        if (owner)
            QTest::mouseRelease(owner->windowHandle(), Qt::LeftButton, Qt::NoModifier, press);
    }
    else
        scroll->setScrollTop(mode == "end" ? 180 : 60);
    QTest::qWait(20);
    const bool matched = mode == "always" ? scroll && owner : !scroll && !owner;
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write safety report");
    file.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    delete owner;
    return matched ? 0 : 1;
}
