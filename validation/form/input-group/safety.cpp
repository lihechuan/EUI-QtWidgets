#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EInputGroup.h"
#include "style/ETheme.h"

#ifdef EUI_INPUT_GROUP_LAYOUT_PROPOSAL
#include "../../../build/input-group-layout-proposal.h"
using InputGroupUnderTest = InputGroupProposal;
#else
using InputGroupUnderTest = EUI::EInputGroup;
#endif

class SafetyBlock : public QWidget
{
public:
    QSize sizeHint() const override
    {
        const auto result = hint;
        if (hintAction)
        {
            auto callback = hintAction;
            hintAction    = {};
            callback();
        }
        return result;
    }
    QSize minimumSizeHint() const override { return QSize(0, 0); }

    mutable std::function<void()> hintAction;
    QSize hint = QSize(40, 24);
};

class GeometryAction : public QObject
{
public:
    bool eventFilter(QObject *receiver, QEvent *event) override
    {
        if (action && (type == QEvent::None ? event->type() == QEvent::Resize || event->type() == QEvent::Move
                                            : event->type() == type))
        {
            const QPointer<QObject> guard(receiver);
            auto callback = action;
            action        = {};
            callback();
            return !guard;
        }
        return false;
    }

    std::function<void()> action;
    QEvent::Type type = QEvent::None;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen")
        qFatal("input_group_safety output case; offscreen required");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    const QString mode      = QString::fromLocal8Bit(argv[2]);
    const bool deferred     = mode.endsWith("-deferred");
    const QString operation = deferred ? mode.left(mode.size() - 9) : mode;
    QWidget owner;
    owner.setWindowFlag(Qt::Tool);
    owner.setWindowOpacity(0);
    owner.resize(400, 200);
    owner.show();
    auto *group = new InputGroupUnderTest(&owner);
    QPointer<InputGroupUnderTest> guard(group);
    group->contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    group->setGeometry(10, 30, 160, 40);
    auto *first  = new SafetyBlock;
    auto *second = new SafetyBlock;
    first->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    second->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    group->addWidget(first, 1);
    group->addWidget(second);
    QPointer<QWidget> firstGuard(first), secondGuard(second);
    group->show();
    QTest::qWait(30);
    bool passed   = false;
    bool callback = false;
    GeometryAction geometry;
    QWidget external;
    if (mode == "take-at")
    {
        auto *item = group->contentLayout()->takeAt(0);
        passed     = item && item->widget() == first && group->contentLayout()->count() == 1 && firstGuard;
        delete item;
        passed &= bool(firstGuard);
    }
    if (mode == "remove-widget")
    {
        group->contentLayout()->removeWidget(first);
        passed = group->contentLayout()->count() == 1 && firstGuard && first->parentWidget() == group;
    }
    if (mode == "child-delete")
    {
        delete first;
        group->contentLayout()->activate();
        passed = !firstGuard && secondGuard && group->contentLayout()->count() == 1;
    }
    if (mode == "child-reparent")
    {
        first->setParent(&external);
        group->contentLayout()->activate();
        passed = firstGuard && group->contentLayout()->count() == 1 && first->parentWidget() == &external;
    }
    if (mode == "owner-delete")
    {
        delete group;
        passed = !guard && !firstGuard && !secondGuard;
    }
    if (mode == "focus-target-delete" || mode == "focus-owner-delete")
    {
        first->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        group->contentLayout()->setStretch(0, 0);
        first->setFocusPolicy(Qt::StrongFocus);
        group->resize(0, 0);
        QTest::qWait(30);
        owner.windowHandle()->requestActivate();
        QTest::qWait(10);
        QApplication::setActiveWindow(&owner);
        first->clearFocus();
        geometry.type   = QEvent::FocusIn;
        geometry.action = [&]
        {
            callback = true;
            if (mode == "focus-owner-delete")
                delete group;
            else
                delete first;
        };
        first->installEventFilter(&geometry);
        const auto point = first->mapTo(&owner, QPoint(first->width() / 2, first->height() / 2));
        QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point);
        passed =
            callback && !firstGuard && (mode == "focus-owner-delete" ? !guard && !secondGuard : guard && secondGuard);
    }
    if (mode.startsWith("hint-"))
    {
        if (mode == "hint-remove-self")
            first->hint = QSize(70, 24);
        first->hintAction = [&]
        {
            callback = true;
            if (mode == "hint-owner-delete")
                delete group;
            if (mode == "hint-child-delete")
                delete first;
            if (mode == "hint-other-delete")
                delete second;
            if (mode == "hint-remove-self")
                delete group->contentLayout()->takeAt(0);
        };
        group->contentLayout()->invalidate();
        const auto hint = group->contentLayout()->sizeHint();
        if (mode == "hint-owner-delete")
            passed = callback && !guard && !firstGuard && !secondGuard;
        if (mode == "hint-child-delete")
            passed = callback && guard && !firstGuard && secondGuard && group->contentLayout()->count() == 1;
        if (mode == "hint-other-delete")
            passed = callback && guard && firstGuard && !secondGuard && group->contentLayout()->count() == 1;
        if (mode == "hint-remove-self")
            passed = callback && guard && firstGuard && secondGuard && group->contentLayout()->count() == 1 &&
                     hint == QSize(40, 24);
    }
    if (mode.startsWith("geometry-"))
    {
        geometry.action = [&]
        {
            callback = true;
            if (operation == "geometry-owner-delete" || operation == "geometry-setter-owner-delete")
            {
                if (deferred)
                    group->deleteLater();
                else
                    delete group;
            }
            if (mode == "geometry-child-delete")
                delete first;
            if (mode == "geometry-other-delete")
                delete second;
            if (mode == "geometry-reenter")
                group->setSpacing(3.5);
        };
        first->installEventFilter(&geometry);
        if (operation == "geometry-setter-owner-delete")
            group->setSpacing(20.5);
        else
            group->contentLayout()->setGeometry(QRect(0, 0, 220, 60));
        if (operation == "geometry-owner-delete" || operation == "geometry-setter-owner-delete")
        {
            passed = callback && (deferred ? bool(guard) : !guard);
            if (deferred)
            {
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                passed &= !guard && !firstGuard && !secondGuard;
            }
        }
        if (mode == "geometry-child-delete")
            passed = callback && guard && !firstGuard && secondGuard;
        if (mode == "geometry-other-delete")
            passed = callback && guard && firstGuard && !secondGuard;
        if (mode == "geometry-reenter")
        {
            QTest::qWait(30);
            passed = callback && guard && group->property("spacing").toReal() == 3.5;
        }
    }
    if (mode == "spacing-delete")
    {
#ifdef EUI_INPUT_GROUP_LAYOUT_PROPOSAL
        QObject::connect(group,
                         &InputGroupUnderTest::spacingChanged,
                         group,
                         [&]
                         {
                             callback = true;
                             delete group;
                         });
#endif
        group->setSpacing(9.5);
        passed = callback && !guard;
    }
    if (mode == "spacing-reenter")
    {
#ifdef EUI_INPUT_GROUP_LAYOUT_PROPOSAL
        QObject::connect(group,
                         &InputGroupUnderTest::spacingChanged,
                         group,
                         [&](qreal value)
                         {
                             callback = true;
                             if (value == 9.5)
                                 group->setSpacing(-2.5);
                         });
#endif
        group->setSpacing(9.5);
        passed = callback && guard && group->property("spacing").toReal() == -2.5;
    }
    delete guard.data();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"case", mode},
                                           {"callback", callback},
                                           {"passed", passed},
                                           {"total", 1},
                                           {"failures", passed ? 0 : 1}})
                     .toJson());
    return passed ? 0 : 1;
}
