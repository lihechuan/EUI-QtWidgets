#include <QDir>
#include <QFile>
#include <QEvent>
#include <QPointer>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EIcon.h"
#include "EIcons.h"
#include "style/ETheme.h"

class IconProbe : public EUI::EIcon
{
public:
    std::function<void()> callback;

protected:
    void changeEvent(QEvent *event) override
    {
        EIcon::changeEvent(event);
        if (event->type() == QEvent::FontChange && callback)
        {
            auto action = std::move(callback);
            action();
        }
    }
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc != 3)
        qFatal("icon_safety output case");
    const QString mode       = QString::fromLocal8Bit(argv[2]);
    QPointer<IconProbe> icon = new IconProbe;
    icon->setIconSource(int(EUI::EIcons::IconType::HOUSE));
    bool called    = false;
    icon->callback = [&]
    {
        called = true;
        if (mode == "font-delete")
            delete icon.data();
        else if (mode == "font-source")
            icon->setIconSource(int(EUI::EIcons::IconType::GIT));
        else if (mode == "font-size")
            icon->setIconSize(0);
        else if (mode == "font-text")
            icon->setText("Custom");
    };
    icon->setIconSize(34);
    bool matched = called;
    if (mode == "font-delete")
        matched = matched && icon.isNull();
    else if (mode == "font-source")
        matched = matched && icon && icon->text() == " ";
    else if (mode == "font-size")
        matched = matched && icon && icon->text().isEmpty() && icon->font().pixelSize() == 1;
    else if (mode == "font-text")
        matched = matched && icon && icon->text() == "Custom";
    else
        qFatal("Unknown icon safety case");
    delete icon.data();
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write icon safety report");
    report.write(QJsonDocument(QJsonObject{{"total", 1}, {"failures", matched ? 0 : 1}, {"case", mode}}).toJson());
    return matched ? 0 : 1;
}
