#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QLineEdit>
#include <functional>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>

#include "EInput.h"
#include "ELabel.h"
#include "EIftaLabel.h"
#include "EFloatLabel.h"
#include "style/ETheme.h"

class EventAction : public QObject
{
public:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == type && action)
        {
            auto callback = action;
            action        = {};
            callback();
        }
        return false;
    }

    std::function<void()> action;
    QEvent::Type type = QEvent::FocusIn;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen")
        qFatal("labels_safety output case; offscreen required");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    const QString mode = QString::fromLocal8Bit(argv[2]);
    bool passed        = false;
    if (mode.startsWith("overflow-"))
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(420, 150);
        owner.show();
        QWidget replacement;
        replacement.setAttribute(Qt::WA_DontShowOnScreen);
        replacement.resize(420, 150);
        replacement.show();
        auto *floating = new EUI::EFloatLabel(&owner);
        QPointer<EUI::EFloatLabel> safe(floating);
        floating->setLabel("A long account label that crosses its field");
        auto *target = new QLineEdit;
        floating->setControl(target);
        floating->setGeometry(20, 40, 0, 0);
        floating->show();
        auto *label = floating->findChild<EUI::ELabel *>();
        EventAction action;
        int activated = 0;
        if (mode == "overflow-focus-delete")
        {
            action.action = [&] { delete floating; };
        }
        else
            QObject::connect(label,
                             &EUI::ELabel::activated,
                             floating,
                             [&]
                             {
                                 ++activated;
                                 if (mode == "overflow-activated-delete")
                                     delete floating;
                             });
        QWidget *host = &owner;
        if (mode == "overflow-reparent")
        {
            floating->setParent(&replacement);
            floating->show();
            host = &replacement;
        }
        if (mode == "overflow-resize")
        {
            floating->resize(240, 52);
            floating->resize(0, 0);
        }
        QTest::qWait(300);
        QApplication::setActiveWindow(host);
        target->clearFocus();
        if (mode == "overflow-focus-delete")
            target->installEventFilter(&action);
        host->grab();
        const auto point = label->mapTo(host, QPoint(100, label->height() / 2));
        auto *receiver   = host->childAt(point);
        if (!receiver)
            receiver = host;
        QTest::mouseClick(receiver, Qt::LeftButton, Qt::NoModifier, receiver->mapFrom(host, point));
        passed =
            mode == "overflow-focus-delete" || mode == "overflow-activated-delete" ? !safe : safe && activated == 1;
        delete safe.data();
    }
    else if (mode.startsWith("label-"))
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(300, 120);
        auto *label = new EUI::ELabel(&owner);
        QPointer<EUI::ELabel> safe(label);
        label->setText("Account");
        label->setGeometry(0, 0, 100, 24);
        auto *target = new QLineEdit(&owner);
        target->setGeometry(0, 50, 160, 30);
        label->setTarget(target);
        owner.show();
        QApplication::setActiveWindow(&owner);
        target->clearFocus();
        EventAction action;
        if (mode == "label-focus-delete")
        {
            action.action = [&] { delete label; };
            target->installEventFilter(&action);
        }
        else if (mode == "label-target-delete")
        {
            delete target;
            passed = !label->activate();
        }
        else if (mode == "label-notify-delete")
        {
            QObject::connect(label, &EUI::ELabel::targetChanged, label, [&] { delete label; });
            delete target;
            passed = !safe;
        }
        else if (mode == "label-notify-retarget")
        {
            auto *next = new QLineEdit(&owner);
            QObject::connect(label,
                             &EUI::ELabel::targetChanged,
                             label,
                             [&](QWidget *value)
                             {
                                 if (!value)
                                     label->setTarget(next);
                             });
            delete target;
            passed = label->target() == next;
        }
        else
            QObject::connect(label, &EUI::ELabel::activated, label, [&] { delete label; });
        if (mode == "label-mouse-delete")
        {
            QMouseEvent release(
                QEvent::MouseButtonRelease, QPointF(10, 10), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
            QApplication::sendEvent(label, &release);
            passed = !safe;
        }
        else if (mode != "label-target-delete" && mode != "label-notify-delete" && mode != "label-notify-retarget")
        {
            label->activate();
            passed = !safe;
        }
        delete safe.data();
    }
    else
    {
        auto *label = mode.startsWith("ifta-") ? new EUI::EIftaLabel : new EUI::EFloatLabel;
        label->setAttribute(Qt::WA_DontShowOnScreen);
        QPointer<EUI::EFloatLabel> safe(label);
        QLineEdit *target = mode == "ifta-padding-retarget" ? static_cast<QLineEdit *>(new EUI::EInput) : new QLineEdit;
        target->setTextMargins(1, 7, 3, 4);
        QPointer<QLineEdit> safeTarget(target);
        if (mode == "float-raised-delete")
        {
            QObject::connect(label, &EUI::EFloatLabel::raisedChanged, label, [&] { delete label; });
            label->setFixed(true);
            passed = !safe;
        }
        if (mode == "float-control-reentrant")
        {
            auto *replacement = new QLineEdit;
            replacement->setText("Replacement");
            bool reentered = false;
            QObject::connect(label,
                             &EUI::EFloatLabel::raisedChanged,
                             label,
                             [&](bool)
                             {
                                 if (!reentered)
                                 {
                                     reentered = true;
                                     label->setControl(replacement);
                                 }
                             });
            target->setText("Initial");
            label->setControl(target);
            passed = label->findChild<QLineEdit *>() == replacement;
            if (!target->parent())
                delete target;
        }
        if (mode == "float-target-delete")
        {
            target->setText("Value");
            label->setControl(target);
            delete target;
            passed = !label->filled() && !label->raised() && label->sizeHint() == QSize(180, 52);
        }
        if (mode == "float-destroyed-retarget")
        {
            target->setText("Old");
            label->setControl(target);
            auto *replacement = new QLineEdit;
            replacement->setText("New");
            const auto retarget = QObject::connect(label,
                                                   &EUI::EFloatLabel::targetChanged,
                                                   label,
                                                   [&](QWidget *value)
                                                   {
                                                       if (!value)
                                                           label->setTarget(replacement);
                                                   });
            delete target;
            passed = label->target() == replacement && label->findChild<EUI::ELabel *>()->target() == replacement &&
                     label->filled() && label->raised();
            QObject::disconnect(retarget);
            delete replacement;
        }
        if (mode == "float-clear-control")
        {
            target->setText("Value");
            label->setControl(target);
            label->setControl(nullptr);
            passed = !label->filled() && !label->raised() && target->parent() != label;
        }
        if (mode == "ifta-release-padding")
        {
            label->setControl(target);
            label->setFixed(false);
            passed = target->textMargins() == QMargins(1, 7, 3, 4);
        }
        if (mode == "ifta-padding-retarget")
        {
            auto *replacement = new EUI::EInput;
            QPointer<EUI::EInput> next(replacement);
            EventAction action;
            action.type   = QEvent::DynamicPropertyChange;
            action.action = [&] { label->setTarget(replacement); };
            target->installEventFilter(&action);
            label->setControl(target);
            label->setFixed(false);
            passed = label->target() == replacement && !label->filled() && !label->raised();
            delete label;
            if (next)
                delete next.data();
        }
        delete safe.data();
        if (safeTarget && !safeTarget->parent())
            delete safeTarget.data();
    }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"case", mode}, {"passed", passed}, {"total", 1}, {"failures", passed ? 0 : 1}})
            .toJson());
    return passed ? 0 : 1;
}
