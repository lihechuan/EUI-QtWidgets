#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPointer>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ESplitter.h"
#include "ESplitterPanel.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    Block(QSize hint, QWidget *parent) : QWidget(parent), m_hint(hint) {}

    QSize sizeHint() const override { return m_hint; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }

private:
    QSize m_hint;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("splitter_parity imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QStringList variants{
        "normal",       "fixed",         "fill-min",       "overflow-min",  "all-max",         "collapse-api",
        "hidden-last",  "dynamic-show",  "negative-size",  "zero-size",     "vertical",        "first-size",
        "all-sizes",    "percent",       "minimum",        "maximum",       "min-percent",     "max-percent",
        "hidden",       "empty",         "single",         "zero-width",    "zero-height",     "small",
        "handle-small", "handle-large",  "collapse-first", "collapse-last", "restore-first",   "collapse-disabled",
        "dynamic-size", "dynamic-min",   "dynamic-max",    "dynamic-width", "dynamic-percent", "dynamic-orientation",
        "dynamic-hide", "dynamic-remove"};
    QJsonArray samples;
    int failures = 0;
    for (const auto &variant : variants)
    {
        if (argc > 3 && !variant.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        const bool vertical    = variant == "vertical";
        const bool collapsible = variant.startsWith("collapse-") || variant == "restore-first";
        const int width        = variant == "zero-width" ? 0 : variant == "small" ? 80 : 300;
        const int height       = variant == "zero-height" ? 0 : 180;
        const int handle       = variant == "handle-small" ? 2 : variant == "handle-large" ? 12 : 6;
        const int count        = variant == "empty" ? 0 : variant == "single" ? 1 : 3;
        QString children;
        const QStringList names{"one", "two", "three"};
        QList<QVariant> sizes, minima, maxima;
        for (int i = 0; i < count; ++i)
        {
            QVariant size    = variant == "all-sizes"              ? QVariant(80 + i * 10)
                               : i == 0 && variant == "first-size" ? QVariant(80)
                               : i == 0 && (variant == "percent" || variant == "dynamic-percent") ? QVariant("50%")
                                                                                                  : QVariant();
            QVariant minimum = i == 0 && variant == "minimum"       ? QVariant(100)
                               : i == 0 && variant == "min-percent" ? QVariant("40%")
                                                                    : QVariant(0);
            QVariant maximum = i == 0 && variant == "maximum"       ? QVariant(25)
                               : i == 0 && variant == "max-percent" ? QVariant("5%")
                                                                    : QVariant();
            if (variant == "fill-min" && i == 2)
                minimum = 250;
            if (variant == "overflow-min")
                minimum = 150;
            if (variant == "all-max")
                maximum = 30;
            if (variant == "negative-size" && i == 0)
                size = -10;
            if (variant == "zero-size" && i == 0)
                size = 0;
            sizes.append(size);
            minima.append(minimum);
            maxima.append(maximum);
            const auto qml = [](const QVariant &value, const QString &fallback)
            {
                return !value.isValid()                         ? fallback
                       : value.userType() == QMetaType::QString ? "'" + value.toString() + "'"
                                                                : value.toString();
            };
            children +=
                QString("ESplitterPanel{id:%1;objectName:'%1';implicitWidth:%2;implicitHeight:%3;size:%4;min:%5;max:%6;"
                        "visible:%7;collapsible:%8;resizable:%9;Rectangle{anchors.fill:parent;}}")
                    .arg(names[i])
                    .arg(40 + i * 10)
                    .arg(20 + i * 12)
                    .arg(qml(size, "undefined"),
                         qml(minimum, "0"),
                         qml(maximum, "Infinity"),
                         (variant == "hidden" && i == 1 || variant == "hidden-last" && i == 2 ||
                          variant == "dynamic-show" && i == 1)
                             ? "false"
                             : "true",
                         collapsible && variant != "collapse-disabled" ? "true" : "false",
                         variant == "fixed" && i == 0 ? "false" : "true");
        }
        QString commands;
        if (variant == "collapse-first" || variant == "restore-first" || variant == "collapse-disabled")
            commands = "one.setCollapsed(true)";
        if (variant == "collapse-last")
            commands = "three.setCollapsed(true)";
        if (variant == "dynamic-size")
            commands = "one.size=100";
        if (variant == "dynamic-min")
            commands = "one.min=100";
        if (variant == "dynamic-max")
            commands = "one.max=20";
        if (variant == "dynamic-width" || variant == "dynamic-percent")
            commands = "split.width=420";
        if (variant == "dynamic-orientation")
            commands = "split.layout='vertical'";
        if (variant == "dynamic-show")
            commands = "two.visible=true";
        if (variant == "collapse-api")
            commands = "split.collapsePanel(0,true,'end')";
        if (variant == "dynamic-hide")
            commands = "two.visible=false";
        if (variant == "dynamic-remove")
            commands = "two.destroy()";
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:480;height:280;function mutate(){%1}\n"
                    "function "
                    "restore(){one.setCollapsed(false)}\nESplitter{id:split;objectName:'tested';width:%2;height:%3;"
                    "layout:'%4';handleSize:%5;%6}}")
                .arg(commands)
                .arg(width)
                .arg(height)
                .arg(vertical ? "vertical" : "horizontal")
                .arg(handle)
                .arg(children)
                .toUtf8(),
            QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(480, 280);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("tested");
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(480, 280);
        EUI::ESplitter splitter(&owner);
        splitter.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
        splitter.setHandleWidth(handle);
        QList<QPointer<EUI::ESplitterPanel>> panels;
        for (int i = 0; i < count; ++i)
        {
            auto *panel = new EUI::ESplitterPanel(&splitter);
            panel->addWidget(new Block(QSize(40 + i * 10, 20 + i * 12), panel));
            splitter.addWidget(panel);
            panel->setPanelSize(sizes[i]);
            panel->setMinimumExtent(minima[i]);
            panel->setMaximumExtent(maxima[i]);
            panel->setCollapsible(collapsible && variant != "collapse-disabled");
            panel->setResizable(!(variant == "fixed" && i == 0));
            if (variant == "hidden" && i == 1 || variant == "hidden-last" && i == 2 ||
                variant == "dynamic-show" && i == 1)
                panel->hide();
            panels.append(panel);
        }
        splitter.setGeometry(0, 0, width, height);
        owner.show();
        splitter.show();
        QTest::qWait(30);
        if (!commands.isEmpty())
        {
            QMetaObject::invokeMethod(root, "mutate");
            if (variant == "collapse-first" || variant == "restore-first" || variant == "collapse-disabled")
                panels[0]->setCollapsed(true);
            if (variant == "collapse-last")
                panels[2]->setCollapsed(true);
            if (variant == "dynamic-size")
                panels[0]->setPanelSize(100);
            if (variant == "dynamic-min")
                panels[0]->setMinimumExtent(100);
            if (variant == "dynamic-max")
                panels[0]->setMaximumExtent(20);
            if (variant == "dynamic-width" || variant == "dynamic-percent")
                splitter.resize(420, splitter.height());
            if (variant == "dynamic-orientation")
                splitter.setOrientation(Qt::Vertical);
            if (variant == "dynamic-show")
                panels[1]->show();
            if (variant == "collapse-api")
                splitter.collapsePanel(0, true, QStringLiteral("end"));
            if (variant == "dynamic-hide")
                panels[1]->hide();
            if (variant == "dynamic-remove")
                delete panels[1].data();
            QTest::qWait(30);
            if (variant == "restore-first")
            {
                QMetaObject::invokeMethod(root, "restore");
                panels[0]->setCollapsed(false);
                QTest::qWait(30);
            }
        }
        bool matched = true;
        QJsonArray geometry;
        for (int i = 0; i < count; ++i)
        {
            auto *item               = root->findChild<QQuickItem *>(names[i]);
            const auto actual        = panels[i];
            const bool visible       = item && item->isVisible();
            const bool actualVisible = actual && actual->isVisibleTo(&splitter);
            const auto r             = actual ? actual->geometry() : QRect();
            bool same                = visible == actualVisible;
            if (visible && actualVisible)
                same =
                    same &&
                    r == QRect(qRound(item->x()), qRound(item->y()), qRound(item->width()), qRound(item->height())) &&
                    item->property("collapsed").toBool() == actual->collapsed();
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
        failures += !matched;
        samples.append(QJsonObject{{"case", variant},
                                   {"matched", matched},
                                   {"children", geometry},
                                   {"referenceWidth", reference->width()},
                                   {"widgetsWidth", splitter.width()},
                                   {"referenceHeight", reference->height()},
                                   {"widgetsHeight", splitter.height()}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write splitter report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
