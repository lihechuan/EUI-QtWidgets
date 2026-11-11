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

#include "ECol.h"
#include "ERow.h"
#include "style/ETheme.h"

class Column : public EUI::ECol
{
public:
    Column(int height, QWidget *parent) : ECol(parent), m_height(height) {}

    QSize sizeHint() const override { return QSize(40, m_height); }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
    void setHintHeight(int height)
    {
        m_height = height;
        updateGeometry();
    }

private:
    int m_height;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("row_parity imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    QJsonArray samples;
    int failures = 0;
    QStringList variants{"normal",
                         "content",
                         "content-change",
                         "dynamic-reparent",
                         "window-explicit",
                         "dynamic-viewport-reset",
                         "wrap",
                         "gutter",
                         "asym-gutter",
                         "negative-gutter",
                         "middle",
                         "bottom",
                         "center",
                         "end",
                         "space-between",
                         "space-around",
                         "space-evenly",
                         "single-between",
                         "offset",
                         "push-pull",
                         "zero-span",
                         "hidden",
                         "empty",
                         "zero-width",
                         "odd-width",
                         "dynamic-width",
                         "dynamic-gutter",
                         "dynamic-height",
                         "dynamic-hide",
                         "dynamic-show",
                         "dynamic-delete",
                         "dynamic-span",
                         "dynamic-zero",
                         "dynamic-window-width",
                         "dynamic-offset",
                         "dynamic-shift",
                         "dynamic-justify",
                         "dynamic-align",
                         "dynamic-responsive",
                         "dynamic-clear",
                         "window-viewport",
                         "window-resize"};
    for (int width : {0, 767, 768, 769, 991, 992, 993, 1199, 1200, 1201, 1919, 1920, 1921})
        variants.append(QString("responsive-%1").arg(width));
    for (const auto &variant : variants)
    {
        if (argc > 3 && !variant.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        const bool responsive = variant.startsWith("responsive-") || variant == "dynamic-responsive" ||
                                variant == "dynamic-clear" || variant.startsWith("window-") ||
                                variant == "dynamic-reparent" || variant == "dynamic-viewport-reset";
        const int width        = variant == "zero-width" ? 0 : variant == "odd-width" ? 221 : 300;
        const int hgap         = variant == "gutter"            ? 12
                                 : variant == "asym-gutter"     ? 7
                                 : variant == "negative-gutter" ? -4
                                                                : 0;
        const int vgap         = variant == "gutter"            ? 12
                                 : variant == "asym-gutter"     ? 19
                                 : variant == "negative-gutter" ? -3
                                                                : 0;
        const QString justify  = variant == "center" || variant == "end" || variant.startsWith("space-") ? variant
                                 : variant == "single-between" ? "space-between"
                                                               : "start";
        const QString align    = variant == "middle" ? "middle" : variant == "bottom" ? "bottom" : "top";
        const int viewport     = variant.startsWith("responsive-") ? variant.mid(11).toInt() : 767;
        const QList<int> spans = variant == "wrap" || variant == "asym-gutter" ? QList<int>{12, 12, 12}
                                 : variant == "zero-span"                      ? QList<int>{0, 8, 8}
                                                                               : QList<int>{4, 6, 8};
        const QStringList names{"one", "two", "three"};
        QString children;
        for (int i = 0; i < 3; ++i)
        {
            const bool hidden = variant == "empty" || (variant == "hidden" && i == 1) ||
                                (variant == "single-between" && i != 0) || (variant == "dynamic-show" && i == 1);
            children +=
                QString("ECol{id:%1;objectName:'%1';span:%2;height:%3;visible:%4;offset:%5;push:%6;pull:%7;%8}")
                    .arg(names[i])
                    .arg(spans[i])
                    .arg(20 + i * 12)
                    .arg(hidden ? "false" : "true")
                    .arg(variant == "offset" ? i + 1 : 0)
                    .arg(variant == "push-pull" ? i + 2 : 0)
                    .arg(variant == "push-pull" ? i : 0)
                    .arg(responsive ? "xs:({span:4,offset:1});sm:8;md:({push:2});lg:({span:12,pull:1});xl:({offset:0});"
                                    : "");
        }
        QString commands;
        if (variant == "dynamic-width")
            commands = "row.width=150";
        if (variant == "dynamic-gutter")
            commands = "row.gutter=[13,17]";
        if (variant == "dynamic-height")
            commands = "one.height=65";
        if (variant == "dynamic-hide")
            commands = "two.visible=false";
        if (variant == "dynamic-show")
            commands = "two.visible=true";
        if (variant == "dynamic-delete")
            commands = "two.destroy()";
        if (variant == "dynamic-span")
            commands = "one.span=20";
        if (variant == "dynamic-zero")
            commands = "one.span=0";
        if (variant == "dynamic-window-width")
            commands = "row.width=0";
        if (variant == "dynamic-offset")
            commands = "two.offset=14";
        if (variant == "dynamic-shift")
            commands = "one.push=3;one.pull=1";
        if (variant == "dynamic-justify")
            commands = "row.justify='space-evenly'";
        if (variant == "dynamic-align")
            commands = "row.align='middle'";
        if (variant == "dynamic-responsive")
            commands = "row.viewportWidth=1200";
        if (variant == "dynamic-clear")
            commands = "one.sm=null";
        const auto viewportBinding = (variant.startsWith("window-") || variant == "dynamic-reparent")
                                         ? QString()
                                         : QString("viewportWidth:%1;").arg(viewport);
        QQmlComponent component(&engine);
        component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:1000;height:300;"
                                  "function mutate(){%1}\nERow{id:row;objectName:'tested';width:%2;gutter:[%3,%4];"
                                  "justify:'%5';align:'%6';%7%8}}")
                              .arg(commands)
                              .arg(width)
                              .arg(hgap)
                              .arg(vgap)
                              .arg(justify, align, viewportBinding, children)
                              .toUtf8(),
                          QUrl());
        QScopedPointer<QObject> root(component.create());
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        QQuickWindow window;
        window.resize(1000, 300);
        static_cast<QQuickItem *>(root.data())->setParentItem(window.contentItem());
        auto *reference = root->findChild<QQuickItem *>("tested");
        if (variant == "window-explicit")
            reference->setProperty("viewportWidth", 767);
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(1000, 300);
        QWidget newOwner;
        QQuickWindow newWindow;
        EUI::ERow row(&owner);
        row.setGutter(hgap, vgap);
        row.setAlign(align == "middle" ? Qt::AlignVCenter : align == "bottom" ? Qt::AlignBottom : Qt::AlignTop);
        row.setJustify(justify);
        if (!variant.startsWith("window-") && variant != "dynamic-reparent")
            row.setViewportWidth(viewport);
        if (variant == "window-explicit")
            row.setViewportWidth(767);
        QList<QPointer<Column>> blocks;
        QList<QPointer<EUI::ECol>> actualColumns;
        for (int i = 0; i < 3; ++i)
        {
            auto *block = new Column(20 + i * 12, &row);
            block->setSpan(spans[i]);
            if (variant == "offset")
                block->setOffset(i + 1);
            if (variant == "push-pull")
            {
                block->setPush(i + 2);
                block->setPull(i);
            }
            if (responsive)
            {
                block->setResponsive(0, {{"span", 4}, {"offset", 1}});
                block->setResponsive(768, {{"span", 8}});
                block->setResponsive(992, {{"push", 2}});
                block->setResponsive(1200, {{"span", 12}, {"pull", 1}});
                block->setResponsive(1920, {{"offset", 0}});
            }
            EUI::ECol *column = block;
            if (variant == "content" || variant == "content-change")
            {
                column = new EUI::ECol(&row);
                column->setSpan(spans[i]);
                block->setParent(column);
                column->addWidget(block);
            }
            row.addWidget(column);
            actualColumns.append(column);
            blocks.append(block);
            if (variant == "empty" || (variant == "hidden" && i == 1) || (variant == "single-between" && i != 0) ||
                (variant == "dynamic-show" && i == 1))
                block->hide();
        }
        row.resize(width, 200);
        owner.show();
        row.show();
        QTest::qWait(10);
        row.layout()->activate();
        if (!commands.isEmpty())
        {
            QMetaObject::invokeMethod(root.data(), "mutate");
            if (variant == "dynamic-width")
                row.resize(150, row.height());
            if (variant == "dynamic-gutter")
                row.setGutter(13, 17);
            if (variant == "dynamic-height")
                blocks[0]->setHintHeight(65);
            if (variant == "dynamic-hide")
                blocks[1]->hide();
            if (variant == "dynamic-show")
                blocks[1]->show();
            if (variant == "dynamic-delete")
                delete blocks[1].data();
            if (variant == "dynamic-span")
                blocks[0]->setSpan(20);
            if (variant == "dynamic-zero")
                blocks[0]->setSpan(0);
            if (variant == "dynamic-window-width")
                row.resize(0, row.height());
            if (variant == "dynamic-offset")
                blocks[1]->setOffset(14);
            if (variant == "dynamic-shift")
            {
                blocks[0]->setPush(3);
                blocks[0]->setPull(1);
            }
            if (variant == "dynamic-justify")
                row.setJustify("space-evenly");
            if (variant == "dynamic-align")
                row.setAlign(Qt::AlignVCenter);
            if (variant == "dynamic-responsive")
                row.setViewportWidth(1200);
            if (variant == "dynamic-clear")
                blocks[0]->setResponsive(768, {});
        }
        if (variant == "content-change")
        {
            blocks[0]->setHintHeight(65);
            auto *item = root->findChild<QQuickItem *>("one");
            item->setHeight(65);
        }
        if (variant == "dynamic-viewport-reset")
        {
            reference->setProperty("viewportWidth", 1000);
            row.setViewportWidth(-1);
        }
        if (variant == "dynamic-reparent")
        {
            newOwner.setAttribute(Qt::WA_DontShowOnScreen);
            newOwner.resize(1300, 300);
            newWindow.resize(1300, 300);
            static_cast<QQuickItem *>(root.data())->setParentItem(newWindow.contentItem());
            row.setParent(&newOwner);
            newOwner.show();
            row.show();
        }
        if (variant == "window-resize")
        {
            owner.resize(1300, 300);
            window.resize(1300, 300);
        }
        QTest::qWait(10);
        const int height = row.layout()->heightForWidth(row.width());
        bool matched     = qAbs(reference->implicitHeight() - height) < 1e-6;
        QJsonArray geometry;
        for (int i = 0; i < 3; ++i)
        {
            auto *item               = root->findChild<QQuickItem *>(names[i]);
            const auto block         = actualColumns[i];
            const bool visible       = item && item->isVisible();
            const bool actualVisible = block && block->isVisibleTo(&row);
            const auto area          = block ? block->property("euiLayoutRect").toRectF() : QRectF();
            bool same                = visible == actualVisible;
            if (visible && actualVisible && item->width() > 0)
                same =
                    same && qAbs(item->x() - area.x()) < 1e-6 && qAbs(item->y() - area.y()) < 1e-6 &&
                    qAbs(item->width() - area.width()) < 1e-6 && qAbs(item->height() - area.height()) < 1e-6 &&
                    block->geometry() ==
                        QRect(qRound(area.x()), qRound(area.y()), qMax(0, qCeil(area.width())), qRound(area.height()));
            if (visible && actualVisible && item->width() <= 0)
                same = same && block->width() == 0;
            matched = matched && same;
            geometry.append(QJsonObject{{"child", names[i]},
                                        {"matched", same},
                                        {"referenceVisible", visible},
                                        {"widgetsVisible", actualVisible},
                                        {"referenceX", item ? item->x() : -1},
                                        {"referenceY", item ? item->y() : -1},
                                        {"referenceWidth", item ? item->width() : -1},
                                        {"referenceHeight", item ? item->height() : -1},
                                        {"widgetsX", area.x()},
                                        {"widgetsY", area.y()},
                                        {"widgetsWidth", area.width()},
                                        {"widgetsHeight", area.height()}});
        }
        failures += !matched;
        samples.append(QJsonObject{{"case", variant},
                                   {"matched", matched},
                                   {"referenceViewport", reference->property("viewportWidth").toDouble()},
                                   {"widgetsWindowWidth", row.window()->width()},
                                   {"referenceHeight", reference->implicitHeight()},
                                   {"widgetsHeight", height},
                                   {"children", geometry}});
        static_cast<QQuickItem *>(root.data())->setParentItem(nullptr);
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write row report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
