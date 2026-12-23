#include <QDir>
#include <QFile>
#include <QtTest>
#include <QPainter>
#include <QScrollBar>
#include <QTableView>
#include <QDockWidget>
#include <QFontComboBox>
#include <QJsonDocument>
#include <QMdiSubWindow>
#include <QTemporaryDir>
#include <QInputMethodEvent>

#include "EUI.h"

using namespace EUI;

class ExtensionTests : public QObject
{
    Q_OBJECT

private slots:
    void diff();
    void gantt();
    void pivot();
    void query();
    void diagram();
    void editing();
    void mapView();
    void adaptive();
    void commands();
    void formulas();
    void graphics();
    void dashboard();
    void documents();
    void selectors();
    void workspace();
    void buttonSeams();
    void mapFeatures();
    void conversation();
    void dynamicForms();
    void fileExplorer();
    void moreFormulas();
    void propertyGrid();
    void compactSwitch();
    void documentTable();
    void documentTheme();
    void arcAndGradient();
    void barcodeFormats();
    void structuredText();
    void animationLayers();
    void crossSheetRange();
    void rangeAndButtons();
    void styleExtensions();
    void equationNotation();
    void historyDestruction();
    void documentArrangement();
    void spreadsheetViewport();
    void equationAndAnimation();
    void initialDocumentGeometry();
};

void ExtensionTests::documents()
{
    QTemporaryDir temp;
    QVERIFY(temp.isValid());
    const auto docx = QUrl::fromLocalFile(temp.filePath("新文件.docx"));
    const auto pdf  = QUrl::fromLocalFile(temp.filePath("test.pdf"));
    EDocumentEditor editor;
    editor.setHeader("REPORT-22");
    editor.setFooter("CONFIDENTIAL");
    editor.setHtml("<p><b>Bold text</b> and <i>italic</i> 你好</p><p style='page-break-before:always'>SECOND PAGE</p>");
    auto *preview = editor.preview();
    QCOMPARE(preview->pageCount(), 2);
    QVERIFY(!preview->goToPage(3));
    QVERIFY(preview->goToPage(2));
    QVERIFY(!preview->setZoom(qQNaN()));
    QVERIFY(preview->setZoom(.5));
    QCOMPARE(preview->pageImage().width(), 397);
    QVERIFY(!preview->printTo(""));
    QVERIFY(!preview->exportPdf({}));
    QVERIFY(preview->exportPdf(pdf));
    QVERIFY(!editor.openDocx(docx));
    QVERIFY(editor.editor()->plainText().contains("你好"));
    QVERIFY(editor.saveDocx(docx));
    QVERIFY(!editor.saveDocx(docx));
    editor.setHtml("changed");
    QVERIFY(editor.openDocx(docx));
    QCOMPARE(editor.header(), QString("REPORT-22"));
    QCOMPARE(editor.footer(), QString("CONFIDENTIAL"));
    QVERIFY(editor.editor()->plainText().contains("你好"));
    QCOMPARE(editor.preview()->pageCount(), 2);
    QVERIFY(editor.openDocx(QUrl::fromLocalFile(QFINDTESTDATA("data/manual-page.docx"))));
    QCOMPARE(editor.editor()->plainText(), QString("Bold text\n你好\nSECOND PAGE"));
    QCOMPARE(editor.preview()->pageCount(), 2);
    QVERIFY(editor.saveDocx(docx, true));
    QVERIFY(editor.openDocx(docx));
    QCOMPARE(editor.preview()->pageCount(), 2);
    editor.setReadOnly(true);
    QVERIFY(!editor.saveDocx(docx, true));
    EPdfViewer viewer;
    QVERIFY(!viewer.open(docx));
#ifdef EUI_TEST_PDF
    QVERIFY(viewer.supported());
    QVERIFY(editor.preview()->exportPdf(pdf));
    viewer.resize(620, 440);
    viewer.show();
    QVERIFY(viewer.open(pdf));
    QCoreApplication::processEvents();
    const auto first = viewer.grab().toImage();
    QCOMPARE(viewer.pageCount(), 2);
    QCOMPARE(viewer.search("SECOND"), QVariantList{2});
    QCoreApplication::processEvents();
    const auto second = viewer.grab().toImage();
    QVERIFY(first != second);
    QCOMPARE(first.pixelColor(25, 100), QColor(Qt::white));
    QCOMPARE(second.pixelColor(25, 100), QColor(Qt::white));
    QCOMPARE(viewer.page(), 2);
    QVERIFY(viewer.goToPage(1));
    QVERIFY(viewer.findNext());
    QCOMPARE(viewer.page(), 2);
    QVERIFY(viewer.setZoom(1.25));
    QVERIFY(!viewer.setZoom(0));
    QVERIFY(!viewer.goToPage(3));
    QVERIFY(viewer.search("xyz").isEmpty());
#endif
}

void ExtensionTests::fileExplorer()
{
    QTemporaryDir temp;
    QVERIFY(temp.isValid());
    QDir dir(temp.path());
    QVERIFY(dir.mkpath("inside/child"));
    QFile f(dir.filePath("inside/child/test.txt"));
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("中文 abc");
    f.close();
    EFileExplorer view;
    view.setRootFolder(QUrl::fromLocalFile(dir.filePath("inside")));
    QVERIFY(view.errorString().isEmpty());
    QCOMPARE(view.entries().size(), 1);
    QVERIFY(!view.up());
    QVERIFY(!view.open(QUrl::fromLocalFile(temp.path())));
    QVERIFY(!view.open(QUrl("https://example.org/")));
    QVERIFY(view.open(QUrl::fromLocalFile(f.fileName())));
    QCOMPARE(view.preview(), QString("中文 abc"));
    QVERIFY(view.up());
    QVERIFY(!view.up());
    QVERIFY(view.refresh());
    view.setRootFolder({});
    QVERIFY(view.preview().isEmpty());
    QVERIFY(view.selectedFile().isEmpty());
}

void ExtensionTests::rangeAndButtons()
{
    ERangeInput range;
    QVERIFY(range.setRange(-5, 8));
    QVERIFY(range.commit({}, 0));
    QVERIFY(!range.startValue().isValid());
    QCOMPARE(range.endValue().toDouble(), 0.);
    QVERIFY(!range.commit("1.1x", 1.5));
    QVERIFY(!range.commit(3, 1));
    QVERIFY(!range.valid());
    QVERIFY(!range.commit(-7, 1));
    QVERIFY(range.commit(-.75, 2.5));
    QVERIFY(range.clear());
    range.setAllowEmpty(false);
    QVERIFY(!range.clear());
    QVERIFY(!range.commit(0, qInf()));
    EButtonGroup group;
    auto *a = new EButton("A");
    auto *b = new EButton("B");
    a->setCheckable(true);
    b->setCheckable(true);
    group.addButton(a);
    group.addButton(b);
    group.setSize(ESize::Small);
    group.setExclusive(true);
    a->click();
    b->click();
    QCOMPARE(group.checkedButton(), b);
    QVERIFY(!a->isChecked());
    QCOMPARE(b->controlSize(), ESize::Small);
    group.setOrientation(Qt::Vertical);
    QCOMPARE(group.orientation(), Qt::Vertical);
    group.setDisabled(true);
    QVERIFY(!b->isEnabled());
}

void ExtensionTests::dynamicForms()
{
    ESchemaForm form;
    form.setModel({{"ask", false}, {"qty", 0}, {"name", ""}});
    form.setSchema({QVariantMap{{"prop", "ask"}, {"type", "switch"}},
                    QVariantMap{{"prop", "name"}, {"required", true}},
                    QVariantMap{{"prop", "qty"}, {"type", "number"}},
                    QVariantMap{{"prop", "name"}}});
    form.setVisibleWhen("name", [](const QVariantMap &values) { return values.value("ask").toBool(); });
    form.setLinkFields(
        [](const QString &key, const QVariant &value) {
            return key == "ask" ? QVariantMap{{"qty", value.toBool() ? 25 : 0}} : QVariantMap();
        });
    QCOMPARE(form.schema().size(), 3);
    QVERIFY(form.validate());
    QVERIFY(form.edit("ask", true));
    QCOMPARE(form.modelValue("qty").toInt(), 25);
    QVERIFY(!form.validate());
    QVERIFY(form.edit("name", "Sue"));
    QVERIFY(form.validate());
    QVERIFY(!form.edit("unknown", 1));
    form.setSchema({QVariantMap{{"prop", "name"}}});
    QCOMPARE(form.modelValue("name").toString(), QString("Sue"));
    EFormList list;
    list.setFields({QVariantMap{{"prop", "name"}}, QVariantMap{{"prop", "qty"}, {"type", "number"}}});
    list.setLimits(1, 3);
    list.setModel({QVariantMap{{"name", "A"}}, QVariantMap{{"name", "B"}}});
    auto *a = list.itemAt(0);
    a->getField("name")->setError("error");
    QVERIFY(list.move(0, 1));
    QCOMPARE(list.itemAt(1), a);
    QVERIFY(list.insert(0, {{"name", "Z"}}));
    QVERIFY(!list.add());
    QCOMPARE(list.itemAt(2)->getField("name")->message(), QString("error"));
    QVERIFY(list.update(2, {{"name", "C"}}));
    QVERIFY(list.remove(1));
    QCOMPARE(list.model().at(1).toMap().value("name").toString(), QString("C"));
    QVERIFY(list.remove(0));
    QVERIFY(!list.remove(0));
}

void ExtensionTests::propertyGrid()
{
    EPropertyGrid grid;
    grid.setFields({QVariantMap{{"name", "enabled"}, {"type", "bool"}},
                    QVariantMap{{"name", "mode"}, {"options", QVariantList{"a", "b"}}},
                    QVariantMap{{"name", "count"}, {"type", "int"}, {"min", 0}, {"group", "Data"}}});
    grid.setObject({{"count", 2}, {"mode", "b"}, {"enabled", true}});
    QVERIFY(grid.setValue("count", "5"));
    QVERIFY(!grid.setValue("count", "nan"));
    QVERIFY(!grid.setValue("count", 1.1));
    QVERIFY(!grid.setValue("mode", "c"));
    QVERIFY(grid.setValue("enabled", false));
    QVERIFY(grid.modified("enabled"));
    QVERIFY(grid.resetField("enabled"));
    QVERIFY(!grid.modified("enabled"));
    QVERIFY(!grid.setValue("unknown", 1));
    grid.setObject({{"count", 6}, {"mode", "b"}, {"enabled", true}});
    QVERIFY(!grid.modified("count"));
    QCOMPARE(grid.valueFor("count").toInt(), 6);
    ESettingCard card;
    card.setValue(true);
    QCOMPARE(card.editor()->property("checked").toBool(), true);
    card.setEditorType("select", {"a", "b"});
    card.setValue("b");
    QCOMPARE(qobject_cast<QComboBox *>(card.editor())->currentIndex(), 1);
}

void ExtensionTests::selectors()
{
    ECascaderPanel panel;
    panel.setOptions({QVariantMap{{"label", "A"},
                                  {"value", 0},
                                  {"children", QVariantList{QVariantMap{{"value", 1}, {"label", "B"}}}}},
                      QVariantMap{{"label", "C"}, {"value", 2}, {"disabled", true}}});
    QVERIFY(panel.selectLevel(0, 0));
    QVERIFY(panel.selectLevel(1, 0));
    QCOMPARE(panel.value().toList(), QVariantList({0, 1}));
    QVERIFY(!panel.commitPath({2}));
    panel.clearSelection();
    panel.setMultiple(true);
    QVERIFY(panel.checkPath({0}, true));
    QCOMPARE(panel.checkedState({0}), 2);
    EMultiColumnSelect select;
    select.setColumns({QVariantMap{{"key", "id"}, {"width", 60}}, QVariantMap{{"key", "label"}, {"label", "Title"}}});
    select.setRows({QVariantMap{{"id", 1}, {"label", "first"}, {"disabled", true}},
                    QVariantMap{{"id", 0}, {"label", "second"}},
                    QVariant()});
    QVERIFY(!select.selectRow(0));
    select.setQuery("SEC");
    QCOMPARE(select.count(), 1);
    QVERIFY(select.selectRow(0));
    QCOMPARE(select.value().toInt(), 0);
    QCOMPARE(select.currentText(), QString("second"));
    select.setQuery("NONE");
    QVERIFY(!select.selectRow(0));
    EFontPicker fonts;
    QVERIFY(!fonts.choose("", 12, QFont::Bold));
    const auto family = fonts.findChild<QFontComboBox *>()->itemText(0);
    QVERIFY(fonts.choose(family, 18, QFont::Bold, true));
    QVERIFY(fonts.value().italic());
    QVERIFY(fonts.value().bold());
    QCOMPARE(fonts.value().pointSize(), 18);
    EWheelPicker wheel;
    wheel.setColumns({QVariantList{0, QVariantMap{{"value", 1}, {"disabled", true}}, 2}, QVariantList{}});
    wheel.setColumnSource(1,
                          [](const QVariantList &parent) {
                              return parent.value(0).toInt() == 0 ? QVariantList{"a", "b"} : QVariantList{"c", "d"};
                          });
    QCOMPARE(wheel.value(), QVariantList({0, "a"}));
    QVERIFY(!wheel.select(0, 1));
    QVERIFY(wheel.step(1, 1));
    QCOMPARE(wheel.value(), QVariantList({0, "b"}));
    QVERIFY(wheel.step(0, 1));
    QCOMPARE(wheel.value(), QVariantList({2, "c"}));
    QVERIFY(!wheel.step(3, 1));
}
void ExtensionTests::query()
{
    EFilterBuilder filter;
    filter.setFields({"available", "price", "stock"});
    QVERIFY(filter.addRule("available", "equals", true));
    QVERIFY(filter.addGroup("or"));
    QVERIFY(filter.addRule("price", "greater", 8, {1}));
    QVERIFY(filter.addRule("stock", "less", 3, {1}));
    QVERIFY(filter.matches({{"available", true}, {"price", 5}, {"stock", 2}}));
    QVERIFY(!filter.matches({{"available", false}, {"price", 12}, {"stock", 1}}));
    QVERIFY(!filter.matches({{"available", true}, {"price", 1}, {"stock", 10}}));
    const auto json = filter.toJSON();
    QVERIFY(filter.removeRule({0}));
    QVERIFY(filter.restore(json));
    QVERIFY(!filter.addRule("unlisted", "equals", 0));
    QVERIFY(!filter.restore(R"({"rules":[{"field":"stock","operator":"unknown"}]})"));
    QCOMPARE(filter.toJSON(), json);
}

void ExtensionTests::structuredText()
{
    EHighlight marks;
    marks.setText("Eui eui [eui] <img>");
    marks.setKeywords({"eui", "[eui]", "<img", "img"});
    QCOMPARE(marks.matchCount(), 4);
    QVERIFY(!marks.renderedText().contains("<img"));
    marks.setCaseSensitive(true);
    QCOMPARE(marks.matchCount(), 3);
    EJsonViewer viewer;
    viewer.setSourceText("{");
    QVERIFY(!viewer.parseError().isEmpty());
    viewer.setSourceText(R"({"a.b":{"value":[0,true,null]},"a":2})");
    QVERIFY(viewer.parseError().isEmpty());
    QVERIFY(viewer.toggle("$[\"a.b\"]"));
    viewer.setFilterText("true");
    auto *tree       = viewer.tree();
    const auto items = tree->findItems("true", Qt::MatchExactly | Qt::MatchRecursive, 1);
    QCOMPARE(items.size(), 1);
    tree->setCurrentItem(items.first());
    QCOMPARE(viewer.currentPath(), QString("$[\"a.b\"].value[1]"));
    viewer.setSourceText("42");
    QCOMPARE(tree->topLevelItem(0)->text(1), QString("42"));
    ELogViewer log;
    log.setHistoryLimit(3);
    log.append("first");
    log.setFollow(false);
    log.append("network", "warning");
    log.append("NET", "error");
    log.append("ok");
    QCOMPARE(log.pendingCount(), 3);
    QCOMPARE(log.entries().size(), 3);
    QVERIFY(!log.view()->toPlainText().contains("first"));
    log.setFilterText("net");
    QCOMPARE(log.filteredEntries().size(), 2);
    log.setLevel("error");
    QCOMPARE(log.filteredEntries().first().toMap().value("text").toString(), QString("NET"));
    log.resume();
    QCOMPARE(log.pendingCount(), 0);
    log.clear();
    QVERIFY(log.entries().isEmpty());
    EMarkdown markdown;
    markdown.setText("# Title\n~~~cpp\nint x = 1");
    markdown.append("\n~~~~\n[link](https://example.org/)");
    QCOMPARE(markdown.codeBlocks(), QStringList{"int x = 1"});
    QVERIFY(!markdown.copyCode(1));
}
void ExtensionTests::editing()
{
    ECodeEditor code;
    code.setPlainText("Item {\n    property string name: \"中文😀\"\n}\n");
    QCOMPARE(code.blockCount(), 4);
    QVERIFY(code.goTo(2, 5));
    QCOMPARE(code.textCursor().positionInBlock(), 4);
    QVERIFY(!code.goTo(0, 1));
    QVERIFY(code.findNext("中文😀"));
    QCOMPARE(code.textCursor().selectedText(), QString("中文😀"));
    QCOMPARE(code.replaceAll("中文😀", "$&"), 1);
    QVERIFY(code.toPlainText().contains("$&"));
    code.undo();
    QVERIFY(code.toPlainText().contains("中文😀"));
    QVERIFY(!code.findNext("."));
    code.setDiagnostics({QVariantMap{{"line", 3}, {"message", "missing"}}});
    QCOMPARE(code.diagnosticAt(3).value("message").toString(), QString("missing"));
    code.setReadOnly(true);
    QCOMPARE(code.replaceAll("Item", "Other"), 0);
    code.setHighlight(false);
    code.setHighlight(true);
    EBlockEditor blocks;
    QVERIFY(blocks.insert(0, {{"type", "heading"}, {"text", "title"}}));
    QVERIFY(!blocks.insert(0, {{"type", "unexpected"}, {"text", ""}}));
    QVERIFY(blocks.insert(1, {{"type", "paragraph"}, {"text", "one"}}));
    QVERIFY(blocks.insert(1, {{"type", "code"}, {"text", "two"}}));
    const auto saved = blocks.serialize();
    QVERIFY(blocks.move(0, 2));
    QVERIFY(blocks.remove(2));
    QVERIFY(!blocks.load("bad"));
    QCOMPARE(blocks.blocks().size(), 2);
    QVERIFY(blocks.load(saved));
    QCOMPARE(blocks.blocks().at(1).toMap().value("text").toString(), QString("two"));
    blocks.setReadOnly(true);
    QVERIFY(!blocks.remove(0));
}
void ExtensionTests::diff()
{
    EDiffViewer diff;
    QVERIFY(!diff.nextChange());
    diff.compare("A\nB\nC\nD\nE\nF\nG", "A\nX\nY\nC\nE\nF\nH");
    QCOMPARE(diff.rowCount(), 8);
    QCOMPARE(diff.changeCount(), 3);
    QCOMPARE(diff.rowType(1), QString("changed"));
    QCOMPARE(diff.rowType(2), QString("added"));
    QCOMPARE(diff.rowType(4), QString("deleted"));
    QVERIFY(diff.nextChange());
    QCOMPARE(diff.currentChange(), 0);
    QVERIFY(diff.previousChange());
    QCOMPARE(diff.currentChange(), 2);
    QVERIFY(!diff.goToChange(4));
    diff.compare("A\nB  \nC", "A\nB\nC");
    diff.setIgnoreWhitespace(true);
    QCOMPARE(diff.changeCount(), 0);
    diff.setAfter("");
    QCOMPARE(diff.rowCount(), 3);
    QCOMPARE(diff.rowType(0), QString("deleted"));
    diff.compare("a\nb\na", "a\na");
    QCOMPARE(diff.rowType(1), QString("deleted"));
    const auto middle = QString("same\n").repeated(1600);
    diff.compare("start\n" + middle + "end", "first\n" + middle + "last");
    QCOMPARE(diff.changeCount(), 2);
    QCOMPARE(diff.rowCount(), 1602);
}

void ExtensionTests::workspace()
{
    EDockManager manager;
    manager.setCentralWidget(new QWidget);
    manager.resize(680, 420);
    QVERIFY(manager.addPanel("files", "Files", new QLabel("Files")));
    QVERIFY(manager.addPanel("help", "Help", new QLabel("Help"), Qt::RightDockWidgetArea));
    QVERIFY(!manager.addPanel("files", "Duplicate", nullptr));
    manager.show();
    QCoreApplication::processEvents();
    const auto saved = manager.saveLayout();
    QVERIFY(manager.merge("files", "help"));
    QVERIFY(!manager.dock("files", Qt::NoDockWidgetArea));
    QVERIFY(manager.dock("help", Qt::BottomDockWidgetArea));
    QVERIFY(manager.floatPanel("help", QPoint(10, 10)));
    QVERIFY(manager.panel("help")->isFloating());
    QVERIFY(!manager.restoreLayout("invalid"));
    QVERIFY(manager.restoreLayout(saved));
    QVERIFY(!manager.panel("help")->isFloating());
    QCOMPARE(manager.dockWidgetArea(manager.panel("help")), Qt::RightDockWidgetArea);
    EMdiArea area;
    area.resize(640, 480);
    area.show();
    QVERIFY(area.add("1", "One", new QLabel("1")));
    QVERIFY(!area.add("1", "Duplicate", nullptr));
    QVERIFY(area.add("2", "Two", new QLabel("2")));
    QVERIFY(area.arrange("tile"));
    QVERIFY(!area.arrange("unknown"));
    QVERIFY(area.setDocumentGeometry("1", QRect(-10, 1000, 240, 100)));
    QCOMPARE(area.document("1")->pos().x(), 0);
    QVERIFY(area.document("1")->geometry().bottom() < area.viewport()->height());
    QVERIFY(area.arrange("cascade"));
    QVERIFY(area.activate("1"));
    QCOMPARE(area.activeId(), QString("1"));
    QVERIFY(area.closeDocument("1"));
}

void ExtensionTests::commands()
{
    EUndoView history;
    history.reset(10);
    QVERIFY(!history.undo());
    QVERIFY(history.push("edit", 12));
    QVERIFY(history.push("move", 14));
    QVERIFY(history.undo());
    QCOMPARE(history.currentValue().toInt(), 12);
    QVERIFY(history.redo());
    QVERIFY(history.goTo(0));
    QVERIFY(history.push("rename", 24));
    QVERIFY(!history.redo());
    QVERIFY(history.setLimit(1));
    QVERIFY(history.push("delete", 32));
    QVERIFY(history.undo());
    QCOMPARE(history.currentValue().toInt(), 24);
    QVERIFY(!history.goTo(-1));
    EStatusBar status;
    status.setText("saved");
    QVERIFY(!status.showMessage("bad", -1));
    QVERIFY(status.showMessage("loading", 30));
    QCOMPARE(status.displayText(), QString("loading"));
    QTRY_COMPARE(status.displayText(), QString("saved"));
    ERibbon ribbon;
    ribbon.setQuickActions({QVariantMap{{"id", "save"}, {"label", "Save"}}});
    ribbon.setPages({QVariantMap{{"label", "Home"}}, QVariantMap{{"label", "Image"}, {"context", "picture"}}});
    QCOMPARE(ribbon.visiblePages().size(), 1);
    QVERIFY(!ribbon.select(1));
    ribbon.setContext("picture");
    QVERIFY(ribbon.select(1));
    QCOMPARE(ribbon.currentPage().value("label").toString(), QString("Image"));
    ribbon.setContext("");
    QCOMPARE(ribbon.currentIndex(), 0);
    QVERIFY(!ribbon.invoke({{"id", 0}, {"disabled", true}}));
    QVERIFY(ribbon.invoke(ribbon.quickActions().first().toMap()));
    ESystemTrayIcon tray;
    QVERIFY(!tray.shown());
    QVERIFY(!tray.notify("T", "M"));
    tray.setActions({QVariantMap{{"id", 1}, {"label", "first"}}, QVariantMap{{"id", 2}, {"disabled", true}}});
    QVERIFY(tray.invoke(0));
    QVERIFY(!tray.invoke(1));
    QVERIFY(!tray.invoke(2));
    EBottomNavigation nav;
    nav.setItems({"One", QVariantMap{{"label", "Two"}, {"disabled", true}}, "Last"});
    QVERIFY(nav.select(0));
    QVERIFY(nav.step(1));
    QCOMPARE(nav.currentIndex(), 2);
    QVERIFY(nav.step(1));
    QCOMPARE(nav.currentIndex(), 0);
    nav.show();
    ETrigger trigger;
    trigger.setTarget(&nav);
    trigger.setContent(new QLabel("Details"));
    QVERIFY(trigger.open());
    QVERIFY(trigger.isVisible());
    trigger.hide();
}

void ExtensionTests::adaptive()
{
    QWidget parent;
    parent.resize(640, 480);
    EDragMove drag(&parent);
    drag.resize(100, 60);
    QVERIFY(drag.moveTo(-1, 900));
    QCOMPARE(drag.pos(), QPoint(0, 420));
    drag.setAxes(Qt::Horizontal);
    QVERIFY(drag.moveTo(20, 1));
    QCOMPARE(drag.pos(), QPoint(20, 420));
    drag.setEnabled(false);
    QVERIFY(!drag.moveTo(0, 0));
    EResizeBox box(&parent);
    box.setMaximumHeight(200);
    QVERIFY(box.resizeTo(0, 250));
    QCOMPARE(box.width(), box.minimumWidth());
    QCOMPARE(box.height(), 200);
    ETagGroup tags(&parent);
    tags.resize(480, 42);
    tags.setMaxVisible(2);
    tags.setItems({"alpha", "beta", "delta"});
    QCOMPARE(tags.visibleCount(), 2);
    QCOMPARE(tags.hiddenItems().first().toString(), QString("delta"));
    tags.setCollapseStart(true);
    QCOMPARE(tags.hiddenItems().first().toString(), QString("alpha"));
    parent.show();
    tags.resize(12, 42);
    QCOMPARE(tags.visibleCount(), 0);
    tags.setMaxVisible(-1);
    tags.resize(480, 42);
    QCOMPARE(tags.visibleCount(), 3);
    QVERIFY(tags.remove(1));
    QVERIFY(!tags.remove(-1));
    QCOMPARE(tags.visibleCount(), 2);
    ELoadingBar line(&parent);
    line.start();
    line.start();
    QCOMPARE(line.pendingCount(), 2);
    QVERIFY(line.fail());
    QVERIFY(line.isVisible());
    QVERIFY(line.failed());
    QVERIFY(line.finish());
    QVERIFY(!line.finish());
    QCOMPARE(line.value(), 100);
    QTRY_VERIFY(!line.isVisible());
    line.start();
    QVERIFY(!line.failed());
    line.reset();
    EMarquee message(&parent);
    message.setText("Hello Qt");
    message.resize(20, 25);
    message.show();
    QVERIFY(message.overflowing());
    message.setPaused(true);
    QVERIFY(!message.running());
    ERelativeTime relative;
    const auto start = QDateTime::fromMSecsSinceEpoch(0);
    QVERIFY(relative.display({}, start).isEmpty());
    QVERIFY(relative.display(start, start.addSecs(120)).contains("2"));
    QVERIFY(relative.display(start, start.addSecs(600)) != relative.display(start.addSecs(600), start));
    EKbd key;
    key.setSequence(QKeySequence("Ctrl+Shift++"));
    QVERIFY(key.text().endsWith('+'));
}

void ExtensionTests::conversation()
{
    EChatInput input;
    QVERIFY(!input.send());
    QVERIFY(input.attach("file.txt"));
    QVERIFY(!input.removeAttachment(1));
    QVERIFY(input.removeAttachment(0));
    input.setText("one");
    input.setBusy(true);
    QVERIFY(!input.send());
    input.setBusy(false);
    input.show();
    input.input()->moveCursor(QTextCursor::End);
    QTest::keyClick(input.input(), Qt::Key_Return, Qt::ShiftModifier);
    QVERIFY(input.text().size() > 3);
    QInputMethodEvent composing("pinyin", {});
    QApplication::sendEvent(input.input(), &composing);
    QVERIFY(!input.send());
    QInputMethodEvent committed;
    committed.setCommitString("拼音");
    QApplication::sendEvent(input.input(), &committed);
    QSignalSpy spy(&input, &EChatInput::submitted);
    QTest::keyClick(input.input(), Qt::Key_Return);
    QCOMPARE(spy.size(), 1);
    QVERIFY(input.text().isEmpty());
    QVERIFY(input.attach(QVariantMap{{"name", "a.txt"}}));
    QVERIFY(input.send());
    QVERIFY(input.attachments().isEmpty());
    EChatView chat;
    chat.resize(400, 180);
    chat.show();
    QVariantList messages;
    for (int i = 0; i < 32; ++i)
        messages.append(
            QVariantMap{{"text", QString::number(i)}, {"sender", i % 3 ? "guest" : "other"}, {"role", "guest"}});
    chat.setMessages(messages);
    QVERIFY(chat.grouped(2));
    QVERIFY(!chat.grouped(3));
    QCoreApplication::processEvents();
    chat.scrollToItem(chat.item(13), QAbstractItemView::PositionAtTop);
    chat.verticalScrollBar()->setValue(chat.verticalScrollBar()->value() + 7);
    auto *anchor = chat.itemAt(1, 1);
    QVERIFY(anchor);
    const auto before = chat.visualItemRect(anchor);
    QVERIFY(!chat.prepend({}));
    QVERIFY(chat.prepend({"one", "two"}));
    QCoreApplication::processEvents();
    QCOMPARE(chat.itemAt(1, 1), anchor);
    QCOMPARE(chat.visualItemRect(anchor).y(), before.y());
    QVERIFY(chat.append({{"role", "user"}, {"text", "ok"}}));
    QCOMPARE(chat.count(), 35);
    EComment comment;
    comment.setReplies({QVariantMap{{"author", "a"}, {"replies", QVariantList{QVariantMap{{"author", "b"}}}}},
                        QVariantMap{{"author", "c"}}});
    QCOMPARE(comment.topLevelItem(0)->child(0)->child(0)->data(0, Qt::UserRole).toList(), QVariantList({0, 0}));
}

void ExtensionTests::graphics()
{
    EImageCropper crop;
    QImage original(160, 80, QImage::Format_RGB32);
    original.fill(Qt::red);
    QPainter painter(&original);
    painter.fillRect(80, 0, 80, 80, Qt::blue);
    painter.end();
    crop.setImage(original);
    QVERIFY(crop.setCrop(QRectF(.125, 0, .75, 1)));
    QVERIFY(!crop.setCrop(QRectF(.1, .2, -.1, .2)));
    QCOMPARE(crop.sourceRect(), QRect(20, 0, 120, 80));
    QVERIFY(crop.rotate(90));
    QVERIFY(!crop.rotate(1));
    QCOMPARE(crop.cropped().size(), QSize(80, 120));
    QCOMPARE(crop.cropped().pixelColor(40, 10), QColor(Qt::red));
    QCOMPARE(crop.cropped().pixelColor(40, 100), QColor(Qt::blue));
    crop.setAspectRatio(1);
    QCOMPARE(crop.sourceRect().size(), QSize(80, 80));
    ESignature ink;
    ink.resize(220, 90);
    QVERIFY(!ink.beginStroke(qQNaN(), 2));
    QVERIFY(ink.beginStroke(10, 15));
    QVERIFY(!ink.beginStroke(10, 15));
    QVERIFY(ink.addPoint(210, 60));
    QVERIFY(ink.endStroke());
    QVERIFY(!ink.addPoint(2, 2));
    QCOMPARE(ink.image().pixelColor(0, 0).alpha(), 0);
    QVERIFY(ink.image().pixelColor(10, 15).alpha() > 0);
    QVERIFY(ink.undo());
    QVERIFY(!ink.exportImage("empty.png"));
    EBarcode barcode;
    barcode.setValue("4006381333930");
    QVERIFY(!barcode.valid());
    barcode.setValue("400638133393");
    QCOMPARE(barcode.digits(), QString("4006381333931"));
    QCOMPARE(barcode.modules().size(), 95);
    QCOMPARE(barcode.modules().mid(45, 5), QString("01010"));
    barcode.setQuietZone(0);
    QCOMPARE(barcode.sizeHint().width(), 234);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const auto path = dir.filePath("code.png");
    QVERIFY(barcode.exportImage(path));
    QCOMPARE(QImage(path).size(), barcode.sizeHint());
    barcode.setValue("012345678901");
    QCOMPARE(barcode.digits(), QString("0123456789012"));
}
void ExtensionTests::equationAndAnimation()
{
    EEquation formula;
    formula.setFormula("\\frac{x^2+1}{\\sqrt{a_1}}");
    QVERIFY(formula.valid());
    QVERIFY(formula.sizeHint().height() > formula.pixelSize() * 1.8);
    formula.setFormula("x_{2");
    QVERIFY(!formula.valid());
    formula.setFormula("\\unknown{a}");
    QVERIFY(!formula.valid());
    formula.setFormula("x^{a^2}+\\pi");
    QVERIFY(formula.valid());
    ELottie player;
    player.setAutoPlay(false);
    player.setLoops(1);
    player.resize(120, 60);
    QVERIFY(!player.play());
    QVERIFY(!player.setAnimationData("bad"));
    QVERIFY(!player.setAnimationData(R"({"w":120,"h":60,"fr":30,"ip":0,"op":30,"layers":[{"ty":5}]})"));
    QVERIFY(player.setAnimationData(
        R"({"w":120,"h":60,"fr":30,"ip":0,"op":30,"layers":[{"ty":4,"shapes":[{"ty":"el","p":{"a":1,"k":[{"t":0,"s":[20,30]},{"t":30,"s":[100,30]}]},"s":{"k":[26,26]}},{"ty":"fl","c":{"k":[1,0.2,0,1]}}]}]})"));
    QCOMPARE(player.duration(), 1000.);
    QVERIFY(player.seek(0.5));
    const auto middle = player.grab().toImage();
    QCOMPARE(middle.pixelColor(60, 30), QColor(255, 51, 0));
    QVERIFY(!player.seek(1.1));
    QVERIFY(player.play());
    player.pause();
    QVERIFY(!player.playing());
    QVERIFY(player.seek(.95));
    QVERIFY(player.play());
    QTRY_VERIFY(!player.playing());
    QCOMPARE(player.progress(), 1.);
    QCOMPARE(player.grab().toImage().pixelColor(100, 30), QColor(255, 51, 0));
    player.stop();
    QCOMPARE(player.progress(), 0.);
}

void ExtensionTests::dashboard()
{
    EDashboardLayout board;
    QVERIFY(board.setPanels({QVariantMap{{"id", 0}, {"x", 0}, {"y", 0}, {"w", 4}, {"h", 2}},
                             QVariantMap{{"id", 1}, {"x", 4}, {"y", 0}, {"w", 4}, {"h", 2}}}));
    QVERIFY(board.setContent(0, new QLabel("Example")));
    const auto saved = board.saveLayout();
    QVERIFY(!board.movePanel(0, 1, 1));
    QVERIFY(!board.resizePanel(1, 9, 1));
    QVERIFY(!board.restoreLayout("invalid"));
    QCOMPARE(board.saveLayout(), saved);
    QVERIFY(board.movePanel(1, 4, 2));
    QVERIFY(board.resizePanel(0, 12, 2));
    QCOMPARE(board.rowCount(), 4);
    QVERIFY(board.restoreLayout(saved));
    QCOMPARE(board.rowCount(), 2);
    QVERIFY(!board.movePanel(1, -1, 2));
    QVERIFY(!board.restoreLayout(R"([{"id":1,"x":0,"y":2147483647,"w":1,"h":1}])"));
    QVERIFY(!board.restoreLayout(R"([{"id":1,"x":0,"y":1.5,"w":1,"h":1}])"));
    QCOMPARE(board.saveLayout(), saved);
}
void ExtensionTests::pivot()
{
    EPivotPanel panel;
    panel.setFields({"city", "team", "qty"});
    panel.setRows({QVariantMap{{"city", "NH"}, {"team", "A"}, {"qty", 3}},
                   QVariantMap{{"city", "NH"}, {"team", "A"}, {"qty", 1}},
                   QVariantMap{{"city", "NH"}, {"team", "B"}, {"qty", 7}},
                   QVariantMap{{"city", "SH"}, {"team", "B"}, {"qty", 0}}});
    QVERIFY(panel.assign("row", "city"));
    QVERIFY(panel.assign("column", "team"));
    QVERIFY(panel.assign("value", "qty"));
    QCOMPARE(panel.result().value("columns").toList().size(), 3);
    auto rows = panel.result().value("rows").toList();
    QCOMPARE(rows.size(), 2);
    QCOMPARE(rows.at(0).toMap().value("A").toInt(), 4);
    QCOMPARE(rows.at(1).toMap().value("B").toInt(), 0);
    panel.setMethod("avg");
    QCOMPARE(panel.result().value("rows").toList().first().toMap().value("A").toInt(), 2);
    QVERIFY(panel.filter("team", "A"));
    QCOMPARE(panel.result().value("rows").toList().size(), 1);
    QVERIFY(!panel.filter("missing", 2));
    QVERIFY(panel.filter("team"));
    panel.setMethod("max");
    QCOMPARE(panel.result().value("rows").toList().first().toMap().value("A").toInt(), 3);
}

void ExtensionTests::spreadsheetViewport()
{
    for (const auto *address : {"B2", "L40"})
    {
        QWidget parent;
        ESpreadsheet sheet(&parent);
        QVERIFY(sheet.select(0, address));
        sheet.resize(760, 280);
        parent.resize(sheet.size());
        parent.show();
        QCoreApplication::processEvents();
        auto *table = sheet.findChild<QTableView *>();
        QVERIFY(table);
        QCOMPARE(sheet.currentCell(), QString(address));
        QVERIFY(table->viewport()->rect().contains(table->visualRect(table->currentIndex())));
        if (sheet.currentCell() == "B2")
        {
            QCOMPARE(table->rowAt(0), 0);
            QCOMPARE(table->columnAt(0), 0);
        }
        QVERIFY(sheet.select(0, "A1"));
        QCOMPARE(table->rowAt(0), 0);
        QCOMPARE(table->columnAt(0), 0);
    }
}

void ExtensionTests::crossSheetRange()
{
    ESpreadsheet sheet;
    QVERIFY(sheet.setCell("A1", 3));
    QVERIFY(sheet.setCell("A2", 6));
    QVERIFY(sheet.setCell("A3", "sample"));
    QVERIFY(sheet.addSheet("O'Brien"));
    QVERIFY(sheet.setCell("A1", "=SUM(Sheet1!A1:A3)"));
    QCOMPARE(sheet.cellValue("A1").toDouble(), 9.);
    QVERIFY(sheet.setCell("A2", "=AVERAGE(Sheet1!A3:A1)"));
    QCOMPARE(sheet.cellValue("A2").toDouble(), 4.5);
    QVERIFY(sheet.setCell("B1", "=SUM('O''Brien'!A1:A2)+Sheet1!A1", 0));
    QCOMPARE(sheet.cellValue("B1", 0).toDouble(), 16.5);
    QVERIFY(sheet.setCell("A1", 4, 0));
    QCOMPARE(sheet.cellValue("B1", 0).toDouble(), 19.);
    QVERIFY(sheet.setCell("C1", "=SUM(Missing!A1:A3)"));
    QCOMPARE(sheet.cellValue("C1").toString(), QString("#REF!"));
    QVERIFY(sheet.setCell("A2", "='O''Brien'!A1", 0));
    QCOMPARE(sheet.cellValue("A1").toString(), QString("#CYCLE!"));
}

void ExtensionTests::formulas()
{
    ESpreadsheet sheet;
    QVERIFY(sheet.setDimensions(10000, 28));
    QCOMPARE(sheet.address(0, 26), QString("AA1"));
    QVERIFY(!sheet.setCell("AC1", "1"));
    QVERIFY(sheet.setCell("A1", 3));
    QVERIFY(sheet.setCell("A2", "2"));
    QVERIFY(sheet.setCell("B1", "=A1+A2*4"));
    QVERIFY(sheet.setCell("B2", "=SUM(A1:A2,1)"));
    QVERIFY(sheet.setCell("C1", "=AVERAGE(A1:B2)"));
    QCOMPARE(sheet.cellValue("B1").toDouble(), 11.);
    QCOMPARE(sheet.cellValue("B2").toDouble(), 6.);
    QCOMPARE(sheet.cellValue("C1").toDouble(), 5.5);
    QVERIFY(sheet.setCell("A1", 5));
    QCOMPARE(sheet.cellValue("C1").toDouble(), 7.);
    QVERIFY(sheet.addSheet("Totals"));
    QVERIFY(!sheet.addSheet("Totals"));
    QVERIFY(sheet.setCell("A1", "=Sheet1!C1 * (2+1)"));
    QCOMPARE(sheet.cellValue("A1").toDouble(), 21.);
    QVERIFY(sheet.setCell("A1", 3, 0));
    QCOMPARE(sheet.cellValue("A1").toDouble(), 16.5);
    QVERIFY(sheet.setCell("B1", "=1/0"));
    QCOMPARE(sheet.cellValue("B1").toString(), QString("#DIV/0!"));
    QVERIFY(sheet.setCell("B2", "=B3"));
    QVERIFY(sheet.setCell("B3", "=B2"));
    QCOMPARE(sheet.cellValue("B2").toString(), QString("#CYCLE!"));
    QVERIFY(sheet.setCell("C2", "=anything()"));
    QCOMPARE(sheet.cellValue("C2").toString(), QString("#ERROR!"));
    QVERIFY(sheet.setCell("C2", "=SUM(D1:Z10000)"));
    QCOMPARE(sheet.cellValue("C2").toString(), QString("#LIMIT!"));
    QVERIFY(sheet.setCell("C2", "=missing!A1"));
    QCOMPARE(sheet.cellValue("C2").toString(), QString("#REF!"));
    QVERIFY(sheet.setCell("C2", "= 2 + MIN(1, 3) + 4/2"));
    QCOMPARE(sheet.cellValue("C2").toInt(), 5);
    sheet.setReadOnly(true);
    QVERIFY(!sheet.setCell("C2", 0));
}

void ExtensionTests::gantt()
{
    EGantt plan;
    plan.resize(620, 260);
    plan.setTasks(
        {QVariantMap{{"id", 1}, {"start", 0}, {"duration", 8}, {"locked", true}},
         QVariantMap{{"id", 2}, {"parentId", 1}, {"start", 0}, {"duration", 3}},
         QVariantMap{{"id", 3}, {"parentId", 1}, {"start", 4}, {"duration", 3}, {"dependsOn", QVariantList{2}}},
         QVariantMap{{"id", 4}, {"start", 7}, {"milestone", true}, {"dependsOn", QVariantList{3}}}});
    QCOMPARE(plan.rows().size(), 4);
    QVERIFY(!plan.schedule(1, 1, 8));
    QVERIFY(!plan.schedule(2, 0, 5));
    QVERIFY(!plan.schedule(3, 1, 2));
    QVERIFY(!plan.schedule(3, 5, 3));
    QVERIFY(plan.schedule(2, 1, 3));
    QVERIFY(plan.schedule(4, 8, 9));
    QCOMPARE(plan.tasks().at(3).toMap().value("duration").toInt(), 0);
    QVERIFY(plan.toggle(1));
    QCOMPARE(plan.rows().size(), 2);
    QVERIFY(plan.toggle(1));
    QCOMPARE(plan.rows().size(), 4);
    plan.show();
    QCoreApplication::processEvents();
    QTest::mousePress(plan.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(230, 95));
    QTest::mouseRelease(plan.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(194, 95));
    QCOMPARE(plan.tasks().at(1).toMap().value("start").toInt(), 0);
    QTest::mousePress(plan.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(267, 95));
    QTest::mouseRelease(plan.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(303, 95));
    QCOMPARE(plan.tasks().at(1).toMap().value("duration").toInt(), 4);
}

void ExtensionTests::diagram()
{
    EDiagram diagram;
    diagram.resize(600, 300);
    diagram.show();
    QVERIFY(diagram.addNode({{"id", 0}, {"x", 12}, {"y", 60}}));
    QVERIFY(diagram.addNode({{"id", 1}, {"x", 240}, {"y", 36}}));
    QVERIFY(!diagram.addNode({{"id", 1}, {"x", 0}, {"y", 0}}));
    QVERIFY(!diagram.connectNodes(0, 0));
    QVERIFY(!diagram.connectNodes(0, 2));
    QTest::mousePress(&diagram, Qt::LeftButton, Qt::NoModifier, QPoint(122, 82));
    QTest::mouseRelease(&diagram, Qt::LeftButton, Qt::NoModifier, QPoint(240, 58));
    QCOMPARE(diagram.edges().size(), 1);
    QVERIFY(!diagram.connectNodes(0, 1));
    QVERIFY(diagram.moveNode(1, 224, 95));
    QCOMPARE(diagram.nodeFor(1).value("x").toInt(), 228);
    QCOMPARE(diagram.nodeFor(1).value("y").toInt(), 96);
    QVERIFY(diagram.selectRect(QRectF(0, 0, 150, 100)));
    QCOMPARE(diagram.selection().size(), 1);
    QVERIFY(diagram.removeSelected());
    QCOMPARE(diagram.edges().size(), 0);
    QVERIFY(diagram.undo());
    QCOMPARE(diagram.edges().size(), 1);
    QVERIFY(diagram.undo());
    QCOMPARE(diagram.nodeFor(1).value("x").toInt(), 240);
    QTest::mousePress(&diagram, Qt::LeftButton, Qt::NoModifier, QPoint(6, 8));
    QTest::mouseRelease(&diagram, Qt::LeftButton, Qt::NoModifier, QPoint(390, 110));
    QCOMPARE(diagram.selection().size(), 2);
    diagram.setEditable(false);
    QVERIFY(!diagram.removeSelected());
}

void ExtensionTests::mapView()
{
    EMapView map;
    map.resize(560, 300);
    map.show();
    QVERIFY(map.setView(105, 36, 4));
    const auto point = map.toScreen(108.8, 35.68);
    const auto ll    = map.fromScreen(point.x(), point.y());
    QVERIFY(qAbs(ll.x() - 108.8) < .0001 && qAbs(ll.y() - 35.68) < .0001);
    QVERIFY(!map.setView(0, 92, 4));
    QVERIFY(!map.setView(qQNaN(), 12, 4));
    map.setLayers({QVariantMap{
        {"id", "road"},
        {"type", "LineString"},
        {"coordinates", QVariantList{QVariantList{102, 34}, QVariantList{104, 35}, QVariantList{108.8, 35.68}}}}});
    map.setMarkers({QVariantMap{{"longitude", 108.8}, {"latitude", 35.68}, {"label", "A"}, {"layer", "road"}},
                    QVariantMap{{"longitude", 180}, {"latitude", -93}},
                    QVariant()});
    QCOMPARE(map.visibleMarkers().size(), 1);
    QVERIFY(map.setLayerVisible("road", false));
    QCOMPARE(map.visibleLayers().size(), 0);
    QCOMPARE(map.visibleMarkers().size(), 0);
    QVERIFY(map.setLayerVisible("road", true));
    QCOMPARE(map.visibleMarkers().size(), 1);
    QSignalSpy clicked(&map, &EMapView::markerClicked);
    QTest::mouseClick(&map, Qt::LeftButton, Qt::NoModifier, point.toPoint());
    QCOMPARE(clicked.size(), 1);
    QTest::mousePress(&map, Qt::LeftButton, Qt::NoModifier, QPoint(120, 130));
    QTest::mouseRelease(&map, Qt::LeftButton, Qt::NoModifier, QPoint(164, 160));
    QVERIFY(map.longitude() < 105);
}

void ExtensionTests::styleExtensions()
{
    EText label("MMMMMMMMMMMMMM");
    const auto hint = label.sizeHint();
    label.resize(hint);
    label.setGradientColors({"#de0020", "#0020de"});
    QCOMPARE(hint, label.sizeHint());
    const auto image = label.grab().toImage();
    int red = 0, blue = 0;
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
        {
            const auto color = image.pixelColor(x, y);
            if (x < image.width() / 2 && color.red() > color.blue() + 25)
                ++red;
            if (x > image.width() / 2 && color.blue() > color.red() + 25)
                ++blue;
        }
    QVERIFY(red > 5 && blue > 5);
    label.setGradientColors({});
    EStatistic number;
    number.setValue(100);
    number.setDuration(100);
    QCOMPARE(number.displayValue(), QString("100"));
    number.setAnimated(true);
    QVERIFY(number.animating());
    QTRY_VERIFY(!number.animating());
    QCOMPARE(number.displayNumber(), 100.);
    number.setValue(-50);
    QTRY_VERIFY(!number.animating());
    QCOMPARE(number.displayNumber(), -50.);
    number.setDuration(0);
    number.setValue(90);
    QVERIFY(!number.animating());
    QCOMPARE(number.displayNumber(), 90.);
}

void ExtensionTests::arcAndGradient()
{
    QWidget stage;
    stage.resize(640, 480);
    EFloatButtonGroup group(&stage);
    group.setGeometry(200, 200, 48, 48);
    group.setTrigger("click");
    group.setArc(true);
    auto *first = new EFloatButton(&group);
    auto *last  = new EFloatButton(&group);
    group.addWidget(first);
    group.addWidget(last);
    stage.show();
    group.setOpen(true);
    QCoreApplication::processEvents();
    QCOMPARE(first->mapTo(&stage, QPoint(24, 24)), QPoint(128, 224));
    QCOMPARE(last->mapTo(&stage, QPoint(24, 24)), QPoint(224, 128));
    group.setArc(false);
    QCoreApplication::processEvents();
    QVERIFY(first->y() < last->y());
    group.setOpen(false);
    EColorPicker picker(&stage);
    picker.setValue("#112233");
    picker.show();
    picker.setGradientEnabled(true);
    QVERIFY(!picker.setGradient({}, 90));
    QVERIFY(!picker.setStop(0, 1.2, Qt::red));
    QVERIFY(!picker.removeStop(0));
    QVERIFY(picker.setGradient(
        {QVariantMap{{"position", 1}, {"color", "#123456"}}, QVariantMap{{"position", 0}, {"color", "#abcdef"}}}, -20));
    QCOMPARE(picker.gradientAngle(), 340.);
    picker.open();
    QVERIFY(picker.setStop(2, .5, QColor("#cc3322")));
    QCOMPARE(picker.currentStop(), 1);
    QCOMPARE(picker.gradientStops().size(), 3);
    QVERIFY(picker.cancel());
    QCOMPARE(picker.gradientStops().size(), 2);
    picker.open();
    QVERIFY(picker.setStop(2, .5, QColor("#cc3322")));
    QVERIFY(picker.confirm());
    QCOMPARE(picker.gradientStops().size(), 3);
    QCOMPARE(picker.color(), QColor("#112233"));
    picker.setGradientEnabled(false);
    QCOMPARE(picker.color(), QColor("#112233"));
}

void ExtensionTests::buttonSeams()
{
    EButtonGroup group;
    auto *left  = new EButton("Left");
    auto *right = new EButton("Right");
    group.addButton(left);
    group.addButton(right);
    group.resize(580, 145);
    group.show();
    QCoreApplication::processEvents();
    QCOMPARE(right->x(), left->geometry().right() + 1);
    group.setOrientation(Qt::Vertical);
    QCoreApplication::processEvents();
    QCOMPARE(right->y(), left->geometry().bottom() + 1);
}

void ExtensionTests::compactSwitch()
{
    EPropertyGrid grid;
    grid.setObject({{"enabled", true}});
    grid.resize(640, 185);
    grid.show();
    QCoreApplication::processEvents();
    auto *toggle = qobject_cast<ESwitch *>(grid.editorFor("enabled"));
    QVERIFY(toggle);
    QCOMPARE(toggle->size(), toggle->sizeHint());
    toggle->click();
    QCOMPARE(grid.valueFor("enabled"), QVariant(false));
}

void ExtensionTests::initialDocumentGeometry()
{
    QWidget parent;
    EMdiArea area(&parent);
    area.setFixedHeight(350);
    QVERIFY(area.add("1", "Document", new QLabel("1")));
    QVERIFY(area.setDocumentGeometry("1", QRect(40, 36, 260, 145)));
    area.resize(644, 350);
    parent.show();
    QCoreApplication::processEvents();
    QCOMPARE(area.document("1")->geometry(), QRect(40, 36, 260, 145));
}

void ExtensionTests::historyDestruction()
{
    auto *history = new EUndoView;
    history->reset(QString("initial"));
    QVERIFY(history->push("Insert", "draft"));
    QSignalSpy changes(history, &EUndoView::valueChanged);
    delete history;
    QCOMPARE(changes.size(), 0);
}

void ExtensionTests::documentArrangement()
{
    EMdiArea area;
    area.resize(735, 490);
    area.show();
    QVERIFY(!area.arrange("vertical"));
    for (const auto *key : {"a", "b", "c"})
        QVERIFY(area.add(key, key, new QLabel(key)));
    QCoreApplication::processEvents();
    QVERIFY(area.arrange("horizontal"));
    QCOMPARE(area.document("a")->geometry().right() + 1, area.document("b")->x());
    QCOMPARE(area.document("c")->geometry().right() + 1, area.viewport()->width());
    QVERIFY(area.arrange("vertical"));
    QCOMPARE(area.document("a")->geometry().bottom() + 1, area.document("b")->y());
    QCOMPARE(area.document("c")->geometry().bottom() + 1, area.viewport()->height());
}

void ExtensionTests::documentTheme()
{
    EMdiArea area;
    auto *theme = ETheme::instance();
    theme->setDark(false);
    const auto light = area.background().color();
    theme->setDark(true);
    const auto dark = area.background().color();
    theme->setDark(false);
    QVERIFY(light.lightness() > 180);
    QVERIFY(dark.lightness() < 100);
    QCOMPARE(area.background().color(), light);
}

void ExtensionTests::moreFormulas()
{
    ESpreadsheet sheet;
    QVERIFY(sheet.setCell("A1", 3));
    QVERIFY(sheet.setCell("A2", -3));
    QVERIFY(sheet.setCell("A3", 4));
    QVERIFY(sheet.setCell("A4", "note"));
    const QList<QPair<QString, QVariant>> cases = {
        {"=PRODUCT(A1:A4, 2)", -72.0},
        {"=MEDIAN(A1:A4)", 3.0},
        {"=MEDIAN(10,1,8,2)", 5.0},
        {"=MEDIAN(A4:A5)", "#NUM!"},
        {"=PRODUCT(A4:A5)", 0.0},
        {"=SQRT(ABS(A2)*A1)", 3.0},
        {"=round(-12.75,1)", -12.8},
        {"=ROUND(125,-1)", 130.0},
        {"=SUM($A$1:$A3,ABS(A$2))", 7.0},
        {"=PRODUCT(Sheet1!$A$3,2)", 8.0},
        {"=SQRT(-1)", "#NUM!"},
        {"=ABS(1,2)", "#ERROR!"},
        {"=ROUND(2)", "#ERROR!"},
        {"=ROUND(2,1.5)", "#NUM!"},
        {"=ROUND(2,600)", "#NUM!"},
        {"=MEDIAN(B1:B2)", "#CYCLE!"},
        {"=ABS(A4)", "#VALUE!"},
    };
    for (const auto &entry : cases)
    {
        QVERIFY(sheet.setCell("B1", entry.first));
        QCOMPARE(sheet.cellValue("B1"), entry.second);
    }
}

void ExtensionTests::barcodeFormats()
{
    EBarcode code;
    QCOMPARE(code.property("format").toString(), QString("EAN-13"));
    code.setValue("9638507");
    QVERIFY(!code.valid());
    QVERIFY(code.setProperty("format", "EAN-8"));
    QCOMPARE(code.digits(), QString("96385074"));
    QCOMPARE(code.modules().size(), 67);
    QCOMPARE(code.modules().mid(31, 5), QString("01010"));
    QCOMPARE(code.sizeHint().width(), 178);
    code.setValue("96385074");
    QVERIFY(code.valid());
    code.setValue("96385075");
    QVERIFY(!code.valid());
    code.setValue("1234567x");
    QVERIFY(!code.valid());
    QVERIFY(code.setProperty("format", "UPC-A"));
    code.setValue("03600029145");
    QCOMPARE(code.digits(), QString("036000291452"));
    QCOMPARE(code.modules().size(), 95);
    const auto upc = code.modules();
    code.setValue("036000291453");
    QVERIFY(!code.valid());
    code.setValue("036000291452");
    QVERIFY(code.valid());
    QVERIFY(code.setProperty("format", "EAN-13"));
    code.setValue("0036000291452");
    QCOMPARE(code.modules(), upc);
    QVERIFY(code.setProperty("format", "unknown"));
    QVERIFY(!code.valid());
    QVERIFY(code.modules().isEmpty());
}

void ExtensionTests::equationNotation()
{
    EEquation item;
    item.setFormula("\\sqrt[3]{x^3}");
    QVERIFY2(item.valid(), qPrintable(item.errorString()));
    const int cubeWidth = item.sizeHint().width();
    item.setFormula("\\sqrt{x^3}");
    QVERIFY(cubeWidth > item.sizeHint().width());
    item.setFormula("\\sqrt[n+1]{\\frac{\\alpha}{\\Gamma}}");
    QVERIFY(item.valid());
    item.setFormula("\\text{rate in m/s} = \\underline{x} \\Rightarrow \\bar{y}");
    QVERIFY(item.valid());
    item.setFormula("\\xi \\notin A \\cup B, \\tau \\sim \\exp(\\rho) \\times 50\\%");
    QVERIFY(item.valid());
    for (const auto text : {"\\sqrt[]{x}",
                            "\\sqrt[2{x}",
                            "\\sqrt[3]",
                            "\\sqrt[2}]{x}",
                            "\\text{abc",
                            "\\text{}",
                            "\\underline{}",
                            "\\bar",
                            "x^2^3"})
    {
        item.setFormula(text);
        QVERIFY2(!item.valid() && !item.errorString().isEmpty(), text);
    }
    item.setFormula("\\sqrt[\\sqrt[2]{3}]{x}");
    QVERIFY(item.valid());
}

void ExtensionTests::mapFeatures()
{
    EMapView map;
    map.resize(560, 300);
    map.show();
    const auto data = QJsonDocument::fromJson(R"([
        {"id":"stops","data":{"type":"FeatureCollection","features":[
            {"type":"Feature","properties":{"name":"Hub"},"geometry":{"type":"Point","coordinates":[0,0]}},
            {"type":"Feature","properties":{"label":"Stop"},"geometry":{"type":"GeometryCollection","geometries":[
                {"type":"MultiPoint","coordinates":[[-40,20],[32,-16],["3",4],[0,93],null]},
                {"type":"LineString","coordinates":[[-40,20],[32,-16]]}
            ]}},
            {"type":"Feature","geometry":null}
        ]}}
    ])");
    map.setLayers(data.toVariant().toList());
    const auto points = map.visibleMarkers();
    QCOMPARE(points.size(), 3);
    QCOMPARE(points.at(0).toMap().value("label").toString(), QString("Hub"));
    QCOMPARE(points.at(2).toMap().value("label").toString(), QString("Stop"));
    QCOMPARE(points.at(2).toMap().value("longitude").toDouble(), 32.);
    QSignalSpy hit(&map, &EMapView::markerClicked);
    QTest::mouseClick(&map, Qt::LeftButton, Qt::NoModifier, QPoint(280, 150));
    QCOMPARE(hit.size(), 1);
    const auto marker = hit.at(0).at(0).toMap();
    QCOMPARE(marker.value("layer").toString(), QString("stops"));
    QCOMPARE(marker.value("properties").toMap().value("name").toString(), QString("Hub"));
    QVERIFY(map.setLayerVisible("stops", false));
    QCOMPARE(map.visibleMarkers().size(), 0);
    QVERIFY(map.setLayerVisible("stops", true));
    QCOMPARE(map.visibleMarkers().size(), 3);
    const auto quiet = QVariantMap{{"id", "quiet"},
                                   {"visible", false},
                                   {"geometry", QVariantMap{{"type", "Point"}, {"coordinates", QVariantList{0, 0}}}}};
    map.setLayers({quiet});
    map.setMarkers({QVariantMap{{"layer", "quiet"}, {"longitude", 5}, {"latitude", 8}}});
    QCOMPARE(map.visibleMarkers().size(), 0);
    QVERIFY(map.setLayerVisible("quiet", true));
    QCOMPARE(map.visibleMarkers().size(), 2);
    QVERIFY(!map.setLayerVisible("missing", false));
    map.setLayers({quiet});
    QCOMPARE(map.visibleMarkers().size(), 0);
}

void ExtensionTests::animationLayers()
{
    ELottie player;
    player.setAutoPlay(false);
    player.resize(120, 60);
    const auto load = [&](const QByteArray &layers)
    { return player.setAnimationData(R"({"w":120,"h":60,"fr":30,"ip":0,"op":30,"layers":)" + layers + "}"); };
    const QByteArray layers = R"([
        {"ty":1,"ind":1,"parent":2,"sw":80,"sh":48,"sc":"#ff0000","ks":{"p":{"k":[5,4]}},"hasMask":true,
         "masksProperties":[{"mode":"a","o":{"k":100},"pt":{"k":{"c":true,"v":[[0,0],[20,0],[20,24],[0,24]]}}}]},
        {"ty":3,"ind":2,"parent":0,"ks":{"p":{"k":[5,6]}}},
        {"ty":3,"ind":0,"hd":true,"ks":{"p":{"a":1,"k":[{"t":0,"s":[0,0]},{"t":30,"s":[80,0]}]},"o":{"k":0}}},
        {"ty":1,"sw":120,"sh":60,"sc":"#0000ff"}
    ])";
    QVERIFY(load(layers));
    QVERIFY(player.seek(.5));
    const auto image = player.grab().toImage();
    QCOMPARE(image.pixelColor(60, 20), QColor(Qt::red));
    QCOMPARE(image.pixelColor(72, 20), QColor(Qt::blue));
    QCOMPARE(image.pixelColor(48, 20), QColor(Qt::blue));
    QCOMPARE(image.pixelColor(60, 36), QColor(Qt::blue));
    for (const auto invalid :
         {R"([{"ty":1,"ind":1,"parent":2}])",
          R"([{"ty":3,"ind":2},{"ty":3,"ind":2}])",
          R"([{"ty":3,"ind":2,"parent":2}])",
          R"([{"ty":3,"ind":2,"parent":0},{"ty":3,"ind":0,"parent":2}])",
          R"([{"ty":4,"shapes":[],"hasMask":true}])",
          R"([{"ty":4,"shapes":[],"masksProperties":[{"mode":"s","pt":{"k":{"c":true,"v":[[0,0],[20,0],[20,24]]}}}]}])",
          R"([{"ty":4,"shapes":[],"masksProperties":[{"mode":"a","pt":{"k":{"v":[[]]}}}]}])"})
    {
        QVERIFY(!load(invalid));
        QVERIFY(!player.ready() && !player.playing() && !player.errorString().isEmpty());
    }
    QVERIFY(load(layers));
    QVERIFY(player.ready() && player.errorString().isEmpty());
}

void ExtensionTests::documentTable()
{
    QTemporaryDir temp;
    QVERIFY(temp.isValid());
    const auto file = QUrl::fromLocalFile(temp.filePath("table.docx"));
    EDocumentEditor editor;
    QVERIFY(editor.openDocx(QUrl::fromLocalFile(QFINDTESTDATA("data/simple-grid.docx"))));
    QVERIFY(!editor.partialImport());
    QCOMPARE(editor.html().count("<table"), 1);
    QCOMPARE(editor.html().count("<td"), 4);
    QVERIFY(editor.saveDocx(file));
    editor.setHtml("changed");
    QVERIFY(editor.openDocx(file));
    QCOMPARE(editor.html().count("<table"), 1);
    QCOMPARE(editor.html().count("<tr"), 2);
    QCOMPARE(editor.html().count("<td"), 4);
    for (const auto text : {"Before", "Plan", "价格", "Box", "X2", "29.50", "After"})
        QVERIFY(editor.editor()->plainText().contains(QString::fromUtf8(text)));
    QCOMPARE(editor.preview()->pageCount(), 2);
    QVERIFY(editor.openDocx(QUrl::fromLocalFile(QFINDTESTDATA("data/irregular-grid.docx"))));
    QVERIFY(editor.partialImport());
    QVERIFY(editor.editor()->plainText().contains("X2"));
    QVERIFY(!editor.saveDocx(file, true));
    QVERIFY(editor.openDocx(QUrl::fromLocalFile(QFINDTESTDATA("data/merged-grid.docx"))));
    QVERIFY(!editor.partialImport());
    QVERIFY(editor.saveDocx(file, true));
    editor.setHtml("changed");
    QVERIFY(editor.openDocx(file));
    QCOMPARE(editor.html().count("<td"), 11);
    QCOMPARE(editor.html().count("colspan=\"2\""), 2);
    QCOMPARE(editor.html().count("rowspan=\"2\""), 2);
    for (const auto text : {"项目", "价格", "X1", "X2", "24", "After"})
        QVERIFY(editor.editor()->plainText().contains(QString::fromUtf8(text)));
    QCOMPARE(editor.preview()->pageCount(), 2);
    QVERIFY(editor.preview()->setZoom(1));
    const auto image = editor.preview()->pageImage();
    QCOMPARE(image.width(), 794);
    int longest = 0;
    for (int y = 75; y < 240; ++y)
    {
        int run = 0;
        for (int x = 50; x < 240; ++x)
        {
            run = qRed(image.pixel(x, y)) < 210 ? run + 1 : 0;
            longest = qMax(longest, run);
        }
    }
    QVERIFY2(longest >= 48, "Missing table border");
    editor.setHtml("<table><tr><td><table><tr><td>Nested</td></tr></table></td></tr></table>");
    QVERIFY(!editor.saveDocx(file, true));
    QVERIFY(editor.openDocx(file));
    QVERIFY(editor.editor()->plainText().contains("X2"));
}

QTEST_MAIN(ExtensionTests)
#include "extensions.moc"
