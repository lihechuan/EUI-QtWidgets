#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <stdexcept>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QVariantAnimation>
#include <QQuickItemGrabResult>
#include <QDynamicPropertyChangeEvent>

#include "EList.h"
#include "EListy.h"
#include "EListbox.h"
#include "ELoading.h"
#include "EListItem.h"
#include "EContainer.h"
#include "style/ETheme.h"

class ContextFilter : public QObject
{
protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == QEvent::DynamicPropertyChange &&
            static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "itemData" && onData)
            onData();
        return false;
    }

public:
    std::function<void()> onData;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("Usage: list_parity imports output [filter]");
    QDir out(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(out.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool listy : {false, true})
        for (bool dark : {false, true})
            for (const QString &variant : {QString("default"),
                                           QString("empty"),
                                           QString("primitive"),
                                           QString("many"),
                                           QString("bordered"),
                                           QString("header"),
                                           QString("footer"),
                                           QString("pagination"),
                                           QString("page"),
                                           QString("grid"),
                                           QString("custom"),
                                           QString("custom-height"),
                                           QString("group"),
                                           QString("sticky"),
                                           QString("scroll"),
                                           QString("narrow"),
                                           QString("resize"),
                                           QString("click"),
                                           QString("grid3"),
                                           QString("grid-odd"),
                                           QString("custom-short"),
                                           QString("custom-zero"),
                                           QString("disabled"),
                                           QString("group-error"),
                                           QString("split-off"),
                                           QString("clear"),
                                           QString("model-replace"),
                                           QString("page-invalid"),
                                           QString("key-scroll"),
                                           QString("typed-values"),
                                           QString("null-label"),
                                           QString("group-types"),
                                           QString("group-null"),
                                           QString("group-title"),
                                           QString("group-custom"),
                                           QString("virtual-off"),
                                           QString("overscan-zero"),
                                           QString("empty-text"),
                                           QString("header-custom"),
                                           QString("footer-custom"),
                                           QString("page-shrink"),
                                           QString("key-number"),
                                           QString("empty-object"),
                                           QString("false-title"),
                                           QString("item-disabled"),
                                           QString("header-both"),
                                           QString("footer-both"),
                                           QString("grid-fraction"),
                                           QString("sticky-boundary"),
                                           QString("sticky-empty"),
                                           QString("scroll-null"),
                                           QString("scroll-blank"),
                                           QString("scroll-hex"),
                                           QString("scroll-invalid"),
                                           QString("scroll-infinite"),
                                           QString("scroll-align-invalid"),
                                           QString("key-offset-null"),
                                           QString("key-offset-blank"),
                                           QString("key-bottom"),
                                           QString("key-duplicate"),
                                           QString("group-top"),
                                           QString("page-zero"),
                                           QString("loading-empty"),
                                           QString("loading-rows"),
                                           QString("loading-switch")})
            {
                const auto name = QString("%1-%2-%3").arg(listy ? "listy" : "list", dark ? "dark" : "light", variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                if (listy && (variant == "split-off" || variant.startsWith("grid") || variant == "bordered" ||
                              variant == "header" || variant == "footer" || variant == "pagination" ||
                              variant == "page" || variant == "grid"))
                    continue;
                if (!listy && (variant.startsWith("group") || variant.startsWith("sticky") ||
                               variant.startsWith("key-") || variant.startsWith("scroll-")))
                    continue;
                if (listy && (variant == "empty-text" || variant == "header-custom" || variant == "footer-custom" ||
                              variant == "header-both" || variant == "footer-both" || variant == "page-shrink" ||
                              variant == "page-zero" || variant.startsWith("loading")))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                int width = variant == "grid-odd" ? 241 : variant == "narrow" ? 181 : 360, height = 260;
                QVariantList data;
                for (int i = 0;
                     i < (variant == "many" || variant == "scroll" || variant == "pagination" || variant == "page" ||
                                  variant.startsWith("sticky") || variant.startsWith("scroll-") ||
                                  variant.startsWith("key-") || variant == "group-top"
                              ? 18
                              : 3);
                     ++i)
                    data.append(QVariantMap{{"key", i},
                                            {"title", QString("Item %1").arg(i)},
                                            {"description", QString("Description %1").arg(i)},
                                            {"group", i % 2 ? "Beta" : "Alpha"}});
                if (variant == "empty")
                    data.clear();
                if (variant == "primitive")
                    data = {"First", "Second", "Third"};
                if (variant == "typed-values")
                    data = {QVariant(), true, false, 0, 42};
                if (variant == "null-label")
                    data = {QVariantMap{{"label", QVariant()}, {"title", "Fallback"}},
                            QVariantMap{{"label", false}},
                            QVariantMap{{"label", 0}}};
                if (variant == "group-types")
                    data = {QVariantMap{{"title", "Bool"}, {"group", true}},
                            QVariantMap{{"title", "Number"}, {"group", 1}},
                            QVariantMap{{"title", "String"}, {"group", "1"}}};
                if (variant == "group-null")
                    data = {QVariantMap{{"title", "Null"}, {"group", QJsonValue(QJsonValue::Null).toVariant()}}};
                if (variant == "empty-text" || variant == "loading-empty")
                    data.clear();
                if (variant == "empty-object")
                    data = {QVariantMap{}};
                if (variant == "false-title")
                    data = {QVariantMap{{"title", false}}, QVariantMap{{"title", 0}}};
                if (variant == "item-disabled")
                {
                    auto first        = data[0].toMap();
                    first["disabled"] = true;
                    data[0]           = first;
                }
                if (variant == "sticky-empty")
                    for (auto &raw : data)
                    {
                        auto row     = raw.toMap();
                        row["group"] = "";
                        raw          = row;
                    }
                if (variant == "key-duplicate")
                    data.append(data[1]);
                QString props;
                if (!listy)
                {
                    props += QString("bordered:%1;").arg(variant == "bordered" ? "true" : "false");
                    if (variant == "header" || variant == "header-both")
                        props += "headerText:'Header';";
                    if (variant == "footer" || variant == "footer-both")
                        props += "footerText:'Footer';";
                    if (variant == "pagination" || variant == "page")
                        props += "pagination:true;pageSize:4;";
                    if (variant == "page-shrink")
                        props += "pagination:true;pageSize:1;";
                    if (variant == "page-zero")
                        props += "pagination:true;pageSize:0;";
                    if (variant == "loading-empty" || variant == "loading-rows")
                        props += "loading:true;";
                    if (variant == "empty-text")
                        props += "emptyText:'No entries';";
                    if (variant == "header-custom" || variant == "footer-custom" || variant == "header-both" ||
                        variant == "footer-both")
                        props += QString("%1Delegate:Component{Rectangle{implicitHeight:30;color:'#c06080'}}")
                                     .arg(variant.startsWith("header") ? "header" : "footer");
                    if (variant.startsWith("grid"))
                        props += variant == "grid3"           ? "grid:({columns:3});"
                                 : variant == "grid-fraction" ? "grid:({columns:2.8});"
                                                              : "grid:({columns:2});";
                }
                if (variant.startsWith("custom"))
                    props += QString("itemDelegate:Component{Rectangle{implicitHeight:%1;color:'#c06080'}}")
                                 .arg(variant == "custom-short"  ? 12
                                      : variant == "custom-zero" ? 0
                                      : variant == "custom"      ? 34
                                                                 : 76);
                if (listy && (variant == "group" || variant == "group-top" || variant.startsWith("sticky")))
                    props += QString("group:({key:'group'});sticky:%1;")
                                 .arg(variant.startsWith("sticky") ? "true" : "false");
                if (listy && (variant == "sticky-boundary" || variant == "sticky-empty"))
                    props += "virtual:false;";
                if (listy && variant == "group-top")
                    props += "virtual:false;";
                if (listy && variant.startsWith("group-") && variant != "group-error" && variant != "group-top")
                {
                    props += variant == "group-title"
                                 ? "group:({key:'group',title:function(key,items){return key+':'+items.length}});"
                                 : "group:({key:'group'});";
                    if (variant == "group-custom")
                        props += "groupHeaderDelegate:Component{Rectangle{implicitHeight:24;color:'#c06080'}}";
                }
                if (listy && variant == "virtual-off")
                    props += "virtual:false;";
                if (listy && variant == "overscan-zero")
                    props += "overscan:0;";
                if (variant == "split-off")
                    props += "split:false;";
                if (variant == "disabled")
                    props += "enabled:false;";
                if (variant == "group-error")
                    props += "group:({key:'missing'});";
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15\nimport EUI "
                            "1.0\nRectangle{width:560;height:400;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);%2{objectName:'reference';x:20;y:20;width:%3;height:%4;"
                            "items:%5;%6}}")
                        .arg(dark ? "true" : "false", listy ? "EListy" : "EList")
                        .arg(width)
                        .arg(height)
                        .arg(QString::fromUtf8(
                                 QJsonDocument(QJsonArray::fromVariantList(data)).toJson(QJsonDocument::Compact)),
                             props)
                        .toUtf8(),
                    QUrl());
                QObject *root = component.create();
                if (!root)
                    qFatal("%s: %s", qPrintable(name), qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(560, 400);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(560, 400);
                owner.setAutoFillBackground(true);
                auto pal = owner.palette();
                pal.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(pal);
                auto *widget = listy ? new EUI::EListy(&owner) : new EUI::EList(&owner);
                widget->setGeometry(20, 20, width, height);
                if (variant == "bordered")
                    widget->setBordered(true);
                if (variant == "header" || variant == "header-both")
                    widget->setHeaderText("Header");
                if (variant == "footer" || variant == "footer-both")
                    widget->setFooterText("Footer");
                if (variant == "pagination" || variant == "page")
                {
                    widget->setPagination(true);
                    widget->setPageSize(4);
                }
                if (variant == "page-shrink")
                {
                    widget->setPagination(true);
                    widget->setPageSize(1);
                }
                if (variant == "page-zero")
                {
                    widget->setPagination(true);
                    widget->setPageSize(0);
                }
                if (variant == "loading-empty" || variant == "loading-rows")
                    widget->setLoading(true);
                if (variant == "empty-text")
                    widget->setEmptyText("No entries");
                if (variant == "header-custom" || variant == "footer-custom" || variant == "header-both" ||
                    variant == "footer-both")
                {
                    auto *slot = new QWidget;
                    slot->setFixedHeight(30);
                    slot->setAutoFillBackground(true);
                    auto palette = slot->palette();
                    palette.setColor(QPalette::Window, QColor("#c06080"));
                    slot->setPalette(palette);
                    if (variant.startsWith("header"))
                        widget->setHeaderWidget(slot);
                    else
                        widget->setFooterWidget(slot);
                }
                if (variant.startsWith("grid"))
                    widget->setGrid(QVariantMap{{"columns",
                                                 variant == "grid3"           ? 3
                                                 : variant == "grid-fraction" ? 2.8
                                                                              : 2}});
                if (variant.startsWith("custom"))
                    widget->setItemFactory(
                        [=](const QVariant &, int, QWidget *parent)
                        {
                            auto *w = new QWidget(parent);
                            w->setFixedHeight(variant == "custom-short"  ? 12
                                              : variant == "custom-zero" ? 0
                                              : variant == "custom"      ? 34
                                                                         : 76);
                            w->setAutoFillBackground(true);
                            auto pal = w->palette();
                            pal.setColor(QPalette::Window, QColor("#c06080"));
                            w->setPalette(pal);
                            return w;
                        });
                if (listy && (variant == "group" || variant == "group-top" || variant.startsWith("sticky")))
                {
                    widget->setGroup("group");
                    widget->setSticky(variant.startsWith("sticky"));
                    if (variant != "sticky")
                        widget->setVirtual(false);
                }
                if (listy && variant.startsWith("group-") && variant != "group-error" && variant != "group-top")
                {
                    widget->setGroup("group");
                    if (variant == "group-title")
                        widget->setGroupTitleMethod([](const QVariant &key, const QVariantList &items)
                                                    { return key.toString() + ':' + QString::number(items.size()); });
                    if (variant == "group-custom")
                        widget->setGroupHeaderFactory(
                            [](const QVariant &, const QString &, QWidget *parent)
                            {
                                auto *header = new QWidget(parent);
                                header->setFixedHeight(24);
                                header->setAutoFillBackground(true);
                                auto palette = header->palette();
                                palette.setColor(QPalette::Window, QColor("#c06080"));
                                header->setPalette(palette);
                                return header;
                            });
                }
                if (listy && variant == "virtual-off")
                    widget->setVirtual(false);
                if (listy && variant == "overscan-zero")
                    widget->setOverscan(0);
                if (variant == "split-off")
                    widget->setSplit(false);
                if (variant == "disabled")
                    widget->setEnabled(false);
                if (variant == "group-error")
                    widget->setGroup("missing");
                widget->setModelData(data);
                owner.show();
                widget->show();
                QTest::qWait(80);
                const auto eval = [&](QString code)
                {
                    QQmlExpression e(qmlContext(reference), reference, code);
                    auto r = e.evaluate();
                    if (e.hasError())
                        qFatal("%s", qPrintable(e.error().toString()));
                    return r;
                };
                QSignalSpy clicks(widget, &EUI::EList::itemActivated), pages(widget, &EUI::EList::pageChanged);
                QSignalSpy originalClicks(reference, SIGNAL(itemClicked(QVariant, int))),
                    originalPages(reference, listy ? SIGNAL(itemClicked(QVariant, int)) : SIGNAL(pageChanged(int)));
                bool returns = true;
                if (variant == "loading-switch")
                {
                    eval("loading=true");
                    widget->setLoading(true);
                }
                if (listy && variant.startsWith("scroll-"))
                {
                    QVariantMap config;
                    QString expression;
                    if (variant == "scroll-null")
                    {
                        config     = {{"top", QVariant()}};
                        expression = "scrollTo({top:null})";
                    }
                    if (variant == "scroll-blank")
                    {
                        config     = {{"top", " "}};
                        expression = "scrollTo({top:' '})";
                    }
                    if (variant == "scroll-hex")
                    {
                        config     = {{"top", "0x64"}};
                        expression = "scrollTo({top:'0x64'})";
                    }
                    if (variant == "scroll-invalid")
                    {
                        config     = {{"top", "bad"}};
                        expression = "scrollTo({top:'bad'})";
                    }
                    if (variant == "scroll-infinite")
                    {
                        config     = {{"top", qInf()}};
                        expression = "scrollTo({top:Infinity})";
                    }
                    if (variant == "scroll-align-invalid")
                    {
                        config     = {{"key", 1}, {"align", "left"}};
                        expression = "scrollTo({key:1,align:'left'})";
                    }
                    returns = eval(expression).toBool() == widget->scrollTo(config);
                }
                if (listy && (variant == "key-offset-null" || variant == "key-offset-blank"))
                {
                    const bool blank = variant.endsWith("blank");
                    returns          = eval(blank ? "scrollTo({key:3,align:'top',offset:' '})"
                                                  : "scrollTo({key:3,align:'top',offset:null})")
                                  .toBool() ==
                              widget->scrollTo(QVariantMap{
                                  {"key", 3}, {"align", "top"}, {"offset", blank ? QVariant(" ") : QVariant()}});
                }
                if (listy && variant == "key-bottom")
                    returns = eval("scrollTo({key:10,align:'bottom',offset:7})").toBool() ==
                              widget->scrollTo(QVariantMap{{"key", 10}, {"align", "bottom"}, {"offset", 7}});
                if (listy && variant == "key-duplicate")
                    returns = eval("scrollTo({key:1})").toBool() == widget->scrollTo(QVariantMap{{"key", 1}});
                if (listy && variant == "group-top")
                    returns = eval("scrollTo({groupKey:'Beta',align:'top'})").toBool() ==
                              widget->scrollTo(QVariantMap{{"groupKey", "Beta"}, {"align", "top"}});
                if (variant == "page-shrink")
                {
                    eval("setPage(3);items=[{title:'Current'}]");
                    widget->setPage(3);
                    widget->setModelData({QVariantMap{{"title", "Current"}}});
                }
                if (variant == "key-number" && listy)
                    returns = eval("scrollTo({key:1.0,align:'top'})").toBool() ==
                              widget->scrollTo(QVariantMap{{"key", 1.0}, {"align", "top"}});
                if (variant == "clear")
                {
                    eval("items=[]");
                    widget->setModelData({});
                }
                if (variant == "model-replace")
                {
                    eval("items=[{title:'Changed',description:'New'}]");
                    widget->setModelData({QVariantMap{{"title", "Changed"}, {"description", "New"}}});
                }
                if (variant == "page-invalid" && !listy)
                    returns = eval("setPage(0)").toBool() == widget->setPage(0);
                if (variant == "disabled")
                    returns = listy ? eval("scrollTo(20)").toBool() == widget->scrollTo(20.)
                                    : eval("setPage(1)").toBool() == widget->setPage(1);
                if (variant == "key-scroll" && listy)
                    returns = eval("scrollTo({key:9,align:'top'})").toBool() ==
                              widget->scrollTo(QVariantMap{{"key", 9}, {"align", "top"}});
                if (variant == "page")
                    returns = eval("setPage(2)").toBool() == widget->setPage(2);
                if (variant == "scroll" || variant.startsWith("sticky"))
                {
                    if (listy)
                    {
                        const int top = variant == "sticky-boundary" ? 410 : 100;
                        returns       = eval(QString("scrollTo(%1)").arg(top)).toBool() == widget->scrollTo(top);
                    }
                    else
                    {
                        eval("view.contentY=100");
                        widget->verticalScrollBar()->setValue(100);
                    }
                }
                if (variant == "resize")
                {
                    reference->setWidth(241);
                    widget->resize(241, height);
                }
                if (variant == "click" || variant == "item-disabled")
                {
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(55, 40));
                    QTest::mouseClick(widget->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(35, 20));
                }
                QTest::qWait(80);

                if (variant.startsWith("loading"))
                {
                    QObject *state = nullptr;
                    for (auto *child : reference->findChildren<QObject *>())
                    {
                        if (child->inherits("QQuickNumberAnimation"))
                            child->setProperty("running", false);
                        if (child->metaObject()->indexOfProperty("cycleOffsetDeg") >= 0)
                            state = child;
                    }
                    if (!state)
                        qFatal("Missing loading animation state");
                    state->setProperty("angle", 0);
                    auto *rotation = widget->findChild<QVariantAnimation *>("loadingRotation");
                    if (!rotation)
                        qFatal("Missing loading rotation");
                    rotation->pause();
                    rotation->setCurrentTime(0);
                    QTest::qWait(30);
                }

                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("capture failed");
                auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                     actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (original.size() != actual.size())
                    qFatal("size mismatch");
                int difference = 0, maximum = 0;
                for (int y = 0; y < original.height(); ++y)
                    for (int x = 0; x < original.width(); ++x)
                    {
                        auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        int d =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        difference += d > 1;
                        maximum = qMax(maximum, d);
                    }
                bool state = returns &&
                             widget->sizeHint() ==
                                 QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                             clicks.size() == originalClicks.size() && (listy || pages.size() == originalPages.size());
                if (!listy)
                    state = state && widget->page() == reference->property("currentPage").toInt() &&
                            widget->columns() == reference->property("columns").toInt() &&
                            widget->pageCount() == reference->property("pageCount").toInt();
                if (listy)
                    state = state && widget->errorString() == reference->property("errorString").toString();
                const double originalY =
                    eval(listy ? "contentY-originY" : "view ? view.contentY-view.originY : 0").toDouble();
                state     = state && widget->verticalScrollBar()->value() == qRound(originalY);
                bool pass = state && !difference;
                failures += !pass;
                samples.append(QJsonObject{
                    {"case", name},
                    {"matched", pass},
                    {"stateMatched", state},
                    {"differentPixels", difference},
                    {"maxDelta", maximum},
                    {"referenceHeight", reference->implicitHeight()},
                    {"widgetsHeight", widget->sizeHint().height()},
                    {"referenceClicks", originalClicks.size()},
                    {"referenceScrollY", originalY},
                    {"referenceContentHeight",
                     eval(listy ? "contentHeight" : "view ? view.contentHeight : 0").toDouble()},
                    {"widgetsContentHeight", widget->verticalScrollBar()->maximum() + widget->viewport()->height()},
                    {"widgetsScrollY", widget->verticalScrollBar()->value()},
                    {"widgetsClicks", clicks.size()}});
                original.save(out.filePath(name + "-reference.png"));
                actual.save(out.filePath(name + "-widgets.png"));
                delete widget;
            }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "scroll-guard")
    {
        EUI::EContainer owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(300, 300);
        EUI::EListbox list(&owner);
        list.setGeometry(0, 0, 260, 240);
        QVariantList rows;
        for (int i = 0; i < 30; ++i)
            rows.append(QString("Row %1").arg(i));
        list.setModelData(rows);
        owner.show();
        list.show();
        QTest::qWait(40);
        list.verticalScrollBar()->setValue(100);
        QTest::qWait(20);
        for (auto *bar : list.viewport()->findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly))
            if (bar->orientation() == Qt::Vertical)
            {
                bool ok = bar->y() == 0;
                failures += !ok;
                samples.append(
                    QJsonObject{{"case", "listbox-scroll-handle-position"}, {"matched", ok}, {"y", bar->y()}});
                qInfo() << "listbox handle" << bar->geometry() << ok;
            }
    }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](QString name, bool ok)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", ok}});
            failures += !ok;
            qInfo() << name << ok;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 300);
        owner.show();
        {
            EUI::EListy list(&owner);
            list.resize(320, 270);
            list.setOverscan(80);
            QVariantList items;
            for (int i = 0; i < 10000; ++i)
                items.append(QVariantMap{{"key", i}, {"label", QString::number(i)}});
            int changes = 0;
            QObject::connect(list.model(), &QAbstractItemModel::dataChanged, &list, [&changes] { ++changes; });
            list.setModelData(items);
            check("batch-insert", list.count() == items.size() && changes <= 2 * items.size());
            list.show();
            QTest::qWait(20);
            check("scroll-by-key", list.scrollTo({{"key", 9999}, {"align", "top"}}));
            QTest::qWait(20);
            const auto last = list.item(list.count() - 1);
            check("virtual-buffer", last && list.itemWidget(last) && !list.itemWidget(list.item(list.count() - 64)) &&
                                        list.visualItemRect(last).bottom() == list.viewport()->height() - 1);
        }
        {
            auto *list = new EUI::EList(&owner);
            QPointer<EUI::EList> safe(list);
            list->setItemFactory(
                [&](const QVariant &, int, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    return nullptr;
                });
            list->setModelData({"Row"});
            list->show();
            QTest::qWait(20);
            check("factory-deletes-owner", !safe);
        }
        {
            auto *list = new EUI::EListy(&owner);
            QPointer<EUI::EList> safe(list);
            list->setModelData({"Row"});
            list->setKeyMethod(
                [&](const QVariant &, int) -> QVariant
                {
                    delete safe.data();
                    return 0;
                });
            check("key-method-deletes-owner", !safe);
        }
        {
            EUI::EList list(&owner);
            bool replaced = false;
            list.setKeyMethod(
                [&](const QVariant &, int) -> QVariant
                {
                    if (!replaced)
                    {
                        replaced = true;
                        list.setModelData({"Current"});
                    }
                    return 0;
                });
            list.setModelData({"Stale"});
            QTest::qWait(20);
            check("key-method-replaces-model",
                  list.modelData() == QVariantList{"Current"} && list.visibleRows().size() == 1 &&
                      list.visibleRows()[0].toMap().value("item") == "Current");
        }
        {
            auto *list = new EUI::EList(&owner);
            QPointer<EUI::EList> safe(list);
            list->setModelData({"Old"});
            QObject::connect(list, &EUI::EList::itemsChanged, &owner, [&] { delete safe.data(); });
            list->setModelData({"New"});
            check("model-notification-deletes-owner", !safe);
        }
        {
            EUI::EList list(&owner);
            QPointer<QWidget> stale;
            bool replaced = false;
            list.setItemFactory(
                [&](const QVariant &, int, QWidget *parent)
                {
                    if (!replaced)
                    {
                        replaced = true;
                        list.setModelData({"Current"});
                    }
                    stale = new QWidget(parent);
                    return stale.data();
                });
            list.setModelData({"Old"});
            list.show();
            QTest::qWait(30);
            check("factory-replaces-model",
                  list.modelData() == QVariantList{"Current"} && list.visibleRows().size() == 1);
        }
    }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]).startsWith("safety-"))
    {
        const QString filter = QString::fromLocal8Bit(argv[3]);
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 300);
        owner.show();
        auto *list = new EUI::EList(&owner);
        QPointer<EUI::EList> safe(list);
        bool passed = false;
        if (filter == "safety-page" || filter == "safety-page-size")
        {
            list->setModelData({"First", "Second", "Third"});
            list->setPageSize(1);
            list->setPagination(true);
            bool armed = false;
            list->setKeyMethod(
                [&](const QVariant &, int) -> QVariant
                {
                    if (armed)
                        delete safe.data();
                    return 0;
                });
            armed = true;
            if (filter == "safety-page")
                list->setPage(2);
            else
                list->setPageSize(2);
            passed = !safe;
        }
        if (filter == "safety-factory-orphan")
        {
            QPointer<QWidget> created;
            list->setItemFactory(
                [&](const QVariant &, int, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    created = new QWidget;
                    return created;
                });
            list->setModelData({"Row"});
            if (safe)
                list->show();
            QTest::qWait(20);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            passed = !safe && !created;
            delete created.data();
        }
        if (filter == "safety-factory-viewport")
        {
            list->setItemFactory([&](const QVariant &, int, QWidget *) { return list->viewport(); });
            list->setModelData({"Row"});
            list->show();
            QTest::qWait(20);
            passed = safe && !list->errorString().isEmpty() && list->count() == 0;
        }
        if (filter == "safety-header-ancestor")
        {
            list->setHeaderWidget(&owner);
            passed = safe && list->parentWidget() == &owner && owner.parentWidget() == nullptr;
        }
        if (filter == "safety-context")
        {
            list->setIndexOffset(8);
            list->setGroup("group");
            list->setKeyMethod([](const QVariant &, int index) { return QString("key%1").arg(index); });
            list->setItemFactory([](const QVariant &, int, QWidget *parent) { return new QWidget(parent); });
            list->setGroupHeaderFactory([](const QVariant &, const QString &, QWidget *parent)
                                        { return new QWidget(parent); });
            list->setModelData({QVariantMap{{"title", "Row"}, {"group", "Group"}}});
            list->show();
            QTest::qWait(20);
            auto *header  = list->itemWidget(list->item(0));
            auto *content = list->itemWidget(list->item(1));
            passed        = header && content && header->property("groupKey") == "Group" &&
                     header->property("groupTitle") == "Group" &&
                     content->property("itemData").toMap().value("title") == "Row" &&
                     content->property("itemIndex") == 8 && content->property("itemKey") == "key8" &&
                     content->property("groupKey") == "Group" &&
                     content->property("listControl").value<QObject *>() == list;
        }
        if (filter == "safety-context-delete")
        {
            ContextFilter filter;
            filter.onData = [&] { delete safe.data(); };
            list->setItemFactory(
                [&](const QVariant &, int, QWidget *parent)
                {
                    auto *widget = new QWidget(parent);
                    widget->installEventFilter(&filter);
                    return widget;
                });
            list->setModelData({"Row"});
            list->show();
            QTest::qWait(20);
            passed = !safe;
        }
        if (filter == "safety-factory-stale-error")
        {
            bool replaced = false;
            list->setItemFactory(
                [&](const QVariant &, int, QWidget *parent) -> QWidget *
                {
                    if (!replaced)
                    {
                        replaced = true;
                        list->setModelData({"Current"});
                        throw std::runtime_error("Stale error");
                    }
                    return new QWidget(parent);
                });
            list->setModelData({"Old"});
            list->show();
            QTest::qWait(30);
            passed = safe && list->errorString().isEmpty() && list->count() == 1 && list->visibleRows().size() == 1 &&
                     list->visibleRows()[0].toMap().value("item") == "Current";
        }
        if (filter == "safety-factory-throws")
        {
            QSignalSpy errors(list, &EUI::EList::errorChanged);
            list->setItemFactory(
                [](const QVariant &, int, QWidget *) -> QWidget * { throw std::runtime_error("Failure"); });
            list->setModelData({"Row"});
            list->show();
            QTest::qWait(20);
            passed = list->count() == 0 && list->visibleRows().isEmpty() && !list->errorString().isEmpty() &&
                     errors.size() == 1;
            list->setItemFactory({});
            QTest::qWait(20);
            passed = passed && list->count() == 1 && list->errorString().isEmpty() && errors.size() == 2;
        }
        failures += !passed;
        samples.append(QJsonObject{{"case", filter}, {"matched", passed}});
        qInfo() << filter << passed;
    }
    QFile file(out.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
