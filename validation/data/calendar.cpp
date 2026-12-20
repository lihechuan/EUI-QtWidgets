#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QAbstractItemView>
#include <QQuickItemGrabResult>
#include <QDynamicPropertyChangeEvent>

#include "ECalendar.h"
#include "EContainer.h"
#include "style/ETheme.h"

class CalendarContextFilter : public QObject
{
public:
    std::function<void()> callback;

protected:
    bool eventFilter(QObject *object, QEvent *event) override
    {
        QPointer<QObject> guard(object);
        if (event->type() == QEvent::DynamicPropertyChange &&
            static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "day" && callback)
            callback();
        return !guard;
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    if (qEnvironmentVariableIsSet("EUI_CALENDAR_WINDOW_CAPTURE") &&
        QString::fromLocal8Bit(qgetenv("QT_QPA_PLATFORM")) != "windows")
        qFatal("Window capture requires the native Windows platform");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("calendar_parity imports output [filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "base-compat")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            failures += !matched;
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
        };
        for (const QString &type : {QString("date"),
                                    QString("week"),
                                    QString("month"),
                                    QString("year"),
                                    QString("quarter"),
                                    QString("dates"),
                                    QString("months"),
                                    QString("years"),
                                    QString("quarters"),
                                    QString("daterange"),
                                    QString("monthrange"),
                                    QString("yearrange"),
                                    QString("quarterrange")})
        {
            EUI::EDatePickerPanel panel;
            panel.setAttribute(Qt::WA_DontShowOnScreen);
            panel.setType(type);
            const auto expected         = panel.valueFor(QDate(2024, 2, 15));
            EUI::EDatePickerPanel *base = &panel;
            const bool selected         = base->selectDate(QDate(2024, 2, 15));
            const bool many             = type.contains("range") || type.endsWith('s');
            check(type,
                  selected &&
                      (many ? panel.value().toList() == QVariantList{expected} : panel.value().toString() == expected));
        }
        for (const auto key : {Qt::Key_Home, Qt::Key_End})
        {
            EUI::EDatePickerPanel panel;
            panel.setAttribute(Qt::WA_DontShowOnScreen);
            panel.setValue("2024-02-15");
            panel.focusCalendar();
            QTest::keyClick(&panel, key);
            QTest::keyClick(&panel, Qt::Key_Return);
            check(key == Qt::Key_Home ? "keyboard-home" : "keyboard-end",
                  panel.value().toString() == (key == Qt::Key_Home ? "2024-02-12" : "2024-02-18"));
        }
        EUI::EDatePickerPanel panel;
        panel.setAttribute(Qt::WA_DontShowOnScreen);
        panel.setValue("2024-02-12");
        panel.focusCalendar();
        QTest::keyClick(&panel, Qt::Key_Home);
        QTest::keyClick(&panel, Qt::Key_Return);
        check("keyboard-home-zero", panel.value().toString() == "2024-02-12");
        panel.setType("quarter");
        panel.setValue("2024-Q1");
        panel.show();
        QApplication::setActiveWindow(&panel);
        panel.focusCalendar();
        auto *focus = QApplication::focusWidget();
        check("quarter-keyboard-focus", focus == &panel);
        if (focus)
        {
            QTest::keyClick(focus, Qt::Key_Right);
            QApplication::processEvents();
            auto *outline = panel.findChild<QWidget *>("datePanelFocus");
            auto *periods = panel.findChild<QWidget *>("datePanelPeriods");
            auto *grid    = qobject_cast<QGridLayout *>(periods->layout());
            auto *second  = qobject_cast<EUI::EButton *>(grid->itemAtPosition(0, 1)->widget());
            check("quarter-focus-before-selection",
                  second && second->text() == "Q2" && outline && outline->isVisible() &&
                      outline->geometry() == second->geometry() && panel.value().toString() == "2024-Q1");
            QTest::keyClick(focus, Qt::Key_Return);
            panel.clearFocus();
            check("quarter-outline-hidden-without-focus", outline && !outline->isVisible());
        }
        check("quarter-keyboard-right", panel.value().toString() == "2024-Q2");
        auto *periods = panel.findChild<QWidget *>("datePanelPeriods");
        auto *grid    = qobject_cast<QGridLayout *>(periods->layout());
        auto *third   = grid->itemAtPosition(0, 2)->widget();
        check("period-button-tab-focus", bool(third->focusPolicy() & Qt::TabFocus));
        third->setFocus(Qt::TabFocusReason);
        QApplication::processEvents();
        auto *outline = panel.findChild<QWidget *>("datePanelFocus");
        check("period-button-tab-outline", outline && outline->isVisible() && outline->geometry() == third->geometry());
        check("period-button-fills-column", third->width() == grid->cellRect(0, 2).width());
        QTest::keyClick(third, Qt::Key_Space);
        check("period-button-space-selects", panel.value().toString() == "2024-Q3");
        panel.setView(QDate(2024, 1, 31));
        QTest::keyClick(&panel, Qt::Key_Down);
        QTest::keyClick(&panel, Qt::Key_Return);
        check("quarter-keyboard-next-row", panel.value().toString() == "2024-Q4");
        QTest::keyClick(&panel, Qt::Key_Right);
        QTest::keyClick(&panel, Qt::Key_Return);
        check("quarter-keyboard-next-year", panel.value().toString() == "2025-Q1");
        panel.setMinimumDate(QDate(2024, 5, 17));
        panel.setMaximumDate(QDate(2024, 10, 1));
        panel.setDisabledDate([](const QDate &date)
                              { return date != QDate(2024, 5, 17) && date != QDate(2024, 10, 1); });
        panel.setView(QDate(2024, 5, 17));
        check("quarter-skips-disabled", panel.navigate(1) && panel.monthShown() == 10);
        check("quarter-stops-at-maximum", !panel.navigate(1));
        check("quarter-reaches-partial-minimum", panel.navigate(-1) && panel.monthShown() == 5);
        check("quarter-stops-at-minimum", !panel.navigate(-1));
        panel.setType("date");
        panel.setViewMode("month");
        panel.setView(QDate(2024, 10, 1));
        check("month-drill-down-partial", panel.navigate(-1) && panel.monthShown() == 5);
        QTest::keyClick(&panel, Qt::Key_Return);
        QTest::keyClick(&panel, Qt::Key_Return);
        check("month-drill-down-selects-allowed-day", panel.value().toString() == "2024-05-17");
        panel.setViewMode("month");
        check("month-drill-down-rejects-disabled",
              !panel.selectPeriod(QDate(2024, 6, 1)) && panel.viewMode() == "month");
        auto *may = grid->itemAtPosition(1, 1)->widget();
        QTest::mouseClick(may, Qt::LeftButton);
        check("month-click-enters-date-view", panel.viewMode() == "date");
        panel.setValue(QString());
        QTest::keyClick(&panel, Qt::Key_Return);
        check("month-click-focuses-allowed-day", panel.value().toString() == "2024-05-17");
        panel.setDisabledDate({});
        panel.setMinimumDate({});
        panel.setMaximumDate({});
        panel.setType("month");
        panel.setView(QDate(2024, 1, 31));
        QTest::keyClick(&panel, Qt::Key_Right);
        QTest::keyClick(&panel, Qt::Key_Return);
        check("month-after-january-31", panel.value().toString() == "2024-02");
        panel.setType("year");
        panel.setMaximumDate(QDate(2025, 1, 10));
        panel.setView(QDate(2024, 2, 29));
        QTest::keyClick(&panel, Qt::Key_Right);
        QTest::keyClick(&panel, Qt::Key_Return);
        check("year-after-leap-day", panel.value().toString() == "2025");
        panel.setType("date");
        panel.setValue("2024-02-29");
        panel.focusCalendar();
        focus = QApplication::focusWidget();
        QSignalSpy nativeSelection(&panel, &QCalendarWidget::selectionChanged);
        QSignalSpy nativeActivation(&panel, &QCalendarWidget::activated);
        QSignalSpy picked(&panel, &EUI::EDatePickerPanel::picked);
        if (focus)
        {
            QTest::keyClick(focus, Qt::Key_Right);
            check("day-navigation-native-selection",
                  panel.selectedDate() == QDate(2024, 3, 1) && nativeSelection.count() == 1 && picked.isEmpty() &&
                      panel.value().toString() == "2024-02-29");
            QTest::keyClick(focus, Qt::Key_Return);
        }
        check("day-keyboard-after-period-view", panel.value().toString() == "2024-03-01");
        check("day-native-activation",
              nativeActivation.count() == 1 && nativeActivation.first().first().toDate() == QDate(2024, 3, 1) &&
                  picked.count() == 1);
        panel.setValue("2024-01-31");
        panel.focusCalendar();
        focus = QApplication::focusWidget();
        if (focus)
        {
            QTest::keyClick(focus, Qt::Key_PageDown);
            check("day-page-down-native-selection", panel.selectedDate() == QDate(2024, 2, 29));
            QTest::keyClick(focus, Qt::Key_Return);
        }
        check("day-page-down-clamps-month-end", panel.value().toString() == "2024-02-29");
        panel.setValue("2024-02-15");
        panel.setFirstDayOfWeek(Qt::Sunday);
        panel.resize(441, 360);
        auto *gridView = panel.findChild<QAbstractItemView *>();
        for (const auto direction : {Qt::LeftToRight, Qt::RightToLeft})
        {
            for (const bool weeks : {false, true})
            {
                panel.setLayoutDirection(direction);
                panel.setShowWeekNumber(weeks);
                QApplication::processEvents();
                auto *viewport   = gridView->viewport();
                const int start  = weeks ? 24 : 0;
                const qreal step = (viewport->width() - start + 6) / 7.;
                const int x      = qRound(start + (4 + .5) * step - 3);
                const int y      = qRound(30 + 2.5 * (viewport->height() - 24) / 6. - 3);
                const QPoint hit(direction == Qt::RightToLeft ? viewport->width() - 1 - x : x, y);
                const auto index = gridView->indexAt(hit);
                QSignalSpy selected(&panel, &EUI::EDatePickerPanel::picked);
                QTest::mouseClick(viewport, Qt::LeftButton, {}, hit);
                check(QString("grid-hit-%1-weeks-%2").arg(int(direction)).arg(weeks),
                      index.row() == 3 && index.column() == 4 + int(weeks) && selected.count() == 1 &&
                          panel.value().toString() == "2024-02-15");
            }
        }
        panel.setEnabled(false);
        check("disabled-panel-rejects-navigation", !panel.navigate(1));
        QFile report(output.filePath("report.json"));
        report.open(QIODevice::WriteOnly);
        report.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}})
                         .toJson());
        qInfo() << samples.size() << "checks" << failures << "failures";
        return failures ? 1 : 0;
    }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]).startsWith("safety-"))
    {
        const QString test = QString::fromLocal8Bit(argv[3]);
        QWidget host;
        host.setAttribute(Qt::WA_DontShowOnScreen);
        auto *calendar = new EUI::ECalendar(&host);
        QPointer<EUI::ECalendar> safe(calendar);
        bool matched = false;
        if (test == "safety-formatter")
        {
            calendar->setFormatter(
                [&](int value, const QString &)
                {
                    delete safe.data();
                    return QString::number(value);
                });
            matched = !safe;
        }
        if (test == "safety-cell-factory")
        {
            calendar->setDateCellFactory(
                [&](const QVariantMap &, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    return nullptr;
                });
            if (safe)
                calendar->show();
            host.show();
            QTest::qWait(30);
            matched = !safe;
        }
        if (test == "safety-allowed")
        {
            calendar->setDisabledDate(
                [&](const QDate &)
                {
                    delete safe.data();
                    return false;
                });
            if (safe)
                calendar->show();
            host.show();
            QTest::qWait(30);
            matched = !safe;
        }
        if (test == "safety-header-ancestor")
        {
            calendar->setHeaderWidget(&host);
            matched = safe && calendar->parentWidget() == &host && host.parentWidget() == nullptr;
        }
        if (test == "safety-header-viewport")
        {
            auto *view = calendar->findChild<QAbstractItemView *>();
            QPointer<QWidget> viewport(view->viewport());
            calendar->setHeaderWidget(viewport);
            matched = safe && viewport && view->viewport() == viewport && viewport->parentWidget() == view;
        }
        if (test == "safety-factory-viewport")
        {
            auto *view = calendar->findChild<QAbstractItemView *>();
            QPointer<QWidget> viewport(view->viewport());
            calendar->setDateCellFactory([&](const QVariantMap &, QWidget *) { return viewport.data(); });
            QTest::qWait(10);
            matched = safe && viewport && view->viewport() == viewport && viewport->parentWidget() == view;
        }
        if (test == "safety-factory-orphan")
        {
            QPointer<QWidget> orphan;
            calendar->setDateCellFactory(
                [&](const QVariantMap &, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    orphan = new QWidget;
                    return orphan;
                });
            QTest::qWait(10);
            matched = !safe && !orphan;
        }
        if (test == "safety-factory-duplicate")
        {
            QPointer<QWidget> cell;
            calendar->setDateCellFactory(
                [&](const QVariantMap &, QWidget *parent) -> QWidget *
                {
                    if (!cell)
                    {
                        cell = new QWidget(parent);
                        cell->setObjectName("calendarUniqueCell");
                    }
                    return cell;
                });
            QTest::qWait(10);
            matched = safe && cell && calendar->findChildren<QWidget *>("calendarUniqueCell").size() == 1;
        }
        if (test == "safety-context-delete")
        {
            CalendarContextFilter filter;
            filter.callback = [&] { delete safe.data(); };
            calendar->setDateCellFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    auto *widget = new QWidget(parent);
                    widget->installEventFilter(&filter);
                    return widget;
                });
            matched = !safe;
        }
        if (test == "safety-formatter-reentry")
        {
            bool replaced = false;
            calendar->setValue("2024-02-15");
            calendar->setControllerType("select");
            calendar->setFormatter(
                [&](int value, const QString &)
                {
                    if (!replaced)
                    {
                        replaced = true;
                        calendar->setValue("2025-03-01");
                    }
                    return QString::number(value);
                });
            QTest::qWait(30);
            matched = calendar->yearShown() == 2025 && calendar->monthShown() == 3;
            for (auto *select : calendar->findChildren<EUI::ESelect *>())
                if (select->count() == 201)
                    matched = matched && select->value().toInt() == 2025;
        }
        if (test == "safety-factory-reentry")
        {
            bool replaced = false;
            calendar->setValue("2024-02-15");
            calendar->setDateCellFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    if (!replaced)
                    {
                        replaced = true;
                        calendar->setValue("2025-03-01");
                    }
                    auto *widget = new QWidget(parent);
                    widget->setObjectName("calendarCustomCell");
                    return widget;
                });
            QTest::qWait(30);
            matched          = calendar->yearShown() == 2025 && calendar->monthShown() == 3;
            const auto cells = calendar->findChildren<QWidget *>("calendarCustomCell");
            matched          = matched && cells.size() == 42;
            for (auto *cell : cells)
                matched = matched && cell->property("date").toDate().isValid();
        }
        if (test == "safety-value-notification")
        {
            QObject::connect(calendar, &EUI::EDatePickerPanel::valueChanged, &host, [&] { delete safe.data(); });
            calendar->selectDate(QDate(2024, 2, 16));
            matched = !safe;
        }
        if (test == "safety-picked-notification")
        {
            QObject::connect(calendar, &EUI::EDatePickerPanel::picked, &host, [&] { delete safe.data(); });
            calendar->selectDate(QDate(2024, 2, 16));
            matched = !safe;
        }
        if (test == "safety-selected-notification")
        {
            QObject::connect(calendar, &EUI::ECalendar::dateSelected, &host, [&] { delete safe.data(); });
            calendar->selectDate(QDate(2024, 2, 16));
            matched = !safe;
        }
        QFile report(output.filePath("report.json"));
        report.open(QIODevice::WriteOnly);
        report.write(
            QJsonDocument(QJsonObject{{"total", 1},
                                      {"failures", matched ? 0 : 1},
                                      {"samples", QJsonArray{QJsonObject{{"case", test}, {"matched", matched}}}}})
                .toJson());
        qInfo() << test << matched;
        return matched ? 0 : 1;
    }
    for (bool dark : {false, true})
        for (const QString &variant : {QString("default"),
                                       QString("none"),
                                       QString("select"),
                                       QString("range-one"),
                                       QString("range-two"),
                                       QString("range-invalid"),
                                       QString("minimum"),
                                       QString("maximum"),
                                       QString("disabled-date"),
                                       QString("disabled"),
                                       QString("pick"),
                                       QString("pick-same"),
                                       QString("pick-invalid"),
                                       QString("pick-disabled"),
                                       QString("next-month"),
                                       QString("next-year"),
                                       QString("custom-header"),
                                       QString("custom-cell"),
                                       QString("formatter"),
                                       QString("narrow"),
                                       QString("locale-zh"),
                                       QString("range-next"),
                                       QString("click-day"),
                                       QString("click-disabled"),
                                       QString("click-previous"),
                                       QString("button-next"),
                                       QString("button-previous"),
                                       QString("range-click"),
                                       QString("range-disabled-click"),
                                       QString("keyboard-right"),
                                       QString("keyboard-home"),
                                       QString("type-month"),
                                       QString("fixed-view"),
                                       QString("odd-size"),
                                       QString("font-large"),
                                       QString("range-cross-year"),
                                       QString("controller-unknown"),
                                       QString("controller-empty")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const bool chinese = variant == "locale-zh";
            const int width    = variant == "narrow" ? 321 : variant == "odd-size" ? 441 : 440;
            const int height   = variant == "range-two" || variant == "range-cross-year" ? 760
                                 : variant == "odd-size"                                 ? 481
                                                                                         : 480;
            QString props      = "value:'2024-02-15';year:2024;month:1;";
            if (variant == "none")
                props += "controllerType:'none';";
            if (variant == "controller-unknown")
                props += "controllerType:'custom';";
            if (variant == "controller-empty")
                props += "controllerType:'';";
            if (variant == "select" || variant == "formatter")
                props += "controllerType:'select';";
            if (variant == "range-one" || variant == "range-next" || variant == "range-click" ||
                variant == "range-disabled-click")
                props += "range:['2024-02-04','2024-02-24'];";
            if (variant == "range-two")
                props += "range:['2024-01-28','2024-02-10'];";
            if (variant == "range-cross-year")
                props += "range:['2023-12-31','2024-01-13'];";
            if (variant == "type-month")
                props += "type:'month';";
            if (variant == "fixed-view")
                props += "fixedView:true;";
            if (variant == "font-large")
                props += "font.pixelSize:17;";
            if (variant == "range-invalid")
                props += "range:['2024-02-06','2024-02-18'];";
            if (variant == "minimum")
                props += "minDate:'2024-02-12';";
            if (variant == "maximum")
                props += "maxDate:'2024-02-20';";
            if (variant == "disabled-date" || variant == "pick-disabled" || variant == "click-disabled")
                props += "disabledDate:function(date){return date.getDate()===16};";
            if (variant == "disabled")
                props += "enabled:false;";
            if (variant == "formatter")
                props += "formatter:function(value,type){return type+':'+value};";
            if (variant == "custom-header")
                props += "headerDelegate:Component{Rectangle{implicitHeight:36;color:'#c06080'}}";
            if (variant == "custom-cell")
                props += "dateCellDelegate:Component{Rectangle{color:'#c06080'}}";

            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(qEnvironmentVariableIsSet("EUI_CALENDAR_WINDOW_CAPTURE") ? 1 : 0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:560;height:840;"
                                      "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:{ETheme.setDark(%1);"
                                      "ELocale.language='%2'}ECalendar{objectName:'reference';x:20;y:20;width:%3;"
                                      "height:%4;%5}}")
                                  .arg(dark ? "true" : "false", chinese ? "zh" : "en")
                                  .arg(width)
                                  .arg(height)
                                  .arg(props)
                                  .toUtf8(),
                              QUrl());
            QObject *root = component.create();
            if (!root)
                qFatal("%s: %s", qPrintable(name), qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(560, 840);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");

            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(560, 840);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::ECalendar calendar(&owner);
            calendar.setLocale(QLocale(chinese ? "zh_CN" : "en_US"));
            calendar.setValue("2024-02-15");
            calendar.setCurrentPage(2024, 2);
            if (variant == "none")
                calendar.setControllerType("none");
            if (variant == "controller-unknown")
                calendar.setControllerType("custom");
            if (variant == "controller-empty")
                calendar.setControllerType("");
            if (variant == "select" || variant == "formatter")
                calendar.setControllerType("select");
            if (variant == "range-one" || variant == "range-next" || variant == "range-click" ||
                variant == "range-disabled-click")
                calendar.setRange({"2024-02-04", "2024-02-24"});
            if (variant == "range-two")
                calendar.setRange({"2024-01-28", "2024-02-10"});
            if (variant == "range-cross-year")
                calendar.setRange({"2023-12-31", "2024-01-13"});
            if (variant == "type-month")
                calendar.setType("month");
            if (variant == "fixed-view")
                calendar.setFixedView(true);
            if (variant == "font-large")
            {
                auto font = calendar.font();
                font.setPixelSize(17);
                calendar.setFont(font);
            }
            if (variant == "range-invalid")
                calendar.setRange({"2024-02-06", "2024-02-18"});
            if (variant == "minimum")
                calendar.setMinimumDate(QDate(2024, 2, 12));
            if (variant == "maximum")
                calendar.setMaximumDate(QDate(2024, 2, 20));
            if (variant == "disabled-date" || variant == "pick-disabled" || variant == "click-disabled")
                calendar.setDisabledDate([](const QDate &date) { return date.day() == 16; });
            if (variant == "disabled")
                calendar.setEnabled(false);
            if (variant == "formatter")
                calendar.setFormatter([](int value, const QString &type)
                                      { return type + ':' + QString::number(value); });
            if (variant == "custom-header")
            {
                auto *header = new QWidget;
                header->setFixedHeight(36);
                header->setAutoFillBackground(true);
                auto palette = header->palette();
                palette.setColor(QPalette::Window, QColor("#c06080"));
                header->setPalette(palette);
                calendar.setHeaderWidget(header);
            }
            if (variant == "custom-cell")
                calendar.setDateCellFactory(
                    [](const QVariantMap &, QWidget *parent)
                    {
                        auto *cell = new QWidget(parent);
                        cell->setAutoFillBackground(true);
                        auto palette = cell->palette();
                        palette.setColor(QPalette::Window, QColor("#c06080"));
                        cell->setPalette(palette);
                        return cell;
                    });
            calendar.setGeometry(20, 20, width, height);
            owner.show();
            calendar.show();
            QTest::qWait(60);
            if (view.size() != QSize(560, 840))
            {
                view.resize(560, 840);
                QTest::qWait(30);
            }
            const auto eval = [&](const QString &code)
            {
                QQmlExpression expression(qmlContext(reference), reference, code);
                auto result = expression.evaluate();
                if (expression.hasError())
                    qFatal("%s", qPrintable(expression.error().toString()));
                return result;
            };
            QSignalSpy selected(&calendar, &EUI::ECalendar::dateSelected);
            QSignalSpy picked(&calendar, &EUI::EDatePickerPanel::picked);
            QSignalSpy values(&calendar, &EUI::EDatePickerPanel::valueChanged);
            QSignalSpy originalSelected(reference, SIGNAL(dateSelected(QString)));
            QSignalSpy originalPicked(reference, SIGNAL(picked(QVariant)));
            QSignalSpy originalValues(reference, SIGNAL(valueChanged()));
            bool returns = true;
            if (variant == "pick" || variant == "pick-same" || variant == "pick-invalid" || variant == "pick-disabled")
            {
                const QString day = variant == "pick-same"      ? "2024-02-15"
                                    : variant == "pick-invalid" ? "invalid"
                                                                : "2024-02-16";
                returns = eval(QString("pickDay('%1')").arg(day)).toBool() == calendar.selectDate(QVariant(day));
            }
            if (variant == "next-month" || variant == "next-year")
                returns =
                    eval(QString("selectDate('%1')").arg(variant)).toBool() == calendar.selectDate(QVariant(variant));
            if (variant == "range-next")
                returns = eval("selectDate('next-month')").toBool() == calendar.selectDate(QVariant("next-month"));
            if (variant.startsWith("click-") || variant == "range-click" || variant == "range-disabled-click")
            {
                const auto day  = variant == "click-day"              ? QDate(2024, 2, 16)
                                  : variant == "click-disabled"       ? QDate(2024, 2, 16)
                                  : variant == "range-click"          ? QDate(2024, 2, 24)
                                  : variant == "range-disabled-click" ? QDate(2024, 1, 30)
                                                                      : QDate(2024, 1, 29);
                const int index = QDate(2024, 1, 28).daysTo(day);
                const QPoint point(qRound(12 + (index % 7 + .5) * (width - 24) / 7.),
                                   qRound(92 + (index / 7 + .5) * (height - 104) / 6.));
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point + QPoint(20, 20));
                auto *native = calendar.findChild<QAbstractItemView *>();
                QTest::mouseClick(
                    native->viewport(), Qt::LeftButton, Qt::NoModifier, native->viewport()->mapFrom(&calendar, point));
            }
            if (variant.startsWith("keyboard-"))
            {
                eval("focusCalendar()");
                calendar.focusCalendar();
                const auto key = variant == "keyboard-home" ? Qt::Key_Home : Qt::Key_Right;
                QTest::keyClick(&view, key);
                QTest::keyClick(calendar.focusProxy(), key);
                QTest::keyClick(&view, Qt::Key_Return);
                QTest::keyClick(calendar.focusProxy(), Qt::Key_Return);
            }
            if (variant == "type-month" || variant == "fixed-view")
                returns = eval("selectDate('2024-03-16')").toBool() == calendar.selectDate(QVariant("2024-03-16"));
            if (variant.startsWith("button-"))
            {
                const bool next = variant == "button-next";
                QTest::mouseClick(
                    &view, Qt::LeftButton, Qt::NoModifier, QPoint(20 + width - (next ? 38 : 118), 20 + 28));
                auto *button = calendar.findChild<EUI::EButton *>(next ? "calendarAction1" : "calendarAction-1");
                QTest::mouseClick(button, Qt::LeftButton);
                QTest::mouseMove(&view, QPoint(2, 2));
                QEvent leave(QEvent::Leave);
                QApplication::sendEvent(button, &leave);
            }
            QTest::qWait(60);
            const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
            auto grab = view.contentItem()->grabToImage(QSize(qRound(560 * captureScale), qRound(840 * captureScale)));
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Calendar capture failed");
            auto original =
                (qEnvironmentVariableIsSet("EUI_CALENDAR_WINDOW_CAPTURE") ? view.grabWindow() : grab->image())
                    .convertToFormat(QImage::Format_ARGB32);
            auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (original.size() != actual.size())
                qFatal("Calendar image size mismatch: %dx%d vs %dx%d, DPR %g/%g",
                       original.width(),
                       original.height(),
                       actual.width(),
                       actual.height(),
                       view.devicePixelRatio(),
                       owner.devicePixelRatioF());
            int difference = 0, maximum = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto first = original.pixelColor(x, y), second = actual.pixelColor(x, y);
                    const int delta =
                        qMax(qAbs(first.red() - second.red()),
                             qMax(qAbs(first.green() - second.green()), qAbs(first.blue() - second.blue())));
                    maximum = qMax(maximum, delta);
                    difference += delta > 1;
                }
            const bool state =
                returns && calendar.value().toString() == reference->property("value").toString() &&
                calendar.controllerType() == reference->property("controllerType").toString() &&
                calendar.displayedMonths() == reference->property("displayedMonths").toInt() &&
                calendar.validatedRange().size() == eval("validatedRange.length").toInt() &&
                calendar.yearShown() == reference->property("year").toInt() &&
                calendar.monthShown() == reference->property("month").toInt() + 1 &&
                calendar.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                selected.size() == originalSelected.size() && picked.size() == originalPicked.size() &&
                values.size() == originalValues.size();
            const bool matched = state && !difference;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", difference},
                                       {"maxDelta", maximum},
                                       {"referenceYear", reference->property("year").toInt()},
                                       {"widgetsYear", calendar.yearShown()},
                                       {"referenceMonth", reference->property("month").toInt() + 1},
                                       {"widgetsMonth", calendar.monthShown()},
                                       {"referenceValue", reference->property("value").toString()},
                                       {"widgetsValue", calendar.value().toString()},
                                       {"referenceNotifications", originalValues.size()},
                                       {"widgetsNotifications", values.size()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
