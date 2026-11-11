#include <QDir>
#include <QFile>
#include <QTest>
#include <limits>
#include <QPointer>
#include <QJsonArray>
#include <QJsonObject>
#include <QPushButton>
#include <QApplication>
#include <QJsonDocument>

#include "ESplitter.h"
#include "ESplitterPanel.h"

class PaintCounter : public QObject
{
protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        paints += event->type() == QEvent::Paint;
        return false;
    }

public:
    int paints = 0;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc < 2)
        qFatal("splitter_guards output-directory [case]");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, bool matched)
    {
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
    };
    QWidget owner;
    owner.resize(400, 280);
    if (argc > 2)
    {
        const QString mode = QString::fromLocal8Bit(argv[2]);
        auto *splitter     = new EUI::ESplitter(&owner);
        splitter->setGeometry(0, 0, 300, 180);
        auto *first  = new EUI::ESplitterPanel(splitter);
        auto *second = new EUI::ESplitterPanel(splitter);
        first->setPanelSize(80);
        second->setPanelSize(50);
        first->setCollapsible(true);
        owner.show();
        splitter->show();
        QTest::qWait(20);
        QPointer<EUI::ESplitter> guard(splitter);
        const QPoint press = splitter->pos() + splitter->handle(1)->geometry().center();
        if (mode == "delete-start")
        {
            QObject::connect(splitter, &EUI::ESplitter::resizeStart, [&] { delete splitter; });
            QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, press);
        }
        if (mode == "delete-size")
        {
            QObject::connect(first, &EUI::ESplitterPanel::sizeUpdated, [&] { delete splitter; });
            QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, press);
            if (guard)
                QTest::mouseMove(owner.windowHandle(), press + QPoint(20, 0));
        }
        if (mode == "delete-end")
        {
            QObject::connect(splitter, &EUI::ESplitter::resizeEnd, [&] { delete splitter; });
            QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, press);
            QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, press);
            for (int pass = 0; pass < 10 && guard; ++pass)
                QTest::qWait(10);
        }
        if (mode == "delete-collapse")
        {
            QObject::connect(splitter, &EUI::ESplitter::collapsed, [&] { delete splitter; });
            splitter->collapsePanel(0, true);
            for (int pass = 0; pass < 10 && guard; ++pass)
                QTest::qWait(10);
        }
        for (int pass = 0; pass < 10 && guard; ++pass)
            QTest::qWait(10);
        check(mode, !guard);
    }
    else
    {
        EUI::ESplitter splitter(&owner);
        splitter.setGeometry(0, 0, 300, 180);
        EUI::ESplitterPanel first(&splitter), second(&splitter), last(&splitter);
        first.setPanelSize(80);
        second.setPanelSize(50);
        first.setMinimumExtent(30);
        second.setMinimumExtent(20);
        first.setMaximumExtent(100);
        owner.show();
        splitter.show();
        QTest::qWait(20);
        const auto original = splitter.sizes();
        check("base-read-sizes", static_cast<QSplitter *>(&splitter)->sizes() == original);
        check("invalid-negative", !splitter.resizePanels(-1, 20) && splitter.sizes() == original);
        check("invalid-last", !splitter.resizePanels(2, 20) && splitter.sizes() == original);
        check("invalid-nan",
              !splitter.resizePanels(0, std::numeric_limits<qreal>::quiet_NaN()) && splitter.sizes() == original);
        check("invalid-infinite",
              !splitter.resizePanels(0, std::numeric_limits<qreal>::infinity()) && splitter.sizes() == original);
        check("upper-clamp", splitter.resizePanels(0, 1e100) && first.width() == 100 && second.width() == 30);
        check("lower-clamp", splitter.resizePanels(0, -1e100) && first.width() == 30 && second.width() == 100);
        const auto fixed = splitter.sizes();
        second.setResizable(false);
        check("nonresizable", !splitter.resizePanels(0, 10) && splitter.sizes() == fixed);
        check("collapse-invalid",
              !splitter.collapsePanel(-1) && !splitter.collapsePanel(3) && !splitter.collapsePanel(0));
        first.setCollapsible(true);
        splitter.collapsePanel(0, true);
        QTest::qWait(20);
        check("collapse-allowed", first.collapsed() && first.width() == 0);
        first.setCollapsed(false);
        check("restore-size", first.panelSize().toInt() == 30 && first.width() == 30);
        check("base-read-after-resize", static_cast<QSplitter *>(&splitter)->sizes() == splitter.sizes());
        PaintCounter counter;
        splitter.installEventFilter(&counter);
        QTest::qWait(30);
        const int baseline = counter.paints;
        QTest::qWait(120);
        check("idle-no-repaint-loop", counter.paints - baseline <= 2);
        check("panel-count-with-arrows", splitter.count() == 3);
        QSplitter native(&owner);
        native.resize(300, 180);
        EUI::ESplitterPanel plain(&native);
        QWidget other(&native);
        native.addWidget(&plain);
        native.addWidget(&other);
        native.show();
        QTest::qWait(20);
        plain.setMinimumExtent(100);
        plain.setMaximumExtent(120);
        check("plain-qsplitter-constraints", plain.minimumWidth() == 100 && plain.maximumWidth() == 120);
        plain.setPanelSize(110);
        QTest::qWait(10);
        check("plain-qsplitter-size", plain.width() == 110);
        EUI::ESplitter fallback(&owner);
        QSplitter reference(&owner);
        fallback.resize(300, 180);
        reference.resize(300, 180);
        reference.setChildrenCollapsible(false);
        reference.setHandleWidth(6);
        QWidget actual1, actual2, expected1, expected2;
        fallback.addWidget(&actual1);
        fallback.addWidget(&actual2);
        reference.addWidget(&expected1);
        reference.addWidget(&expected2);
        fallback.show();
        reference.show();
        QTest::qWait(20);
        fallback.setSizes({70, 224});
        reference.setSizes({70, 224});
        check("plain-widget-fallback",
              fallback.sizes() == reference.sizes() && actual1.geometry() == expected1.geometry() &&
                  actual2.geometry() == expected2.geometry());
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write splitter guards report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
