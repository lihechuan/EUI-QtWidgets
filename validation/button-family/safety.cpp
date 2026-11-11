#include <QDir>
#include <QFile>
#include <QTest>
#include <QEvent>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <functional>

#include "EButton.h"
#include "EFloatButton.h"

class CallbackFilter : public QObject
{
public:
    int eventType = QEvent::DynamicPropertyChange;
    std::function<void()> action;

protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (int(event->type()) != eventType || !action)
            return false;
        const auto callback = action;
        action = {};
        callback();
        return true;
    }
};

class ReusedButton : public EUI::EButton
{
public:
    static void operator delete(void *) {}
    static void *operator new(std::size_t count)
    {
        static_assert(sizeof(ReusedButton) == sizeof(EUI::EButton), "Only an allocator override is allowed");
        static alignas(EUI::EButton) unsigned char memory[sizeof(EUI::EButton)];
        if (count > sizeof memory)
            qFatal("Replacement allocation exceeds storage");
        return memory;
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    const QString name = QString::fromLocal8Bit(argv[2]);
    QJsonObject details;
    bool matched = false;
    if (name == "size-replace" || name == "plain-replace" || name == "style-replace")
    {
        auto *button = new ReusedButton;
        ReusedButton *replacement = nullptr;
        CallbackFilter filter;
        filter.action = [&]
        {
            delete button;
            replacement = new ReusedButton;
            if (name == "size-replace")
                replacement->setSize(EUI::ESize::Large);
            else if (name == "plain-replace")
                replacement->setPlain(false);
            else
                replacement->setStyleType(EUI::EStyle::Danger);
        };
        button->installEventFilter(&filter);
        if (name == "size-replace")
            button->setSize(EUI::ESize::Small);
        else if (name == "plain-replace")
            button->setPlain(true);
        else
            button->setStyleType(EUI::EStyle::Primary);
        matched = replacement == button &&
                  (name == "size-replace" ? replacement->controlSize() == EUI::ESize::Large
                   : name == "plain-replace" ? !replacement->plain() : replacement->styleType() == EUI::EStyle::Danger);
        details = {{"reusedAddress", replacement == button}, {"size",int(replacement->controlSize())},
                   {"plain",replacement->plain()},{"style",int(replacement->styleType())}};
        delete replacement;
    }
    else if (name == "icon-replace-delete" || name == "icon-replace-reenter" ||
             name == "loading-replace-delete" || name == "loading-replace-reenter")
    {
        auto *button = new EUI::EButton;
        QPointer<EUI::EButton> guard(button);
        auto *first = new QWidget;
        auto *second = new QWidget;
        QPointer<QWidget> secondGuard(second);
        QPointer<QWidget> third;
        first->setObjectName("first");
        second->setObjectName("second");
        const bool loading = name.startsWith("loading-");
        const auto setContent = [&](QWidget *content)
        {
            if (loading)
                button->setLoadingContent(content);
            else
                button->setIconContent(content);
        };
        setContent(first);
        QObject::connect(first,&QObject::destroyed,&app,[&]
        {
            if (name.endsWith("-delete"))
                delete button;
            else
            {
                third = new QWidget;
                third->setObjectName("third");
                setContent(third);
            }
        });
        setContent(second);
        matched = name.endsWith("-delete") ? !guard && !secondGuard
                   : guard && third && !secondGuard && button->findChild<QWidget *>("third") == third;
        details = {{"deleted",!guard},{"secondAlive",!secondGuard.isNull()},{"thirdAlive",!third.isNull()}};
        delete guard.data();
    }
    else if (name == "icon-loading-alias" || name == "loading-icon-alias")
    {
        EUI::EButton button;
        auto *content = new QWidget;
        QPointer<QWidget> guard(content);
        if (name == "icon-loading-alias")
        {
            button.setIconContent(content);
            button.setLoadingContent(content);
            matched = button.iconContent() == content && !button.loadingContent();
            button.setLoadingContent(new QWidget);
            matched = matched && guard && button.iconContent() == content;
        }
        else
        {
            button.setLoadingContent(content);
            button.setIconContent(content);
            matched = button.loadingContent() == content && !button.iconContent();
            button.setIconContent(new QWidget);
            matched = matched && guard && button.loadingContent() == content;
        }
        details = {{"originalAlive", !guard.isNull()}};
    }
    else if (name == "loading-hide-delete")
    {
        auto *button = new EUI::EButton;
        QPointer<EUI::EButton> guard(button);
        auto *content = new QWidget;
        button->setIconContent(content);
        button->show();
        QApplication::processEvents();
        CallbackFilter filter;
        filter.eventType = QEvent::Hide;
        filter.action = [&] { delete button; };
        content->installEventFilter(&filter);
        button->setLoading(true);
        matched = !guard;
        delete guard.data();
    }
    else if (name == "clicked-delete" || name == "pressed-delete" || name == "released-delete")
    {
        auto *button = new EUI::EButton;
        QPointer<EUI::EButton> guard(button);
        const auto callback = [&] { delete button; };
        if (name == "clicked-delete")
            QObject::connect(button,&QAbstractButton::clicked,&app,callback);
        else if (name == "pressed-delete")
            QObject::connect(button,&QAbstractButton::pressed,&app,callback);
        else
            QObject::connect(button,&QAbstractButton::released,&app,callback);
        button->click();
        matched = !guard;
        delete guard.data();
    }
    else
        qFatal("Unknown button safety case");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write safety report");
    report.write(QJsonDocument(QJsonObject{{"case",name},{"total",1},{"matched",matched},{"failures",int(!matched)},
                                         {"details",details}}).toJson());
    return int(!matched);
}
