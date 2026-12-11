#include <QTest>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "controls/data/EEChartsBridge.h"

class EChartsClearTest : public QObject
{
    Q_OBJECT

private slots:
    void beforeReady();
    void afterRenderError();
    void withPendingRenderer();
    void whileInvalidOptionIsInFlight();
};

void EChartsClearTest::beforeReady()
{
    EUI::EEChartsBridge bridge;
    QSignalSpy renders(&bridge, &EUI::EEChartsBridge::renderRequested);
    bridge.setOption({{"title", QVariantMap{{"text", "original"}}}});
    bridge.attach();
    bridge.clear();

    QTRY_COMPARE(renders.count(), 1);
    const auto packet = QJsonDocument::fromJson(renders.first().first().toByteArray()).object();
    QVERIFY(packet.value("applyOption").toBool());
    QVERIFY(packet.value("option").toObject().isEmpty());
}

void EChartsClearTest::afterRenderError()
{
    EUI::EEChartsBridge bridge;
    QSignalSpy renders(&bridge, &EUI::EEChartsBridge::renderRequested);
    bridge.attach();
    QTRY_COMPARE(renders.count(), 1);
    bridge.report("error", "invalid chart option");
    bridge.clear();

    QVERIFY(!bridge.ready());
    QTRY_COMPARE(renders.count(), 2);
    const auto packet = QJsonDocument::fromJson(renders.last().first().toByteArray()).object();
    QVERIFY(packet.value("applyOption").toBool());
    QVERIFY(packet.value("option").toObject().isEmpty());
    bridge.report("ready", "{}");
    QVERIFY(bridge.ready());
    QVERIFY(bridge.errorString().isEmpty());
}

void EChartsClearTest::withPendingRenderer()
{
    EUI::EEChartsBridge bridge;
    QSignalSpy renders(&bridge, &EUI::EEChartsBridge::renderRequested);
    bridge.attach();
    QTRY_COMPARE(renders.count(), 1);
    bridge.report("ready", "{}");
    bridge.setRenderer("svg");
    bridge.clear();

    QTRY_COMPARE(renders.count(), 2);
    const auto packet = QJsonDocument::fromJson(renders.last().first().toByteArray()).object();
    QCOMPARE(packet.value("renderer").toString(), QString("svg"));
    QVERIFY(packet.value("applyOption").toBool());
    QVERIFY(packet.value("option").toObject().isEmpty());
}

void EChartsClearTest::whileInvalidOptionIsInFlight()
{
    EUI::EEChartsBridge bridge;
    QSignalSpy renders(&bridge, &EUI::EEChartsBridge::renderRequested);
    bridge.attach();
    QTRY_COMPARE(renders.count(), 1);
    bridge.report("ready", "{}");
    bridge.setOption({{"series", QVariantList{QVariantMap{{"type", "line"}}}}});
    QTRY_COMPARE(renders.count(), 2);
    bridge.clear();
    bridge.report("error", "missing axis");

    QCOMPARE(renders.count(), 3);
    const auto packet = QJsonDocument::fromJson(renders.last().first().toByteArray()).object();
    QVERIFY(packet.value("applyOption").toBool());
    QVERIFY(packet.value("option").toObject().isEmpty());
    bridge.report("ready", "{}");
    QVERIFY(bridge.ready());
    QVERIFY(bridge.errorString().isEmpty());
}

QTEST_MAIN(EChartsClearTest)
#include "echarts-clear.moc"
