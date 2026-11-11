#include <QDir>
#include <QMouseEvent>
#include <QPainter>
#include <QFile>
#include <QTest>
#include <memory>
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
#include <QQuickItemGrabResult>

#include "EListbox.h"
#include "EInput.h"
#include "EClip.h"
#include "EOrderList.h"
#include "EContainer.h"
#include "style/ETheme.h"

class ListboxContent : public QWidget
{
public:
    explicit ListboxContent(QWidget *parent) : QWidget(parent) {}

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor(property("selected").toBool() ? "#c06080" : "#6080c0"));
    }
};
class ListboxFilter : public QObject
{
public:
    std::function<void(QObject *, QEvent *)> callback;
    bool eventFilter(QObject *object, QEvent *event) override
    {
        QPointer<QObject> guard(object);
        if (callback)
            callback(object, event);
        return !guard;
    }
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: listbox_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool order : {false, true})
        for (bool dark : {false, true})
            for (const QString &variant : {QString("default"),
                                           QString("empty"),
                                           QString("selected"),
                                           QString("multiple"),
                                           QString("disabled"),
                                           QString("disabled-row"),
                                           QString("rich"),
                                           QString("long"),
                                           QString("narrow"),
                                           QString("short"),
                                           QString("filterable"),
                                           QString("filter"),
                                           QString("filter-empty"),
                                           QString("value-key"),
                                           QString("select"),
                                           QString("navigate"),
                                           QString("hover"),
                                           QString("focus"),
                                           QString("move-item"),
                                           QString("move-selected"),
                                           QString("resize"),
                                           QString("click"),
                                           QString("checkbox-click"),
                                           QString("click-twice"),
                                           QString("navigate-up"),
                                           QString("numeric-selection"),
                                           QString("filter-click"),
                                           QString("model-replace"),
                                           QString("custom"),
                                           QString("custom-selected"),
                                           QString("custom-click"),
                                           QString("key-enter"),
                                           QString("drag"),
                                           QString("invalid-select"),
                                           QString("duplicate-values"),
                                           QString("custom-reset"),
                                           QString("locale"),
                                           QString("all-disabled"),
                                           QString("type-values"),
                                           QString("gap-click"),
                                           QString("theme-change"),
                                           QString("odd"),
                                           QString("clipped"),
                                           QString("primitive-values"),
                                           QString("disabled-string")})
            {
                const QString name =
                    QString("%1-%2-%3").arg(order ? "order" : "list", dark ? "dark" : "light", variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const int width    = variant == "narrow" ? 121
                                     : order             ? 340
                                                         : 260,
                          height   = variant == "short" ? 80
                                     : order            ? 280
                                                        : 240;
                QVariantList model = {"Alpha", "Beta", "Gamma", "Delta"};
                if (variant == "empty")
                    model.clear();
                if (variant == "rich")
                    model = {"<b>Alpha</b>", "<i>Beta</i>", "中文内容"};
                if (variant == "long")
                    model = {"A very long label 中文内容 that exceeds the available width",
                             "Another long label 中文内容 that exceeds the available width"};
                if (variant == "disabled-row")
                    model = {QVariantMap{{"label", "Alpha"}, {"value", "a"}},
                             QVariantMap{{"label", "Disabled"}, {"value", "b"}, {"disabled", true}},
                             QVariantMap{{"label", "Gamma"}, {"value", "c"}}};
                if (variant == "value-key")
                    model = {QVariantMap{{"name", "Named first"}, {"key", 1}},
                             QVariantMap{{"name", "Named second"}, {"key", "1"}}};
                const bool multiple = order || variant == "multiple" || variant == "checkbox-click" ||
                                      variant == "click-twice" || variant == "duplicate-values" ||
                                      variant == "type-values";
                const bool filterable = variant.startsWith("filter");
                QVariantList values   = variant == "selected" || variant == "multiple" || variant.startsWith("move")
                                            ? QVariantList{"Beta", "Gamma"}
                                            : QVariantList{};
                if (variant == "numeric-selection")
                {
                    model  = {QVariantMap{{"label", "One"}, {"value", 1}},
                             QVariantMap{{"label", "False"}, {"value", false}},
                             {"Other"}};
                    values = {1.0};
                }
                if (variant == "duplicate-values")
                    values = {"Alpha", "Alpha"};
                if (variant == "all-disabled")
                    model = {QVariantMap{{"label", "First"}, {"disabled", true}},
                             QVariantMap{{"label", "Last"}, {"disabled", true}}};
                if (variant == "type-values")
                {
                    model  = {QVariantMap{{"label", "Zero"}, {"value", 0}},
                             QVariantMap{{"label", "False"}, {"value", false}},
                             QVariantMap{{"label", "String zero"}, {"value", "0"}}};
                    values = {false};
                }
                if (variant == "primitive-values")
                    model = {QVariant(), false, 0, QString(""), QString("Text")};
                if (variant == "disabled-string")
                    model = {QVariantMap{{"label", "Disabled"}, {"disabled", "false"}},
                             QVariantMap{{"label", "Empty"}, {"disabled", ""}}};
                auto data =
                    QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact));
                auto selected = QString::fromUtf8(
                    QJsonDocument(QJsonArray::fromVariantList(values)).toJson(QJsonDocument::Compact));
                QString properties =
                    QString("model:%1;values:%2;filterable:%3;enabled:%4;")
                        .arg(data, selected, filterable ? "true" : "false", variant == "disabled" ? "false" : "true");
                if (!order)
                    properties += QString("multiple:%1;value:%2;")
                                      .arg(multiple ? "true" : "false", variant == "selected" ? "'Beta'" : "null");
                if (variant.startsWith("custom"))
                    properties += "itemDelegate:Component{Rectangle{color:selected?'#c06080':'#6080c0'}}";
                if (variant == "value-key")
                    properties += "labelKey:'name';valueKey:'key';";
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import QtQuick 2.15\nimport EUI "
                                          "1.0\nRectangle{width:500;height:420;color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:{ETheme.setDark(%1);ELocale.language='en_US'}%2{"
                                          "objectName:'reference';x:30;y:30;width:%3;height:%4;%5}}")
                                      .arg(dark ? "true" : "false", order ? "EOrderList" : "EListbox")
                                      .arg(width)
                                      .arg(height)
                                      .arg(properties)
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(500, 420);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(500, 420);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                QWidget *widget =
                    order ? static_cast<QWidget *>(new EUI::EOrderList(&owner)) : new EUI::EListbox(&owner);
                auto *ordering = order ? static_cast<EUI::EOrderList *>(widget) : nullptr;
                auto *list     = ordering ? ordering->view() : static_cast<EUI::EListbox *>(widget);
                list->setMultiple(multiple);
                list->setFilterable(filterable);
                if (variant == "value-key")
                {
                    list->setLabelKey("name");
                    if (ordering)
                        ordering->setValueKey("key");
                    else
                        list->setValueKey("key");
                }
                if (ordering)
                {
                    ordering->setModel(model);
                    ordering->setValues(values);
                }
                else
                {
                    list->setModelData(model);
                    list->setSelectedValues(values);
                    if (variant == "selected")
                        list->setValue("Beta");
                }
                if (variant.startsWith("custom"))
                {
                    list->setItemFactory([](const QVariant &, bool, QWidget *parent)
                                         { return new ListboxContent(parent); });
                }
                widget->setGeometry(30, 30, width, height);
                widget->setEnabled(variant != "disabled");
                owner.show();
                widget->show();
                QTest::qWait(60);
                const auto eval = [&](QString code)
                {
                    QQmlExpression e(qmlContext(reference), reference, code);
                    auto result = e.evaluate();
                    if (e.hasError())
                        qFatal("%s", qPrintable(e.error().toString()));
                    return result;
                };
                if (filterable)
                {
                    eval(order ? "children[0].children[0].hoverEnabled=false" : "children[0].hoverEnabled=false");
                }
                bool a = true, b = true;
                auto *referenceList = order ? reference->childItems().first() : reference;
                QSignalSpy originalActivated(referenceList, SIGNAL(itemClicked(QVariant, int)));
                QSignalSpy actualActivated(list, &EUI::EListbox::itemActivated);
                QSignalSpy originalEdited(referenceList, SIGNAL(changed(QVariant)));
                QSignalSpy actualEdited(list, &EUI::EListbox::changed);

                if (variant == "filter" || variant == "filter-empty")
                {
                    eval(QString("%1filterText='%2'")
                             .arg(order ? "children[0]." : "", variant == "filter" ? "a" : "zzz"));
                    list->setFilterText(variant == "filter" ? "a" : "zzz");
                }
                if (variant == "select")
                {
                    a = eval(order ? "children[0].select(1)" : "select(1)").toBool();
                    b = list->select(1);
                }
                if (variant == "all-disabled")
                {
                    a = eval(order ? "children[0].navigate(1)" : "navigate(1)").toBool();
                    b = list->navigate(1);
                }
                if (variant == "custom-reset")
                {
                    eval("itemDelegate=null");
                    list->setItemFactory({});
                }
                if (variant == "locale")
                {
                    eval("model=[];ELocale.language='zh_CN'");
                    if (ordering)
                        ordering->setModel({});
                    else
                        list->setModelData({});
                    list->setLocale(QLocale("zh_CN"));
                }
                if (variant == "theme-change")
                {
                    eval(QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                    EUI::ETheme::instance()->setDark(!dark);
                    palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                    owner.setPalette(palette);
                }
                if (variant == "gap-click")
                {
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 80));
                    QTest::mouseClick(list->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(62, 42));
                }
                if (variant == "disabled-string")
                {
                    a = eval(order ? "children[0].select(0)" : "select(0)").toBool();
                    b = list->select(0);
                }
                if (variant == "invalid-select")
                {
                    a = eval(order ? "children[0].select(-1)" : "select(-1)").toBool();
                    b = list->select(-1);
                }
                if (variant == "duplicate-values")
                {
                    a = eval(order ? "children[0].select(0)" : "select(0)").toBool();
                    b = list->select(0);
                }
                if (variant == "key-enter")
                {
                    eval(order ? "children[0].forceActiveFocus();children[0].navigate(1)"
                               : "forceActiveFocus();navigate(1)");
                    list->navigate(1);
                    QApplication::setActiveWindow(&owner);
                    list->setFocus();
                    QTest::keyClick(&view, Qt::Key_Space);
                    QTest::keyClick(list, Qt::Key_Space);
                }
                if (variant == "drag" && order)
                {
                    auto send = [&](QEvent::Type type, QPoint point, Qt::MouseButton button, Qt::MouseButtons buttons)
                    {
                        QPoint local = point - QPoint(38, 38);
                        QMouseEvent event(type,
                                          QPointF(local),
                                          QPointF(local),
                                          QPointF(list->viewport()->mapToGlobal(local)),
                                          button,
                                          buttons,
                                          Qt::NoModifier);
                        QApplication::sendEvent(list->viewport(), &event);
                    };
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 58));
                    send(QEvent::MouseButtonPress, QPoint(100, 58), Qt::LeftButton, Qt::LeftButton);
                    QTest::mouseMove(&view, QPoint(100, 146), 80);
                    send(QEvent::MouseMove, QPoint(100, 146), Qt::NoButton, Qt::LeftButton);
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(100, 146), 50);
                    send(QEvent::MouseButtonRelease, QPoint(100, 146), Qt::LeftButton, Qt::NoButton);
                }
                if (variant == "custom-selected")
                {
                    a = eval(order ? "children[0].select(0)" : "select(0)").toBool();
                    b = list->select(0);
                }
                if (variant == "navigate-up")
                {
                    a = eval(order ? "children[0].navigate(-1)" : "navigate(-1)").toBool();
                    b = list->navigate(-1);
                }
                if (variant == "numeric-selection" && order)
                {
                    a = eval("moveSelected('bottom')").toBool();
                    b = ordering->moveSelected("bottom");
                }
                if (variant == "filter-click")
                {
                    eval(QString("%1filterText='ta'").arg(order ? "children[0]." : ""));
                    list->setFilterText("ta");
                }
                if (variant == "model-replace")
                {
                    model = {"New first", "New last"};
                    reference->setProperty("model", model);
                    if (ordering)
                        ordering->setModel(model);
                    else
                        list->setModelData(model);
                }
                if (variant == "click" || variant == "checkbox-click" || variant == "click-twice" ||
                    variant == "filter-click" || variant == "custom-click")
                {
                    QApplication::setActiveWindow(&owner);
                    QTest::qWait(40);
                    const int y = filterable ? 98 : 58;
                    const int x = variant == "checkbox-click" ? 57 : 100;
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(x, y));
                    QTest::mouseClick(list->viewport(),
                                      Qt::LeftButton,
                                      Qt::NoModifier,
                                      QPoint(x - 38, y - 30 - (filterable ? 48 : 8)));
                    if (variant == "click-twice")
                    {
                        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(x, y));
                        QTest::mouseClick(list->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(x - 38, y - 38));
                    }
                }
                if (variant == "navigate")
                {
                    a = eval(order ? "children[0].navigate(1);children[0].navigate(1)" : "navigate(1);navigate(1)")
                            .toBool();
                    b = list->navigate(1) && list->navigate(1);
                }
                if (variant == "focus")
                {
                    eval(order ? "children[0].forceActiveFocus()" : "forceActiveFocus()");
                    QApplication::setActiveWindow(&owner);
                    list->setFocus();
                }
                if (variant == "hover")
                {
                    QTest::mouseMove(&view, QPoint(70, 55));
                    QTest::mouseMove(list->viewport(), QPoint(40, 17));
                }
                if (variant == "move-item" && order)
                {
                    a = eval("moveItem(0,3)").toBool();
                    b = ordering->moveItem(0, 3);
                }
                if (variant == "move-selected" && order)
                {
                    a = eval("moveSelected('down')").toBool();
                    b = ordering->moveSelected("down");
                }
                if (variant == "resize")
                {
                    reference->setWidth(width - 37);
                    widget->resize(width - 37, height);
                }
                if (variant == "filter" || variant == "filter-empty" || variant == "filterable")
                {
                    auto *search = list->findChild<EUI::EInput *>();
                    if (search)
                    {
                        QEvent leave(QEvent::Leave);
                        QApplication::sendEvent(search, &leave);
                        search->setAttribute(Qt::WA_UnderMouse, false);
                    }
                }
                if (variant == "clipped")
                {
                    auto *clip = new QQuickItem(view.contentItem());
                    clip->setPosition(QPointF(30, 30));
                    clip->setSize(reference->size());
                    clip->setClip(true);
                    reference->setParentItem(clip);
                    reference->setPosition({});
                    auto *panel = new EUI::EClip(&owner);
                    delete panel->contentLayout();
                    panel->setGeometry(widget->geometry());
                    widget->setParent(panel);
                    widget->move(0, 0);
                    panel->show();
                    widget->show();
                }
                QTest::qWait(240);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timed out");
                auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                     actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maximum = 0;
                for (int y = 0; y < 420; ++y)
                    for (int x = 0; x < 500; ++x)
                    {
                        auto p = original.pixelColor(x, y), q = actual.pixelColor(x, y);
                        int delta =
                            qMax(qAbs(p.red() - q.red()), qMax(qAbs(p.green() - q.green()), qAbs(p.blue() - q.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const auto referenceValues =
                    QJsonDocument::fromJson(eval("JSON.stringify(values)").toString().toUtf8());
                const auto actualValues   = QJsonDocument(QJsonArray::fromVariantList(list->selectedValues()));
                const auto referenceModel = QJsonDocument::fromJson(eval("JSON.stringify(model)").toString().toUtf8());
                const auto actualModel    = QJsonDocument(QJsonArray::fromVariantList(list->modelData()));
                const int originalCurrent = eval("view.currentIndex").toInt();
                int actualCurrent         = -1;
                for (int i = 0; i <= list->currentRow(); ++i)
                    if (!list->item(i)->isHidden())
                        ++actualCurrent;
                const bool state = widget->sizeHint() ==
                                       QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                                   a == b && referenceValues == actualValues && referenceModel == actualModel &&
                                   originalCurrent == actualCurrent &&
                                   originalActivated.size() == actualActivated.size() &&
                                   originalEdited.size() == actualEdited.size();
                const bool matched = state && !different;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"stateMatched", state},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"referenceActivated", originalActivated.size()},
                                           {"widgetsActivated", actualActivated.size()},
                                           {"referenceEdited", originalEdited.size()},
                                           {"widgetsEdited", actualEdited.size()},
                                           {"referenceCurrent", originalCurrent},
                                           {"widgetsCurrent", actualCurrent},
                                           {"referenceReturn", a},
                                           {"widgetsReturn", b},
                                           {"widgetsWidth", widget->width()},
                                           {"widgetsHeight", widget->height()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](QString name, bool pass)
        {
            qInfo() << name << pass;
            samples.append(QJsonObject{{"case", name}, {"matched", pass}});
            failures += !pass;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        {
            auto *list = new EUI::EListbox(&owner);
            QPointer<EUI::EListbox> safe(list);
            list->setMultiple(true);
            list->setModelData({"First", "Second"});
            QObject::connect(list, &EUI::EListbox::selectedValuesChanged, &owner, [&] { delete safe.data(); });
            list->select(0);
            check("select-notification-deletes-owner", !safe);
        }
        {
            auto *list = new EUI::EListbox(&owner);
            QPointer<EUI::EListbox> safe(list);
            list->setReorderable(true);
            list->setModelData({"First", "Second"});
            QObject::connect(list, &EUI::EListbox::reorderRequested, &owner, [&] { delete safe.data(); });
            list->reorder(0, 1);
            check("reorder-notification-deletes-owner", !safe);
        }
        {
            EUI::EListbox list(&owner);
            list.setMultiple(true);
            list.setModelData({"First", "Second"});
            QObject::connect(&list, &EUI::EListbox::changed, &owner, [&] { list.setModelData({"Replacement"}); });
            list.select(1);
            check("select-replaces-model", list.count() == 1 && list.item(0)->text() == "Replacement");
        }
        {
            auto *list = new EUI::EListbox(&owner);
            QPointer<EUI::EListbox> safe(list);
            QPointer<QWidget> returned;
            list->setModelData({"First"});
            list->setItemFactory(
                [&](const QVariant &, bool, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    returned = new ListboxContent(nullptr);
                    return returned;
                });
            check("factory-deletes-owner", !safe && !returned);
        }
        {
            EUI::EListbox list(&owner);
            list.setModelData({"First"});
            bool changed = false;
            list.setItemFactory(
                [&](const QVariant &, bool, QWidget *parent) -> QWidget *
                {
                    if (!changed)
                    {
                        changed = true;
                        list.setModelData({});
                    }
                    return new ListboxContent(parent);
                });
            check("factory-changes-model", list.modelData().isEmpty() && list.count() == 0);
        }
        {
            EUI::EListbox list(&owner);
            list.setModelData({"First"});
            list.setItemFactory([&](const QVariant &, bool, QWidget *) -> QWidget * { return &owner; });
            check("factory-ancestor-rejected", !owner.parentWidget() && list.count() == 1);
        }
        {
            auto *list = new EUI::EListbox(&owner);
            QPointer<EUI::EListbox> safe(list);
            list->setModelData({"First"});
            list->setItemFactory(
                [&](const QVariant &, bool, QWidget *parent) -> QWidget *
                {
                    auto *widget = new ListboxContent(parent);
                    QObject::connect(widget, &QObject::destroyed, &owner, [&] { delete safe.data(); });
                    return widget;
                });
            list->setItemFactory({});
            check("old-content-deletes-owner", !safe);
        }
        {
            auto *order = new EUI::EOrderList(&owner);
            QPointer<EUI::EOrderList> safe(order);
            order->resize(340, 280);
            owner.show();
            order->show();
            auto *button = order->findChild<EUI::EButton *>();
            if (!button)
                qFatal("Button missing");
            ListboxFilter filter;
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::Move)
                    delete safe.data();
            };
            button->installEventFilter(&filter);
            order->resize(380, 280);
            check("layout-callback-deletes-owner", !safe);
        }
        {
            auto *list = new EUI::EListbox(&owner);
            QPointer<EUI::EListbox> safe(list);
            ListboxFilter filter;
            list->setMultiple(true);
            list->setModelData({"First"});
            list->setItemFactory(
                [&](const QVariant &, bool, QWidget *parent) -> QWidget *
                {
                    auto *content = new ListboxContent(parent);
                    content->installEventFilter(&filter);
                    return content;
                });
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::DynamicPropertyChange)
                    delete safe.data();
            };
            list->select(0);
            check("selected-property-deletes-owner", !safe);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Report failed");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"total", samples.size()}, {"failures", failures}}).toJson());
    qInfo("Listbox %d/%d passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
