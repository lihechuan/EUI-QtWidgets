#include <QDir>
#include <QFile>
#include <QTest>
#include <cstdio>
#include <stdexcept>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#ifdef EUI_CHECK_BOX_FORM_HEADER
#include EUI_CHECK_BOX_FORM_HEADER
#else
#include "ECheckBox.h"
#endif
#include "style/ETheme.h"
#ifndef EUI_CHECK_BOX_FORM_HEADER
#include "ECheckBoxGroup.h"
#include "ECheckBoxButton.h"
#endif

int main(int argc, char **argv)
{
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication::setAttribute(Qt::AA_Use96Dpi);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("check_box_safety output case");
    const QString name = QString::fromLocal8Bit(argv[2]);
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    bool matched = false;
    if (name.startsWith("check-next-") || name.startsWith("button-next-"))
    {
#ifndef EUI_CHECK_BOX_FORM_HEADER
        auto *check = name.startsWith("check-") ? new EUI::ECheckBox : nullptr;
        auto *button = name.startsWith("button-") ? new EUI::ECheckBoxButton : nullptr;
        QAbstractButton *target = check ? static_cast<QAbstractButton *>(check) : button;
        QPointer<QAbstractButton> guard(target);
        int calls = 0;
        const auto failed = [&]
        {
            ++calls;
            if (name.endsWith("failed-delete"))
                delete target;
        };
        if (check)
            QObject::connect(check, &EUI::ECheckBox::nextCheckStateFailed, &app, failed);
        else
            QObject::connect(button, &EUI::ECheckBoxButton::nextCheckStateFailed, &app, failed);
        const auto callback = [&]() -> Qt::CheckState
        {
            if (name.endsWith("next-delete") || name.endsWith("next-delete-throw"))
            {
                delete target;
                if (name.endsWith("throw"))
                    throw std::runtime_error("next state deleted owner");
                return Qt::Checked;
            }
            if (name.endsWith("throw") || name.endsWith("failed-delete"))
                throw std::runtime_error("next state failure");
            if (name.endsWith("replace"))
            {
                if (check)
                    check->setNextCheckState([]{return Qt::Checked;});
                else
                    button->setNextCheckState([]{return Qt::Checked;});
            }
            if (name.endsWith("reenter") && ++calls == 1)
                target->click();
            return Qt::PartiallyChecked;
        };
        if (check)
            check->setNextCheckState(callback);
        else
            button->setNextCheckState(callback);
        target->click();
        if (name.endsWith("replace") && guard)
            target->click();
        matched = name.endsWith("delete") || name.endsWith("delete-throw") ? !guard
                  : name.endsWith("throw") ? guard && calls == 1 && !target->isChecked()
                  : name.endsWith("replace") ? guard && target->isChecked()
                  : guard && calls == 1 && (check ? check->checkState() : button->checkState()) == Qt::PartiallyChecked;
        delete guard.data();
#endif
    }
    else if (name.startsWith("check-state-") || name.startsWith("button-state-") ||
             name.startsWith("check-checked-") || name.startsWith("button-checked-"))
    {
#ifndef EUI_CHECK_BOX_FORM_HEADER
        auto *check = name.startsWith("check-") ? new EUI::ECheckBox : nullptr;
        auto *button = name.startsWith("button-") ? new EUI::ECheckBoxButton : nullptr;
        QAbstractButton *target = check ? static_cast<QAbstractButton *>(check) : button;
        QPointer<QAbstractButton> guard(target);
        if (check)
        {
            if (name.contains("checked"))
                QObject::connect(check, &EUI::ECheckBox::checkedChanged, &app, [&]{delete target;});
            else
                QObject::connect(check, &EUI::ECheckBox::checkStateNotify, &app, [&]{delete target;});
            check->setChecked(true);
        }
        else
        {
            if (name.contains("checked"))
                QObject::connect(button, &EUI::ECheckBoxButton::checkedChanged, &app, [&]{delete target;});
            else
                QObject::connect(button, &EUI::ECheckBoxButton::checkStateNotify, &app, [&]{delete target;});
            button->setChecked(true);
        }
        matched = !guard;
        delete guard.data();
#endif
    }
    else if (name.startsWith("check-") || name.startsWith("button-"))
    {
        QWidget window;
        auto *check = name.startsWith("check-") ? new EUI::ECheckBox : nullptr;
        auto *button = name.startsWith("button-") ? new EUI::ECheckBoxButton : nullptr;
        QAbstractButton *target = check ? static_cast<QAbstractButton *>(check) : button;
        QPointer<QAbstractButton> guard(target);
        int calls = 0;
        const auto changed = [&]
        {
            ++calls;
            if (name.endsWith("delete"))
                delete target;
            else if (calls == 1)
            {
                if (check)
                    check->setValue("other");
                else
                    button->setValue("other");
            }
        };
        if (check)
            QObject::connect(check, &EUI::ECheckBox::valueChanged, &app, changed);
        else
            QObject::connect(button, &EUI::ECheckBoxButton::valueChanged, &app, changed);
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
        else if (name.contains("click"))
            target->click();
        else if (check)
            check->setValue(true);
        else
            button->setValue(true);
        matched = name.endsWith("delete") ? !guard : guard && calls <= 4 &&
                      (check ? check->value() : button->value()) == QVariant("other");
        delete guard.data();
    }
    else
    {
        QWidget owner;
        auto *group = new EUI::ECheckBoxGroup(&owner);
        QPointer<EUI::ECheckBoxGroup> guard(group);
        group->setOptions({"A", "B"});
        int calls = 0;
        if (name == "factory-delete" || name == "factory-delete-throw")
        {
            group->setOptionFactory([&](const QVariant &, QWidget *) -> QAbstractButton *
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
            QObject::connect(group, &EUI::ECheckBoxGroup::optionFactoryFailed, &app,
                             [&]{++calls; if (name == "factory-failed-delete") delete group;});
            group->setOptionFactory([](const QVariant &, QWidget *) -> QAbstractButton *
                                   {throw std::runtime_error("factory failure");});
            matched = name == "factory-failed-delete" ? !guard : guard && calls == 2 && group->optionButtons().size() == 2;
        }
        else if (name == "factory-replace-model" || name == "factory-replace-factory")
        {
            group->setOptionFactory([&](const QVariant &, QWidget *parent) -> QAbstractButton *
            {
                if (++calls == 1)
                {
                    if (name == "factory-replace-model")
                        group->setOptions({"replacement"});
                    else
                        group->setOptionFactory({});
                }
                return new EUI::ECheckBox("custom", parent);
            });
            matched = guard && (name == "factory-replace-model" ? group->optionButtons().size() == 1 &&
                                            group->optionButtons().first()->property("euiChoiceValue") == QVariant("replacement")
                                                                 : group->optionButtons().size() == 2);
        }
        else if (name == "factory-invalid-ancestor")
        {
            auto *ancestor = new EUI::ECheckBox;
            group->setParent(ancestor);
            group->setOptionFactory([&](const QVariant &, QWidget *){return ancestor;});
            matched = guard && group->optionButtons().size() == 2 && group->parentWidget() == ancestor;
            delete ancestor;
        }
        else if (name == "group-value-delete" || name == "group-value-reenter")
        {
            QObject::connect(group, &EUI::ECheckBoxGroup::valueChanged, &app,
                             [&]
                             {
                                 if (name == "group-value-delete")
                                     delete group;
                                 else if (++calls == 1)
                                     group->setSelectedValues({"B"});
                             });
            group->setSelectedValues({"A"});
            matched = name == "group-value-delete" ? !guard : guard && group->selectedValues() == QVariantList{"B"};
        }
        else if (name == "group-changed-delete")
        {
            QObject::connect(group, &EUI::ECheckBoxGroup::changed, &app, [&]{delete group;});
            group->toggle("A", true);
            matched = !guard;
        }
        else if (name == "group-child-value-delete" || name == "group-child-state-delete" || name == "group-child-value-reenter")
        {
            auto *child = qobject_cast<EUI::ECheckBox *>(group->optionButtons().first());
            const auto action = [&]
            {
                if (name.endsWith("delete"))
                    delete group;
                else if (++calls == 1)
                    group->setSelectedValues({"B"});
            };
            if (name.contains("state"))
                QObject::connect(child, &QCheckBox::stateChanged, &app, action);
            else
                QObject::connect(child, &EUI::ECheckBox::valueChanged, &app, action);
            group->setSelectedValues({"A"});
            matched = name.endsWith("delete") ? !guard : guard && group->selectedValues() == QVariantList{"B"} &&
                       !group->optionButtons().first()->isChecked() && group->optionButtons().at(1)->isChecked();
        }
        else if (name == "group-rejected-delete")
        {
            QObject::connect(group, &EUI::ECheckBoxGroup::selectionRejected, &app, [&]{delete group;});
            group->toggle("missing", true);
            matched = !guard;
        }
        else if (name == "group-click-delete" || name == "group-click-rebuild" || name == "group-window-delete")
        {
            QObject::connect(group, &EUI::ECheckBoxGroup::changed, &app,
                             [&]
                             {
                                 if (name.endsWith("delete"))
                                     delete group;
                                 else
                                     group->setOptions({"replacement"});
                             });
            if (name.contains("window"))
            {
                group->setGeometry(QRect(QPoint(20, 20), group->sizeHint()));
                owner.resize(260, 150);
                owner.show();
                group->show();
                QTest::qWait(5);
                auto *choice = group->optionButtons().first();
                QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier,
                                  choice->mapTo(&owner, choice->rect().center()));
            }
            else
                group->optionButtons().first()->click();
            matched = name.endsWith("delete") ? !guard : guard && group->optionButtons().size() == 1 &&
                       group->model() == QVariantList{"replacement"};
        }
        else if (name == "option-destroy-delete" || name == "option-destroy-reenter")
        {
            QObject::connect(group->optionButtons().first(), &QObject::destroyed, &app,
                             [&]
                             {
                                 if (name == "option-destroy-delete")
                                     delete group;
                                 else if (++calls == 1)
                                     group->setOptions({"replacement"});
                             });
            group->setOptions({"outer"});
            matched = name == "option-destroy-delete" ? !guard : guard && group->model() == QVariantList{"replacement"} &&
                                       group->optionButtons().size() == 1 &&
                                       group->findChildren<EUI::ECheckBox *>(QString(), Qt::FindDirectChildrenOnly).size() == 1;
        }
        else if (name == "option-external-delete")
        {
            delete group->optionButtons().first();
            group->setOptions({"new"});
            matched = guard && group->optionButtons().size() == 1;
        }
        else
            qFatal("Unknown check-box safety case");
        delete guard.data();
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"total", 1}, {"failures", matched ? 0 : 1},
                                         {"case", name}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
