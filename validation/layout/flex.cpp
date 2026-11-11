#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPointer>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QJsonObject>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QScopedPointer>

#include "EFlex.h"
#include "EFlexItem.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    Block(const QSize &hint, QWidget *parent) : QWidget(parent), m_hint(hint) {}

    QSize sizeHint() const override { return m_hint; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
    void setHint(const QSize &hint)
    {
        m_hint = hint;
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
        qFatal("flex_parity imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    const QStringList variants{"normal",
                               "vertical",
                               "wrap",
                               "vertical-wrap",
                               "reverse",
                               "vertical-reverse",
                               "start",
                               "center",
                               "end",
                               "space-between",
                               "space-around",
                               "space-evenly",
                               "align-start",
                               "align-center",
                               "align-end",
                               "content-center",
                               "content-end",
                               "content-between",
                               "content-around",
                               "content-evenly",
                               "content-stretch",
                               "padding",
                               "asym-gap",
                               "negative-gap",
                               "empty",
                               "hidden",
                               "single",
                               "zero",
                               "grow",
                               "shrink",
                               "basis",
                               "min",
                               "max",
                               "weighted-grow",
                               "weighted-shrink",
                               "order",
                               "self",
                               "mixed",
                               "zero-width",
                               "zero-height",
                               "dynamic-width",
                               "dynamic-height",
                               "dynamic-gap",
                               "dynamic-hide",
                               "dynamic-show",
                               "dynamic-remove",
                               "dynamic-grow",
                               "dynamic-basis",
                               "dynamic-min",
                               "dynamic-max",
                               "dynamic-order",
                               "dynamic-self",
                               "dynamic-wrap",
                               "dynamic-reverse",
                               "dynamic-orientation",
                               "dynamic-align",
                               "dynamic-justify",
                               "dynamic-padding"};
    QJsonArray samples;
    int failures = 0;
    for (const auto &variant : variants)
    {
        if (argc > 3 && !variant.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        const bool vertical = variant.startsWith("vertical");
        const bool elastic  = variant == "grow" || variant == "shrink" || variant == "basis" || variant == "min" ||
                             variant == "max" || variant.startsWith("weighted-") || variant == "order" ||
                             variant == "self" || variant == "mixed" || variant == "dynamic-grow" ||
                             variant == "dynamic-basis" || variant == "dynamic-min" || variant == "dynamic-max" ||
                             variant == "dynamic-order" || variant == "dynamic-self";
        const bool wrap    = variant.contains("wrap") && variant != "dynamic-wrap" || variant.startsWith("content-");
        const bool reverse = variant.endsWith("reverse") && variant != "dynamic-reverse";
        const int width    = variant == "zero-width" ? 0
                             : variant == "wrap" || variant == "shrink" || variant == "min" ||
                                  variant == "weighted-shrink" || variant.startsWith("content-")
                                 ? 110
                                 : 240;
        const int height   = variant == "zero-height" ? 0 : variant == "vertical-wrap" ? 65 : 120;
        const int padding  = variant == "padding" ? 9 : 0;
        const QSize gap    = variant == "asym-gap"       ? QSize(7, 17)
                             : variant == "negative-gap" ? QSize(-7, -3)
                                                         : QSize(12, 12);
        const QString justify =
            variant == "center" || variant == "end" || variant.startsWith("space-") ? variant : "start";
        const QString align   = variant.startsWith("align-") ? variant.mid(6) : "stretch";
        const QString content = variant == "content-between"     ? "space-between"
                                : variant == "content-around"    ? "space-around"
                                : variant == "content-evenly"    ? "space-evenly"
                                : variant.startsWith("content-") ? variant.mid(8)
                                                                 : "start";
        const QList<QSize> hints{QSize(variant == "zero" ? 0 : 40, 20), QSize(60, 32), QSize(50, 44)};
        QString children;
        QList<bool> elastics;
        QList<qreal> growth;
        QList<qreal> basis;
        QList<qreal> minimum;
        QList<qreal> maximum;
        QList<qreal> shrink;
        const QStringList names{"one", "two", "three"};
        for (int i = 0; i < 3; ++i)
        {
            const bool useElastic = elastic && (variant != "mixed" || i != 1);
            elastics.append(useElastic);
            growth.append(
                variant == "grow" || variant == "max" || variant == "weighted-grow" || variant == "mixed" ? i + 1 : 0);
            basis.append(variant == "basis" ? (i + 1) * 30 : -1);
            minimum.append(variant == "min" && i == 0 ? 38 : 0);
            maximum.append(variant == "max" && i == 0 ? 45 : QWIDGETSIZE_MAX);
            shrink.append(variant == "weighted-shrink" ? i + 1 : 1);
            const bool hidden = variant == "empty" || variant == "hidden" && i == 1 || variant == "single" && i != 0 ||
                                variant == "dynamic-show" && i == 1;
            const auto item = QString("objectName:'%1';visible:%2;").arg(names[i], hidden ? "false" : "true");
            if (useElastic)
                children +=
                    QString(
                        "EFlexItem{id:%1;%2grow:%3;basis:%4;minSize:%5;maxSize:%6;shrink:%7;order:%8;alignSelf:'%9';"
                        "Rectangle{implicitWidth:%10;implicitHeight:%11;}}")
                        .arg(names[i], item)
                        .arg(growth[i])
                        .arg(basis[i])
                        .arg(minimum[i])
                        .arg(maximum[i])
                        .arg(shrink[i])
                        .arg(variant == "order" ? 2 - i : 0)
                        .arg(variant == "self" && i == 0 ? "end" : "auto")
                        .arg(hints[i].width())
                        .arg(hints[i].height());
            else
                children += QString("Rectangle{id:%1;%2width:%3;height:%4;implicitWidth:%3;implicitHeight:%4;}")
                                .arg(names[i], item)
                                .arg(hints[i].width())
                                .arg(hints[i].height());
        }
        QString commands;
        if (variant == "dynamic-width")
            commands = "flex.width=110";
        if (variant == "dynamic-height")
            commands = "one.height=65;one.implicitHeight=65";
        if (variant == "dynamic-gap")
            commands = "flex.gap=[3,19]";
        if (variant == "dynamic-hide")
            commands = "two.visible=false";
        if (variant == "dynamic-show")
            commands = "two.visible=true";
        if (variant == "dynamic-remove")
            commands = "two.destroy()";
        if (variant == "dynamic-grow")
            commands = "one.grow=1";
        if (variant == "dynamic-basis")
            commands = "one.basis=90";
        if (variant == "dynamic-min")
            commands = "one.minSize=90";
        if (variant == "dynamic-max")
            commands = "one.maxSize=10";
        if (variant == "dynamic-order")
            commands = "one.order=2";
        if (variant == "dynamic-self")
            commands = "one.alignSelf='center'";
        if (variant == "dynamic-wrap")
            commands = "flex.wrap=true;flex.width=110";
        if (variant == "dynamic-reverse")
            commands = "flex.reverse=true";
        if (variant == "dynamic-orientation")
            commands = "flex.orientation='vertical'";
        if (variant == "dynamic-align")
            commands = "flex.align='end'";
        if (variant == "dynamic-justify")
            commands = "flex.justify='space-evenly'";
        if (variant == "dynamic-padding")
            commands = "flex.padding=7";
        QQmlComponent component(&engine);
        component.setData(
            QString(
                "import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:300;function mutate(){%1}\n"
                "EFlex{id:flex;objectName:'tested';width:%2;height:%3;orientation:'%4';wrap:%5;reverse:%6;gap:[%7,%8];"
                "padding:%9;justify:'%10';align:'%11';alignContent:'%12';%13}}")
                .arg(commands)
                .arg(width)
                .arg(height)
                .arg(vertical ? "vertical" : "horizontal", wrap ? "true" : "false", reverse ? "true" : "false")
                .arg(gap.width())
                .arg(gap.height())
                .arg(padding)
                .arg(justify, align, content, children)
                .toUtf8(),
            QUrl());
        QScopedPointer<QObject> root(component.create());
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        auto *reference = root->findChild<QQuickItem *>("tested");
        QQuickWindow window;
        window.resize(400, 300);
        static_cast<QQuickItem *>(root.data())->setParentItem(window.contentItem());
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 300);
        EUI::EFlex flex(&owner);
        flex.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
        flex.setGap(gap);
        flex.setWrap(wrap);
        flex.setReverse(reverse);
        flex.setAlign(align);
        flex.setJustify(justify);
        flex.setAlignContent(content);
        flex.contentLayout()->setContentsMargins(padding, padding, padding, padding);
        QList<QPointer<QWidget>> widgets;
        QList<QPointer<Block>> blocks;
        for (int i = 0; i < 3; ++i)
        {
            auto *block   = new Block(hints[i], &flex);
            QWidget *item = block;
            if (elastics[i])
            {
                auto *elasticItem = new EUI::EFlexItem(&flex);
                elasticItem->addWidget(block);
                elasticItem->setGrow(growth[i]);
                elasticItem->setBasis(basis[i]);
                elasticItem->setMinSize(minimum[i]);
                elasticItem->setMaxSize(maximum[i]);
                elasticItem->setShrink(shrink[i]);
                elasticItem->setOrder(variant == "order" ? 2 - i : 0);
                elasticItem->setAlignSelf(variant == "self" && i == 0 ? "end" : "auto");
                item = elasticItem;
            }
            flex.addWidget(item);
            widgets.append(item);
            blocks.append(block);
            if (variant == "empty" || variant == "hidden" && i == 1 || variant == "single" && i != 0 ||
                variant == "dynamic-show" && i == 1)
                item->hide();
        }
        flex.resize(width, height);
        owner.show();
        flex.show();
        QTest::qWait(30);
        if (!commands.isEmpty())
        {
            QMetaObject::invokeMethod(root.data(), "mutate");
            if (variant == "dynamic-width")
                flex.resize(110, flex.height());
            if (variant == "dynamic-height")
                blocks[0]->setHint(QSize(40, 65));
            if (variant == "dynamic-gap")
                flex.setGap(QSize(3, 19));
            if (variant == "dynamic-hide")
                widgets[1]->hide();
            if (variant == "dynamic-show")
                widgets[1]->show();
            if (variant == "dynamic-remove")
                delete widgets[1].data();
            auto *first = qobject_cast<EUI::EFlexItem *>(widgets[0].data());
            if (variant == "dynamic-grow")
                first->setGrow(1);
            if (variant == "dynamic-basis")
                first->setBasis(90);
            if (variant == "dynamic-min")
                first->setMinSize(90);
            if (variant == "dynamic-max")
                first->setMaxSize(10);
            if (variant == "dynamic-order")
                first->setOrder(2);
            if (variant == "dynamic-self")
                first->setAlignSelf("center");
            if (variant == "dynamic-wrap")
            {
                flex.setWrap(true);
                flex.resize(110, flex.height());
            }
            if (variant == "dynamic-reverse")
                flex.setReverse(true);
            if (variant == "dynamic-orientation")
                flex.setOrientation(Qt::Vertical);
            if (variant == "dynamic-align")
                flex.setAlign("end");
            if (variant == "dynamic-justify")
                flex.setJustify("space-evenly");
            if (variant == "dynamic-padding")
                flex.contentLayout()->setContentsMargins(7, 7, 7, 7);
        }
        QTest::qWait(30);
        bool matched = true;
        QJsonArray geometry;
        for (int i = 0; i < 3; ++i)
        {
            auto *item               = root->findChild<QQuickItem *>(names[i]);
            const auto actual        = widgets[i];
            const bool visible       = item && item->isVisible();
            const bool actualVisible = actual && actual->isVisibleTo(&flex);
            bool same                = visible == actualVisible;
            const auto r             = actual ? actual->geometry() : QRect();
            const auto logical       = actual ? actual->property("euiLayoutRect").toRectF() : QRectF();
            if (visible && actualVisible)
                same =
                    same && qAbs(item->x() - logical.x()) < 1e-6 && qAbs(item->y() - logical.y()) < 1e-6 &&
                    qAbs(item->width() - logical.width()) < 1e-6 && qAbs(item->height() - logical.height()) < 1e-6 &&
                    r == QRect(
                             qRound(logical.x()), qRound(logical.y()), qCeil(logical.width()), qCeil(logical.height()));
            matched = matched && same;
            geometry.append(QJsonObject{{"child", names[i]},
                                        {"matched", same},
                                        {"referenceVisible", visible},
                                        {"widgetsVisible", actualVisible},
                                        {"referenceX", item ? item->x() : -1},
                                        {"referenceY", item ? item->y() : -1},
                                        {"referenceWidth", item ? item->width() : -1},
                                        {"referenceHeight", item ? item->height() : -1},
                                        {"widgetsX", r.x()},
                                        {"widgetsY", r.y()},
                                        {"widgetsWidth", r.width()},
                                        {"widgetsHeight", r.height()}});
        }
        const auto hint    = flex.sizeHint();
        const bool natural = hint == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
        const int heightForWidth = flex.contentLayout()->heightForWidth(flex.width());
        const bool heightMatched = heightForWidth == qRound(reference->implicitHeight());
        matched                  = matched && natural && heightMatched;
        failures += !matched;
        samples.append(QJsonObject{{"case", variant},
                                   {"matched", matched},
                                   {"natural", natural},
                                   {"heightForWidthMatched", heightMatched},
                                   {"heightForWidth", heightForWidth},
                                   {"children", geometry},
                                   {"referenceHintWidth", reference->implicitWidth()},
                                   {"referenceHintHeight", reference->implicitHeight()},
                                   {"widgetsHintWidth", hint.width()},
                                   {"widgetsHintHeight", hint.height()}});
        static_cast<QQuickItem *>(root.data())->setParentItem(nullptr);
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write flex report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
