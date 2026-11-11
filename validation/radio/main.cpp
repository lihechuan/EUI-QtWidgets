#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <cstdio>
#include <QJSValue>
#include <QPainter>
#include <QCheckBox>
#include <stdexcept>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QAbstractAnimation>
#include <private/qabstractanimation_p.h>
// Behavior jobs belong to Qt's QML timer; expose that timer before Quick's private headers include it.
#define private public
#include <private/qabstractanimationjob_p.h>
#undef private
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "ERadio.h"
#include "EFormItem.h"
#include "ERadioGroup.h"
#include "ERadioButton.h"
#include "style/ETheme.h"

void seekAnimations(QList<QAbstractAnimationJob *> &jobs, QWidget *widgets, int time)
{
    if (jobs.isEmpty())
    {
        auto *timer = QQmlAnimationTimer::instance();
        jobs        = timer->animations + timer->animationsToStart;
        for (auto *job : jobs)
            if (job->isRunning())
                job->pause();
    }
    for (auto *job : jobs)
        job->setCurrentTime(time);
    for (auto *animation : widgets->findChildren<QAbstractAnimation *>())
    {
        if (animation->state() == QAbstractAnimation::Stopped)
            continue;
        if (animation->state() == QAbstractAnimation::Running)
            animation->pause();
        animation->setCurrentTime(time);
    }
}

QVariant valueOf(const QVariant &value)
{
    return value.userType() == qMetaTypeId<QJSValue>() ? value.value<QJSValue>().toVariant() : value;
}

QJsonValue jsonValue(const QVariant &value)
{
    if (QMetaType::typeFlags(value.userType()).testFlag(QMetaType::IsEnumeration))
        return value.toInt();
    return !value.isValid() ? QJsonObject{{"undefined", true}} : QJsonValue::fromVariant(value);
}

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

class ValueObserver : public QObject
{
    Q_OBJECT

public:
    QObject *target    = nullptr;
    QJsonArray *events = nullptr;

public slots:
    void recordValue() { events->append(QJsonArray{"value", jsonValue(target->property("value"))}); }
    void recordModel() { events->append(QJsonArray{"model", jsonValue(target->property("modelValue"))}); }
    void recordCheckable() { events->append(QJsonArray{"checkable", target->property("checkable").toBool()}); }
    void recordCanceled() { events->append(QJsonArray{"canceled"}); }
};

int main(int argc, char **argv)
{
    qInstallMessageHandler([](QtMsgType, const QMessageLogContext &, const QString &message)
                           { fprintf(stderr, "%s\n", qPrintable(message)); });
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QQuickWindow::setSceneGraphBackend("software");
    QApplication::setAttribute(Qt::AA_Use96Dpi);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    QApplication::setDoubleClickInterval(1);
    EUI::ETheme::instance()->apply();
    if (argc < 4)
        qFatal("radio_parity imports output mode");
    const QString mode        = QString::fromLocal8Bit(argv[3]);
    const bool appearance     = mode == "appearance";
    const bool animation      = mode == "animation";
    const bool separate       = mode.startsWith("behavior-");
    const bool referenceInput = mode != "behavior-widgets";
    const bool widgetsInput   = mode != "behavior-reference";
    const auto filter         = qEnvironmentVariable("RADIO_CASES").split(',');
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList kinds{"ERadio", "ERadioButton", "ERadioGroup"};
    const QStringList buttonBehavior{"default",
                                     "api",
                                     "api-write",
                                     "key-number",
                                     "key-string",
                                     "key-bool",
                                     "key-null",
                                     "key-undefined",
                                     "label",
                                     "label-null",
                                     "label-undefined",
                                     "label-with-key",
                                     "effective-key-match",
                                     "effective-label-match",
                                     "value-repeat",
                                     "text-change",
                                     "key-change-selected",
                                     "label-change-selected",
                                     "model-text",
                                     "model-number",
                                     "model-string-number",
                                     "model-bool-number",
                                     "model-null",
                                     "model-undefined",
                                     "model-unmatched",
                                     "model-repeat",
                                     "model-clear",
                                     "checked",
                                     "unchecked",
                                     "toggle",
                                     "toggle-checked",
                                     "click",
                                     "click-twice",
                                     "click-label",
                                     "click-edge",
                                     "right-click",
                                     "press-cancel",
                                     "space",
                                     "return",
                                     "disabled-click",
                                     "disabled-model",
                                     "not-checkable",
                                     "not-checkable-checked",
                                     "checkable-off-selected",
                                     "checkable-off-selected-repeat",
                                     "checkable-off-selected-same-checked",
                                     "checkable-off-selected-clear",
                                     "checkable-off-selected-recheck",
                                     "checkable-off-selected-toggle",
                                     "checkable-off-selected-click",
                                     "checkable-off-selected-space",
                                     "checkable-off-unselected",
                                     "checkable-enable",
                                     "checkable-set-checked",
                                     "checkable-set-model",
                                     "checkable-set-toggle",
                                     "checkable-property-off",
                                     "checkable-property-on",
                                     "nonexclusive-click-twice",
                                     "exclusive-click",
                                     "exclusive-set",
                                     "exclusive-uncheck",
                                     "exclusive-uncheck-peer",
                                     "validate-enabled-change",
                                     "validate-disabled-change",
                                     "validate-enabled-blur",
                                     "validate-disabled-blur",
                                     "validate-disabled-submit",
                                     "validate-queued-disable",
                                     "validate-reenable"};
    const QStringList groupBehavior{"default",
                                    "api",
                                    "api-write",
                                    "api-null-options",
                                    "api-empty-options",
                                    "api-mapped-options",
                                    "set-value",
                                    "set-same-value",
                                    "unknown-value",
                                    "null-value",
                                    "undefined-value",
                                    "typed-values",
                                    "typed-string",
                                    "duplicate-value",
                                    "null-options",
                                    "mapped-options",
                                    "fallback-props",
                                    "disabled-option",
                                    "disabled-first-duplicate",
                                    "disabled-group",
                                    "select",
                                    "select-repeat",
                                    "select-unknown",
                                    "click",
                                    "click-twice",
                                    "replace-model",
                                    "clear-model",
                                    "buttons",
                                    "button-click",
                                    "size-change",
                                    "validate-enabled-change",
                                    "validate-disabled-change",
                                    "validate-enabled-blur",
                                    "validate-disabled-blur",
                                    "validate-disabled-submit",
                                    "validate-queued-disable",
                                    "validate-reenable"};
    const QStringList buttonAppearance{"default",
                                       "checked",
                                       "initial-checked",
                                       "small",
                                       "large",
                                       "no-border",
                                       "primary",
                                       "success",
                                       "info",
                                       "warning",
                                       "danger",
                                       "custom-color",
                                       "indicator-zero",
                                       "indicator-large",
                                       "radius-zero",
                                       "radius-large",
                                       "border-zero",
                                       "border-wide",
                                       "empty",
                                       "chinese",
                                       "rich",
                                       "newlines",
                                       "long",
                                       "font",
                                       "rtl",
                                       "narrow",
                                       "short",
                                       "disabled",
                                       "disabled-checked",
                                       "hover",
                                       "pressed",
                                       "focus"};
    const QStringList groupAppearance{"default",
                                      "selected",
                                      "buttons",
                                      "buttons-selected",
                                      "small",
                                      "large",
                                      "disabled",
                                      "disabled-option",
                                      "mapped-options",
                                      "typed-values",
                                      "duplicate-value",
                                      "null-options",
                                      "long",
                                      "narrow",
                                      "clear-model",
                                      "size-change"};
    for (const auto &kind : kinds)
        for (bool dark : (appearance || animation ? QList<bool>{false, true} : QList<bool>{false}))
        {
            const bool group = kind == "ERadioGroup";
            const auto cases = animation ? (group ? QStringList{"on", "off", "interrupt", "buttons-on", "buttons-off"}
                                                  : QStringList{"on", "off", "interrupt"})
                               : appearance ? (group ? groupAppearance : buttonAppearance)
                                            : (group ? groupBehavior : buttonBehavior);
            for (const auto &name : cases)
            {
                if (kind != "ERadio" && name.startsWith("indicator-"))
                    continue;
                if (kind != "ERadioButton" && (name.startsWith("radius-") || name.startsWith("border-")))
                    continue;
                if (kind == "ERadioButton" && name == "no-border")
                    continue;
                if (!filter.first().isEmpty() && !filter.contains(name) && !filter.contains(kind + "/" + name))
                    continue;
                const bool formCase = name.startsWith("validate-");
                const QString label = kind + "/" + (appearance || animation ? (dark ? "dark-" : "light-") : "") + name;
                EUI::ETheme::instance()->setDark(dark);
                QJsonArray events;
                QList<QAbstractAnimationJob *> jobs;
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                const QByteArray controlQml = kind.toUtf8() + "{id:control;objectName:'reference';" +
                                              QByteArray(formCase ? "" : "x:20;y:20;") +
                                              QByteArray(group ? "options:['A','B','C'];" : "text:'Option';") +
                                              QByteArray(name == "initial-checked" ? "checked:true;" : "") + "}";
                const QByteArray body =
                    formCase ? QByteArray("EFormItem{id:field;x:20;y:20;prop:'choice';width:240;rules:[{enum:['Option']"
                                          ",message:'required',trigger:['change','blur']}];") +
                                   controlQml + "}"
                             : controlQml;
                component.setData(
                    "import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:scene;width:320;height:150;"
                    "property alias control:control;property var events:[];property var secondary:null;property bool "
                    "recordCheckable:" +
                        QByteArray(name.startsWith("checkable-") ? "true;" : "false;") +
                        "property var "
                        "item:" +
                        QByteArray(formCase ? "field;" : "null;") +
                        "function encoded(value){return value===undefined?{undefined:true}:value}"
                        "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(" +
                        QByteArray(dark ? "true" : "false") + ");" + body +
                        "Connections{target:control;ignoreUnknownSignals:true;"
                        "function onValueChanged(){scene.events.push(['value',scene.encoded(control.value)])}"
                        "function onModelValueChanged(){scene.events.push(['model',scene.encoded(control.modelValue)])}"
                        "function onChanged(value){scene.events.push(['changed',scene.encoded(value)])}"
                        "function onCheckedChanged(){scene.events.push(['checked',control.checked])}"
                        "function "
                        "onCheckableChanged(){if(scene.recordCheckable)scene.events.push(['checkable',control."
                        "checkable])}"
                        "function onPressed(){scene.events.push(['pressed'])}"
                        "function onCanceled(){scene.events.push(['canceled'])}"
                        "function onReleased(){scene.events.push(['released'])}"
                        "function onClicked(){scene.events.push(['clicked',control.checked])}}}",
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(320, 150);
                const auto evaluate = [&](const QString &script)
                {
                    QQmlExpression expression(qmlContext(root), root, script);
                    const auto result = expression.evaluate();
                    if (expression.hasError())
                        qFatal("%s", qPrintable(expression.error().toString()));
                    return valueOf(result);
                };
                QWidget owner;
                owner.setFocusPolicy(Qt::StrongFocus);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                owner.resize(320, 150);
                EUI::ERadioGroup *choices = group ? new EUI::ERadioGroup(&owner) : nullptr;
                EUI::ERadio *radio        = kind == "ERadio" ? new EUI::ERadio("Option", &owner) : nullptr;
                EUI::ERadioButton *button = kind == "ERadioButton" ? new EUI::ERadioButton(&owner) : nullptr;
                if (button)
                    button->setText("Option");
                QWidget *widget           = group   ? static_cast<QWidget *>(choices)
                                            : radio ? static_cast<QWidget *>(radio)
                                                    : button;
                QAbstractButton *abstract = radio ? static_cast<QAbstractButton *>(radio) : button;
                if (name == "initial-checked")
                {
                    if (radio)
                        radio->setChecked(true);
                    if (button)
                        button->setChecked(true);
                }
                if (choices)
                    choices->setOptions({"A", "B", "C"});
                EUI::EFormItem *field = nullptr;
                if (formCase)
                {
                    field = new EUI::EFormItem(&owner);
                    field->setGeometry(20, 20, 240, 100);
                    field->setField("choice", QString(), widget);
                    field->setRules({QVariantMap{{"enum", QVariantList{"Option"}},
                                                 {"message", "required"},
                                                 {"trigger", QStringList{"change", "blur"}}}});
                }
                widget->setGeometry(QRect(QPoint(20, 20), widget->sizeHint()));
                if (referenceInput)
                    view.show();
                if (widgetsInput)
                {
                    owner.show();
                    widget->show();
                    owner.setFocus();
                }
                QTest::qWait(10);
                view.resize(320, 150);
                owner.resize(320, 150);
                QApplication::processEvents();
                seekAnimations(jobs, widget, 300);
                jobs.clear();
                evaluate("events=[]");
                if (choices)
                {
                    QObject::connect(choices,
                                     &EUI::ERadioGroup::valueChanged,
                                     &owner,
                                     [&](const QVariant &value) {
                                         events.append(QJsonArray{"value", jsonValue(value)});
                                     });
                    QObject::connect(choices,
                                     &EUI::ERadioGroup::changed,
                                     &owner,
                                     [&](const auto &value) {
                                         events.append(QJsonArray{"changed", jsonValue(value)});
                                     });
                }
                else
                {
                    auto *observer = new ValueObserver;
                    observer->setParent(&owner);
                    observer->target = widget;
                    observer->events = &events;
                    for (const auto &name : {"value", "modelValue"})
                    {
                        const int property = widget->metaObject()->indexOfProperty(name);
                        if (property < 0)
                            continue;
                        const auto notify = widget->metaObject()->property(property).notifySignal();
                        if (notify.isValid())
                            QObject::connect(widget,
                                             notify,
                                             observer,
                                             observer->metaObject()->method(observer->metaObject()->indexOfSlot(
                                                 QString(name == QString("value") ? "recordValue()" : "recordModel()")
                                                     .toUtf8()
                                                     .constData())));
                    }
                    if (name.startsWith("checkable-"))
                    {
                        const auto property =
                            widget->metaObject()->property(widget->metaObject()->indexOfProperty("checkable"));
                        if (property.hasNotifySignal())
                            QObject::connect(widget,
                                             property.notifySignal(),
                                             observer,
                                             observer->metaObject()->method(
                                                 observer->metaObject()->indexOfSlot("recordCheckable()")));
                    }
                    const auto changed = [&](const QVariant &value) {
                        events.append(QJsonArray{"changed", jsonValue(value)});
                    };
                    if (radio)
                        QObject::connect(radio, &EUI::ERadio::changed, &owner, changed);
                    else
                        QObject::connect(button, &EUI::ERadioButton::changed, &owner, changed);
                    const int canceled = widget->metaObject()->indexOfSignal("canceled()");
                    if (canceled >= 0)
                        QObject::connect(
                            widget,
                            widget->metaObject()->method(canceled),
                            observer,
                            observer->metaObject()->method(observer->metaObject()->indexOfSlot("recordCanceled()")));
                    QObject::connect(abstract,
                                     &QAbstractButton::toggled,
                                     &owner,
                                     [&](bool checked) {
                                         events.append(QJsonArray{"checked", checked});
                                     });
                    QObject::connect(
                        abstract, &QAbstractButton::pressed, &owner, [&] { events.append(QJsonArray{"pressed"}); });
                    QObject::connect(
                        abstract, &QAbstractButton::released, &owner, [&] { events.append(QJsonArray{"released"}); });
                    QObject::connect(abstract,
                                     &QAbstractButton::clicked,
                                     &owner,
                                     [&](bool checked) {
                                         events.append(QJsonArray{"clicked", checked});
                                     });
                }
                const auto setKey = [&](const QVariant &value, const QString &expression)
                {
                    if (radio)
                        radio->setValue(value);
                    if (button)
                        button->setValue(value);
                    evaluate("control.value=" + expression);
                };
                const auto setLabel = [&](const QVariant &value, const QString &expression)
                {
                    if (radio)
                        radio->setLabel(value);
                    if (button)
                        button->setLabel(value);
                    evaluate("control.label=" + expression);
                };
                const auto setModelValue = [&](const QVariant &value, const QString &expression)
                {
                    if (radio)
                        radio->setModelValue(value);
                    if (button)
                        button->setModelValue(value);
                    if (choices)
                        choices->setSelectedValue(value);
                    evaluate(QString("control.") + (group ? "value=" : "modelValue=") + expression);
                };
                const auto setChecked = [&](bool checked)
                {
                    jobs.clear();
                    if (radio)
                        radio->setChecked(checked);
                    if (button)
                        button->setChecked(checked);
                    evaluate(QString("control.checked=") + (checked ? "true" : "false"));
                };
                const auto setCheckable = [&](bool checkable)
                {
                    if (radio)
                        radio->setCheckable(checkable);
                    if (button)
                        button->setCheckable(checkable);
                    evaluate(QString("control.checkable=") + (checkable ? "true" : "false"));
                };
                const auto setSize = [&](int size)
                {
                    if (choices)
                        choices->setSize(EUI::ESize(size));
                    if (radio)
                        radio->setSize(EUI::ESize(size));
                    if (button)
                        button->setSize(EUI::ESize(size));
                    evaluate("control.size=" + QString::number(size));
                };
                const auto setModel = [&](const QVariantList &value, const QString &expression)
                {
                    choices->setModel(value);
                    evaluate("control.options=" + expression);
                };
                QVariant quickResult;
                QVariant widgetResult;
                bool writesAccepted = true;
                if (name == "api-write")
                {
                    const QVariantMap properties = group ? QVariantMap{{"size", 2},
                                                                       {"buttonStyle", true},
                                                                       {"validateEvent", false},
                                                                       {"options", QVariantList{"D", "E"}},
                                                                       {"value", "E"}}
                                                         : QVariantMap{{"size", 2},
                                                                       {"styleType", 4},
                                                                       {"color", QColor("#a33f91")},
                                                                       {"validateEvent", false},
                                                                       {"label", "label"},
                                                                       {"value", 7},
                                                                       {"modelValue", 7}};
                    for (auto entry = properties.begin(); entry != properties.end(); ++entry)
                        writesAccepted =
                            widget->setProperty(entry.key().toUtf8().constData(), entry.value()) && writesAccepted;
                    evaluate(group ? "control.size=2;control.buttonStyle=true;control.validateEvent=false;control."
                                     "options=['D','E'];control.value='E'"
                                   : "control.size=2;control.styleType=4;control.color='#a33f91';control.validateEvent="
                                     "false;control.label='label';control.value=7;control.modelValue=7");
                    if (radio)
                    {
                        writesAccepted = radio->setProperty("optSize", 24) &&
                                         radio->setProperty("borderVisible", false) && writesAccepted;
                        evaluate("control.optSize=24;control.borderVisible=false");
                    }
                    if (button)
                    {
                        writesAccepted =
                            button->setProperty("radius", 6) && button->setProperty("borderWidth", 2) && writesAccepted;
                        evaluate("control.radius=6;control.borderWidth=2");
                    }
                }
                if (formCase)
                {
                    const auto enableValidation = [&](bool enabled)
                    {
                        widget->setProperty("validateEvent", enabled);
                        evaluate(QString("control.validateEvent=") + (enabled ? "true" : "false"));
                    };
                    setModelValue("Option", "'Option'");
                    QTest::qWait(20);
                    field->clearValidation();
                    evaluate("item.clearValidation()");
                    enableValidation(name == "validate-enabled-change" || name == "validate-queued-disable");
                    setModelValue("invalid", "'invalid'");
                    if (name.endsWith("blur"))
                    {
                        QTest::qWait(20);
                        field->clearValidation();
                        evaluate("item.clearValidation()");
                        enableValidation(name == "validate-enabled-blur");
                        if (referenceInput)
                        {
                            view.requestActivate();
                            evaluate("control.forceActiveFocus()");
                            QTest::qWait(10);
                            evaluate("scene.forceActiveFocus()");
                        }
                        if (widgetsInput)
                        {
                            owner.activateWindow();
                            widget->setFocus();
                            QTest::qWait(10);
                            owner.setFocus();
                        }
                    }
                    else if (name == "validate-disabled-submit")
                    {
                        field->validate();
                        evaluate("item.validate('submit')");
                    }
                    if (name == "validate-queued-disable")
                        enableValidation(false);
                    if (name == "validate-reenable")
                    {
                        QTest::qWait(20);
                        enableValidation(true);
                        setModelValue("Option", "'Option'");
                    }
                    QTest::qWait(30);
                }
                else if (!group)
                {
                    if (name == "disabled-model")
                    {
                        widget->setEnabled(false);
                        evaluate("control.enabled=false");
                    }
                    if (name == "nonexclusive-click-twice")
                    {
                        abstract->setAutoExclusive(false);
                        evaluate("control.autoExclusive=false");
                    }
                    if (name.startsWith("key-"))
                    {
                        const QVariant key       = name == "key-number"      ? QVariant(1)
                                                   : name == "key-string"    ? QVariant("1")
                                                   : name == "key-bool"      ? QVariant(true)
                                                   : name == "key-null"      ? QVariant::fromValue(nullptr)
                                                   : name == "key-undefined" ? QVariant()
                                                                             : QVariant("A");
                        const QString expression = name == "key-number"      ? "1"
                                                   : name == "key-string"    ? "'1'"
                                                   : name == "key-bool"      ? "true"
                                                   : name == "key-null"      ? "null"
                                                   : name == "key-undefined" ? "undefined"
                                                                             : "'A'";
                        setKey(key, expression);
                    }
                    if (name == "label" || name == "label-with-key" || name == "label-change-selected")
                        setLabel("Label", "'Label'");
                    if (name == "label-null" || name == "label-undefined")
                        setLabel(name == "label-null" ? QVariant::fromValue(nullptr) : QVariant(),
                                 name == "label-null" ? "null" : "undefined");
                    if (name == "label-with-key")
                        setKey(1, "1");
                    if (name == "effective-key-match" || name == "effective-label-match")
                    {
                        setModelValue("Pending", "'Pending'");
                        if (name == "effective-key-match")
                            setKey("Pending", "'Pending'");
                        else
                            setLabel("Pending", "'Pending'");
                    }
                    if (name == "value-repeat")
                    {
                        setKey(1, "1");
                        setKey(1, "1");
                    }
                    if (name.startsWith("model-") || name == "disabled-model")
                    {
                        const QVariant value =
                            name == "model-number" || name == "model-string-number" || name == "model-bool-number"
                                ? QVariant(1)
                            : name == "model-null"      ? QVariant::fromValue(nullptr)
                            : name == "model-undefined" ? QVariant()
                            : name == "model-unmatched" ? QVariant("unknown")
                                                        : QVariant("Option");
                        const QString expression =
                            name == "model-number" || name == "model-string-number" || name == "model-bool-number" ? "1"
                            : name == "model-null"      ? "null"
                            : name == "model-undefined" ? "undefined"
                            : name == "model-unmatched" ? "'unknown'"
                                                        : "'Option'";
                        if (name == "model-number" || name == "model-string-number" || name == "model-bool-number" ||
                            name == "model-null")
                            setKey(name == "model-string-number" ? QVariant("1")
                                   : name == "model-bool-number" ? QVariant(true)
                                                                 : value,
                                   name == "model-string-number" ? "'1'"
                                   : name == "model-bool-number" ? "true"
                                                                 : expression);
                        setModelValue(value, expression);
                        if (name == "model-repeat")
                            setModelValue(value, expression);
                        if (name == "model-clear")
                            setModelValue(QVariant(), "undefined");
                    }
                    if (name == "checked" || name == "unchecked" || name == "toggle-checked" || name == "checked" ||
                        name == "key-change-selected" || name == "label-change-selected" || name == "text-change" ||
                        name == "disabled-checked" || name == "exclusive-uncheck")
                        setChecked(true);
                    if (name == "unchecked" || name == "exclusive-uncheck")
                        setChecked(false);
                    if (name == "key-change-selected")
                        setKey("Replacement", "'Replacement'");
                    if (name == "label-change-selected")
                        setLabel("Replacement", "'Replacement'");
                    if (name == "text-change")
                    {
                        if (radio)
                            radio->setText("Replacement");
                        else
                            button->setText("Replacement");
                        evaluate("control.text='Replacement'");
                    }
                    if (name == "toggle" || name == "toggle-checked")
                    {
                        if (radio)
                            radio->toggle();
                        if (button)
                            button->toggle();
                        evaluate("control.toggle()");
                    }
                    if (name == "not-checkable" || name == "not-checkable-checked")
                    {
                        setCheckable(false);
                        if (name == "not-checkable-checked")
                            setChecked(true);
                    }
                    if (name.startsWith("checkable-"))
                    {
                        if (name.startsWith("checkable-off-selected") || name == "checkable-property-off")
                            setChecked(true);
                        if (name == "checkable-property-off")
                        {
                            widget->setProperty("checkable", false);
                            evaluate("control.checkable=false");
                        }
                        else
                            setCheckable(false);
                        if (name.endsWith("-repeat"))
                            setCheckable(false);
                        if (name.endsWith("-same-checked") || name == "checkable-set-checked")
                            setChecked(true);
                        if (name.endsWith("-clear") || name.endsWith("-recheck"))
                            setChecked(false);
                        if (name.endsWith("-recheck"))
                            setChecked(true);
                        if (name.endsWith("-toggle"))
                        {
                            if (radio)
                                radio->toggle();
                            if (button)
                                button->toggle();
                            evaluate("control.toggle()");
                        }
                        if (name == "checkable-set-model")
                            setModelValue("Option", "'Option'");
                        if (name == "checkable-enable")
                            setCheckable(true);
                        if (name == "checkable-property-on")
                        {
                            widget->setProperty("checkable", true);
                            evaluate("control.checkable=true");
                        }
                    }
                    if (name.startsWith("exclusive-") && name != "exclusive-uncheck")
                    {
                        auto *second = button ? static_cast<QAbstractButton *>(new EUI::ERadioButton(&owner))
                                              : static_cast<QAbstractButton *>(new EUI::ERadio("Second", &owner));
                        second->setText("Second");
                        second->setGeometry(20, 70, 120, 32);
                        second->show();
                        evaluate("secondary=Qt.createQmlObject('import EUI 1.0;" + kind +
                                 "{x:20;y:70;width:120;text:\"Second\"}',scene);secondary.objectName='second'");
                        setChecked(true);
                        if (name == "exclusive-set")
                        {
                            second->setChecked(true);
                            evaluate("secondary.checked=true");
                        }
                        else if (name == "exclusive-uncheck-peer")
                            setChecked(false);
                        else
                        {
                            if (referenceInput)
                                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(70, 85));
                            if (widgetsInput)
                                QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(70, 85));
                        }
                        widgetResult = second->isChecked();
                        quickResult  = evaluate("secondary.checked");
                    }
                }
                else
                {
                    if (name.startsWith("typed-"))
                        setModel({1, "1", true}, "[1,'1',true]");
                    if (name == "null-options" || name == "api-null-options")
                        setModel({QVariant(), "A", QVariant::fromValue(nullptr), "B"}, "[undefined,'A',null,'B']");
                    if (name == "api-empty-options")
                        setModel({}, "[]");
                    if (name == "mapped-options" || name == "fallback-props" || name == "api-mapped-options")
                    {
                        choices->setProps(name == "fallback-props"
                                              ? QVariantMap{{"value", ""}, {"label", ""}, {"disabled", ""}}
                                              : QVariantMap{{"value", "id"}, {"label", "title"}, {"disabled", "off"}});
                        evaluate(name == "fallback-props" ? "control.props={value:'',label:'',disabled:''}"
                                                          : "control.props={value:'id',label:'title',disabled:'off'}");
                        setModel(name == "fallback-props"
                                     ? QVariantList{QVariantMap{{"value", "A"}, {"label", "Alpha"}}}
                                     : QVariantList{QVariantMap{{"id", "A"}, {"title", "Alpha"}},
                                                    QVariantMap{{"id", "B"}, {"title", "Beta"}, {"off", true}}},
                                 name == "fallback-props" ? "[{value:'A',label:'Alpha'}]"
                                                          : "[{id:'A',title:'Alpha'},{id:'B',title:'Beta',off:true}]");
                    }
                    if (name == "disabled-option" || name == "disabled-first-duplicate")
                        setModel({QVariantMap{{"value", "A"}, {"label", "A"}, {"disabled", true}},
                                  name == "disabled-first-duplicate" ? "A" : "B"},
                                 name == "disabled-first-duplicate" ? "[{value:'A',label:'A',disabled:true},'A']"
                                                                    : "[{value:'A',label:'A',disabled:true},'B']");
                    if (name == "duplicate-value")
                        setModel({"A", "A", "B"}, "['A','A','B']");
                    if (name == "set-value" || name == "set-same-value" || name == "selected" ||
                        name == "buttons-selected" || name == "duplicate-value")
                        setModelValue("A", "'A'");
                    if (name == "set-same-value")
                        setModelValue("A", "'A'");
                    if (name == "unknown-value")
                        setModelValue("other", "'other'");
                    if (name == "null-value")
                        setModelValue(QVariant::fromValue(nullptr), "null");
                    if (name == "undefined-value")
                        setModelValue(QVariant(), "undefined");
                    if (name == "typed-values")
                        setModelValue(1, "1");
                    if (name == "typed-string")
                        setModelValue("1", "'1'");
                    if (name == "buttons" || name == "button-click" || name == "buttons-selected" ||
                        name.startsWith("buttons-"))
                    {
                        choices->setButtonStyle(true);
                        evaluate("control.buttonStyle=true");
                    }
                    if (name == "size-change")
                        setSize(0);
                    if (name == "disabled-group")
                    {
                        choices->setEnabled(false);
                        evaluate("control.enabled=false");
                    }
                    if (name.startsWith("select") || name == "disabled-option" || name == "disabled-first-duplicate" ||
                        name == "disabled-group")
                    {
                        const QString key = name == "select-unknown" ? "unknown" : "A";
                        widgetResult      = choices->select(key);
                        quickResult       = evaluate("control.select('" + key + "')");
                        if (name == "select-repeat")
                        {
                            widgetResult = choices->select(key);
                            quickResult  = evaluate("control.select('" + key + "')");
                        }
                    }
                    if (name == "replace-model")
                        setModel({"D", "E"}, "['D','E']");
                    if (name == "clear-model")
                        setModel({}, "[]");
                }
                if (name.startsWith("disabled") && name != "disabled-option" && name != "disabled-first-duplicate")
                {
                    widget->setEnabled(false);
                    evaluate("control.enabled=false");
                }
                if (appearance)
                {
                    if (name == "small" || name == "large")
                        setSize(name == "small" ? 0 : 2);
                    if (!group)
                    {
                        if (name == "no-border")
                        {
                            radio->setBorderVisible(false);
                            evaluate("control.borderVisible=false");
                        }
                        const QStringList styles{"default", "primary", "success", "info", "warning", "danger"};
                        const int style = styles.indexOf(name);
                        if (style > 0)
                        {
                            if (radio)
                                radio->setStyleType(EUI::EStyle(style));
                            if (button)
                                button->setStyleType(EUI::EStyle(style));
                            evaluate("control.styleType=" + QString::number(style));
                            setChecked(true);
                        }
                        if (name == "custom-color")
                        {
                            if (radio)
                                radio->setColor(QColor("#a33f91"));
                            if (button)
                                button->setColor(QColor("#a33f91"));
                            evaluate("control.color='#a33f91'");
                            setChecked(true);
                        }
                        if (name.startsWith("indicator-"))
                        {
                            radio->setIndicatorSize(name == "indicator-zero" ? 0 : 24);
                            evaluate(name == "indicator-zero" ? "control.optSize=0" : "control.optSize=24");
                        }
                        if (name.startsWith("radius-"))
                        {
                            button->setRadius(name == "radius-zero" ? 0 : 9);
                            evaluate(name == "radius-zero" ? "control.radius=0" : "control.radius=9");
                        }
                        if (name.startsWith("border-"))
                        {
                            button->setBorderWidth(name == "border-zero" ? 0 : 3);
                            evaluate(name == "border-zero" ? "control.borderWidth=0" : "control.borderWidth=3");
                        }
                        if (name == "empty" || name == "chinese" || name == "rich" || name == "newlines" ||
                            name == "long")
                        {
                            const QString text = name == "empty"     ? ""
                                                 : name == "chinese" ? QString::fromUtf8("閫夋嫨閫夐」")
                                                 : name == "rich"    ? "<b>A</b> &amp; <i>B</i>"
                                                 : name == "newlines"
                                                     ? "Line one\nLine two"
                                                     : "A long option with overflow beyond the natural control width";
                            if (radio)
                                radio->setText(text);
                            else
                                button->setText(text);
                            evaluate("control.text=" +
                                     QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact))
                                         .mid(1)
                                         .chopped(1));
                        }
                        if (name == "font")
                        {
                            auto font = widget->font();
                            font.setFamily("Consolas");
                            font.setPixelSize(20);
                            font.setItalic(true);
                            widget->setFont(font);
                            evaluate(
                                "control.font.family='Consolas';control.font.pixelSize=20;control.font.italic=true");
                        }
                        if (name == "rtl")
                        {
                            widget->setLayoutDirection(Qt::RightToLeft);
                            evaluate("control.LayoutMirroring.enabled=true");
                        }
                    }
                    else if (name == "long")
                        setModel({"Long option A", "Long option B", "Long option C"},
                                 "['Long option A','Long option B','Long option C']");
                    widget->resize(name == "narrow" ? 60
                                   : group          ? 270
                                                    : 160,
                                   name == "short" ? 12 : qMax(widget->sizeHint().height(), group ? 70 : 0));
                    evaluate("control.width=" + QString::number(widget->width()) +
                             ";control.height=" + QString::number(widget->height()));
                }
                else
                {
                    widget->resize(widget->sizeHint());
                    evaluate("control.width=control.implicitWidth;control.height=control.implicitHeight");
                }
                QApplication::processEvents();
                if (name.contains("click") && !name.startsWith("exclusive-") || name == "press-cancel" ||
                    name == "space" || name.endsWith("-space") || name == "return" || name == "not-checkable")
                {
                    const auto action = [&](QWindow *window, bool quick)
                    {
                        QPoint point =
                            quick ? evaluate("control.mapToItem(scene,control.width/2,control.height/2)").toPoint()
                                  : widget->mapTo(&owner, widget->rect().center());
                        if (group)
                        {
                            if (quick)
                                point = evaluate(
                                            "(function(){var c=control.contentItem.children;for(var "
                                            "i=0;i<c.length;i++)if(c[i].item)return "
                                            "c[i].mapToItem(scene,c[i].width/2,c[i].height/2);return Qt.point(0,0)})()")
                                            .toPoint();
                            else if (!choices->optionButtons().isEmpty())
                                point = choices->optionButtons().first()->mapTo(
                                    &owner, choices->optionButtons().first()->rect().center());
                        }
                        if (name == "space" || name.endsWith("-space") || name == "return")
                        {
                            if (quick)
                            {
                                view.requestActivate();
                                evaluate("control.forceActiveFocus()");
                            }
                            else
                            {
                                owner.activateWindow();
                                widget->setFocus();
                            }
                            QTest::keyClick(
                                window, name == "space" || name.endsWith("-space") ? Qt::Key_Space : Qt::Key_Return);
                        }
                        else if (name == "press-cancel")
                        {
                            QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, point);
                            QTest::mouseMove(window, QPoint(310, 140));
                            QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, QPoint(310, 140));
                        }
                        else
                        {
                            if (name == "click-label")
                                point.setX(widget->x() + widget->width() - 16);
                            if (name == "click-edge")
                                point.setX(widget->x() + widget->width() - 1);
                            for (int index = 0; index < (name.endsWith("click-twice") ? 2 : 1); ++index)
                                QTest::mouseClick(window,
                                                  name == "right-click" ? Qt::RightButton : Qt::LeftButton,
                                                  Qt::NoModifier,
                                                  point);
                        }
                    };
                    if (referenceInput)
                        action(&view, true);
                    if (widgetsInput)
                        action(owner.windowHandle(), false);
                }
                if (appearance && (name == "hover" || name == "pressed" || name == "focus"))
                {
                    view.requestActivate();
                    evaluate("control.forceActiveFocus()");
                    owner.activateWindow();
                    widget->setFocus();
                    if (name != "focus")
                    {
                        QTest::mouseMove(&view, QPoint(60, 30));
                        QTest::mouseMove(owner.windowHandle(), QPoint(60, 30));
                        if (name == "pressed")
                        {
                            QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(60, 30));
                            QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(60, 30));
                        }
                    }
                }
                QApplication::processEvents();
                seekAnimations(jobs, widget, 300);
                const auto append = [&](const QString &sample, const QJsonObject &expected, const QJsonObject &actual)
                {
                    const bool matched = separate || expected == actual;
                    failures += !matched;
                    samples.append(QJsonObject{
                        {"case", sample}, {"matched", matched}, {"reference", expected}, {"widgets", actual}});
                };
                if (appearance || animation)
                {
                    const auto takeFrame = [&](const QString &frame)
                    {
                        const auto reference = capture(view).convertToFormat(QImage::Format_ARGB32);
                        const auto widgets   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                        if (reference.size() != widgets.size())
                            qFatal("Image size mismatch");
                        int difference = 0;
                        int maximum    = 0;
                        for (int y = 0; y < widgets.height(); ++y)
                            for (int x = 0; x < widgets.width(); ++x)
                            {
                                const auto a    = widgets.pixelColor(x, y);
                                const auto b    = reference.pixelColor(x, y);
                                const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                                       qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                                maximum         = qMax(maximum, delta);
                                difference += delta > 1;
                            }
                        QString filename = frame;
                        filename.replace('/', '-');
                        reference.save(output.filePath(filename + "-reference.png"));
                        widgets.save(output.filePath(filename + "-widgets.png"));
                        QJsonObject expected{{"difference", 0},
                                             {"hint",
                                              QJsonArray{qRound(evaluate("control.implicitWidth").toDouble()),
                                                         qRound(evaluate("control.implicitHeight").toDouble())}}};
                        QJsonObject actual{
                            {"difference", difference},
                            {"hint", QJsonArray{widget->sizeHint().width(), widget->sizeHint().height()}}};
                        if (animation && radio)
                        {
                            expected.insert("opacity", evaluate("control.indicator.children[0].opacity").toDouble());
                            const auto *mark = radio->findChild<QVariantAnimation *>("radioMarkAnimation");
                            actual.insert("opacity",
                                          mark && mark->currentValue().isValid() ? mark->currentValue().toReal()
                                          : radio->isChecked()                   ? 1.
                                                                                 : 0.);
                        }
                        append(frame, expected, actual);
                        auto row = samples.last().toObject();
                        row.insert("largestRgbaDelta", maximum);
                        row.insert("physicalSize", QJsonArray{reference.width(), reference.height()});
                        row.insert("referenceFont",
                                   QJsonObject{{"family", evaluate("control.font.family").toString()},
                                               {"pixelSize", evaluate("control.font.pixelSize").toInt()},
                                               {"bold", evaluate("control.font.bold").toBool()}});
                        row.insert("widgetsFont",
                                   QJsonObject{{"family", widget->font().family()},
                                               {"pixelSize", widget->font().pixelSize()},
                                               {"bold", widget->font().bold()}});
                        samples.replace(samples.size() - 1, row);
                    };
                    if (!animation)
                        takeFrame(label);
                    else
                    {
                        const bool off = name.endsWith("off");
                        if (group)
                            setModelValue(off ? QVariant("A") : QVariant(), off ? "'A'" : "undefined");
                        else
                            setChecked(off);
                        seekAnimations(jobs, widget, 300);
                        if (group)
                            setModelValue(off ? QVariant() : QVariant("A"), off ? "undefined" : "'A'");
                        else
                            setChecked(!off);
                        jobs.clear();
                        for (int time : {0, 50, 100, 150, 200, 300})
                        {
                            seekAnimations(jobs, widget, name == "interrupt" && time > 100 ? time - 100 : time);
                            if (name == "interrupt" && time == 100)
                            {
                                if (group)
                                    setModelValue(QVariant(), "undefined");
                                else
                                    setChecked(false);
                                jobs.clear();
                                seekAnimations(jobs, widget, 0);
                            }
                            takeFrame(label + "/" + QString::number(time));
                        }
                    }
                }
                else
                {
                    QJsonObject expected;
                    QJsonObject actual;
                    if (formCase)
                    {
                        actual   = {{"state", field->validationState()}, {"message", field->message()}};
                        expected = {{"state", evaluate("item.validationState").toInt()},
                                    {"message", evaluate("item.validationMessage").toString()}};
                    }
                    else if (name == "api" || name.startsWith("api-"))
                    {
                        auto properties = group ? QStringList{"size",
                                                              "props",
                                                              "options",
                                                              "effectiveOptions",
                                                              "buttonStyle",
                                                              "validateEvent",
                                                              "value"}
                                                : QStringList{"label",
                                                              "value",
                                                              "effectiveValue",
                                                              "modelValue",
                                                              "size",
                                                              "styleType",
                                                              "color",
                                                              "validateEvent",
                                                              "checked",
                                                              "checkable"};
                        if (radio)
                            properties.append({"optSize", "borderVisible"});
                        if (button)
                            properties.append({"radius", "borderWidth"});
                        for (const auto &property : properties)
                        {
                            const auto key = property.toUtf8();
                            actual.insert(property, jsonValue(widget->property(key.constData())));
                            expected.insert(property, jsonValue(evaluate("control." + property)));
                            actual.insert(property + "Public",
                                          widget->metaObject()->indexOfProperty(key.constData()) >= 0);
                            expected.insert(property + "Public", true);
                        }
                        if (name == "api-write")
                        {
                            actual.insert("writesAccepted", writesAccepted);
                            expected.insert("writesAccepted", true);
                        }
                    }
                    else if (group)
                    {
                        QJsonArray options;
                        for (auto *choice : choices->optionButtons())
                            options.append(QJsonObject{{"text", choice->text()},
                                                       {"checked", choice->isChecked()},
                                                       {"enabled", choice->isEnabled()}});
                        actual = {
                            {"value", jsonValue(choices->selectedValue())}, {"choices", options}, {"events", events}};
                        expected = QJsonValue::fromVariant(
                                       evaluate("(function(){var result=[];var c=control.contentItem.children;for(var "
                                                "i=0;i<c.length;i++)if(c[i].item)result.push({text:c[i].item.text,"
                                                "checked:c[i].item.checked,enabled:c[i].item.enabled});return "
                                                "{value:encoded(control.value),choices:result,events:events}})()"))
                                       .toObject();
                    }
                    else
                    {
                        actual   = {{"effectiveValue", jsonValue(radio ? radio->value() : button->value())},
                                  {"modelValue", jsonValue(radio ? radio->modelValue() : button->modelValue())},
                                  {"checked", abstract->isChecked()},
                                  {"events", events}};
                        expected = QJsonValue::fromVariant(
                                       evaluate("({effectiveValue:encoded(control.effectiveValue),modelValue:encoded("
                                                "control.modelValue),checked:control.checked,events:events})"))
                                       .toObject();
                    }
                    if (name.startsWith("checkable-"))
                    {
                        actual.insert("checkable", widget->property("checkable").toBool());
                        expected.insert("checkable", evaluate("control.checkable").toBool());
                    }
                    if (quickResult.isValid())
                    {
                        expected.insert("result", jsonValue(quickResult));
                        actual.insert("result", jsonValue(widgetResult));
                    }
                    append(label, expected, actual);
                }
            }
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples},
                                           {"fontDpi", qEnvironmentVariable("QT_FONT_DPI")},
                                           {"fontDir", qEnvironmentVariable("QT_QPA_FONTDIR")},
                                           {"devicePixelRatio", app.devicePixelRatio()}})
                     .toJson());
    return failures ? 1 : 0;
}

#include "main.moc"
