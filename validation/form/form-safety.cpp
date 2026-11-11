#include <QDir>
#include <QFile>
#include <QEvent>
#include <QPointer>
#include <QLineEdit>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QDynamicPropertyChangeEvent>
#include "EForm.h"
#include "EFormItem.h"

class FormCallback : public QObject
{
public:
    explicit FormCallback(QObject *parent) : QObject(parent) {}

protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() != QEvent::DynamicPropertyChange || !armed)
            return false;
        if (static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() != property)
            return false;
        armed             = false;
        const auto action = callback;
        if (action)
            action();
        return true;
    }

public:
    bool armed = false;
    QByteArray property;
    std::function<void()> callback;
};
int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("form_callback_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QPointer<EUI::EFormItem> item = new EUI::EFormItem;
    item->setAttribute(Qt::WA_DontShowOnScreen);
    QPointer<QLineEdit> control = new QLineEdit(item);
    item->setField("amount", "Amount", control);
    QPointer<QWidget> message = new QWidget(item);
    item->setMessageWidget(message);
    item->setRules({QVariantMap{{"required", true}, {"message", "bad"}}});
    bool called    = false;
    int completed  = 0;
    int callbacks  = 0;
    bool cancelled = false;
    QObject::connect(item, &EUI::EFormItem::validated, &app, [&] { ++completed; });
    FormCallback observer(&app);
    bool sizeMatched = true;
    if (mode.startsWith("form-size-"))
    {
        QPointer<EUI::EForm> form = new EUI::EForm;
        form->addField(item);
        QPointer<EUI::EFormItem> next = new EUI::EFormItem;
        auto *nextControl             = new QLineEdit(next);
        next->setField("second", "Second", nextControl);
        form->addField(next);
        observer.property = "euiApplyingConfig";
        observer.callback = [&]
        {
            called = true;
            if (mode == "form-size-owner-delete")
                delete form.data();
            else if (mode == "form-size-next-delete")
                delete next.data();
            else
                item->clearValidation();
        };
        control->installEventFilter(&observer);
        observer.armed = true;
        form->setSize(EUI::ESize::Small);
        sizeMatched = mode == "form-size-owner-delete"  ? !form && !item && !control
                      : mode == "form-size-next-delete" ? form && item && !next
                                                        : item && item->validationState() == 0;
        delete form.data();
    }
    else if (mode == "native-dynamic-delete")
    {
        QPointer<QWidget> parent = new QWidget;
        QPointer<QWidget> child  = new QWidget(parent);
        observer.property        = "message";
        observer.callback        = [&]
        {
            called = true;
            delete parent.data();
        };
        child->installEventFilter(&observer);
        observer.armed = true;
        child->setProperty("message", "bad");
        if (parent || child)
            return 2;
    }
    else if (mode == "validated-owner-delete")
    {
        QObject::connect(item,
                         &EUI::EFormItem::validated,
                         &app,
                         [&]
                         {
                             called = true;
                             delete item.data();
                         });
        item->validate();
    }
    else
    {
        const bool messageEvent = mode.startsWith("message-");
        observer.property       = messageEvent ? "message" : "euiInvalid";
        observer.callback       = [&]
        {
            called = true;
            if (mode.endsWith("owner-delete"))
                delete item.data();
            else if (mode.endsWith("control-delete"))
                delete control.data();
            else if (mode.endsWith("widget-delete"))
                delete message.data();
            else if (mode == "message-reenter-clear" || mode == "message-validate-reenter-clear")
                item->clearValidation();
            else
                qFatal("Unknown form callback safety mode");
        };
        (messageEvent ? message.data() : control.data())->installEventFilter(&observer);
        observer.armed = true;
        if (mode.contains("-validate-"))
            item->validateAsync(
                [&](bool, const QString &, bool wasCancelled)
                {
                    ++callbacks;
                    cancelled = wasCancelled;
                });
        else
            item->setError("bad");
    }
    const bool matched =
        called && (mode.startsWith("form-size-")     ? sizeMatched
                   : mode.endsWith("owner-delete")   ? !item
                   : mode.endsWith("control-delete") ? !control
                   : mode.endsWith("widget-delete")  ? !message
                   : mode.endsWith("reenter-clear")
                       ? item && item->validationState() == 0 && completed == 0 &&
                             (mode.contains("-validate-") ? callbacks == 1 && cancelled : callbacks == 0)
                       : true);
    if (item)
        delete item.data();
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write form callback safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
