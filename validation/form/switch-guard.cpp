#include <stdexcept>
#include <QApplication>
#include <QSignalBlocker>

#include "ESwitch.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ESwitch item;
    int failures   = 0;
    int rejections = 0;
    std::function<void(bool)> finish;
    const auto start = [&](std::function<void(bool)> done) { finish = done; };
    const auto check = [&](bool passed, const char *description)
    {
        if (!passed)
        {
            ++failures;
            qWarning("Switch guard failed: %s", description);
        }
    };
    QObject::connect(&item, &EUI::ESwitch::changeRejected, [&] { ++rejections; });

    item.setAsyncBeforeChange(start);
    item.click();
    if (!item.loading() || !finish)
        return 1;
    finish(false);
    finish(true);
    app.processEvents();
    check(!item.isChecked() && !item.loading(), "duplicate completion");

    item.setChecked(false);
    item.setAsyncBeforeChange(
        [&](std::function<void(bool)> done)
        {
            finish = done;
            throw std::runtime_error("denied");
        });
    item.click();
    finish(true);
    app.processEvents();
    check(!item.isChecked() && !item.loading() && rejections == 1, "late result after exception");

    item.setChecked(false);
    item.setAsyncBeforeChange(start);
    item.click();
    item.setBeforeChange([] { return true; });
    finish(true);
    app.processEvents();
    check(!item.isChecked() && !item.loading(), "replacement");
    item.click();
    check(item.isChecked(), "retry");

    item.setLoading(true);
    item.setAsyncBeforeChange(start);
    check(item.loading(), "manual loading");
    item.setLoading(false);
    item.click();
    item.setEnabled(false);
    item.setEnabled(true);
    finish(true);
    app.processEvents();
    check(item.isChecked() && !item.loading(), "disable and re-enable");

    item.click();
    item.setLoading(false);
    const auto old = finish;
    item.click();
    old(true);
    app.processEvents();
    check(item.isChecked() && item.loading(), "old result during a new request");
    finish(true);
    app.processEvents();
    check(!item.isChecked() && !item.loading() && rejections == 1, "accepted change");

    {
        EUI::ESwitch temporary;
        temporary.setAsyncBeforeChange(start);
        temporary.click();
    }
    finish(true);
    app.processEvents();

    EUI::ESwitch model;
    int changes = 0;
    QObject::connect(&model, &EUI::ESwitch::valueChanged, [&] { ++changes; });
    model.setActiveValue("yes");
    check(!changes && !model.isChecked(), "inactive switch ignores active mapping edits");
    model.setInactiveValue("no");
    model.setInactiveValue("no");
    check(changes == 1 && model.value().toString() == "no", "distinct mapped value notifications");
    model.setAsyncBeforeChange(start);
    model.click();
    model.setValue("yes");
    check(!model.loading() && model.isChecked(), "external model cancels validation");
    model.setValue("no");
    finish(true);
    app.processEvents();
    check(!model.isChecked() && !model.loading(), "old guard cannot overwrite later model values");

    model.click();
    model.setChecked(true);
    check(!model.loading() && model.isChecked(), "external checked state cancels validation");
    model.setChecked(false);
    finish(true);
    app.processEvents();
    check(!model.isChecked(), "obsolete checked result");

    model.click();
    model.setActiveValue("go");
    check(!model.loading(), "target mapping cancels validation");
    finish(true);
    app.processEvents();
    check(!model.isChecked(), "old guard cannot apply a different mapping");

    model.click();
    model.click();
    model.setActiveValue("go");
    check(model.loading(), "repeated input and identical mapping keep the request");
    finish(true);
    app.processEvents();
    check(model.isChecked() && model.value().toString() == "go", "retry after model change");
    changes = 0;
    model.setInactiveValue("stop");
    model.setActiveValue("go");
    check(!changes, "checked switch ignores unrelated or unchanged mappings");
    model.setActiveValue(1);
    model.setActiveValue(true);
    check(changes == 2 && model.value().userType() == QMetaType::Bool, "distinct mapping types");
    model.setInactiveValue(true);
    model.setChecked(false);
    check(changes == 2, "toggling identical mapped values does not notify");

    EUI::ESwitch blocked;
    blocked.setAsyncBeforeChange(start);
    blocked.click();
    {
        const QSignalBlocker mute(&blocked);
        blocked.setChecked(false);
        check(blocked.loading(), "unchanged blocked state keeps the pending request");
        blocked.setChecked(true);
        check(!blocked.loading(), "blocked signals still cancel validation");
        blocked.setChecked(false);
    }
    finish(true);
    app.processEvents();
    check(!blocked.isChecked(), "obsolete result after blocked updates");

    EUI::ESwitch pressed;
    QObject::connect(&pressed, &EUI::ESwitch::pressed, [&] { pressed.setChecked(true); });
    pressed.click();
    check(pressed.isChecked(), "model update during press");
    pressed.click();
    check(!pressed.isChecked(), "subsequent press uses the updated model");

    EUI::ESwitch types;
    types.setActiveValue(true);
    types.setInactiveValue(1);
    types.setChecked(true);
    types.setValue(1);
    check(!types.isChecked() && types.value().userType() == QMetaType::Int, "inactive int vs active bool");
    types.setValue(true);
    check(types.isChecked() && types.value().userType() == QMetaType::Bool, "active bool vs inactive int");

    qInfo("Switch guard failures: %d", failures);
    return failures;
}
