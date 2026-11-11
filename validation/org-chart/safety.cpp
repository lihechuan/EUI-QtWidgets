#include <QDir>
#include <QFile>
#include <QTest>
#include <QEvent>
#include <QScrollBar>
#include <QJsonObject>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QVariantAnimation>
#include <QDynamicPropertyChangeEvent>

#include "EOrgChart.h"
#include "style/ETheme.h"

class CallbackFilter : public QObject
{
protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        QPointer<QObject> guard(watched);
        if (event->type() == QEvent::DynamicPropertyChange &&
            static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "orgChartScrollY")
            callback();
        return guard.isNull();
    }

public:
    std::function<void()> callback;
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("org_chart_safety mode report");
    const QString mode             = QString::fromLocal8Bit(argv[1]);
    QPointer<EUI::EOrgChart> chart = new EUI::EOrgChart;
    const QVariantMap replacement{{"key", "replacement"}, {"label", "Replacement"}};
    const QVariantMap model{{"key", "root"},
                            {"label", "Root"},
                            {"children", QVariantList{QVariantMap{{"key", "child"}, {"label", "Child"}}}}};
    chart->setModel(model);
    bool fired  = false;
    bool passed = false;
    if (mode == "factory-delete" || mode == "factory-reenter" || mode == "factory-throw")
    {
        chart->setNodeFactory(
            [&](const QVariantMap &, bool, QWidget *) -> QWidget *
            {
                if (!fired)
                {
                    fired = true;
                    if (mode == "factory-delete")
                        delete chart.data();
                    else if (mode == "factory-reenter")
                        chart->setModel(replacement);
                    else
                        throw 1;
                }
                return nullptr;
            });
        passed =
            fired && (mode == "factory-delete" ? chart.isNull()
                      : mode == "factory-reenter"
                          ? chart->chartLayout().value("nodes").toList().size() == 1 &&
                                chart->chartLayout().value("nodes").toList()[0].toMap().value("key") == "replacement" &&
                                chart->findChildren<QWidget *>("orgChartNode").size() >= 1
                          : chart->chartLayout().value("nodes").toList().size() == 2);
    }
    else if (mode == "click-delete")
    {
        QObject::connect(chart,
                         &EUI::EOrgChart::nodeClicked,
                         [&]
                         {
                             fired = true;
                             delete chart.data();
                         });
        chart->select("root");
        passed = fired && chart.isNull();
    }
    else if (mode == "click-reenter")
    {
        QObject::connect(chart, &EUI::EOrgChart::nodeClicked, [&] { chart->setSelectedKeys({"child"}); });
        QObject::connect(chart,
                         &EUI::EOrgChart::selectionChanged,
                         [&](const QVariantList &keys)
                         {
                             fired  = true;
                             passed = keys == QVariantList{"child"};
                         });
        chart->select("root");
        passed = fired && passed;
    }
    else if (mode == "model-delete")
    {
        QObject::connect(chart,
                         &EUI::ETree::nodesChanged,
                         [&]
                         {
                             fired = true;
                             delete chart.data();
                         });
        chart->setModel(replacement);
        passed = fired && chart.isNull();
    }
    else if (mode == "selection-delete" || mode == "toggle-delete")
    {
        chart->setNodeFactory(
            [&](const QVariantMap &, bool, QWidget *) -> QWidget *
            {
                if (fired)
                    delete chart.data();
                return nullptr;
            });
        fired = true;
        if (mode == "selection-delete")
            chart->setSelectedKeys({"child"});
        else
            chart->toggle("root");
        passed = chart.isNull();
    }
    else if (mode == "handle-delete" || mode == "handle-owner-delete" || mode == "handle-repeat")
    {
        QVariantMap deep = model;
        for (int index = 0; index < 8; ++index)
            deep = QVariantMap{{"key", index}, {"label", "Deep"}, {"children", QVariantList{deep}}};
        chart->setModel(deep);
        chart->resize(240, 100);
        chart->setAttribute(Qt::WA_DontShowOnScreen);
        chart->show();
        QApplication::processEvents();
        QPointer<QScrollBar> handle;
        for (auto *bar : chart->findChildren<QScrollBar *>())
            if (bar->isVisible() && bar->orientation() == Qt::Vertical && bar->parentWidget() == chart->viewport())
                handle = bar;
        if (!handle)
            qFatal("Missing actual vertical scroll handle");
        CallbackFilter filter;
        filter.callback = [&]
        {
            if (fired)
                return;
            fired = true;
            if (mode == "handle-delete")
                delete handle.data();
            else
                delete chart.data();
        };
        if (mode == "handle-repeat")
        {
            QTest::mousePress(handle, Qt::LeftButton, Qt::NoModifier, QPoint(8, 8));
            const QPointF point(8, 63);
            const auto move = [&]
            {
                QMouseEvent event(QEvent::MouseMove,
                                  point,
                                  point,
                                  handle->mapToGlobal(point.toPoint()),
                                  Qt::NoButton,
                                  Qt::LeftButton,
                                  Qt::NoModifier);
                QApplication::sendEvent(handle, &event);
            };
            move();
            const qreal value = handle->property("euiScrollHandlePosition").toReal();
            chart->verticalScrollBar()->setValue(qRound(value) - 1);
            const bool cleared = !chart->property("orgChartScrollY").isValid();
            move();
            passed = cleared && qAbs(value - qRound(value)) > 1e-6 &&
                     chart->property("orgChartScrollY").toReal() == value &&
                     chart->verticalScrollBar()->value() == qRound(value);
            QTest::mouseRelease(handle, Qt::LeftButton, Qt::NoModifier, point.toPoint());
        }
        else
        {
            chart->installEventFilter(&filter);
            QTest::mousePress(handle, Qt::LeftButton, Qt::NoModifier, QPoint(8, 8));
            passed = fired && handle.isNull() && (mode == "handle-delete" ? !chart.isNull() : chart.isNull());
        }
    }
    else if (mode.startsWith("wheel-"))
    {
        QVariantMap deep = model;
        for (int index = 0; index < 8; ++index)
            deep = QVariantMap{{"key", index}, {"label", "Deep"}, {"children", QVariantList{deep}}};
        chart->setModel(deep);
        chart->resize(240, 100);
        chart->setAttribute(Qt::WA_DontShowOnScreen);
        chart->show();
        QApplication::processEvents();
        CallbackFilter filter;
        if (mode == "wheel-delete" || mode == "wheel-frame-delete" || mode == "wheel-reenter")
        {
            filter.callback = [&]
            {
                if (fired || mode == "wheel-frame-delete" && chart->property("orgChartScrollY").toReal() == 0)
                    return;
                fired = true;
                if (mode == "wheel-delete" || mode == "wheel-frame-delete")
                    delete chart.data();
                else
                    chart->setModel(replacement);
            };
            chart->installEventFilter(&filter);
        }
        QPointer<QWidget> otherBar;
        if (mode.startsWith("wheel-opacity"))
        {
            QVariantAnimation *opacity = nullptr;
            for (auto *clock : chart->findChildren<QVariantAnimation *>("euiScrollHandleOpacity"))
                if (auto *bar = qobject_cast<QWidget *>(clock->parent()))
                {
                    if (bar->isVisible())
                        opacity = clock;
                    else
                        otherBar = bar;
                }
            if (!opacity || !otherBar)
                qFatal("Missing actual opacity animation or second handle");
            const auto destroy = [&]
            {
                if (fired)
                    return;
                fired = true;
                if (mode.endsWith("owner"))
                    delete chart.data();
                else
                    delete otherBar.data();
            };
            if (mode.contains("state"))
                QObject::connect(opacity,
                                 &QVariantAnimation::stateChanged,
                                 [&, destroy](QAbstractAnimation::State state)
                                 {
                                     if (state == QAbstractAnimation::Running)
                                         destroy();
                                 });
            else
                QObject::connect(
                    opacity, &QVariantAnimation::valueChanged, [&, destroy](const QVariant &) { destroy(); });
        }
        const QPointF point(20, 20);
        QWheelEvent wheel(
            point, point, QPoint(), QPoint(0, -120), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QApplication::sendEvent(chart->viewport(), &wheel);
        if (mode.startsWith("wheel-opacity"))
            passed = fired && (mode.endsWith("owner") ? chart.isNull() : otherBar.isNull());
        else if (mode == "wheel-frame-delete")
        {
            chart->findChild<QAbstractAnimation *>("orgChartVerticalInertia")->setCurrentTime(64);
            passed = fired && chart.isNull();
        }
        else if (mode == "wheel-delete")
            passed = fired && chart.isNull();
        else if (mode == "wheel-reenter")
            passed = fired && chart && chart->chartLayout().value("nodes").toList().size() == 1 &&
                     chart->chartLayout().value("nodes").toList().first().toMap().value("key") == "replacement";
        else
        {
            auto *clock = chart->findChild<QAbstractAnimation *>("orgChartVerticalInertia");
            clock->setCurrentTime(64);
            const auto position = chart->property("orgChartScrollY");
            chart->verticalScrollBar()->setValue(10);
            passed = position.toReal() > 0 && clock->state() == QAbstractAnimation::Stopped &&
                     !chart->property("orgChartScrollY").isValid();
        }
    }
    else
        qFatal("Unknown safety mode");
    delete chart.data();
    QFile report(QString::fromLocal8Bit(argv[2]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write safety report");
    report.write(QJsonDocument(QJsonObject{{"mode", mode}, {"passed", passed}}).toJson());
    return passed ? 0 : 1;
}
