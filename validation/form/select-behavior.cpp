#include <QDir>
#include <QFile>
#include <QTest>
#include <QLabel>
#include <thread>
#include <stdexcept>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "ESelect.h"
#include "ECascader.h"
#include "ETimeSelect.h"
#include "ETreeSelect.h"
#include "style/ETheme.h"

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
    else if (filter == "derived")
    {
        EUI::ETimeSelect time;
        time.setAttribute(Qt::WA_DontShowOnScreen);
        check("time-range", time.setRange(QTime(8, 0), QTime(9, 0), 30), true);
        check("time-options", QJsonArray::fromStringList(time.timeOptions()), QJsonArray{"08:00", "08:30", "09:00"});
        time.setValue("08:30");
        time.setEditable(true);
        check("time-commit", time.commitInput("09:00"), true);
        check("time-value", time.value().toString(), "09:00");
        check("time-invalid", time.commitInput("25:00"), false);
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
        cascader.setOptions({QVariantMap{{"label", "Parent"},
                                         {"value", "p"},
                                         {"children", QVariantList{QVariantMap{{"label", "Child"}, {"value", "c"}}}}}});
        check("cascader-path", cascader.commitPath({"p", "c"}), true);
        check("cascader-value", QJsonValue::fromVariant(cascader.value()), QJsonArray{"p", "c"});
        cascader.open();
        check("cascader-popup", bool(cascader.findChild<QFrame *>("selectPopup")), true);
        cascader.close();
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
