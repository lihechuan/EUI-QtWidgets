#include <QDir>
#include <QFile>
#include <QTest>
#include <QEvent>
#include <QPointer>
#include <stdexcept>
#include <QJsonArray>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QButtonGroup>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QGraphicsEffect>

#include "ERadio.h"
#include "ERadioGroup.h"
#include "ERadioButton.h"

class NotifyAction : public QObject
{
    Q_OBJECT

public:
    std::function<void()> action;

public slots:
    void run() { action(); }
};

class DeletionFilter : public QObject
{
public:
    std::function<void()> action;

protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() != QEvent::DynamicPropertyChange || !action)
            return false;
        const auto callback = action;
        action              = {};
        callback();
        return true;
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("radio_safety output case");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    const QString name = QString::fromLocal8Bit(argv[2]);
    bool matched       = false;
    QJsonObject details;
    if (name.contains("-checkable-"))
    {
        const bool radio = name.startsWith("radio-");
        QAbstractButton *target =
            radio ? static_cast<QAbstractButton *>(new EUI::ERadio("Option")) : new EUI::ERadioButton;
        target->setProperty("text", "Option");
        const QPointer<QAbstractButton> guard(target);
        const auto setChecked = [&](bool checked)
        {
            if (radio)
                static_cast<EUI::ERadio *>(target)->setChecked(checked);
            else
                static_cast<EUI::ERadioButton *>(target)->setChecked(checked);
        };
        const auto setCheckable = [&](bool checkable)
        {
            if (radio)
                static_cast<EUI::ERadio *>(target)->setCheckable(checkable);
            else
                static_cast<EUI::ERadioButton *>(target)->setCheckable(checkable);
        };
        const bool forced         = name.endsWith("forced-delete");
        const bool checkedReenter = name.endsWith("checked-reenter");
        if (forced)
            setCheckable(false);
        else if (!checkedReenter)
            setChecked(true);
        int calls = 0;
        NotifyAction action;
        action.action = [&]
        {
            ++calls;
            if (calls != 1)
                return;
            if (name.endsWith("delete"))
                delete target;
            else if (checkedReenter)
                setChecked(true);
            else
                setCheckable(true);
        };
        const auto property = target->metaObject()->property(target->metaObject()->indexOfProperty("checkable"));
        if (property.hasNotifySignal())
            QObject::connect(target,
                             property.notifySignal(),
                             &action,
                             action.metaObject()->method(action.metaObject()->indexOfSlot("run()")));
        if (forced)
            setChecked(true);
        else
            setCheckable(false);
        if (forced)
        {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            matched = !guard && calls == 1;
#else
            matched = guard && calls == 0 && target->isChecked() && !target->property("checkable").toBool();
#endif
        }
        else if (name.endsWith("delete"))
            matched = !guard && calls == 1;
        else if (checkedReenter)
        {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            matched = guard && calls == 2 && target->isChecked() && target->property("checkable").toBool();
#else
            matched = guard && calls == 1 && target->isChecked() && !target->property("checkable").toBool();
#endif
        }
        else
            matched = guard && calls == 2 && target->isChecked() && target->property("checkable").toBool();
        details = {{"calls", calls}, {"deleted", !guard}};
        delete guard.data();
    }
    else if (name.endsWith("peer-delete") || name.contains("native-group"))
    {
        auto *owner = new QWidget;
        QPointer<QWidget> ownerGuard(owner);
        const bool radio = name.startsWith("radio-");
        QAbstractButton *first =
            radio ? static_cast<QAbstractButton *>(new EUI::ERadio("Option", owner)) : new EUI::ERadioButton(owner);
        QAbstractButton *second =
            radio ? static_cast<QAbstractButton *>(new EUI::ERadio("Second", owner)) : new EUI::ERadioButton(owner);
        first->setText("Option");
        second->setText("Second");
        const QPointer<QAbstractButton> firstGuard(first);
        const QPointer<QAbstractButton> secondGuard(second);
        QJsonArray groupEvents;
        const auto setChecked = [](QAbstractButton *button, bool checked)
        {
            if (auto *radio = qobject_cast<EUI::ERadio *>(button))
                radio->setChecked(checked);
            else
                qobject_cast<EUI::ERadioButton *>(button)->setChecked(checked);
        };
        const bool multiple = name.endsWith("multiple");
        auto *group         = name.contains("native-group") ? new QButtonGroup(owner) : nullptr;
        if (group)
        {
            group->setExclusive(!multiple);
            group->addButton(first, 1);
            group->addButton(second, 2);
            QObject::connect(
                group,
                &QButtonGroup::idToggled,
                &app,
                [&](int id, bool checked)
                {
                    const auto value = group->button(id)->property("modelValue");
                    groupEvents.append(QJsonArray{id, checked, value.isValid() ? value.toString() : "<undefined>"});
                });
        }
        setChecked(first, true);
        if (name.endsWith("peer-delete"))
        {
            const auto destroy = [&] { delete ownerGuard.data(); };
            if (radio)
                QObject::connect(qobject_cast<EUI::ERadio *>(first), &EUI::ERadio::changed, &app, destroy);
            else
                QObject::connect(qobject_cast<EUI::ERadioButton *>(first), &EUI::ERadioButton::changed, &app, destroy);
        }
        setChecked(second, true);
        if (group && ownerGuard)
        {
            second->click();
            details                   = {{"events", groupEvents},
                       {"firstChecked", first->isChecked()},
                       {"secondChecked", second->isChecked()},
                       {"checkedId", group->checkedId()}};
            const QJsonArray expected = multiple ? QJsonArray{QJsonArray{1, true, "Option"},
                                                              QJsonArray{2, true, "Second"},
                                                              QJsonArray{2, false, "<undefined>"}}
                                                 : QJsonArray{QJsonArray{1, true, "Option"},
                                                              QJsonArray{1, false, "<undefined>"},
                                                              QJsonArray{2, true, "Second"}};
            matched = firstGuard && secondGuard && first->isChecked() == multiple && second->isChecked() != multiple &&
                      group->checkedButton() == (multiple ? first : second) && groupEvents == expected;
        }
        else
            matched = !firstGuard && !secondGuard;
        delete ownerGuard.data();
    }
    else if (name == "radio-label-event-delete" || name == "radio-effect-delete")
    {
        auto *radio = new EUI::ERadio("Option");
        QPointer<EUI::ERadio> guard(radio);
        radio->resize(name == "radio-label-event-delete" ? 61 : 160, 32);
        QEvent initial(QEvent::FontChange);
        QCoreApplication::sendEvent(radio, &initial);
        DeletionFilter filter;
        if (name == "radio-label-event-delete")
        {
            filter.action = [&] { delete radio; };
            radio->findChild<QWidget *>("radioLabel")->installEventFilter(&filter);
            radio->setIndicatorSize(15);
        }
        else
        {
            QObject::connect(radio->graphicsEffect(),
                             &QGraphicsEffect::enabledChanged,
                             &app,
                             [&](bool enabled)
                             {
                                 if (enabled)
                                     delete radio;
                             });
            radio->setIndicatorSize(240);
        }
        QEvent event(QEvent::FontChange);
        QCoreApplication::sendEvent(radio, &event);
        matched = !guard;
        delete guard.data();
    }
    else if (name.startsWith("radio-") || name.startsWith("button-"))
    {
        QWidget window;
        auto *radio  = name.startsWith("radio-") ? new EUI::ERadio("Option") : nullptr;
        auto *button = name.startsWith("button-") ? new EUI::ERadioButton : nullptr;
        if (button)
            button->setText("Option");
        QAbstractButton *target = radio ? static_cast<QAbstractButton *>(radio) : button;
        QPointer<QAbstractButton> guard(target);
        int calls          = 0;
        const auto changed = [&](const QVariant &)
        {
            if (++calls == 1)
            {
                if (name.endsWith("delete"))
                    delete target;
                else if (name.contains("value") && !name.contains("model"))
                {
                    if (radio)
                        radio->setValue("replacement");
                    else
                        button->setValue("replacement");
                }
                else if (radio)
                    radio->setModelValue("replacement");
                else
                    button->setModelValue("replacement");
            }
        };
        NotifyAction observer;
        if (name.contains("model") || name.contains("value"))
        {
            observer.action     = [&] { changed(QVariant()); };
            const auto property = target->metaObject()->property(
                target->metaObject()->indexOfProperty(name.contains("model") ? "modelValue" : "value"));
            QObject::connect(target,
                             property.notifySignal(),
                             &observer,
                             observer.metaObject()->method(observer.metaObject()->indexOfSlot("run()")));
        }
        else if (name.contains("checked"))
            QObject::connect(target, &QAbstractButton::toggled, &app, [&] { delete target; });
        else if (radio)
            QObject::connect(radio, &EUI::ERadio::changed, &app, changed);
        else
            QObject::connect(button, &EUI::ERadioButton::changed, &app, changed);
        if (name.contains("window"))
        {
            target->setParent(&window);
            target->setGeometry(QRect(QPoint(20, 20), target->sizeHint()));
            window.resize(260, 100);
            window.show();
            target->show();
            QTest::qWait(5);
            QTest::mouseClick(window.windowHandle(), Qt::LeftButton, Qt::NoModifier, target->geometry().center());
        }
        else if (name.contains("model"))
        {
            if (radio)
                radio->setModelValue("Option");
            else
                button->setModelValue("Option");
        }
        else if (name.contains("value"))
        {
            if (radio)
                radio->setValue("key");
            else
                button->setValue("key");
        }
        else if (radio)
            radio->setChecked(true);
        else
            button->setChecked(true);
        matched = name.endsWith("delete") ? !guard
                                          : guard && calls <= 4 &&
                                                (name.contains("value") && !name.contains("model")
                                                     ? radio ? radio->keyValue() : button->keyValue()
                                                 : radio ? radio->modelValue()
                                                         : button->modelValue()) == QVariant("replacement");
        delete guard.data();
    }
    else
    {
        QWidget owner;
        auto *group = new EUI::ERadioGroup(&owner);
        QPointer<EUI::ERadioGroup> guard(group);
        group->setOptions({"A", "B"});
        int calls = 0;
        if (name == "factory-delete" || name == "factory-delete-throw")
        {
            group->setOptionFactory(
                [&](const QVariant &, QWidget *) -> QAbstractButton *
                {
                    delete group;
                    if (name.endsWith("throw"))
                        throw std::runtime_error("factory deleted owner");
                    return nullptr;
                });
            matched = !guard;
        }
        else if (name == "factory-throw" || name == "factory-failed-delete")
        {
            QObject::connect(group,
                             &EUI::ERadioGroup::optionFactoryFailed,
                             &app,
                             [&]
                             {
                                 ++calls;
                                 if (name == "factory-failed-delete")
                                     delete group;
                             });
            group->setOptionFactory(
                [](const QVariant &, QWidget *) -> QAbstractButton * { throw std::runtime_error("factory failure"); });
            matched =
                name == "factory-failed-delete" ? !guard : guard && calls == 2 && group->optionButtons().size() == 2;
        }
        else if (name == "factory-replace-model" || name == "factory-replace-factory")
        {
            group->setOptionFactory(
                [&](const QVariant &, QWidget *parent) -> QAbstractButton *
                {
                    if (++calls == 1)
                    {
                        if (name == "factory-replace-model")
                            group->setOptions({"replacement"});
                        else
                            group->setOptionFactory({});
                    }
                    return new EUI::ERadio("custom", parent);
                });
            matched = guard &&
                      (name == "factory-replace-model"
                           ? group->optionButtons().size() == 1 &&
                                 group->optionButtons().first()->property("euiChoiceValue") == QVariant("replacement")
                           : group->optionButtons().size() == 2);
        }
        else if (name == "factory-invalid-ancestor")
        {
            auto *ancestor = new EUI::ERadio;
            group->setParent(ancestor);
            group->setOptionFactory([&](const QVariant &, QWidget *) { return ancestor; });
            matched = guard && group->optionButtons().size() == 2 && group->parentWidget() == ancestor;
            delete ancestor;
        }
        else if (name == "group-value-delete" || name == "group-value-reenter")
        {
            QObject::connect(group,
                             &EUI::ERadioGroup::valueChanged,
                             &app,
                             [&]
                             {
                                 if (name == "group-value-delete")
                                     delete group;
                                 else if (++calls == 1)
                                     group->setSelectedValue("B");
                             });
            group->setSelectedValue("A");
            matched = name == "group-value-delete" ? !guard : guard && group->selectedValue() == QVariant("B");
        }
        else if (name == "group-changed-delete")
        {
            QObject::connect(group, &EUI::ERadioGroup::changed, &app, [&] { delete group; });
            group->select("A");
            matched = !guard;
        }
        else if (name == "option-destroy-delete" || name == "option-destroy-reenter")
        {
            QObject::connect(group->optionButtons().first(),
                             &QObject::destroyed,
                             &app,
                             [&]
                             {
                                 if (name == "option-destroy-delete")
                                     delete group;
                                 else if (++calls == 1)
                                     group->setOptions({"replacement"});
                             });
            group->setOptions({"C"});
            matched = name == "option-destroy-delete"
                          ? !guard
                          : guard && group->optionButtons().size() == 1 &&
                                group->optionButtons().first()->property("euiChoiceValue") == QVariant("replacement");
        }
        else if (name == "option-external-delete")
        {
            delete group->optionButtons().first();
            group->setOptions({"C"});
            matched = guard && group->optionButtons().size() == 1;
        }
        else if (name == "group-click-rebuild" || name == "group-window-delete")
        {
            QObject::connect(group,
                             &EUI::ERadioGroup::changed,
                             &app,
                             [&]
                             {
                                 if (name == "group-window-delete")
                                     delete group;
                                 else if (++calls == 1)
                                     group->setOptions({"C"});
                             });
            if (name == "group-window-delete")
            {
                owner.resize(400, 120);
                group->setGeometry(20, 20, 300, 60);
                owner.show();
                group->show();
                QTest::qWait(5);
                auto *choice = group->optionButtons().first();
                QTest::mouseClick(owner.windowHandle(),
                                  Qt::LeftButton,
                                  Qt::NoModifier,
                                  choice->mapTo(&owner, choice->rect().center()));
            }
            else
                group->optionButtons().first()->click();
            matched = name == "group-window-delete" ? !guard : guard && group->optionButtons().size() == 1;
        }
        delete guard.data();
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"case", name},
                                           {"total", 1},
                                           {"failures", matched ? 0 : 1},
                                           {"matched", matched},
                                           {"details", details}})
                     .toJson());
    return matched ? 0 : 1;
}

#include "safety.moc"
