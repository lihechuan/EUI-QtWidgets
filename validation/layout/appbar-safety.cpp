#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EAppBar.h"
#include "ETextButton.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("appbar_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    if (!QStringList{"close", "delete-bar", "delete-owner", "reparent"}.contains(mode))
        qFatal("unknown appbar mode");
    QPointer<QWidget> owner = new QWidget;
    owner->setAttribute(Qt::WA_DontShowOnScreen);
    owner->resize(400, 160);
    QWidget next;
    next.setAttribute(Qt::WA_DontShowOnScreen);
    next.resize(400, 160);
    QPointer<EUI::EAppBar> bar = new EUI::EAppBar(owner);
    bar->resize(400, 40);
    owner->show();
    next.show();
    bar->show();
    QTest::qWait(10);
    int calls = 0;
    QObject::connect(bar,
                     &EUI::EAppBar::closeRequested,
                     [&]
                     {
                         ++calls;
                         if (mode == "delete-bar")
                             delete bar;
                         else if (mode == "delete-owner")
                             delete owner;
                         else if (mode == "reparent")
                         {
                             bar->setParent(&next);
                             bar->show();
                         }
                     });
    auto *close = bar->findChild<EUI::ETextButton *>("eAppBarCloseButton");
    if (!close)
        qFatal("appbar close button missing");
    close->click();
    const bool matched = calls == 1 && (mode == "delete-bar"     ? !bar && owner && owner->isVisible()
                                        : mode == "delete-owner" ? !bar && !owner
                                        : mode == "reparent"     ? owner->isVisible() && !next.isVisible() && bar &&
                                                                   bar->parentWidget() == &next
                                                             : owner && !owner->isVisible());
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write appbar report");
    file.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    delete owner;
    return matched ? 0 : 1;
}
