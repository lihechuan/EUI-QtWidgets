#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EContainer.h"
#include "ECountdown.h"
#include "EStatistic.h"
#include "style/ETheme.h"
#include "EConfigProvider.h"

class StatisticSlot : public QWidget
{
public:
    explicit StatisticSlot(QSize size);
    void setSize(QSize size);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QSize m_size;
};
StatisticSlot::StatisticSlot(QSize size) : m_size(size)
{
}
QSize StatisticSlot::sizeHint() const
{
    return m_size;
}
void StatisticSlot::setSize(QSize size)
{
    m_size = size;
    updateGeometry();
}
void StatisticSlot::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#6080c0"));
}
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: statistic_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool enabled : {true, false})
            for (const QString &variant : {QString("default"),
                                           QString("title"),
                                           QString("affixes"),
                                           QString("precision"),
                                           QString("negative"),
                                           QString("invalid"),
                                           QString("bool-true"),
                                           QString("bool-false"),
                                           QString("null"),
                                           QString("blank"),
                                           QString("numeric-string"),
                                           QString("exponent"),
                                           QString("formatter"),
                                           QString("separators"),
                                           QString("title-slot"),
                                           QString("prefix-slot"),
                                           QString("suffix-slot"),
                                           QString("all-slots"),
                                           QString("zero-slots"),
                                           QString("tall-slots"),
                                           QString("large-height"),
                                           QString("narrow"),
                                           QString("rich-title"),
                                           QString("newline-title"),
                                           QString("countdown"),
                                           QString("countdown-days"),
                                           QString("countdown-ms"),
                                           QString("rich-value"),
                                           QString("newline-value"),
                                           QString("empty-value"),
                                           QString("title-resize"),
                                           QString("prefix-resize"),
                                           QString("suffix-resize"),
                                           QString("config-small"),
                                           QString("locale-separators"),
                                           QString("remove-slots"),
                                           QString("zero-width-slots"),
                                           QString("fixed-slots")})
            {
                const QString name =
                    QString("%1-%2-%3").arg(dark ? "dark" : "light", enabled ? "enabled" : "disabled", variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const bool countdown = variant.startsWith("countdown");
                const bool titleSlot =
                    variant == "title-slot" || variant == "title-resize" || variant.endsWith("slots");
                const bool prefixSlot =
                    variant == "prefix-slot" || variant == "prefix-resize" || variant.endsWith("slots");
                const bool suffixSlot =
                    variant == "suffix-slot" || variant == "suffix-resize" || variant.endsWith("slots");
                const int slotHeight = variant == "zero-slots" ? 0 : variant == "tall-slots" ? 50 : 16;
                const QString title  = variant == "rich-title"           ? "<b>Active</b>"
                                       : variant == "newline-title"      ? "Active\nusers"
                                       : variant == "title" || titleSlot ? "Active users"
                                                                         : "";
                const QVariant value = countdown ? QVariant(QDateTime::currentMSecsSinceEpoch() + 90061023)
                                       : variant == "bool-true"      ? QVariant(true)
                                       : variant == "bool-false"     ? QVariant(false)
                                       : variant == "null"           ? QVariant()
                                       : variant == "blank"          ? QVariant(" ")
                                       : variant == "invalid"        ? QVariant("unavailable")
                                       : variant == "numeric-string" ? QVariant("12345.6")
                                       : variant == "exponent"       ? QVariant("1.2e3")
                                       : variant == "negative"       ? QVariant(-12345.678)
                                                                     : QVariant(12345.678);
                const int precision  = variant == "precision" ? 5 : 2;
                const QString format = variant == "countdown-days" ? "DD [days] HH:mm:ss"
                                       : variant == "countdown-ms" ? "ss.SSS"
                                                                   : "HH:mm:ss";
                const QString encodedValue =
                    QString::fromUtf8(
                        QJsonDocument(QJsonArray{QJsonValue::fromVariant(value)}).toJson(QJsonDocument::Compact))
                        .mid(1)
                        .chopped(1);
                const QString encodedTitle =
                    QString::fromUtf8(QJsonDocument(QJsonArray{title}).toJson(QJsonDocument::Compact))
                        .mid(1)
                        .chopped(1);
                const auto slotQml = [&](const QString &property, bool active, int width)
                {
                    if (variant == "zero-width-slots")
                        width = 0;
                    return active ? QString("%1:Component{Rectangle{width:%2;height:%3;color:'#6080c0'}};")
                                        .arg(property)
                                        .arg(width)
                                        .arg(slotHeight)
                                  : QString();
                };
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                QString source =
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:600;height:220;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);EStatistic{objectName:'reference';x:40;y:40;enabled:%2;"
                            "value:%3;title:%4;precision:%5;countdown:%6;format:'%7';%8%9%10%11%12}}")
                        .arg(dark ? "true" : "false", enabled ? "true" : "false", encodedValue, encodedTitle)
                        .arg(precision)
                        .arg(countdown ? "true" : "false",
                             format,
                             slotQml("titleDelegate", titleSlot, 80),
                             slotQml("prefixDelegate", prefixSlot, 15),
                             slotQml("suffixDelegate", suffixSlot, 25),
                             variant == "formatter"    ? "formatter:function(value){return 'Value '+value};"
                             : variant == "separators" ? "groupSeparator:' ';decimalSeparator:',';"
                             : variant == "affixes"    ? "prefix:'$';suffix:' / day';"
                                                       : "",
                             variant == "large-height" ? "height:130;"
                             : variant == "narrow"     ? "width:50;"
                                                       : "");
                source.replace("}};", "}}");
                if (variant == "config-small")
                {
                    source.replace(";EStatistic{", ";EConfigProvider{size:0;EStatistic{");
                    source.chop(2);
                    source += "}}}";
                }
                if (variant == "locale-separators")
                {
                    source.replace(";EStatistic{",
                                   ";EConfigProvider{locale:({name:'en',texts:{NumberGroupSeparator:' "
                                   "',NumberDecimalSeparator:','}});EStatistic{");
                    source.chop(2);
                    source += "}}}";
                }
                if (variant == "rich-value")
                    source.replace("precision:2;", "precision:2;formatter:function(){return '<b>Value</b>'};");
                if (variant == "newline-value")
                    source.replace("precision:2;", "precision:2;formatter:function(){return 'First\\nSecond'};");
                if (variant == "empty-value")
                    source.replace("precision:2;", "precision:2;formatter:function(){return ''};");
                component.setData(source.toUtf8(), QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(600, 220);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EConfigProvider owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                if (variant == "config-small")
                    owner.setControlSize(EUI::ESize::Small);
                if (variant == "locale-separators")
                    owner.setLocale(QVariantMap{
                        {"name", "en"},
                        {"texts", QVariantMap{{"NumberGroupSeparator", " "}, {"NumberDecimalSeparator", ","}}}});
                owner.resize(600, 220);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                EUI::EStatistic widget(&owner);
                widget.setEnabled(enabled);
                widget.setValue(value);
                widget.setTitle(title);
                widget.setPrecision(precision);
                widget.setFormat(format);
                widget.setCountdown(countdown);
                const bool zeroWidth = variant == "zero-width-slots";
                auto *titleContent   = titleSlot ? new StatisticSlot(QSize(zeroWidth ? 0 : 80, slotHeight)) : nullptr;
                auto *prefixContent  = prefixSlot ? new StatisticSlot(QSize(zeroWidth ? 0 : 15, slotHeight)) : nullptr;
                auto *suffixContent  = suffixSlot ? new StatisticSlot(QSize(zeroWidth ? 0 : 25, slotHeight)) : nullptr;
                if (titleSlot)
                    widget.setTitleWidget(titleContent);
                if (prefixSlot)
                    widget.setPrefixWidget(prefixContent);
                if (suffixSlot)
                    widget.setSuffixWidget(suffixContent);
                if (variant == "fixed-slots")
                {
                    auto *title = new QWidget;
                    title->setFixedSize(80, slotHeight);
                    auto *prefix = new QWidget;
                    prefix->setFixedSize(15, slotHeight);
                    auto *suffix = new QWidget;
                    suffix->setFixedSize(25, slotHeight);
                    for (auto *content : {title, prefix, suffix})
                    {
                        content->setAutoFillBackground(true);
                        auto color = content->palette();
                        color.setColor(QPalette::Window, QColor("#6080c0"));
                        content->setPalette(color);
                    }
                    widget.setTitleWidget(title);
                    widget.setPrefixWidget(prefix);
                    widget.setSuffixWidget(suffix);
                }
                if (variant == "formatter")
                    widget.setFormatter([](const QVariant &value) { return "Value " + value.toString(); });
                if (variant == "rich-value")
                    widget.setFormatter([](const QVariant &) { return "<b>Value</b>"; });
                if (variant == "newline-value")
                    widget.setFormatter([](const QVariant &) { return "First\nSecond"; });
                if (variant == "empty-value")
                    widget.setFormatter([](const QVariant &) { return ""; });
                if (variant == "separators")
                    widget.setSeparators(" ", ",");
                if (variant == "affixes")
                {
                    widget.setPrefix("$");
                    widget.setSuffix(" / day");
                }
                widget.resize(variant == "narrow" ? 50 : widget.sizeHint().width(),
                              variant == "large-height" ? 130 : widget.sizeHint().height());
                widget.move(40, 40);
                owner.show();
                if (variant == "remove-slots")
                {
                    QTest::qWait(20);
                    for (const auto *property : {"titleDelegate", "prefixDelegate", "suffixDelegate"})
                        reference->setProperty(property, QVariant::fromValue<QQmlComponent *>(nullptr));
                    widget.setTitleWidget(nullptr);
                    widget.setPrefixWidget(nullptr);
                    widget.setSuffixWidget(nullptr);
                    widget.adjustSize();
                }
                if (variant.endsWith("resize"))
                {
                    QTest::qWait(20);
                    const QSize changedSize(90, 45);
                    auto *content = titleSlot ? titleContent : prefixSlot ? prefixContent : suffixContent;
                    content->setSize(changedSize);
                    for (auto *item : reference->findChildren<QQuickItem *>())
                        if (item->parentItem() && item->parentItem()->inherits("QQuickLoader"))
                            item->setSize(changedSize);
                    widget.adjustSize();
                }
                if (countdown)
                {
                    QTest::qWait(10);
                    widget.stop();
                    for (auto *object : reference->findChildren<QObject *>())
                    {
                        if (object->inherits("QQmlTimer"))
                            object->setProperty("running", false);
                        if (object->property("now").isValid())
                            object->setProperty("now", value.toLongLong() - widget.remaining());
                    }
                }
                QTest::qWait(60);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timed out");
                const auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                           actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maximum = 0;
                for (int y = 0; y < 220; ++y)
                    for (int x = 0; x < 600; ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool geometry =
                    widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
                const bool matched =
                    !different && geometry && widget.displayValue() == reference->property("displayValue").toString();
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"geometry", geometry},
                                           {"referenceValue", reference->property("displayValue").toString()},
                                           {"widgetsValue", widget.displayValue()},
                                           {"referenceHeight", reference->implicitHeight()},
                                           {"widgetsHeight", widget.sizeHint().height()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                view.hide();
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Statistic guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(300, 150);
        owner.show();
        EUI::EStatistic widget(&owner);
        auto *first = new StatisticSlot(QSize(80, 16));
        widget.setTitleWidget(first);
        auto *replacement = new StatisticSlot(QSize(90, 20));
        QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setTitleWidget(replacement); });
        QPointer<QWidget> candidate(new StatisticSlot(QSize(40, 10)));
        widget.setTitleWidget(candidate);
        check("title-reentrant-replacement", !candidate && replacement->isVisibleTo(&widget));
        if (!failures)
        {
            auto *content = new StatisticSlot(QSize(10, 10));
            content->setParent(replacement);
            widget.setTitleWidget(content);
            check("nested-title-preserved", content->isVisibleTo(&widget));
            widget.setPrefixWidget(content);
            check("slot-alias-rejected", content->parentWidget() == &widget);
            widget.setSuffixWidget(&widget);
            widget.setTitleWidget(&owner);
            check("self-and-ancestor-rejected", widget.parentWidget() == &owner && !owner.parentWidget());
            delete content;
            app.processEvents();
            widget.setValue(5);
            check("external-destruction-safe", widget.displayValue() == "5");
            auto *doomed = new EUI::EStatistic(&owner);
            QPointer<EUI::EStatistic> guard(doomed);
            QObject::connect(doomed, &EUI::EStatistic::changed, &owner, [&] { delete guard.data(); });
            doomed->setCountdown(true);
            check("changed-may-destroy-owner", !guard);
            doomed = new EUI::EStatistic(&owner);
            guard  = doomed;
            QObject::connect(doomed, &EUI::EStatistic::finished, &owner, [&] { delete guard.data(); });
            doomed->setCountdown(true);
            check("finished-may-destroy-owner", !guard);
            doomed = new EUI::EStatistic(&owner);
            guard  = doomed;
            doomed->setFormatter(
                [&](const QVariant &)
                {
                    delete guard.data();
                    return QString("done");
                });
            check("formatter-may-destroy-owner", !guard);
            doomed               = new EUI::EStatistic(&owner);
            guard                = doomed;
            bool destroyOnFormat = false;
            doomed->setFormatter(
                [&](const QVariant &)
                {
                    if (destroyOnFormat)
                        delete guard.data();
                    return QString("done");
                });
            destroyOnFormat = true;
            doomed->setFormat("HH");
            check("format-refresh-may-destroy-owner", !guard);
            EUI::ECountdown countdown(&owner);
            QSignalSpy finished(&countdown, &EUI::ECountdown::finish);
            bool replaced = false;
            QObject::connect(&countdown,
                             &EUI::EStatistic::changed,
                             &owner,
                             [&](qreal left)
                             {
                                 if (!left && !replaced)
                                 {
                                     replaced = true;
                                     countdown.setValue(QDateTime::currentMSecsSinceEpoch() + 10000);
                                 }
                             });
            countdown.setValue(-1);
            QTest::qWait(10);
            check("changed-replacement-cancels-stale-finish",
                  replaced && finished.isEmpty() && countdown.remaining() > 0);
        }
    }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "timing")
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import QtQuick 2.15;import EUI "
                          "1.0;Item{width:300;height:150;ECountdown{objectName:'reference';format:'ss.SSS'}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(300, 150);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("reference");
        EUI::ECountdown widget;
        widget.setAttribute(Qt::WA_DontShowOnScreen);
        widget.setFormat("ss.SSS");
        widget.show();
        QTest::qWait(20);
        QSignalSpy originalChanged(reference, SIGNAL(changed(double))),
            actualChanged(&widget, &EUI::EStatistic::changed);
        QSignalSpy originalFinished(reference, SIGNAL(finish())), actualFinished(&widget, &EUI::ECountdown::finish);
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"referenceChanges", originalChanged.size()},
                                       {"widgetsChanges", actualChanged.size()}});
            failures += !matched;
            qInfo("Countdown %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        const qint64 deadline = QDateTime::currentMSecsSinceEpoch() + 10000;
        reference->setProperty("value", deadline);
        widget.setValue(deadline);
        check("value-change-is-deferred", originalChanged.isEmpty() && actualChanged.isEmpty());
        QTest::qWait(10);
        check("value-change-delivered", originalChanged.size() == actualChanged.size() && actualChanged.size() == 1);
        QTest::qWait(100);
        check("millisecond-cadence",
              qAbs(originalChanged.size() - actualChanged.size()) <= 1 && actualChanged.size() >= 3);
        reference->setEnabled(false);
        widget.setEnabled(false);
        const int stoppedOriginal = originalChanged.size(), stoppedActual = actualChanged.size();
        QTest::qWait(100);
        check("disabled-stops-ticks",
              originalChanged.size() == stoppedOriginal && actualChanged.size() == stoppedActual);
        reference->setProperty("value", -1);
        widget.setValue(-1);
        check("finish-is-deferred", originalFinished.isEmpty() && actualFinished.isEmpty());
        QTest::qWait(10);
        check("past-value-finishes-once", originalFinished.size() == 1 && actualFinished.size() == 1);
        QMetaObject::invokeMethod(reference, "tick");
        widget.tick();
        check("repeat-tick-does-not-refinish", originalFinished.size() == 1 && actualFinished.size() == 1);
        reference->setProperty("value", -2);
        widget.setValue(-2);
        QTest::qWait(10);
        check("new-value-rearms-finish", originalFinished.size() == 2 && actualFinished.size() == 2);
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Statistic: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
