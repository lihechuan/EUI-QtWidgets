#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EInputGroup.h"
#include "style/ETheme.h"
#include "../../../build/input-group-layout-proposal.h"

class Block : public QWidget
{
public:
    explicit Block(const QSize &hint, QWidget *parent) : QWidget(parent), m_hint(hint) {}
    QSize sizeHint() const override { return m_hint; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }

private:
    QSize m_hint;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen")
        qFatal("native_layout unused-imports output; offscreen required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray checks;
    int failures = 0;
    for (const QString &variant : {QString("spacing"),
                                   QString("stretch"),
                                   QString("nested"),
                                   QString("hidden"),
                                   QString("gap")})
        for (int width : {100, 300})
        {
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(700, 180);
            EUI::EInputGroup original(&owner);
            InputGroupProposal proposal(&owner);
            const auto populate = [&](QBoxLayout *layout, QWidget *group)
            {
                auto *first = new Block(QSize(40, 20), group);
                first->setObjectName("first");
                first->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                layout->addWidget(first);
                if (variant == "stretch")
                    layout->addStretch(1);
                else if (variant == "nested")
                {
                    auto *nested = new QHBoxLayout;
                    nested->setContentsMargins(0, 0, 0, 0);
                    auto *middle = new Block(QSize(30, 24), group);
                    middle->setObjectName("middle");
                    middle->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                    nested->addWidget(middle);
                    layout->addLayout(nested);
                }
                else
                    layout->addSpacing(20);
                auto *last = new Block(QSize(50, 32), group);
                last->setObjectName("last");
                last->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                layout->addWidget(last);
                layout->setSizeConstraint(QLayout::SetNoConstraint);
                group->resize(width, 60);
            };
            populate(original.contentLayout(), &original);
            populate(proposal.contentLayout(), &proposal);
            original.move(0, 0);
            proposal.move(350, 0);
            owner.show();
            original.show();
            proposal.show();
            QTest::qWait(20);
            if (variant == "remove")
            {
                delete original.contentLayout()->takeAt(1);
                delete proposal.contentLayout()->takeAt(1);
            }
            if (variant == "hidden")
            {
                original.findChild<QWidget *>("first")->hide();
                proposal.findChild<QWidget *>("first")->hide();
            }
            if (variant == "gap")
            {
                original.setSpacing(13);
                proposal.setSpacing(13);
            }
            original.contentLayout()->activate();
            proposal.contentLayout()->activate();
            QTest::qWait(20);
            bool passed = original.sizeHint() == proposal.sizeHint() &&
                          original.contentLayout()->count() == proposal.contentLayout()->count();
            QJsonArray geometry;
            for (const QString &name : {QString("first"), QString("middle"), QString("last")})
            {
                auto *first  = original.findChild<QWidget *>(name);
                auto *second = proposal.findChild<QWidget *>(name);
                if (!first && !second)
                    continue;
                const bool equal = first && second && first->geometry() == second->geometry();
                passed &= equal;
                geometry.append(QJsonObject{{"child", name},
                                            {"matched", equal},
                                            {"beforeX", first ? first->x() : 0},
                                            {"afterX", second ? second->x() : 0},
                                            {"beforeY", first ? first->y() : 0},
                                            {"afterY", second ? second->y() : 0},
                                            {"beforeWidth", first ? first->width() : 0},
                                            {"afterWidth", second ? second->width() : 0}});
            }
            failures += !passed;
            checks.append(QJsonObject{{"case", variant + '-' + QString::number(width)},
                                      {"passed", passed},
                                      {"beforeHintWidth", original.sizeHint().width()},
                                      {"afterHintWidth", proposal.sizeHint().width()},
                                      {"beforeHintHeight", original.sizeHint().height()},
                                      {"afterHintHeight", proposal.sizeHint().height()},
                                      {"children", geometry}});
        }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"total", checks.size()},
                                           {"failures", failures},
                                           {"checks", checks}})
                     .toJson());
    return failures ? 1 : 0;
}
