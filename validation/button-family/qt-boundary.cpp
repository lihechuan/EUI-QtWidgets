#include <QFile>
#include <QTest>
#include <QEvent>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QPushButton>
#include <cstdio>
#include <functional>

class CallbackFilter : public QObject
{
public:
    int type = QEvent::Hide;
    std::function<void()> action;

protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() != type || !action)
            return false;
        const auto callback = action;
        action = {};
        callback();
        return true;
    }
};

class Probe : public QPushButton
{
protected:
    bool event(QEvent *event) override
    {
        fprintf(stderr,"event before %d down=%d enabled=%d\n",event->type(),isDown(),isEnabled());
        const bool result=QPushButton::event(event);
        fprintf(stderr,"event after %d down=%d enabled=%d\n",event->type(),isDown(),isEnabled());
        return result;
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    const QString name = QString::fromLocal8Bit(argv[1]);
    auto *owner = new QWidget;
    QPointer<QWidget> guard(owner);
    auto *child = new QWidget(owner);
    if (name == "destructor" || name == "destructor-detached")
    {
        QObject::connect(child,&QObject::destroyed,&app,[&]{delete owner;});
        if(name.endsWith("-detached"))child->QObject::setParent(nullptr);
        delete child;
    }
    else if (name == "hide" || name == "hide-detached")
    {
        owner->show();
        QApplication::processEvents();
        CallbackFilter filter;
        filter.action=[&]{delete owner;};
        child->installEventFilter(&filter);
        if(name.endsWith("-detached"))child->QObject::setParent(nullptr);
        child->hide();
        if(name.endsWith("-detached"))delete child;
    }
    else if(name=="disable")
    {
        delete child;
        auto *button=new Probe;
        QObject::connect(button,&QAbstractButton::pressed,&app,[]{fprintf(stderr,"SIGNAL pressed\n");});
        QObject::connect(button,&QAbstractButton::released,&app,[]{fprintf(stderr,"SIGNAL released\n");});
        button->show();
        QApplication::processEvents();
        QTest::mousePress(button,Qt::LeftButton);
        fprintf(stderr,"SETTING DISABLED\n");
        button->setEnabled(false);
        fprintf(stderr,"SET DISABLED DONE\n");
        QTest::mouseRelease(button,Qt::LeftButton);
        delete button;
        delete owner;
    }
    if (guard)
        delete guard.data();
    return 0;
}
