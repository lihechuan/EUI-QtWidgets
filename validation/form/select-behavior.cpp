#include <QDir>
#include <QFile>
#include <QTest>
#include <QLabel>
#include <thread>
#include <stdexcept>
#include <QJsonArray>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QTableView>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QFontMetricsF>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "ESelect.h"
#include "EUpload.h"
#include "ECascader.h"
#include "ETextArea.h"
#include "ETransfer.h"
#include "EContainer.h"
#include "ETextEditor.h"
#include "ETimeSelect.h"
#include "ETreeSelect.h"
#include "ERangeSlider.h"
#include "style/ETheme.h"
#include "EAutocomplete.h"
#include "EConfigProvider.h"
#include "EDateTimePicker.h"
#include "EColorPickerPanel.h"
#include "style/EControlStyle.h"

class SelectProbe : public EUI::ESelect
{
public:
    using ESelect::ESelect;
    using ESelect::setPopupContent;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("select_behavior imports output [case]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, const QJsonValue &actual, const QJsonValue &expected)
    {
        const bool matched = actual == expected;
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"actual", actual}, {"reference", expected}});
    };
    const QString filter = argc > 3 ? QString::fromLocal8Bit(argv[3]) : QString();
    if (filter.startsWith("safety-"))
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        auto *select = new SelectProbe(&owner);
        QPointer<EUI::ESelect> safe(select);
        select->setFilterable(true);
        select->setOptions({"Alpha", "Beta"});
        const auto destroy = [&] { delete safe.data(); };
        if (filter == "safety-select-value" || filter == "safety-remove-value" || filter == "safety-native-index")
        {
            if (filter == "safety-remove-value")
            {
                select->setMultiple(true);
                select->setValue(QVariantList{"Alpha"});
            }
            QObject::connect(select, &EUI::ESelect::valueChanged, &owner, destroy);
            if (filter == "safety-native-index")
                select->setCurrentIndex(0);
            else if (filter == "safety-remove-value")
                select->removeValue("Alpha");
            else
                select->selectValue("Alpha");
        }
        if (filter == "safety-remove-notification")
        {
            select->setMultiple(true);
            select->setValue(QVariantList{"Alpha"});
            QObject::connect(select, &EUI::ESelect::removedTag, &owner, destroy);
            select->removeValue("Alpha");
        }
        if (filter == "safety-clear-loading" || filter == "safety-options-loading" || filter == "safety-remote-loading")
        {
            select->setLoading(true);
            QObject::connect(select, &EUI::ESelect::loadingChanged, &owner, destroy);
            if (filter == "safety-clear-loading")
                select->clearValue();
            else if (filter == "safety-options-loading")
                select->setOptions({"New"});
            else
                select->setRemote(true);
        }
        if (filter == "safety-clear-query" || filter == "safety-clear-notification")
        {
            select->setQuery("Alpha");
            select->setValue("Alpha");
            if (filter == "safety-clear-query")
                QObject::connect(select, &EUI::ESelect::queryChanged, &owner, destroy);
            else
                QObject::connect(select, &EUI::ESelect::cleared, &owner, destroy);
            select->clearValue();
        }
        if (filter == "safety-popup-open" || filter == "safety-popup-close")
        {
            owner.show();
            select->show();
            if (filter == "safety-popup-close")
                select->open();
            QObject::connect(select, &EUI::ESelect::popupVisibleChanged, &owner, destroy);
            if (filter == "safety-popup-open")
                select->open();
            else
                select->close();
        }
        if (filter == "safety-filter-delete")
        {
            select->setQuery("a");
            select->setFilterMethod(
                [&](const QString &, const QVariant &)
                {
                    destroy();
                    return true;
                });
            select->visibleOptions();
        }
        if (filter == "safety-tag-delete")
        {
            select->setMultiple(true);
            select->setValue(QVariantList{"Alpha"});
            select->setTagDelegate(
                [&](const QVariant &, const QString &, QWidget *) -> QWidget *
                {
                    destroy();
                    return nullptr;
                });
        }
        bool matched = !safe;
        if (filter == "safety-filter-reentry")
        {
            select->setPopupHeader(new QLabel("Header"));
            select->setFilterMethod(
                [&](const QString &query, const QVariant &raw)
                {
                    if (query == "a")
                        select->setQuery("Beta");
                    return raw.toString().contains(query, Qt::CaseInsensitive);
                });
            select->setQuery("a");
            QTest::qWait(20);
            auto *list = select->findChild<QListWidget *>("selectOptionList");
            matched    = list && select->query() == "Beta" && list->count() == 1 && list->item(0)->text() == "Beta";
        }
        if (filter == "safety-tag-reentry" || filter == "safety-tag-replace")
        {
            select->setMultiple(true);
            select->setValue(QVariantList{"Alpha", "Beta"});
            int calls = 0;
            select->setTagDelegate(
                [&](const QVariant &, const QString &text, QWidget *parent) -> QWidget *
                {
                    if (++calls == 1)
                    {
                        if (filter == "safety-tag-reentry")
                            select->setValue(QVariantList{"Beta"});
                        else
                            select->setTagDelegate({});
                    }
                    return new QLabel(text, parent);
                });
            QTest::qWait(20);
            int tags = 0;
            for (auto *widget : select->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
                tags += !widget->isHidden() && widget->property("value").isValid();
            matched = tags == (filter == "safety-tag-reentry" ? 1 : 2);
        }
        if (filter == "safety-tag-destroyed")
        {
            select->setMultiple(true);
            select->setValue(QVariantList{"Alpha"});
            QWidget *tag = nullptr;
            select->setTagDelegate(
                [&](const QVariant &, const QString &text, QWidget *parent)
                {
                    tag = new QLabel(text, parent);
                    return tag;
                });
            delete tag;
            select->resize(240, 50);
            select->setValue(QVariantList{"Beta"});
            matched = safe && select->labelFor("Beta") == "Beta";
        }
        if (filter == "safety-tag-orphan")
        {
            select->setMultiple(true);
            select->setValue(QVariantList{"Alpha"});
            QPointer<QWidget> tag;
            select->setTagDelegate(
                [&](const QVariant &, const QString &, QWidget *) -> QWidget *
                {
                    destroy();
                    tag = new QLabel("Orphan");
                    return tag;
                });
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            matched = !safe && !tag;
            delete tag.data();
        }
        if (filter == "safety-native-deferred")
        {
            QObject::connect(select, &EUI::ESelect::valueChanged, select, &QObject::deleteLater);
            select->setCurrentIndex(0);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            matched = !safe;
        }
        if (filter == "safety-header-ancestor" || filter == "safety-footer-ancestor")
        {
            if (filter == "safety-header-ancestor")
                select->setPopupHeader(&owner);
            else
                select->setPopupFooter(&owner);
            matched = safe && !owner.parentWidget() && select->parentWidget() == &owner;
        }
        if (filter == "safety-header-internal" || filter == "safety-footer-internal")
        {
            select->setPopupHeader(new QLabel("Header"));
            auto *search = select->findChild<QWidget *>("selectSearchInput");
            auto *parent = search->parentWidget();
            if (filter == "safety-header-internal")
                select->setPopupHeader(search);
            else
                select->setPopupFooter(search);
            matched = search->parentWidget() == parent && parent->layout()->indexOf(search) == 1;
        }
        if (filter == "safety-header-viewport" || filter == "safety-footer-viewport" ||
            filter == "safety-content-viewport")
        {
            select->setPopupHeader(new QLabel("Header"));
            auto *list     = select->findChild<QListWidget *>("selectOptionList");
            auto *viewport = list->viewport();
            if (filter == "safety-header-viewport")
                select->setPopupHeader(viewport);
            else if (filter == "safety-footer-viewport")
                select->setPopupFooter(viewport);
            else
                select->setPopupContent(viewport);
            matched = viewport->parentWidget() == list;
        }
        if (filter == "safety-ensure-filter")
        {
            select->setQuery("a");
            select->setFilterMethod(
                [&](const QString &, const QVariant &)
                {
                    destroy();
                    return true;
                });
            select->highlightOption(1);
            matched = !safe;
        }
        check(filter, matched, true);
    }
    else if (filter == "transfer-checks")
    {
        EUI::ETransfer transfer;
        transfer.setAttribute(Qt::WA_DontShowOnScreen);
        transfer.resize(transfer.sizeHint());
        transfer.setItems({"Apple", "Pear", "Kiwi"});
        transfer.show();
        QTest::qWait(10);
        auto *list       = transfer.findChild<QListWidget *>("transferSource");
        const auto click = [&](int row, int x)
        {
            const auto area = list->visualItemRect(list->item(row));
            QTest::mouseClick(list->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(x, area.center().y()));
        };
        click(0, 60);
        click(1, 60);
        check("row-click-adds-to-checked",
              QJsonArray::fromVariantList(transfer.checkedKeys(false)),
              QJsonArray{"Apple", "Pear"});
        click(0, 60);
        check("row-click-unchecks", QJsonArray::fromVariantList(transfer.checkedKeys(false)), QJsonArray{"Pear"});
        click(0, 9);
        check("indicator-toggle-once", transfer.checkedKeys(false).contains("Apple"), true);
        transfer.setFilterMethod([](const QString &text, const QVariantMap &record)
                                 { return record.value("label") == (text.isEmpty() ? "Pear" : text); });
        check("custom-empty-query", list->item(0)->isHidden() && !list->item(1)->isHidden(), true);
        transfer.setFilterText(false, "Kiwi");
        check("custom-filter-query", !list->item(2)->isHidden() && list->item(1)->isHidden(), true);
        transfer.setFilterMethod({});
        transfer.setFilterText(false, {});
        transfer.checkKey("Apple", false, false);
        transfer.checkKey("Pear", false, false);
        list->setCurrentRow(2, QItemSelectionModel::NoUpdate);
        QTest::keyClick(list, Qt::Key_Space);
        check("keyboard-check", QJsonArray::fromVariantList(transfer.checkedKeys(false)), QJsonArray{"Kiwi"});
        QTest::keyClick(list, Qt::Key_Right, Qt::ControlModifier);
        check("keyboard-move", QJsonArray::fromVariantList(transfer.value()), QJsonArray{"Kiwi"});
        auto *target = transfer.findChild<QListWidget *>("transferTarget");
        transfer.setDraggable(true);
        const QPoint from = list->visualItemRect(list->item(0)).center();
        const QPoint to =
            list->viewport()->mapFromGlobal(target->viewport()->mapToGlobal(target->viewport()->rect().center()));
        QTest::mousePress(list->viewport(), Qt::LeftButton, Qt::NoModifier, from);
        QTest::mouseRelease(list->viewport(), Qt::LeftButton, Qt::NoModifier, to);
        check("drag-to-other-panel", QJsonArray::fromVariantList(transfer.value()), QJsonArray{"Kiwi", "Apple"});
        int replacements = 0;
        transfer.setFilterMethod(
            [&](const QString &, const QVariantMap &)
            {
                ++replacements;
                transfer.setFilterMethod([](const QString &, const QVariantMap &row)
                                         { return row.value("label") != "Kiwi"; });
                return false;
            });
        check("replacement-applies-to-both-panels",
              replacements == 1 && !list->item(0)->isHidden() && target->count() == 2 && !target->item(0)->isHidden() &&
                  target->item(1)->isHidden(),
              true);
        int calls = 0;
        std::function<bool(const QString &, const QVariantMap &)> replaceSelf;
        replaceSelf = [&](const QString &, const QVariantMap &)
        {
            ++calls;
            transfer.setFilterMethod(replaceSelf);
            return false;
        };
        transfer.setFilterMethod(replaceSelf);
        check("self-replacing-filter-is-bounded", calls, 4);
        transfer.setFilterMethod(
            [](const QString &, const QVariantMap &row)
            {
                if (row.value("label") == "Kiwi")
                    throw std::runtime_error("invalid row");
                return true;
            });
        check("throw-isolates-one-row",
              !list->item(0)->isHidden() && !target->item(0)->isHidden() && target->item(1)->isHidden(),
              true);
        transfer.setFilterMethod({});
        check("clearing-after-throw-restores-rows",
              !list->item(0)->isHidden() && !target->item(0)->isHidden() && !target->item(1)->isHidden(),
              true);
        QPointer<EUI::ETransfer> transient(new EUI::ETransfer);
        transient->setItems({"Transient"});
        transient->setFilterMethod(
            [&](const QString &, const QVariantMap &)
            {
                delete transient.data();
                return true;
            });
        check("filter-releases-component", transient.isNull(), true);
        QPointer<EUI::ETransfer> duringMove(new EUI::ETransfer);
        duringMove->setItems({"A", "B"});
        bool notified = false;
        QObject::connect(duringMove, &EUI::ETransfer::moved, [&] { delete duringMove.data(); });
        QObject::connect(duringMove, &EUI::ETransfer::changed, [&] { notified = true; });
        duringMove->move({"A"}, true);
        check("move-handler-can-release-component", !duringMove && !notified, true);

        QPointer<EUI::ETransfer> duringFilter(new EUI::ETransfer);
        duringFilter->setItems({"A", "B"});
        bool release = false;
        duringFilter->setFilterMethod(
            [&](const QString &, const QVariantMap &)
            {
                if (release)
                    delete duringFilter.data();
                return true;
            });
        release = true;
        duringFilter->move({"A"}, true);
        check("filter-can-release-during-move", duringFilter.isNull(), true);

        EUI::EConfigProvider provider;
        EUI::ETransfer model(&provider);
        model.setItems({"A", "B", "C"});
        model.checkKey("A", true, false);
        model.checkKey("B", true, false);
        model.setValue({"A"});
        check("external-value-prunes-checks", QJsonArray::fromVariantList(model.checkedKeys(false)), QJsonArray{"B"});
        QSignalSpy moved(&model, &EUI::ETransfer::moved);
        model.move({"A", "B", "B", "Z"}, true);
        check("distinct-additions", moved.size() == 1 && moved.last().at(2).toList() == QVariantList{"B"}, true);
        model.move({"A", "C", "B"}, false);
        check("actual-removals", moved.size() == 2 && moved.last().at(2).toList() == QVariantList{"A", "B"}, true);
        model.move({"Z"}, true);
        check("no-empty-move-notification", moved.size(), 2);
        model.setReorderable(true);
        model.setValue({"A", "unloaded", "B"});
        model.reorder(true, 0, 1);
        check("unloaded-keys-retain-position",
              QJsonArray::fromVariantList(model.value()),
              QJsonArray{"B", "unloaded", "A"});
        model.checkKey("A", true, true);
        model.checkKey("B", true, true);
        model.setData({QVariantMap{{"key", "A"}, {"label", "New label"}}});
        check("refreshed-valid-checks", QJsonArray::fromVariantList(model.checkedKeys(true)), QJsonArray{"A"});
        model.setData({QVariantMap{{"key", 1}, {"label", "Number"}}, QVariantMap{{"key", "1"}, {"label", "Text"}}});
        model.setValue({1});
        QSignalSpy changes(&model, &EUI::ETransfer::valueChanged);
        model.setValue({"1"});
        check(
            "typed-value-change", changes.size() == 1 && model.value().first().userType() == QMetaType::QString, true);

        EUI::ETransfer remapped;
        const QVariantMap roles = {{"key", "id"}, {"label", "name"}, {"disabled", "locked"}};
        remapped.setData({QVariantMap{{"id", 1}, {"name", "First"}},
                          QVariantMap{{"key", "fallback"}, {"label", "Default"}},
                          QVariantMap{{"id", 2}, {"name", "Second"}},
                          QVariantMap{{"id", 3}, {"name", "Third"}, {"locked", true}}});
        remapped.setProps(roles);
        check("roles-after-data", remapped.data().size() == 3 && remapped.panelData(false).size() == 3, true);
        remapped.setReorderable(true);
        check("reorder-with-omitted-row", remapped.reorder(false, 0, 1), true);
        remapped.move({3, 2}, true);
        check("custom-disabled-role", QJsonArray::fromVariantList(remapped.value()), QJsonArray{2});
        remapped.setProps({});
        const auto defaults = remapped.panelData(false);
        check(
            "recover-default-roles", defaults.size() == 1 && defaults.first().toMap().value("key") == "fallback", true);
        remapped.setProps(roles);
        check("keep-reordered-data",
              remapped.data().size() == 3 && remapped.data().first().toMap().value("id") == 2,
              true);
        remapped.setData({QVariantMap{{"id", 7}, {"key", "same"}}, QVariantMap{{"id", 8}, {"key", "same"}}});
        remapped.setProps({});
        check("deduplicate-after-role-change", remapped.panelData(false).size() == 1, true);
        remapped.setProps(roles);
        check("recover-unique-rows", remapped.panelData(false).size() == 2, true);
        remapped.setItems({"A", "B"});
        bool replaceRows = true;
        remapped.setFilterMethod(
            [&](const QString &, const QVariantMap &)
            {
                if (replaceRows)
                {
                    replaceRows = false;
                    remapped.setData({QVariantMap{{"key", "C"}, {"label", "New"}}});
                }
                return true;
            });
        const auto *source = remapped.findChild<QListWidget *>("transferSource");
        check("replace-rows-in-filter", source && source->count() == 1 && source->item(0)->text() == "New", true);

        const auto locale = [](const QString &prefix)
        {
            const QVariantMap labels{{"AvailableItems", prefix + "left"},
                                     {"SelectedItems", prefix + "right"},
                                     {"NoOptions", prefix + "none"},
                                     {"Search2", prefix + "search"}};
            return QVariantMap{{"name", "en"}, {"texts", labels}};
        };
        const auto texts = [&]()
        {
            QStringList found;
            for (auto *label : model.findChildren<EUI::EText *>())
                found.append(label->text());
            return found;
        };
        provider.setLocale(locale("test-"));
        app.processEvents();
        auto *search = model.findChild<EUI::EInput *>("transferSearch");
        check("local-titles", texts().contains("test-left") && texts().contains("test-right"), true);
        check("local-empty", texts().contains("test-none"), true);
        check("local-search", search && search->placeholderText() == "test-search", true);
        model.setTitles("user-left", "user-right");
        provider.setLocale(locale("next-"));
        app.processEvents();
        check("explicit-titles", texts().contains("user-left") && texts().contains("user-right"), true);
        check("updated-search", search && search->placeholderText() == "next-search", true);
    }
    else if (filter == "color-preset-wrap")
    {
        EUI::EColorPickerPanel panel;
        panel.setAttribute(Qt::WA_DontShowOnScreen);
        QStringList colors;
        for (int value = 0; value < 10; ++value)
            colors.append(QColor::fromRgb(value, 128, 255).name());
        panel.setPredefine(colors);
        panel.resize(204, 420);
        panel.show();
        QTest::qWait(10);
        const auto buttons = panel.findChildren<EUI::EButton *>();
        const auto swatch  = [&](int index)
        {
            for (auto *button : buttons)
                if (button->accessibleName() == colors.at(index))
                    return button;
            return static_cast<EUI::EButton *>(nullptr);
        };
        check("narrow-panel-width", panel.width(), 204);
        check("seventh-color-wraps", swatch(6) && swatch(0) && swatch(6)->y() == swatch(0)->y() + 30, true);
        panel.resize(360, 420);
        QTest::qWait(10);
        check("tenth-color-fits", swatch(9) && swatch(0) && swatch(9)->y() == swatch(0)->y(), true);
        QTest::mouseClick(swatch(9), Qt::LeftButton);
        check("preset-selects-color", panel.value().toString(), colors.last());
        panel.setShowAlpha(true);
        auto *alpha = panel.findChild<QSlider *>("colorAlphaSlider");
        for (bool dark : {false, true})
        {
            EUI::ETheme::instance()->setDark(dark);
            QApplication::processEvents();
            const auto pixels = alpha->grab().toImage();
            const int top     = (alpha->height() - 12) / 2;
            const auto tokens = EUI::EControlStyle::tokens();
            check(dark ? "dark-checker-surface" : "light-checker-surface",
                  pixels.pixelColor(3, top + 2).name(),
                  tokens.surface.name());
            check(dark ? "dark-checker-pressed" : "light-checker-pressed",
                  pixels.pixelColor(3, top + 8).name(),
                  tokens.surfacePressed.name());
        }
    }
    else if (filter == "public-defaults")
    {
        EUI::EContainer container;
        check(
            "empty-container", container.sizeHint() == QSize(0, 0) && container.minimumSizeHint() == QSize(0, 0), true);
        auto *child = new QWidget(&container);
        child->setFixedSize(20, 30);
        container.addWidget(child);
        check("container-with-content", container.sizeHint() == QSize(44, 54), true);
        delete child;
        check("container-after-removal", container.sizeHint() == QSize(0, 0), true);
        container.contentLayout()->setContentsMargins(3, 4, 5, 6);
        check("container-custom-margins", container.sizeHint() == QSize(8, 10), true);
        EUI::ETextArea area;
        area.ensurePolished();
        const int oneRow = qRound(QFontMetricsF(area.font()).boundingRect(QStringLiteral("Ag")).height() + 14);
        check("empty-textarea-height", area.sizeHint().height(), qMax(32, oneRow));
        EUI::ETextEditor editor;
        editor.setAttribute(Qt::WA_DontShowOnScreen);
        editor.resize(editor.sizeHint());
        editor.show();
        QApplication::processEvents();
        auto *bold = editor.findChild<EUI::ETextButton *>("textEditorFormat_bold");
        auto *redo = editor.findChild<EUI::ETextButton *>("textEditorRedo");
        check("editor-toolbar-one-row", bold && redo && bold->y() == redo->y() && bold->iconPixelSize() == 18, true);
        editor.resize(200, 300);
        QApplication::processEvents();
        check("editor-toolbar-wrap",
              bold && redo && redo->y() > bold->y() &&
                  redo->mapTo(&editor, redo->rect().bottomRight()).y() < editor.editor()->y(),
              true);
        EUI::ERangeSlider range;
        check("range-first", range.firstValue(), range.numberMinimum());
        check("range-second", range.secondValue(), range.numberMaximum());
        range.setValues(20, 70);
        check("range-explicit", QJsonArray::fromVariantList(range.modelValue()), QJsonArray{20, 70});
        EUI::EUpload upload;
        upload.setAttribute(Qt::WA_DontShowOnScreen);
        upload.resize(upload.sizeHint());
        upload.show();
        QApplication::processEvents();
        check("upload-width", upload.sizeHint().width(), 360);
        check("upload-trigger-fills", upload.findChild<QWidget *>("uploadSelectButton")->width(), upload.width());
        EUI::EColorPickerPanel colors;
        check("color-size", colors.sizeHint().height(), 254);
        colors.setShowAlpha(true);
        check("color-alpha-size", colors.sizeHint().height(), 290);
        colors.setShowButtons(true);
        check("color-buttons-size", colors.sizeHint().height(), 334);
        EUI::ETransfer transfer;
        check("transfer-width", transfer.sizeHint().width(), 520);
        check("transfer-height", transfer.sizeHint().height(), 280);
        auto *list  = transfer.findChild<QListWidget *>("transferSource");
        auto *empty = list->viewport()->findChild<EUI::EText *>();
        check("empty-list-label", empty && !empty->isHidden(), true);
        transfer.setItems({"First"});
        check("filled-list-label", empty && empty->isHidden(), true);
        transfer.setFilterText(false, "missing");
        check("filtered-list-label", empty && !empty->isHidden(), true);
    }
    else if (filter == "date-hover")
    {
        EUI::EDatePickerPanel panel;
        panel.setAttribute(Qt::WA_DontShowOnScreen);
        panel.setType("daterange");
        panel.setFirstDayOfWeek(Qt::Sunday);
        panel.setValue(QVariantList{"2024-09-01"});
        panel.resize(panel.sizeHint());
        panel.show();
        QApplication::processEvents();
        auto *view = panel.findChild<QTableView *>();
        if (!view)
            qFatal("Cannot locate calendar view");
        const auto pointAt = [&](int row, int column)
        {
            const auto index = view->model()->index(row, column);
            const auto point = view->visualRect(index).center();
            QMouseEvent move(QEvent::MouseMove,
                             point,
                             view->viewport()->mapToGlobal(point),
                             Qt::NoButton,
                             Qt::NoButton,
                             Qt::NoModifier);
            QApplication::sendEvent(view->viewport(), &move);
            return index.data().toInt();
        };
        check("sunday-displayed-day", pointAt(4, 3), 18);
        check(
            "sunday-range-preview", panel.isInRange(QDate(2024, 9, 17)) && !panel.isInRange(QDate(2024, 9, 18)), true);
        check("previous-month-displayed-day", pointAt(1, 5), 30);
        check("previous-month-preview",
              panel.isInRange(QDate(2024, 8, 31)) && !panel.isInRange(QDate(2024, 8, 30)),
              true);
        panel.setFirstDayOfWeek(Qt::Monday);
        panel.setShowWeekNumber(true);
        panel.setHorizontalHeaderFormat(QCalendarWidget::NoHorizontalHeader);
        panel.setValue(QVariantList{"2024-04-01"});
        QApplication::processEvents();
        check("monday-displayed-day", pointAt(3, 4), 18);
        check(
            "monday-range-preview", panel.isInRange(QDate(2024, 4, 17)) && !panel.isInRange(QDate(2024, 4, 18)), true);
        pointAt(3, 0);
        check("week-number-keeps-preview",
              panel.isInRange(QDate(2024, 4, 17)) && !panel.isInRange(QDate(2024, 4, 18)),
              true);
    }
    else if (filter == "derived")
    {
        QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
        EUI::EDatePicker date;
        EUI::EDateTimePicker dateTime;
        EUI::EDatePickerPanel panel;
        panel.setLocale(QLocale(QLocale::English, QLocale::UnitedStates));
        check("calendar-week-start", int(panel.firstDayOfWeek()), int(Qt::Sunday));
        check("calendar-date-size", panel.sizeHint().height(), 328);
        panel.setView(QDate(2024, 2, 1));
        auto *title = panel.findChild<EUI::ETextButton *>("datePanelTitle");
        check("calendar-month-title", title ? title->text() : QString(), "2024-2");
        panel.setType("month");
        check("calendar-month-size", panel.sizeHint().height(), 284);
        panel.setType("quarter");
        check("calendar-quarter-size", panel.sizeHint().height(), 192);
        panel.setShowFooter(false);
        check("calendar-no-footer", panel.sizeHint().height(), 162);
        check("date-width", date.sizeHint().width(), 220);
        check("datetime-width", dateTime.sizeHint().width(), 280);
        check("datetime-placeholder", dateTime.placeholderText(), "Select a date and time");
        date.setIsRange(true);
        dateTime.setIsRange(true);
        check("date-range-width", date.sizeHint().width(), 360);
        check("datetime-range-width", dateTime.sizeHint().width(), 440);
        EUI::ETimeSelect time;
        time.setAttribute(Qt::WA_DontShowOnScreen);
        check("time-range", time.setRange(QTime(8, 0), QTime(9, 0), 30), true);
        check("time-options", QJsonArray::fromStringList(time.timeOptions()), QJsonArray{"08:00", "08:30", "09:00"});
        time.setValue("08:30");
        time.setEditable(true);
        for (bool dark : {false, true, false})
        {
            EUI::ETheme::instance()->setDark(dark);
            check("time-editor-placeholder", time.lineEdit()->palette().color(QPalette::PlaceholderText).name(),
                  dark ? "#a8abb2" : "#909399");
        }
        check("time-commit", time.commitInput("09:00"), true);
        check("time-value", time.value().toString(), "09:00");
        check("time-invalid", time.commitInput("25:00"), false);
        time.setEditable(true);
        QSignalSpy timeChanges(&time, &EUI::ETimeSelect::changed);
        QSignalSpy timeValues(&time, &EUI::ETimeSelect::valueChanged);
        const auto enterTime = [&](const QString &text)
        {
            time.lineEdit()->selectAll();
            QTest::keyClicks(time.lineEdit(), text);
            QTest::keyClick(time.lineEdit(), Qt::Key_Return);
        };
        enterTime("08:45");
        check("time-no-insertion", time.count(), 3);
        check("time-invalid-restored", time.currentText(), "09:00");
        check("time-invalid-value", time.value().toString(), "09:00");
        check("time-invalid-notices", timeChanges.count(), 0);
        enterTime("08:30");
        QTest::keyClick(time.lineEdit(), Qt::Key_Return);
        check("time-valid-value", time.value().toString(), "08:30");
        check("time-valid-notices", timeChanges.count(), 1);
        check("time-value-notices", timeValues.count(), 1);
        EUI::ETreeSelect tree;
        tree.setAttribute(Qt::WA_DontShowOnScreen);
        tree.setNodes({QVariantMap{{"label", "Parent"},
                                   {"value", "p"},
                                   {"children", QVariantList{QVariantMap{{"label", "Child"}, {"value", "c"}}}}}});
        tree.setValue("c");
        check("tree-label", tree.labelFor(tree.value()), "Child");
        tree.open();
        check("tree-popup", bool(tree.findChild<QFrame *>("selectPopup")), true);
        tree.close();
        EUI::ECascader cascader;
        cascader.setAttribute(Qt::WA_DontShowOnScreen);
        check("cascader-width", cascader.sizeHint().width(), 280);
        check("cascader-placeholder", cascader.placeholderText(), "Select a cascading option");
        cascader.setOptions({QVariantMap{{"label", "Parent"},
                                         {"value", "p"},
                                         {"children", QVariantList{QVariantMap{{"label", "Child"}, {"value", "c"}}}}}});
        check("cascader-path", cascader.commitPath({"p", "c"}), true);
        check("cascader-value", QJsonValue::fromVariant(cascader.value()), QJsonArray{"p", "c"});
        cascader.resize(cascader.sizeHint());
        cascader.show();
        QSignalSpy cleared(&cascader, &EUI::ESelect::cleared);
        const QPoint clearPoint(cascader.width() - 22, cascader.height() / 2);
        QTest::mouseClick(&cascader, Qt::LeftButton, Qt::NoModifier, clearPoint);
        check("cascader-default-clear", QJsonValue::fromVariant(cascader.value()), QJsonArray{});
        check("cascader-cleared-once", cleared.size(), 1);
        cascader.close();
        cascader.setClearable(false);
        cascader.commitPath({"p", "c"});
        QTest::mouseClick(&cascader, Qt::LeftButton, Qt::NoModifier, clearPoint);
        check("cascader-clear-disabled", QJsonValue::fromVariant(cascader.value()), QJsonArray{"p", "c"});
        check("cascader-no-extra-clear", cleared.size(), 1);
        cascader.close();
        cascader.open();
        check("cascader-popup", bool(cascader.findChild<QFrame *>("selectPopup")), true);
        cascader.close();
    }
    else if (filter == "autocomplete")
    {
        EUI::EAutocomplete field;
        field.setAttribute(Qt::WA_DontShowOnScreen);
        field.setTriggerOnFocus(false);
        field.setSuggestions({"London", "Paris"});
        field.setGeometry(100, 220, 220, 32);
        field.show();
        auto *popup = field.findChild<QFrame *>("autocompletePopup");
        if (!popup)
            qFatal("Missing autocomplete popup");
        const auto plain = field.grab().toImage();
        field.setShowArrow(true);
        check("arrow-is-not-an-input-icon", field.grab().toImage() == plain, true);
        QTest::mouseClick(&field, Qt::LeftButton, Qt::NoModifier, QPoint(field.width() - 20, 16));
        check("no-dropdown-button", popup->isVisible(), false);
        field.open();
        check("suggestions-visible", popup->isVisible(), true);
        for (bool above : {true, false})
        {
            field.setPlacement(above ? "top-start" : "bottom-start");
            const auto image = popup->grab().toImage();
            const int y      = above ? image.height() - 2 : 1;
            check(above ? "arrow-below-popup" : "arrow-above-popup",
                  image.pixelColor(image.width() / 2, y).alpha() > 0 && image.pixelColor(16, y).alpha() == 0,
                  true);
        }
        field.setShowArrow(false);
        const auto image = popup->grab().toImage();
        check("arrow-removed", image.pixelColor(16, 1).alpha() > 0, true);
        field.close();
        check("suggestions-hidden", popup->isVisible(), false);
    }
    else if (filter == "navigation")
    {
        EUI::ESelect select;
        select.setAttribute(Qt::WA_DontShowOnScreen);
        select.setFilterable(true);
        select.setOptions(
            {QVariantMap{{"label", "Group"},
                         {"options",
                          QVariantList{QVariantMap{{"label", "Alpha"}, {"value", "a"}},
                                       QVariantMap{{"label", "Disabled"}, {"value", "b"}, {"disabled", true}},
                                       QVariantMap{{"label", "Gamma"}, {"value", "c"}}}}}});
        QQmlEngine engine;
        engine.addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(&engine);
        component.setData(
            "import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:400;property alias selectControl:s;"
            "ESelect{id:s;filterable:true;textRole:'label';valueRole:'value';model:"
            "[{label:'Group',options:[{label:'Alpha',value:'a'},{label:'Disabled',value:'b',disabled:true},"
            "{label:'Gamma',value:'c'}]}]}}",
            QUrl());
        QScopedPointer<QObject> root(component.create());
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        auto *referenceList = root->findChild<QObject *>("selectOptionList");
        if (!referenceList)
            qFatal("Cannot locate reference list");
        for (int direction : {-1, 1, 1, 1, -1, -1, 2, -2, 0})
        {
            const bool result = select.highlightOption(direction);
            QQmlExpression evaluator(
                engine.rootContext(), root.data(), QString("selectControl.highlightOption(%1)").arg(direction));
            const bool expected = evaluator.evaluate().toBool();
            auto *list          = select.findChild<QListWidget *>("selectOptionList");
            check(QString("navigation-%1-%2").arg(samples.size()).arg(direction),
                  QJsonObject{{"result", result}, {"index", list->currentRow()}},
                  QJsonObject{{"result", expected}, {"index", referenceList->property("currentIndex").toInt()}});
        }
        const bool chosen = select.chooseHighlighted();
        QQmlExpression evaluator(engine.rootContext(), root.data(), "selectControl.chooseHighlighted()");
        const bool expected = evaluator.evaluate().toBool();
        QQmlExpression valueExpression(engine.rootContext(), root.data(), "selectControl.value");
        check("navigation-choose",
              QJsonObject{{"result", chosen}, {"value", QJsonValue::fromVariant(select.value())}},
              QJsonObject{{"result", expected}, {"value", QJsonValue::fromVariant(valueExpression.evaluate())}});
    }
    else if (filter == "remote")
    {
        EUI::ESelect select;
        select.setAttribute(Qt::WA_DontShowOnScreen);
        select.setRemote(true);
        select.setDebounce(100000);
        QQmlEngine engine;
        engine.addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(&engine);
        component.setData(
            "import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:400;"
            "property alias selectControl:s;property var pending:[];property int calls:0;property string error:'';"
            "ESelect{id:s;remote:true;debounce:100000;model:[];value:null}"
            "Connections{target:s;function onSearchFailed(message){error=message}}}",
            QUrl());
        QScopedPointer<QObject> root(component.create());
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        int calls = 0;
        QString error;
        QObject::connect(&select, &EUI::ESelect::searchFailed, [&](const QString &message) { error = message; });
        const auto actual = [&]
        {
            return QJsonObject{{"query", select.query()},
                               {"loading", select.loading()},
                               {"options", QJsonArray::fromVariantList(select.options())},
                               {"calls", calls},
                               {"error", error}};
        };
        const auto expected = [&](const QString &action)
        {
            QQmlExpression evaluator(
                engine.rootContext(),
                root.data(),
                "(function(){const s=selectControl;" + action +
                    ";return "
                    "JSON.stringify({query:s.query,loading:s.loading,options:s.model,calls:calls,error:error})})()");
            const auto result = QJsonDocument::fromJson(evaluator.evaluate().toString().toUtf8()).object();
            if (evaluator.hasError())
                qFatal("%s", qPrintable(evaluator.error().toString()));
            return result;
        };
        select.setRemoteMethod(
            [&](const QString &query, auto done)
            {
                ++calls;
                done({query + " result"}, QString());
            });
        select.setQuery("sync");
        select.requestRemote();
        check("remote-sync",
              actual(),
              expected("s.remoteMethod=function(q){++calls;return [q+' result']};"
                       "s.query='sync';s.requestRemote()"));
        using Completion = std::function<void(const QVariantList &, const QString &)>;
        QList<Completion> pending;
        select.setRemoteMethod(
            [&](const QString &, auto done)
            {
                ++calls;
                pending.append(done);
            });
        select.setQuery("first");
        select.requestRemote();
        select.setQuery("second");
        select.requestRemote();
        check("remote-pending",
              actual(),
              expected("s.remoteMethod=function(q){++calls;return {then:function(resolve,reject){"
                       "pending.push({resolve:resolve,reject:reject})}}};"
                       "s.query='first';s.requestRemote();s.query='second';s.requestRemote()"));
        pending.at(0)({"stale"}, QString());
        check("remote-stale", actual(), expected("pending[0].resolve(['stale'])"));
        pending.at(1)({"fresh"}, QString());
        check("remote-current", actual(), expected("pending[1].resolve(['fresh'])"));
        select.setQuery("failure");
        select.requestRemote();
        pending.at(2)({}, "remote failed");
        check("remote-rejected",
              actual(),
              expected("s.query='failure';s.requestRemote();pending[2].reject('remote failed')"));
        select.setRemoteMethod(
            [&](const QString &, auto)
            {
                ++calls;
                throw std::runtime_error("method failed");
            });
        select.setQuery("throw");
        select.requestRemote();
        check("remote-thrown",
              actual(),
              expected("s.remoteMethod=function(){++calls;throw 'method failed'};"
                       "s.query='throw';s.requestRemote()"));
        select.setRemoteMethod([&](const QString &, auto done) { pending.append(done); });
        select.requestRemote();
        pending.last()({"unique"}, QString());
        pending.last()({"duplicate"}, QString());
        check("remote-once", QJsonArray::fromVariantList(select.options()), QJsonArray{"unique"});
        select.requestRemote();
        select.setOptions({"external"});
        pending.last()({"late"}, QString());
        check("remote-external-update", QJsonArray::fromVariantList(select.options()), QJsonArray{"external"});
        select.requestRemote();
        auto completion = pending.last();
        std::thread worker([completion] { completion({"threaded"}, QString()); });
        worker.join();
        QCoreApplication::processEvents();
        check("remote-worker", QJsonArray::fromVariantList(select.options()), QJsonArray{"threaded"});
        Completion afterDelete;
        auto *deleted = new EUI::ESelect;
        deleted->setRemote(true);
        deleted->setRemoteMethod([&](const QString &, auto done) { afterDelete = done; });
        deleted->requestRemote();
        QPointer<EUI::ESelect> safe(deleted);
        delete deleted;
        afterDelete({"deleted"}, QString());
        check("remote-after-delete", !safe, true);
    }
    else
    {
        const QVariantList options{QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                   QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                   QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}};
        const QVariantList grouped{
            QVariantMap{{"label", "Desktop"}, {"options", options}},
            QVariantMap{{"label", "Web"},
                        {"disabled", true},
                        {"options", QVariantList{QVariantMap{{"label", "Vue"}, {"value", "vue"}}}}}};
        for (const QString &name : {QString("single"),
                                    QString("disabled"),
                                    QString("multiple-limit"),
                                    QString("duplicate-remove"),
                                    QString("filter"),
                                    QString("filter-custom"),
                                    QString("create"),
                                    QString("reserve"),
                                    QString("clear"),
                                    QString("clear-multiple"),
                                    QString("roles"),
                                    QString("object-key"),
                                    QString("create-group"),
                                    QString("invalid-group"),
                                    QString("array-item"),
                                    QString("complex-label")})
        {
            if (!filter.isEmpty() && name != filter)
                continue;
            EUI::ESelect select;
            select.setAttribute(Qt::WA_DontShowOnScreen);
            select.setFilterable(true);
            const bool multiple = name == "multiple-limit" || name == "duplicate-remove" || name == "clear-multiple";
            const bool group    = name == "multiple-limit" || name == "filter" || name == "filter-custom" ||
                               name == "disabled" || name == "create-group";
            QVariantList modelData = group ? grouped : options;
            if (name == "invalid-group")
                modelData = {QVariantMap{{"label", "Valid"}, {"value", "valid"}, {"options", "not-a-list"}}};
            if (name == "array-item")
                modelData = {QVariant(QVariantList{"nested"}), "Alpha"};
            if (name == "complex-label")
                modelData = {QVariantMap{{"label", QVariant::fromValue(nullptr)}, {"value", 1}},
                             QVariantMap{{"label", QVariantMap{{"x", 1}}}, {"value", 2}},
                             QVariantMap{{"label", QVariantList{"a", "b"}}, {"value", 3}}};
            select.setMultiple(multiple);
            select.setOptions(modelData);
            select.setValue(multiple ? QVariant(QVariantList()) : QVariant());
            QQmlEngine engine;
            engine.addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(&engine);
            const QString model =
                QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(modelData)).toJson(QJsonDocument::Compact));
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\nItem {width:400;height:400;"
                        "ESelect{id:s;objectName:'select';filterable:true;textRole:'label';valueRole:'value';"
                        "multiple:%1;value:%2;model:%3}"
                        "property alias selectControl:s;property int changes:0;property int removals:0;property int "
                        "clears:0;"
                        "Connections{target:s;function onChanged(value){++changes}"
                        "function onRemovedTag(value){++removals}function onCleared(){++clears}}}")
                    .arg(multiple ? "true" : "false", multiple ? "[]" : "null", model)
                    .toUtf8(),
                QUrl());
            QScopedPointer<QObject> root(component.create());
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            int changes = 0, removals = 0, clears = 0;
            QObject::connect(&select, &EUI::ESelect::changed, [&] { ++changes; });
            QObject::connect(&select, &EUI::ESelect::removedTag, [&] { ++removals; });
            QObject::connect(&select, &EUI::ESelect::cleared, [&] { ++clears; });
            QJsonArray results;
            QString actions;
            if (name == "single")
            {
                results = {select.selectValue("qt"), select.selectValue("qt"), select.selectValue("missing")};
                actions = "[s.selectValue('qt'),s.selectValue('qt'),s.selectValue('missing')]";
            }
            if (name == "disabled")
            {
                results = {select.selectValue("cpp"), select.selectValue("vue")};
                select.setEnabled(false);
                results.append(select.selectValue("qt"));
                actions = "(function(){const r=[s.selectValue('cpp'),s.selectValue('vue')];s.enabled=false;"
                          "r.push(s.selectValue('qt'));return r})()";
            }
            if (name == "multiple-limit")
            {
                select.setMultipleLimit(2);
                results = {select.selectValue("qt"),
                           select.selectValue("qml"),
                           select.selectValue("cpp"),
                           select.selectValue("qt"),
                           select.selectValue("qt"),
                           select.removeValue("missing")};
                actions = "(function(){s.multipleLimit=2;return [s.selectValue('qt'),s.selectValue('qml'),"
                          "s.selectValue('cpp'),s.selectValue('qt'),s.selectValue('qt'),s.removeValue('missing')]})()";
            }
            if (name == "duplicate-remove")
            {
                select.setValue(QVariantList{"qt", "qml", "qt"});
                results = {select.removeValue("qt")};
                actions = "(function(){s.value=['qt','qml','qt'];return [s.removeValue('qt')]})()";
            }
            if (name == "filter" || name == "filter-custom")
            {
                if (name == "filter-custom")
                    select.setFilterMethod([](const QString &, const QVariant &raw)
                                           { return raw.toMap().value("value") == "qml"; });
                select.setQuery("q");
                actions = name == "filter"
                              ? "(s.query='q',[])"
                              : "(s.filterMethod=function(q,raw){return raw.value==='qml'},s.query='q',[])";
            }
            if (name == "create" || name == "reserve")
            {
                select.setAllowCreate(true);
                select.setReserveKeyword(name == "reserve");
                select.setQuery(" Rust ");
                results = {select.selectValue("Rust")};
                actions = QString("(function(){s.allowCreate=true;s.reserveKeyword=%1;s.query=' Rust ';"
                                  "return [s.selectValue('Rust')]})()")
                              .arg(name == "reserve" ? "true" : "false");
            }
            if (name == "clear" || name == "clear-multiple")
            {
                select.setValue(multiple ? QVariant(QVariantList{"qt", "qml"}) : QVariant("qt"));
                select.setQuery("x");
                select.setValueOnClear("none");
                select.setEmptyValues({QVariant(), "none"});
                select.clearValue();
                actions = QString("(function(){s.value=%1;s.query='x';s.valueOnClear='none';"
                                  "s.emptyValues=[undefined,null,'none'];s.clear();return []})()")
                              .arg(multiple ? "['qt','qml']" : "'qt'");
            }
            if (name == "create-group")
            {
                select.setAllowCreate(true);
                select.setQuery("Desktop");
                actions = "(s.allowCreate=true,s.query='Desktop',[])";
            }
            if (name == "invalid-group" || name == "array-item" || name == "complex-label")
                actions = "[]";
            if (name == "roles" || name == "object-key")
            {
                const QVariantList custom{QVariantMap{{"title", "Alpha"}, {"id", 1}},
                                          QVariantMap{{"title", "Beta"}, {"id", 2}}};
                select.setTextRole("title");
                select.setValueRole(name == "roles" ? "id" : "");
                select.setValueKey("id");
                select.setOptions(custom);
                results = {select.selectValue(name == "roles" ? QVariant(2)
                                                              : QVariant(QVariantMap{{"id", 2}, {"extra", true}}))};
                actions = QString("(function(){s.textRole='title';s.valueRole='%1';s.valueKey='id';"
                                  "s.model=[{title:'Alpha',id:1},{title:'Beta',id:2}];return [s.selectValue(%2)]})()")
                              .arg(name == "roles" ? "id" : "", name == "roles" ? "2" : "{id:2,extra:true}");
            }
            const QString expression =
                "(function(){const s=selectControl;const r=" + actions +
                ";return JSON.stringify({results:r,value:s.value===undefined?null:s.value,selected:s.selectedValues,"
                "query:s.query,empty:s.empty,label:s.labelFor(s.value),changes:changes,removals:removals,clears:clears,"
                "visible:s.visibleOptions.map(function(o){return {label:o.label,value:o.value===undefined?null:o.value,"
                "group:!!o.group,disabled:!!o.disabled}})})})()";
            QQmlExpression evaluator(engine.rootContext(), root.data(), expression);
            const auto reference = QJsonDocument::fromJson(evaluator.evaluate().toString().toUtf8()).object();
            if (evaluator.hasError())
                qFatal("%s", qPrintable(evaluator.error().toString()));
            QJsonArray visible;
            for (const auto &raw : select.visibleOptions())
            {
                const auto option = raw.toMap();
                visible.append(QJsonObject{{"label", option.value("label").toString()},
                                           {"value", QJsonValue::fromVariant(option.value("value"))},
                                           {"group", option.value("group").toBool()},
                                           {"disabled", option.value("disabled").toBool()}});
            }
            const QJsonObject actual{{"results", results},
                                     {"value", QJsonValue::fromVariant(select.value())},
                                     {"selected", QJsonArray::fromVariantList(select.selectedValues())},
                                     {"query", select.query()},
                                     {"empty", select.empty()},
                                     {"label", select.labelFor(select.value())},
                                     {"changes", changes},
                                     {"removals", removals},
                                     {"clears", clears},
                                     {"visible", visible}};
            check(name, actual, reference);
        }
    }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures || samples.isEmpty() ? 1 : 0;
}
