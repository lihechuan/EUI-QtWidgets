#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QScopedPointer>

#include "ESpace.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    explicit Block(const QSize &size, QWidget *parent) : QWidget(parent), m_hint(size) {}

    QSize sizeHint() const override { return m_hint; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
    void setHint(const QSize &size)
    {
        m_hint = size;
        updateGeometry();
    }

private:
    QSize m_hint;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("space_parity imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList variants{"normal",
                               "wrap",
                               "nowrap",
                               "vertical",
                               "vertical-wrap",
                               "vertical-nowrap",
                               "top",
                               "end",
                               "stretch",
                               "vertical-center",
                               "vertical-end",
                               "vertical-stretch",
                               "asym-gap",
                               "fill-half",
                               "fill-full",
                               "fill-zero",
                               "hidden",
                               "zero",
                               "spacer",
                               "dynamic-width",
                               "dynamic-gap",
                               "dynamic-child",
                               "dynamic-hide",
                               "dynamic-remove",
                               "dynamic-fill",
                               "dynamic-stretch",
                               "dynamic-direction",
                               "empty",
                               "single",
                               "default-vertical",
                               "default-horizontal",
                               "wrap-boundary",
                               "zero-width",
                               "zero-height",
                               "negative-gap",
                               "fill-negative",
                               "fill-overflow"};
    for (bool dark : {false, true})
        for (const auto &variant : variants)
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const bool vertical      = variant.startsWith("vertical") || variant == "default-vertical";
            const bool wrap          = variant != "nowrap" && variant != "vertical-nowrap";
            const int width          = variant == "zero-width"                                                  ? 0
                                       : variant == "wrap-boundary"                                             ? 112
                                       : variant == "wrap" || variant == "nowrap" || variant.startsWith("fill") ? 110
                                                                                                                : 220;
            const int explicitHeight = variant == "zero-height"                                     ? 0
                                       : variant == "vertical-wrap" || variant == "vertical-nowrap" ? 65
                                                                                                    : -1;
            const QSize gap          = variant == "asym-gap"       ? QSize(7, 17)
                                       : variant == "negative-gap" ? QSize(-5, -7)
                                                                   : QSize(12, 12);
            const bool fill          = variant.startsWith("fill") || variant == "dynamic-fill";
            const int ratio          = variant == "fill-full"       ? 100
                                       : variant == "fill-zero"     ? 0
                                       : variant == "fill-negative" ? -10
                                       : variant == "fill-overflow" ? 140
                                                                    : 50;
            const bool stretch       = variant.endsWith("stretch");
            const bool end           = variant == "end" || variant == "vertical-end";
            const bool top           = variant == "top";
            const QString align      = stretch ? "stretch" : end ? "end" : top ? "start" : "center";
            const QList<QSize> hints{QSize(variant == "zero" ? 0 : 40, 20), QSize(60, 32), QSize(50, 44)};
            QString commands;
            if (variant == "dynamic-width")
                commands = "space.width=110;";
            if (variant == "dynamic-gap")
                commands = "space.size=[3,19];";
            if (variant == "dynamic-child")
                commands = "one.width=90;one.height=48;";
            if (variant == "dynamic-hide")
                commands = "two.visible=false;";
            if (variant == "dynamic-remove")
                commands = "two.destroy();";
            if (variant == "dynamic-fill")
                commands = "space.fill=false;";
            if (variant == "dynamic-stretch")
                commands = "space.alignment='center';";
            if (variant == "dynamic-direction")
                commands = "space.direction=Qt.Vertical;";
            EUI::ETheme::instance()->setDark(dark);
            QQmlEngine engine;
            engine.addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(&engine);
            QString children;
            const QStringList names{"one", "two", "three"};
            for (int i = 0; i < 3; ++i)
                children +=
                    QString("Rectangle{id:%1;objectName:'%1';width:%2;height:%3;visible:%4;}")
                        .arg(names[i])
                        .arg(hints[i].width())
                        .arg(hints[i].height())
                        .arg(variant == "empty" || (variant == "hidden" && i == 1) || (variant == "single" && i != 0)
                                 ? "false"
                                 : "true");
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:360;height:280;"
                                      "function mutate(){%1}\nESpace{id:space;objectName:'tested';width:%2;"
                                      "height:%3;direction:%4;wrap:%5;size:[%6,%7];alignment:'%8';fill:%9;fillRatio:%"
                                      "10;spacer:'%11';%12}}")
                                  .arg(commands)
                                  .arg(width)
                                  .arg(explicitHeight >= 0 ? QString::number(explicitHeight) : "implicitHeight")
                                  .arg(vertical ? "Qt.Vertical" : "Qt.Horizontal")
                                  .arg(wrap ? "true" : "false")
                                  .arg(gap.width())
                                  .arg(gap.height())
                                  .arg(align, fill ? "true" : "false")
                                  .arg(ratio)
                                  .arg(variant == "spacer" ? "|" : "", children)
                                  .toUtf8(),
                              QUrl());
            QScopedPointer<QObject> root(component.create());
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QQuickItem *>("tested");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(360, 280);
            EUI::ESpace space(&owner);
            space.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
            space.setWrap(wrap);
            space.setSize(gap);
            space.setFill(fill);
            space.setFillRatio(ratio);
            if (!variant.startsWith("default-"))
                space.setAlignment(stretch    ? Qt::Alignment()
                                   : vertical ? end ? Qt::AlignRight : Qt::AlignHCenter
                                   : end      ? Qt::AlignBottom
                                   : top      ? Qt::AlignTop
                                              : Qt::AlignCenter);
            if (variant == "spacer")
                space.setSpacer("|");
            QList<QPointer<Block>> blocks;
            for (int i = 0; i < 3; ++i)
            {
                auto *block = new Block(hints[i], &space);
                space.addWidget(block);
                blocks.append(block);
                if (variant == "empty" || (variant == "hidden" && i == 1) || (variant == "single" && i != 0))
                    block->hide();
            }
            space.resize(width, explicitHeight >= 0 ? explicitHeight : 150);
            owner.show();
            space.show();
            QTest::qWait(10);
            auto resizeHeight = [&]
            {
                if (explicitHeight < 0)
                {
                    const int height = space.contentLayout()->heightForWidth(space.width());
                    space.resize(space.width(), height < 0 ? space.contentLayout()->sizeHint().height() : height);
                }
                space.contentLayout()->activate();
            };
            resizeHeight();
            QTest::qWait(10);
            if (!commands.isEmpty())
            {
                QMetaObject::invokeMethod(root.data(), "mutate");
                if (variant == "dynamic-width")
                    space.resize(110, space.height());
                if (variant == "dynamic-gap")
                    space.setSize(QSize(3, 19));
                if (variant == "dynamic-child")
                    blocks[0]->setHint(QSize(90, 48));
                if (variant == "dynamic-hide")
                    blocks[1]->hide();
                if (variant == "dynamic-remove")
                    delete blocks[1].data();
                if (variant == "dynamic-fill")
                    space.setFill(false);
                if (variant == "dynamic-stretch")
                    space.setAlignment(Qt::AlignCenter);
                if (variant == "dynamic-direction")
                    space.setOrientation(Qt::Vertical);
                QTest::qWait(10);
                resizeHeight();
                QTest::qWait(10);
            }
            bool matched = qAbs(reference->height() - space.height()) <= .5;
            QJsonArray geometry;
            for (int i = 0; i < 3; ++i)
            {
                auto *item               = root->findChild<QQuickItem *>(names[i]);
                const auto block         = blocks[i];
                const bool visible       = item && item->isVisible();
                const bool actualVisible = block && block->isVisibleTo(&space);
                bool same                = visible == actualVisible;
                if (visible && actualVisible)
                    same = same && qAbs(item->x() - block->x()) <= .5 && qAbs(item->y() - block->y()) <= .5 &&
                           qAbs(item->width() - block->width()) <= .5 && qAbs(item->height() - block->height()) <= .5;
                matched = matched && same;
                geometry.append(QJsonObject{{"child", names[i]},
                                            {"matched", same},
                                            {"referenceVisible", visible},
                                            {"widgetsVisible", actualVisible},
                                            {"referenceX", item ? item->x() : -1},
                                            {"referenceY", item ? item->y() : -1},
                                            {"referenceWidth", item ? item->width() : -1},
                                            {"referenceHeight", item ? item->height() : -1},
                                            {"widgetsX", block ? block->x() : -1},
                                            {"widgetsY", block ? block->y() : -1},
                                            {"widgetsWidth", block ? block->width() : -1},
                                            {"widgetsHeight", block ? block->height() : -1}});
            }
            const auto hint    = space.sizeHint();
            const bool natural = qAbs(reference->implicitWidth() - hint.width()) <= .5 &&
                                 qAbs(reference->implicitHeight() - hint.height()) <= .5;
            const bool rawRatio = qAbs(reference->property("fillRatio").toDouble() - space.fillRatio()) <= 1e-9;
            matched             = matched && natural && rawRatio;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"natural", natural},
                                       {"rawRatioMatched", rawRatio},
                                       {"referenceRatio", reference->property("fillRatio").toDouble()},
                                       {"widgetsRatio", space.fillRatio()},
                                       {"referenceHeight", reference->height()},
                                       {"widgetsHeight", space.height()},
                                       {"referenceHintWidth", reference->implicitWidth()},
                                       {"referenceHintHeight", reference->implicitHeight()},
                                       {"widgetsHintWidth", hint.width()},
                                       {"widgetsHintHeight", hint.height()},
                                       {"children", geometry}});
        }
    for (bool vertical : {false, true})
        for (bool spacer : {false, true})
        {
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(420, 200);
            EUI::ESpace space(&owner);
            QWidget reference(&owner);
            auto *layout = new QBoxLayout(vertical ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight, &reference);
            layout->setContentsMargins(0, 0, 0, 0);
            layout->setSpacing(12);
            space.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
            QList<Block *> actual;
            QList<Block *> expected;
            for (int i = 0; i < 2; ++i)
            {
                actual.append(new Block(QSize(40 + i * 20, 20 + i * 12), &space));
                expected.append(new Block(QSize(40 + i * 20, 20 + i * 12), &reference));
                space.addWidget(actual.last(), spacer ? 0 : i + 1);
                layout->addWidget(expected.last(), spacer ? 0 : i + 1);
                if (i == 0 && spacer)
                {
                    space.contentLayout()->addSpacing(13);
                    layout->addSpacing(13);
                }
            }
            space.setGeometry(0, 0, 180, 160);
            reference.setGeometry(200, 0, 180, 160);
            owner.show();
            space.show();
            reference.show();
            QTest::qWait(10);
            space.contentLayout()->activate();
            layout->activate();
            bool matched = true;
            for (int i = 0; i < actual.size(); ++i)
                matched = matched && actual[i]->geometry() == expected[i]->geometry();
            failures += !matched;
            samples.append(
                QJsonObject{{"case", QString("native-box-%1-%2").arg(vertical).arg(spacer)}, {"matched", matched}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write space report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
