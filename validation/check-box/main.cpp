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

#include "ECheckBox.h"
#include "EFormItem.h"
#include "style/ETheme.h"
#include "ECheckBoxGroup.h"
#include "ECheckBoxButton.h"

void seekAnimations(QList<QAbstractAnimationJob *> &jobs, QWidget *widgets, int time)
{
    if (jobs.isEmpty())
    {
        auto *timer = QQmlAnimationTimer::instance();
        jobs = timer->animations + timer->animationsToStart;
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
    EUI::ETheme::instance()->apply();
    if (argc < 4)
        qFatal("check_box_parity imports output mode");
    const QString mode = QString::fromLocal8Bit(argv[3]);
    const bool appearance = mode == "appearance";
    const bool animation = mode == "animation";
    const bool separate = mode.startsWith("behavior-");
    const bool referenceInput = mode != "behavior-widgets";
    const bool widgetsInput = mode != "behavior-reference";
    const auto filter = qEnvironmentVariable("CHECK_BOX_CASES").split(',');
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList kinds{"ECheckBox", "ECheckBoxButton", "ECheckBoxGroup"};
    const QStringList buttonBehavior{"default", "api", "api-write", "value-true", "value-false", "value-number", "value-string",
                                     "value-null", "value-undefined", "value-unmatched", "value-repeat",
                                     "true-value-checked", "true-value-unchecked", "false-value-checked",
                                     "false-value-unchecked", "typed-values", "same-values", "checked", "unchecked",
                                     "toggle", "click", "click-twice", "click-label", "click-edge", "right-click",
                                     "press-cancel", "space", "return", "disabled-click", "disabled-value",
                                     "not-checkable", "partial", "partial-to-checked", "tristate-cycle", "next-custom",
                                     "next-throw", "next-throw-checked", "next-negative", "next-large",
                                     "validate-enabled-change", "validate-disabled-change", "validate-enabled-blur",
                                     "validate-disabled-blur", "validate-disabled-submit", "validate-queued-disable",
                                     "validate-reenable"};
    const QStringList groupBehavior{"default", "api", "api-write", "set-value", "set-same-value", "unknown-value", "duplicate-value",
                                    "typed-values", "null-options", "mapped-options", "disabled-option",
                                    "disabled-group", "toggle-add", "toggle-remove", "toggle-selected",
                                    "toggle-unselected", "toggle-unknown", "max", "min", "negative-min",
                                    "negative-max", "click", "click-twice", "click-max", "click-min",
                                    "replace-model", "clear-model", "buttons", "button-click", "size-change",
                                    "validate-enabled-change", "validate-disabled-change", "validate-enabled-blur",
                                    "validate-disabled-blur", "validate-disabled-submit", "validate-queued-disable",
                                    "validate-reenable"};
    const QStringList buttonAppearance{"default", "checked", "partial", "small", "large", "no-border",
                                       "primary", "success", "info", "warning", "danger", "custom-color",
                                       "indicator-zero", "indicator-large", "radius-zero", "radius-large",
                                       "empty", "chinese", "rich", "newlines", "long", "font", "rtl", "narrow",
                                       "short", "disabled", "disabled-checked", "disabled-partial", "hover",
                                       "pressed", "focus", "state-negative", "state-large"};
    const QStringList groupAppearance{"default", "selected", "buttons", "buttons-selected", "small", "large",
                                      "disabled", "disabled-option", "mapped-options", "typed-values", "duplicate-value",
                                      "null-options", "long", "narrow", "clear-model", "size-change"};
    for (const auto &kind : kinds)
        for (bool dark : (appearance || animation ? QList<bool>{false, true} : QList<bool>{false}))
        {
            const bool group = kind == "ECheckBoxGroup";
            const auto cases = animation ? QStringList{"on", "off", "partial", "interrupt", "negative", "large"}
                               : appearance ? (group ? groupAppearance : buttonAppearance)
                                            : (group ? groupBehavior : buttonBehavior);
            if (animation && kind != "ECheckBox")
                continue;
            for (const auto &name : cases)
            {
                const bool formCase = name.startsWith("validate-");
                const QString label = kind + "/" + (appearance || animation ? (dark ? "dark-" : "light-") : "") + name;
                if (!filter.first().isEmpty() && !filter.contains(name) && !filter.contains(kind + "/" + name))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QJsonArray events;
                QList<QAbstractAnimationJob *> jobs;
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                const QByteArray controlQml = kind.toUtf8() + "{id:control;objectName:'reference';" +
                                               QByteArray(formCase ? "" : "x:20;y:20;") +
                                               QByteArray(group ? "options:['A','B','C'];" : "text:'Option';") + "}";
                const QByteArray body = formCase
                                            ? QByteArray("EFormItem{id:field;x:20;y:20;prop:'choice';width:240;rules:[{") +
                                                  (group ? "type:'array',min:1," : "enum:[true],") +
                                                  "message:'required',trigger:['change','blur']}];" + controlQml + "}"
                                            : controlQml;
                component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:scene;width:320;height:150;"
                                  "property alias control:control;property var events:[];"
                                  "property var item:" + QByteArray(formCase ? "field;" : "null;") +
                                  "function encoded(value){return value===undefined?{undefined:true}:value}"
                                  "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(" +
                                      QByteArray(dark ? "true" : "false") + ");" + body +
                                      "Connections{target:control;ignoreUnknownSignals:true;"
                                      "function onValueChanged(){scene.events.push(['value',scene.encoded(control.value)])}"
                                      "function onChanged(value){scene.events.push(['changed',scene.encoded(value)])}"
                                      "function onCheckedChanged(){scene.events.push(['checked',control.checked])}"
                                      "function onCheckStateChanged(){scene.events.push(['state',control.checkState])}"
                                      "function onPressed(){scene.events.push(['pressed'])}"
                                      "function onCanceled(){scene.events.push(['canceled'])}"
                                      "function onReleased(){scene.events.push(['released'])}"
                                      "function onClicked(){scene.events.push(['clicked',control.checked])}}}", QUrl());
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
                    {
                        fprintf(stderr, "%s\n", qPrintable(expression.error().toString()));
                        qFatal("%s", qPrintable(expression.error().toString()));
                    }
                    return valueOf(result);
                };
                QWidget owner;
                owner.setFocusPolicy(Qt::StrongFocus);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                owner.resize(320, 150);
                EUI::ECheckBoxGroup *choices = group ? new EUI::ECheckBoxGroup(&owner) : nullptr;
                EUI::ECheckBox *check = kind == "ECheckBox" ? new EUI::ECheckBox("Option", &owner) : nullptr;
                EUI::ECheckBoxButton *button = kind == "ECheckBoxButton" ? new EUI::ECheckBoxButton(&owner) : nullptr;
                if (button)
                    button->setText("Option");
                QWidget *widget = group ? static_cast<QWidget *>(choices)
                                  : check ? static_cast<QWidget *>(check) : button;
                QAbstractButton *abstract = check ? static_cast<QAbstractButton *>(check) : button;
                if (choices)
                    choices->setOptions({"A", "B", "C"});
                EUI::EFormItem *field = nullptr;
                if (formCase)
                {
                    field = new EUI::EFormItem(&owner);
                    field->setGeometry(20, 20, 240, 100);
                    field->setField("choice", QString(), widget);
                    field->setRules({group ? QVariantMap{{"type", "array"}, {"min", 1}, {"message", "required"},
                                                          {"trigger", QStringList{"change", "blur"}}}
                                           : QVariantMap{{"enum", QVariantList{true}}, {"message", "required"},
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
                if (group)
                {
                    QObject::connect(choices, &EUI::ECheckBoxGroup::valueChanged, &owner,
                                     [&](const QVariantList &value){events.append(QJsonArray{"value", jsonValue(value)});});
                    QObject::connect(choices, &EUI::ECheckBoxGroup::changed, &owner,
                                     [&](const QVariantList &value){events.append(QJsonArray{"changed", jsonValue(value)});});
                }
                else
                {
                    if (check)
                    {
                        QObject::connect(check, &EUI::ECheckBox::valueChanged, &owner,
                                         [&](const QVariant &value){events.append(QJsonArray{"value", jsonValue(value)});});
                        QObject::connect(check, &QCheckBox::stateChanged, &owner,
                                         [&](int value){events.append(QJsonArray{"state", value});});
                        QObject::connect(check, &EUI::ECheckBox::canceled, &owner,
                                         [&]{events.append(QJsonArray{"canceled"});});
                    }
                    if (button)
                    {
                        QObject::connect(button, &EUI::ECheckBoxButton::valueChanged, &owner,
                                         [&](const QVariant &value){events.append(QJsonArray{"value", jsonValue(value)});});
                        QObject::connect(button, &EUI::ECheckBoxButton::stateChanged, &owner,
                                         [&](int value){events.append(QJsonArray{"state", value});});
                        QObject::connect(button, &EUI::ECheckBoxButton::canceled, &owner,
                                         [&]{events.append(QJsonArray{"canceled"});});
                    }
                    QObject::connect(abstract, &QAbstractButton::toggled, &owner,
                                     [&](bool checked){events.append(QJsonArray{"checked", checked});});
                    QObject::connect(abstract, &QAbstractButton::pressed, &owner,
                                     [&]{events.append(QJsonArray{"pressed"});});
                    QObject::connect(abstract, &QAbstractButton::released, &owner,
                                     [&]{events.append(QJsonArray{"released"});});
                    QObject::connect(abstract, &QAbstractButton::clicked, &owner,
                                     [&](bool checked){events.append(QJsonArray{"clicked", checked});});
                }
                const auto setValue = [&](const QVariant &value, const QString &expression)
                {
                    if (check)
                        check->setValue(value);
                    if (button)
                        button->setValue(value);
                    evaluate("control.value=" + expression);
                };
                const auto setChecked = [&](bool checked)
                {
                    jobs.clear();
                    if (check)
                        check->setChecked(checked);
                    if (button)
                        button->setChecked(checked);
                    evaluate(QString("control.checked=") + (checked ? "true" : "false"));
                };
                const auto setState = [&](int state)
                {
                    jobs.clear();
                    if (check)
                        check->setCheckState(Qt::CheckState(state));
                    if (button)
                        button->setCheckState(Qt::CheckState(state));
                    evaluate("control.checkState=" + QString::number(state));
                };
                const auto setSize = [&](int size)
                {
                    if (choices)
                        choices->setSize(EUI::ESize(size));
                    if (check)
                        check->setSize(EUI::ESize(size));
                    if (button)
                        button->setSize(EUI::ESize(size));
                    evaluate("control.size=" + QString::number(size));
                };
                const auto setModel = [&](const QVariantList &value, const QString &expression)
                {
                    choices->setModel(value);
                    evaluate("control.options=" + expression);
                };
                const auto setSelected = [&](const QVariantList &value, const QString &expression)
                {
                    choices->setSelectedValues(value);
                    evaluate("control.value=" + expression);
                };
                QVariant quickResult;
                QVariant widgetResult;
                bool writesAccepted = true;
                if (name == "api-write")
                {
                    QVariantMap properties = group
                                                       ? QVariantMap{{"size", 2}, {"min", -3}, {"max", -2},
                                                                     {"validateEvent", false}, {"options", QVariantList{"D", "E"}},
                                                                     {"value", QVariantList{"E"}}}
                                                       : QVariantMap{{"size", 2}, {"styleType", 4}, {"optSize", 24},
                                                                     {"optRadius", 9}, {"borderVisible", false},
                                                                     {"validateEvent", false}, {"trueValue", "yes"},
                                                                     {"falseValue", "no"}, {"value", "yes"}};
                    if (!group)
                        properties.insert("tristate", true);
                    if (button)
                    {
                        properties.insert("radius", 6);
                        properties.insert("borderWidth", 2);
                    }
                    for (auto entry = properties.begin(); entry != properties.end(); ++entry)
                        writesAccepted = widget->setProperty(entry.key().toUtf8().constData(), entry.value()) && writesAccepted;
                    evaluate(group ? "control.size=2;control.min=-3;control.max=-2;control.validateEvent=false;control.options=['D','E'];control.value=['E']"
                                   : "control.size=2;control.styleType=4;control.optSize=24;control.optRadius=9;control.borderVisible=false;control.validateEvent=false;control.trueValue='yes';control.falseValue='no';control.value='yes'");
                    if (!group)
                        evaluate("control.tristate=true");
                    if (button)
                        evaluate("control.radius=6;control.borderWidth=2");
                }
                if (formCase)
                {
                    const auto validValue = [&](bool valid)
                    {
                        if (group)
                            setSelected(valid ? QVariantList{"A"} : QVariantList{}, valid ? "['A']" : "[]");
                        else
                            setValue(valid, valid ? "true" : "false");
                    };
                    const auto enableValidation = [&](bool enabled)
                    {
                        widget->setProperty("validateEvent", enabled);
                        evaluate(QString("control.validateEvent=") + (enabled ? "true" : "false"));
                    };
                    validValue(true);
                    QTest::qWait(20);
                    field->clearValidation();
                    evaluate("item.clearValidation()");
                    enableValidation(name == "validate-enabled-change" || name == "validate-queued-disable");
                    if (name.endsWith("blur"))
                    {
                        validValue(false);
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
                    else
                    {
                        validValue(false);
                        if (name == "validate-disabled-submit")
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
                            validValue(true);
                        }
                    }
                    QTest::qWait(30);
                }
                if (!group)
                {
                    if (name == "checked" || name == "true-value-checked" || name == "false-value-checked" ||
                        name == "unchecked" || name == "same-values" || name == "disabled-checked" ||
                        name == "next-throw-checked")
                        setChecked(true);
                    if (name == "unchecked")
                        setChecked(false);
                    if (name.startsWith("value-"))
                    {
                        const QVariant value = name == "value-true" || name == "value-repeat" ? QVariant(true)
                                               : name == "value-false" ? QVariant(false)
                                               : name == "value-number" ? QVariant(1)
                                               : name == "value-null" ? QVariant::fromValue(nullptr)
                                               : name == "value-undefined" ? QVariant()
                                               : name == "value-unmatched" ? QVariant("unknown") : QVariant("true");
                        const QString expression = name == "value-null" ? "null" : name == "value-undefined" ? "undefined"
                                                   : name == "value-unmatched" ? "'unknown'" : name == "value-string" ? "'true'"
                                                   : name == "value-number" ? "1" : name == "value-false" ? "false" : "true";
                        setValue(value, expression);
                        if (name == "value-repeat")
                            setValue(value, expression);
                    }
                    if (name.startsWith("true-value") || name == "typed-values" || name == "same-values")
                    {
                        if (check)
                            check->setTrueValue(name == "same-values" ? QVariant(false) : QVariant("yes"));
                        if (button)
                            button->setTrueValue(name == "same-values" ? QVariant(false) : QVariant("yes"));
                        evaluate(name == "same-values" ? "control.trueValue=false" : "control.trueValue='yes'");
                    }
                    if (name.startsWith("false-value") || name == "typed-values")
                    {
                        if (check)
                            check->setFalseValue("no");
                        if (button)
                            button->setFalseValue("no");
                        evaluate("control.falseValue='no'");
                    }
                    if (name == "typed-values")
                        setValue("yes", "'yes'");
                    if (name == "toggle")
                    {
                        abstract->toggle();
                        evaluate("control.toggle()");
                    }
                    if (!animation && (name == "partial" || name == "partial-to-checked" || name == "disabled-partial"))
                        setState(1);
                    if (name == "partial-to-checked")
                        setState(2);
                    if (name == "state-negative" || name == "state-large")
                        setState(name == "state-negative" ? -1 : 3);
                    if (name == "tristate-cycle")
                    {
                        if (check)
                            check->setTristate(true);
                        if (button)
                            button->setTristate(true);
                        evaluate("control.tristate=true");
                    }
                    if (name.startsWith("next-"))
                    {
                        const auto next = [name]() -> Qt::CheckState
                        {
                            if (name.startsWith("next-throw"))
                                throw std::runtime_error("next state failed");
                            return Qt::CheckState(name == "next-negative" ? -1 : name == "next-large" ? 3 : 1);
                        };
                        if (check)
                            check->setNextCheckState(next);
                        if (button)
                            button->setNextCheckState(next);
                        evaluate(name.startsWith("next-throw") ? "control.nextCheckState=function(){throw new Error('next state failed')}"
                                 : "control.nextCheckState=function(){return " + QString::number(name == "next-negative" ? -1 : name == "next-large" ? 3 : 1) + "}");
                    }
                    if (name == "not-checkable")
                    {
                        abstract->setCheckable(false);
                        evaluate("control.checkable=false");
                    }
                }
                else
                {
                    if (name == "typed-values")
                        setModel({1, "1", true}, "[1,'1',true]");
                    if (name == "null-options")
                        setModel({QVariant(), "A", QVariant::fromValue(nullptr), "B"}, "[undefined,'A',null,'B']");
                    if (name == "mapped-options")
                    {
                        choices->setProps({{"value", "id"}, {"label", "title"}, {"disabled", "off"}});
                        evaluate("control.props={value:'id',label:'title',disabled:'off'}");
                        setModel({QVariantMap{{"id", "A"}, {"title", "Alpha"}},
                                  QVariantMap{{"id", "B"}, {"title", "Beta"}, {"off", true}}},
                                 "[{id:'A',title:'Alpha'},{id:'B',title:'Beta',off:true}]");
                    }
                    if (name == "disabled-option")
                        setModel({QVariantMap{{"value", "A"}, {"label", "A"}, {"disabled", true}}, "B"},
                                 "[{value:'A',label:'A',disabled:true},'B']");
                    if (name == "set-value" || name == "set-same-value" || name == "selected" || name == "buttons-selected" ||
                        name == "toggle-remove" || name == "toggle-selected" || name == "min" || name == "click-min")
                        setSelected({"A"}, "['A']");
                    if (name == "set-same-value")
                        setSelected({"A"}, "['A']");
                    if (name == "unknown-value")
                        setSelected({"other"}, "['other']");
                    if (name == "duplicate-value")
                        setSelected({"A", "A", "other"}, "['A','A','other']");
                    if (name == "typed-values")
                        setSelected({1, true}, "[1,true]");
                    if (name == "buttons" || name == "button-click" || name == "buttons-selected")
                    {
                        choices->setButtonStyle(true);
                        evaluate("control.buttonStyle=true");
                    }
                    if (name == "size-change")
                        setSize(0);
                    if (name == "max" || name == "click-max" || name == "negative-max")
                    {
                        choices->setMaximum(name == "negative-max" ? -1 : 1);
                        evaluate(name == "negative-max" ? "control.max=-1" : "control.max=1");
                        setSelected({"A"}, "['A']");
                    }
                    if (name == "min" || name == "click-min" || name == "negative-min")
                    {
                        choices->setMinimum(name == "negative-min" ? -1 : 1);
                        evaluate(name == "negative-min" ? "control.min=-1" : "control.min=1");
                    }
                    if (name == "disabled-group")
                    {
                        choices->setEnabled(false);
                        evaluate("control.enabled=false");
                    }
                    if (name.startsWith("toggle-") || name == "max" || name == "min" || name == "disabled-option" ||
                        name == "disabled-group")
                    {
                        const QString key = name == "toggle-unknown" ? "unknown" : name == "max" ? "B" : "A";
                        const bool selected = name != "toggle-remove" && name != "toggle-unselected" && name != "min";
                        widgetResult = choices->toggle(key, selected);
                        quickResult = evaluate("control.toggle('" + key + "'," + (selected ? "true" : "false") + ")");
                    }
                    if (name == "replace-model")
                        setModel({"D", "E"}, "['D','E']");
                    if (name == "clear-model")
                        setModel({}, "[]");
                }
                if (name == "disabled-click" || name == "disabled-value" || name.startsWith("disabled"))
                {
                    if (name != "disabled-option")
                    {
                        widget->setEnabled(false);
                        evaluate("control.enabled=false");
                    }
                    if (name == "disabled-value")
                        setValue(true, "true");
                }
                if (appearance)
                {
                    if (name == "small" || name == "large")
                        setSize(name == "small" ? 0 : 2);
                    if (!group)
                    {
                        if (name == "no-border" && check)
                        {
                            check->setBorderVisible(false);
                            evaluate("control.borderVisible=false");
                        }
                        const QStringList styles{"default", "primary", "success", "info", "warning", "danger"};
                        const int style = styles.indexOf(name);
                        if (style > 0)
                        {
                            if (check)
                                check->setStyleType(EUI::EStyle(style));
                            if (button)
                                button->setStyleType(EUI::EStyle(style));
                            evaluate("control.styleType=" + QString::number(style));
                            setChecked(true);
                        }
                        if (name == "custom-color")
                        {
                            if (check)
                                check->setColor(QColor("#a33f91"));
                            if (button)
                                button->setColor(QColor("#a33f91"));
                            evaluate("control.color='#a33f91'");
                            setChecked(true);
                        }
                        if (name.startsWith("indicator-") && check)
                        {
                            const int size = name == "indicator-zero" ? 0 : 24;
                            check->setIndicatorSize(size);
                            evaluate("control.optSize=" + QString::number(size));
                        }
                        if (name.startsWith("radius-"))
                        {
                            const int radius = name == "radius-zero" ? 0 : 9;
                            if (check)
                                check->setIndicatorRadius(radius);
                            if (button)
                                button->setRadius(radius);
                            evaluate(QString("control.") + (check ? "optRadius=" : "radius=") + QString::number(radius));
                        }
                        if (name == "empty" || name == "chinese" || name == "rich" || name == "newlines" || name == "long")
                        {
                            const QString text = name == "empty" ? "" : name == "chinese" ? QString::fromUtf8("选择选项")
                                                 : name == "rich" ? "<b>A</b> &amp; <i>B</i>" : name == "newlines" ? "Line one\nLine two"
                                                 : "A long option with overflow beyond the natural control width";
                            abstract->setText(text);
                            evaluate("control.text=" + QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact)).mid(1).chopped(1));
                        }
                        if (name == "font")
                        {
                            auto font = widget->font();
                            font.setFamily("Consolas");
                            font.setPixelSize(20);
                            font.setItalic(true);
                            widget->setFont(font);
                            evaluate("control.font.family='Consolas';control.font.pixelSize=20;control.font.italic=true");
                        }
                        if (name == "rtl")
                        {
                            widget->setLayoutDirection(Qt::RightToLeft);
                            evaluate("control.LayoutMirroring.enabled=true");
                        }
                    }
                    else if (name == "long")
                        setModel({"Long option A", "Long option B", "Long option C"}, "['Long option A','Long option B','Long option C']");
                    const int width = name == "narrow" ? 60 : group ? 270 : 160;
                    const int height = name == "short" ? 12 : qMax(widget->sizeHint().height(), group ? 70 : 0);
                    widget->resize(width, height);
                    evaluate("control.width=" + QString::number(width) + ";control.height=" + QString::number(height));
                }
                else
                {
                    widget->resize(widget->sizeHint());
                    evaluate("control.width=control.implicitWidth;control.height=control.implicitHeight");
                }
                QApplication::processEvents();
                if (name.contains("click") || name == "press-cancel" || name == "right-click" || name == "space" ||
                    name == "return" || name == "not-checkable" || name == "tristate-cycle" || name.startsWith("next-"))
                {
                    const QPoint quickPoint = evaluate("Qt.point(control.x+control.width/2,control.y+control.height/2)").toPoint();
                    const QPoint widgetPoint = widget->geometry().center();
                    const auto action = [&](QWindow *window, QPoint point, bool quick)
                    {
                        if (group)
                        {
                            const int index = name == "click-max" ? 1 : 0;
                            if (quick)
                                point = evaluate("(function(){var c=control.contentItem.children;for(var i=0,n=0;i<c.length;i++)if(c[i].item){if(n++==" +
                                                 QString::number(index) + ")return c[i].mapToItem(scene,c[i].width/2,c[i].height/2)}return Qt.point(0,0)})()").toPoint();
                            else if (index < choices->optionButtons().size())
                            {
                                auto *option = choices->optionButtons().at(index);
                                point = option->mapTo(&owner, option->rect().center());
                            }
                        }
                        if (name == "space" || name == "return")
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
                            QTest::keyClick(window, name == "space" ? Qt::Key_Space : Qt::Key_Return);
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
                            const int count = name == "click-twice" ? 2 : name == "tristate-cycle" ? 3 : 1;
                            for (int index = 0; index < count; ++index)
                                QTest::mouseClick(window, name == "right-click" ? Qt::RightButton : Qt::LeftButton,
                                                  Qt::NoModifier, point);
                        }
                    };
                    if (referenceInput)
                        action(&view, quickPoint, true);
                    if (widgetsInput)
                        action(owner.windowHandle(), widgetPoint, false);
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
                QJsonObject actual;
                QJsonObject expected;
                const auto append = [&](const QString &sample, const QJsonObject &reference, const QJsonObject &widgets)
                {
                    const bool matched = separate || reference == widgets;
                    failures += !matched;
                    samples.append(QJsonObject{{"case", sample}, {"matched", matched}, {"reference", reference}, {"widgets", widgets}});
                };
                if (appearance || animation)
                {
                    const auto takeFrame = [&](const QString &frame)
                    {
                        const auto reference = capture(view).convertToFormat(QImage::Format_ARGB32);
                        const auto widgets = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                        if (reference.size() != widgets.size())
                            qFatal("Image size mismatch");
                        int difference = 0;
                        for (int y = 0; y < widgets.height(); ++y)
                            for (int x = 0; x < widgets.width(); ++x)
                            {
                                const auto a = widgets.pixelColor(x, y);
                                const auto b = reference.pixelColor(x, y);
                                if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                         qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                                    ++difference;
                            }
                        QString filename = frame;
                        filename.replace('/', '-');
                        reference.save(output.filePath(filename + "-reference.png"));
                        widgets.save(output.filePath(filename + "-widgets.png"));
                        QJsonObject expected{{"difference", 0}, {"hint", QJsonArray{qRound(evaluate("control.implicitWidth").toDouble()), qRound(evaluate("control.implicitHeight").toDouble())}}};
                        QJsonObject actual{{"difference", difference}, {"hint", QJsonArray{widget->sizeHint().width(), widget->sizeHint().height()}}};
                        if (animation)
                        {
                            expected.insert("opacity", evaluate("control.indicator.children[0].opacity").toDouble());
                            const auto *mark = check->findChild<QVariantAnimation *>("checkBoxMarkAnimation");
                            actual.insert("opacity", mark && mark->currentValue().isValid() ? mark->currentValue().toReal()
                                                     : check->checkState() > 0 ? 1. : 0.);
                        }
                        append(frame, expected, actual);
                    };
                    if (!animation)
                        takeFrame(label);
                    else
                    {
                        setChecked(name == "off" || name == "negative");
                        seekAnimations(jobs, widget, 300);
                        if (name == "partial")
                            setState(1);
                        else if (name == "negative" || name == "large")
                            setState(name == "negative" ? -1 : 3);
                        else
                            setChecked(name != "off");
                        for (int time : {0, 50, 100, 150, 200, 300})
                        {
                            seekAnimations(jobs, widget, name == "interrupt" && time > 100 ? time - 100 : time);
                            if (name == "interrupt" && time == 100)
                            {
                                setChecked(false);
                                seekAnimations(jobs, widget, 0);
                            }
                            takeFrame(label + "/" + QString::number(time));
                        }
                    }
                }
                else
                {
                    if (formCase)
                    {
                        actual = {{"state", field->validationState()}, {"message", field->message()}};
                        expected = {{"state", evaluate("item.validationState").toInt()},
                                    {"message", evaluate("item.validationMessage").toString()}};
                    }
                    else if (name == "api" || name == "api-write")
                    {
                        auto properties = group ? QStringList{"min", "max", "size", "props", "options", "buttonStyle", "validateEvent", "value"}
                                          : QStringList{"trueValue", "falseValue", "size", "styleType", "optSize", "optRadius", "borderVisible", "validateEvent", "checked", "checkState", "tristate", "value"};
                        if (button)
                            properties.append({"radius", "borderWidth"});
                        for (const auto &property : properties)
                        {
                            const auto key = property.toUtf8();
                            actual.insert(property, jsonValue(widget->property(key.constData())));
                            expected.insert(property, jsonValue(evaluate("control." + property)));
                            actual.insert(property + "Public", widget->metaObject()->indexOfProperty(key.constData()) >= 0);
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
                            options.append(QJsonObject{{"text", choice->text()}, {"checked", choice->isChecked()},
                                                       {"enabled", choice->isEnabled()}, {"value", jsonValue(choice->property("value"))}});
                        actual = {{"value", jsonValue(choices->selectedValues())}, {"choices", options}, {"events", events}};
                        expected = QJsonValue::fromVariant(evaluate("(function(){var result=[];var c=control.contentItem.children;for(var i=0;i<c.length;i++)if(c[i].item)result.push({text:c[i].item.text,checked:c[i].item.checked,enabled:c[i].item.enabled,value:encoded(c[i].item.value)});return {value:encoded(control.value),choices:result,events:events}})()")).toObject();
                    }
                    else
                    {
                        actual = {{"value", jsonValue(check ? check->value() : button->value())}, {"checked", abstract->isChecked()},
                                  {"state", check ? int(check->checkState()) : int(button->checkState())}, {"events", events}};
                        expected = QJsonValue::fromVariant(evaluate("({value:encoded(control.value),checked:control.checked,state:control.checkState,events:events})")).toObject();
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
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples},
                                         {"fontDpi", qEnvironmentVariable("QT_FONT_DPI")},
                                         {"fontDir", qEnvironmentVariable("QT_QPA_FONTDIR")},
                                         {"devicePixelRatio", app.devicePixelRatio()}}).toJson());
    return failures ? 1 : 0;
}
