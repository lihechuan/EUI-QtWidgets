#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QLineEdit>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EText.h"
#include "EIcons.h"
#include "ESpinBox.h"
#include "EFormItem.h"
#include "style/ETheme.h"

QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Software renderer is unavailable");
    QImage image(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(view.devicePixelRatio());
    image.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&image);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return image;
#else
    return view.grabWindow();
#endif
}

QJsonArray geometry(const QRectF &rect)
{
    return {rect.x(), rect.y(), rect.width(), rect.height()};
}

class SlotBlock : public QWidget
{
public:
    QSize hint{17, 13};

    QSize sizeHint() const override { return hint; }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#b33652"));
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QQuickWindow::setSceneGraphBackend("software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 4)
        qFatal("spinbox_extensions imports output mode");
    const QString mode     = QString::fromLocal8Bit(argv[3]);
    const bool appearance  = mode == "appearance";
    const bool quickInput  = mode != "behavior-widgets";
    const bool widgetInput = mode != "behavior-reference";
    const QStringList behaviorCases{"api-default",
                                    "icon-override",
                                    "icon-position",
                                    "icon-zero",
                                    "mouse-default-drag",
                                    "mouse-select-drag",
                                    "mouse-default-double",
                                    "mouse-select-double",
                                    "mouse-default-shift",
                                    "mouse-select-shift",
                                    "keyboard-select",
                                    "select-readonly",
                                    "select-not-editable",
                                    "validate-enabled-change",
                                    "validate-disabled-change",
                                    "validate-disabled-blur",
                                    "validate-disabled-submit",
                                    "validate-queued-disable",
                                    "validate-reenable"};
    const QStringList appearanceCases{"icon-override",       "icon-position",
                                      "icon-zero",           "slot-prefix",
                                      "slot-suffix",         "slot-both",
                                      "slot-right",          "slot-no-controls",
                                      "slot-small",          "slot-large",
                                      "slot-disabled",       "slot-dynamic",
                                      "slot-clear",          "slot-widget",
                                      "slot-tall-widget",    "selection-enabled",
                                      "selection-readonly",  "selection-not-editable",
                                      "selection-active",    "selection-readonly-active",
                                      "selection-blink-off", "selection-blink-on"};
    const auto filter = qEnvironmentVariable("SPINBOX_CASES").split(',');
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : (appearance ? QList<bool>{false, true} : QList<bool>{false}))
        for (const auto &name : appearance ? appearanceCases : behaviorCases)
        {
            if (!filter.first().isEmpty() && !filter.contains(name))
                continue;
            const bool formCase = name.startsWith("validate-");
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            const QByteArray spinQml =
                "ESpinBox{id:control;objectName:'reference';locale:Qt.locale('en_US');numberValue:12} ";
            const QByteArray body = formCase ? "EFormItem{id:field;x:20;y:20;prop:'amount';width:240;"
                                               "rules:[{max:5,message:'limit',trigger:['change','blur']}];" +
                                                   spinQml + "}"
                                             : QByteArray("ESpinBox{id:control;x:20;y:20;objectName:'reference';locale:"
                                                          "Qt.locale('en_US');numberValue:12}");
            component.setData(
                "import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:scene;width:320;height:140;"
                "property alias spin:control;property var events:[];property var item:" +
                    QByteArray(formCase ? "field" : "null") +
                    ";"
                    "color:ETheme.dark?'#141414':'#ffffff';"
                    "Component.onCompleted:ETheme.setDark(" +
                    QByteArray(dark ? "true" : "false") +
                    ");"
                    "Component{id:prefixSlot;EText{objectName:'prefixText';text:'USD'}}"
                    "Component{id:suffixSlot;EText{objectName:'suffixText';text:'kg'}}"
                    "Component{id:blockSlot;Rectangle{implicitWidth:17;implicitHeight:13;color:'#b33652'}}"
                    "Component{id:tallSlot;Rectangle{implicitWidth:17;implicitHeight:43;color:'#b33652'}}" +
                    body + "}",
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(320, 140);
            if (quickInput)
            {
                view.show();
                QTest::qWait(10);
                view.resize(320, 140);
            }
            const auto evaluate = [&](const QString &script)
            {
                QQmlExpression expression(qmlContext(root), root, script);
                auto result = expression.evaluate();
                if (expression.hasError())
                    qFatal("%s", qPrintable(expression.error().toString()));
                return result;
            };
            QWidget owner;
            owner.setFocusPolicy(Qt::StrongFocus);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(320, 140);
            auto *spin = new EUI::ESpinBox(&owner);
            spin->setLocale(QLocale("en_US"));
            spin->setValue(12);
            spin->setGeometry(20, 20, spin->sizeHint().width(), spin->sizeHint().height());
            auto *editor         = spin->findChild<QLineEdit *>("spinBoxEditor");
            EUI::EFormItem *form = nullptr;
            if (formCase)
            {
                form = new EUI::EFormItem(&owner);
                form->setGeometry(20, 20, 240, 90);
                form->setField("amount", QString(), spin);
                form->setRules(
                    {QVariantMap{{"max", 5}, {"message", "limit"}, {"trigger", QStringList{"change", "blur"}}}});
            }
            if (widgetInput)
            {
                owner.show();
                owner.setFocus();
                spin->show();
            }
            const auto setBool = [&](const char *property, bool value)
            {
                spin->setProperty(property, value);
                evaluate("spin." + QString::fromLatin1(property) + "=" + (value ? "true" : "false"));
            };
            if (name.startsWith("icon-"))
            {
                const int up   = name == "icon-zero" ? 0 : int(EUI::EIcons::IconType::ARROW_UP);
                const int down = name == "icon-zero" ? 0 : int(EUI::EIcons::IconType::ARROW_DOWN);
                spin->setProperty("incIcon", up);
                spin->setProperty("decIcon", down);
                evaluate(QString("spin.incIcon=%1;spin.decIcon=%2").arg(up).arg(down));
                if (name == "icon-position")
                {
                    spin->setControlsPosition("right");
                    evaluate("spin.controlsPosition='right'");
                }
            }
            EUI::EText *prefix = nullptr;
            EUI::EText *suffix = nullptr;
            SlotBlock *block   = nullptr;
            if (name.startsWith("slot-"))
            {
                if (name != "slot-suffix")
                {
                    prefix = new EUI::EText("USD");
                    spin->setPrefixWidget(prefix);
                    evaluate("spin.prefixComponent=prefixSlot");
                }
                if (name != "slot-prefix")
                {
                    suffix = new EUI::EText("kg");
                    spin->setSuffixWidget(suffix);
                    evaluate("spin.suffixComponent=suffixSlot");
                }
                if (name == "slot-right")
                {
                    spin->setControlsPosition("right");
                    evaluate("spin.controlsPosition='right'");
                }
                if (name == "slot-no-controls")
                {
                    spin->setControls(false);
                    evaluate("spin.controls=false");
                }
                if (name == "slot-small" || name == "slot-large")
                {
                    const int size = name == "slot-small" ? 0 : 2;
                    spin->setSize(EUI::ESize(size));
                    evaluate("spin.size=" + QString::number(size));
                }
                if (name == "slot-disabled")
                {
                    spin->setEnabled(false);
                    evaluate("spin.enabled=false");
                }
                if (name == "slot-widget" || name == "slot-tall-widget")
                {
                    spin->setPrefixWidget(nullptr);
                    spin->setSuffixWidget(nullptr);
                    delete prefix;
                    delete suffix;
                    prefix = suffix = nullptr;
                    block           = new SlotBlock;
                    if (name == "slot-tall-widget")
                        block->hint.setHeight(43);
                    spin->setPrefixWidget(block);
                    evaluate(name == "slot-tall-widget" ? "spin.prefixComponent=tallSlot;spin.suffixComponent=null"
                                                        : "spin.prefixComponent=blockSlot;spin.suffixComponent=null");
                }
                spin->resize(240, spin->sizeHint().height());
                evaluate("spin.width=240");
                QTest::qWait(20);
                if (name == "slot-dynamic")
                {
                    prefix->setText("United States Dollar");
                    auto *loader = root->findChild<QObject *>("spinBoxPrefix");
                    qvariant_cast<QObject *>(loader->property("item"))->setProperty("text", "United States Dollar");
                }
                if (name == "slot-clear")
                {
                    spin->setPrefixWidget(nullptr);
                    spin->setSuffixWidget(nullptr);
                    evaluate("spin.prefixComponent=null;spin.suffixComponent=null");
                    delete prefix;
                    delete suffix;
                    prefix = suffix = nullptr;
                }
            }
            if (formCase)
            {
                QTest::qWait(20);
                form->clearValidation();
                evaluate("item.clearValidation()");
                if (name != "validate-enabled-change")
                    setBool("validateEvent", false);
                if (name == "validate-disabled-blur")
                {
                    evaluate("spin.forceActiveFocus()");
                    spin->setFocus();
                    QTest::qWait(10);
                    evaluate("scene.forceActiveFocus()");
                    owner.setFocus();
                }
                else if (name == "validate-disabled-submit")
                {
                    form->validate();
                    evaluate("item.validate('submit')");
                }
                else
                {
                    if (name == "validate-queued-disable")
                        setBool("validateEvent", true);
                    spin->setValue(13);
                    evaluate("spin.numberValue=13");
                    if (name == "validate-queued-disable")
                        setBool("validateEvent", false);
                    if (name == "validate-reenable")
                    {
                        QTest::qWait(10);
                        setBool("validateEvent", true);
                        spin->setValue(14);
                        evaluate("spin.numberValue=14");
                    }
                }
            }
            if (name.startsWith("selection-"))
            {
                spin->setRange(0, 99999);
                spin->setValue(12345);
                spin->setEditable(!name.contains("not-editable"));
                spin->setReadOnly(name.contains("readonly"));
                evaluate("spin.to=99999;spin.numberValue=12345;spin.editable=" +
                         QString(!name.contains("not-editable") ? "true" : "false") +
                         ";spin.readOnly=" + QString(name.contains("readonly") ? "true" : "false"));
                setBool("selectByMouse", true);
                QTest::qWait(20);
                evaluate("spin.contentItem.select(1,5)");
                editor->setSelection(1, 4);
            }
            QJsonObject actual;
            QJsonObject reference;
            if (!appearance)
            {
                if (name == "api-default")
                {
                    for (const auto *property : {"incIcon", "decIcon", "selectByMouse", "validateEvent"})
                    {
                        actual.insert(property, QJsonValue::fromVariant(spin->property(property)));
                        actual.insert(QString(property) + "Public", spin->metaObject()->indexOfProperty(property) >= 0);
                        reference.insert(property, QJsonValue::fromVariant(evaluate("spin." + QString(property))));
                        reference.insert(QString(property) + "Public", true);
                    }
                }
                else if (name.startsWith("icon-"))
                {
                    auto *up   = spin->findChild<EUI::ETextButton *>("spinBoxIncrease");
                    auto *down = spin->findChild<EUI::ETextButton *>("spinBoxDecrease");
                    actual     = {{"up", up->iconSource()}, {"down", down->iconSource()}};
                    reference  = {{"up", evaluate("spin.incIcon").toInt()}, {"down", evaluate("spin.decIcon").toInt()}};
                }
                else if (formCase)
                {
                    QTest::qWait(20);
                    actual    = {{"state", form->validationState()},
                              {"message", form->message()},
                              {"value", spin->numberValue().toDouble()}};
                    reference = {{"state", evaluate("item.validationState").toInt()},
                                 {"message", evaluate("item.validationMessage").toString()},
                                 {"value", evaluate("spin.numberValue").toDouble()}};
                }
                else
                {
                    spin->setRange(0, 99999);
                    spin->setValue(12345);
                    spin->setEditable(true);
                    evaluate("spin.to=99999;spin.numberValue=12345;spin.editable=true");
                    if (name.contains("select-") || name == "select-readonly" || name == "select-not-editable")
                        setBool("selectByMouse", true);
                    if (name == "select-readonly")
                    {
                        spin->setReadOnly(true);
                        evaluate("spin.readOnly=true");
                    }
                    if (name == "select-not-editable")
                    {
                        spin->setEditable(false);
                        evaluate("spin.editable=false");
                    }
                    evaluate("spin.forceActiveFocus();spin.contentItem.deselect();spin.contentItem.cursorPosition=0");
                    spin->setFocus();
                    editor->deselect();
                    editor->setCursorPosition(0);
                    QTest::qWait(10);
                    const auto quickEditor = evaluate("Qt.rect(spin.x+spin.contentItem.x,spin.y+spin.contentItem.y,"
                                                      "spin.contentItem.width,spin.contentItem.height)")
                                                 .toRectF();
                    const auto widgetEditor = QRect(editor->mapTo(&owner, QPoint()), editor->size());
                    const QPoint qp         = quickEditor.center().toPoint();
                    const QPoint wp         = QRectF(widgetEditor).center().toPoint();
                    const auto action       = [&](QWindow *window, const QPoint &point)
                    {
                        if (name == "keyboard-select")
                            QTest::keyClick(window, Qt::Key_A, Qt::ControlModifier);
                        else if (name.endsWith("double"))
                            QTest::mouseDClick(window, Qt::LeftButton, Qt::NoModifier, point);
                        else if (name.endsWith("shift"))
                            QTest::mouseClick(window, Qt::LeftButton, Qt::ShiftModifier, point);
                        else
                        {
                            QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, point - QPoint(20, 0));
                            QTest::mouseMove(window, point + QPoint(20, 0), 10);
                            QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, point + QPoint(20, 0));
                        }
                    };
                    if (quickInput)
                        action(&view, qp);
                    if (widgetInput)
                        action(owner.windowHandle(), wp);
                    actual    = {{"selected", editor->selectedText()}, {"cursor", editor->cursorPosition()}};
                    reference = {{"selected", evaluate("spin.contentItem.selectedText").toString()},
                                 {"cursor", evaluate("spin.contentItem.cursorPosition").toInt()}};
                }
            }
            else
            {
                if (!name.startsWith("slot-"))
                    spin->resize(spin->sizeHint());
                QTest::qWait(30);
                if (name.endsWith("active") || name.startsWith("selection-blink-"))
                {
                    view.requestActivate();
                    evaluate("spin.forceActiveFocus()");
                    QTest::qWait(20);
                    evaluate("spin.contentItem.select(1,5)");
                    if (name.startsWith("selection-blink-"))
                        QTest::qWait((name.endsWith("off") ? QApplication::cursorFlashTime() / 2
                                                           : QApplication::cursorFlashTime()) +
                                     70);
                }
                const auto original          = capture(view).convertToFormat(QImage::Format_ARGB32);
                const auto referenceSelected = evaluate("spin.contentItem.selectedText").toString();
                if (name.endsWith("active") || name.startsWith("selection-blink-"))
                {
                    owner.activateWindow();
                    spin->setFocus();
                    QTest::qWait(20);
                    editor->setSelection(1, 4);
                    if (name.startsWith("selection-blink-"))
                        QTest::qWait((name.endsWith("off") ? QApplication::cursorFlashTime() / 2
                                                           : QApplication::cursorFlashTime()) +
                                     70);
                }
                const auto image = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (original.size() != image.size())
                    qFatal("Image size mismatch");
                int difference = 0;
                for (int y = 0; y < image.height(); ++y)
                    for (int x = 0; x < image.width(); ++x)
                    {
                        const auto a = image.pixelColor(x, y);
                        const auto b = original.pixelColor(x, y);
                        if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                 qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                            ++difference;
                    }
                const QString label = QString(dark ? "dark-" : "light-") + name;
                original.save(output.filePath(label + "-reference.png"));
                image.save(output.filePath(label + "-widgets.png"));
                actual    = {{"difference", difference}, {"hintWidth", spin->sizeHint().width()}};
                reference = {{"difference", 0}, {"hintWidth", evaluate("spin.implicitWidth").toDouble()}};
                if (name.startsWith("selection-"))
                {
                    actual.insert("selected", editor->selectedText());
                    reference.insert("selected", referenceSelected);
                }
                if (name.startsWith("slot-"))
                {
                    actual.insert("prefix",
                                  prefix ? geometry(prefix->property("euiLayoutRect").isValid()
                                                        ? prefix->property("euiLayoutRect").toRectF()
                                                        : prefix->geometry())
                                         : QJsonArray());
                    actual.insert("suffix",
                                  suffix ? geometry(suffix->property("euiLayoutRect").isValid()
                                                        ? suffix->property("euiLayoutRect").toRectF()
                                                        : suffix->geometry())
                                         : QJsonArray());
                    auto *prefixLoader = root->findChild<QQuickItem *>("spinBoxPrefix");
                    auto *suffixLoader = root->findChild<QQuickItem *>("spinBoxSuffix");
                    reference.insert(
                        "prefix",
                        prefix
                            ? geometry(QRectF(
                                  prefixLoader->x(), prefixLoader->y(), prefixLoader->width(), prefixLoader->height()))
                            : QJsonArray());
                    reference.insert(
                        "suffix",
                        suffix
                            ? geometry(QRectF(
                                  suffixLoader->x(), suffixLoader->y(), suffixLoader->width(), suffixLoader->height()))
                            : QJsonArray());
                }
            }
            const bool matched = mode.startsWith("behavior-") || actual == reference;
            failures += !matched;
            samples.append(QJsonObject{{"case", QString(appearance ? (dark ? "dark-" : "light-") : "") + name},
                                       {"matched", matched},
                                       {"widgets", actual},
                                       {"reference", reference}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
