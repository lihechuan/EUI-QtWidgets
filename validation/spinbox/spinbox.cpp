#include <QDir>
#include <QFile>
#include <QTest>
#include <memory>
#include <QLineEdit>
#include <stdexcept>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QEnterEvent>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QSGRendererInterface>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
// Use the same physical-DPR render path as QQuickRenderControl::grab().
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "ESpinBox.h"
#include "style/ETheme.h"

QImage captureReference(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Software renderer is unavailable");
    QImage result(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    result.setDevicePixelRatio(view.devicePixelRatio());
    result.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&result);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return result;
#else
    return view.grabWindow();
#endif
}

class SpinBox : public EUI::ESpinBox
{
public:
    using EUI::ESpinBox::ESpinBox;
    using EUI::ESpinBox::stepBy;
};

class SlotWidget : public QWidget
{
public:
    std::function<void(QEvent::Type)> callback;

protected:
    bool event(QEvent *event) override
    {
        const QPointer<SlotWidget> guard(this);
        const auto handler = callback;
        if (handler)
            handler(event->type());
        return guard ? QWidget::event(event) : true;
    }
};

QJsonValue jsonValue(const QVariant &value)
{
    return value.isValid() && !value.isNull() ? QJsonValue::fromVariant(value) : QJsonValue(QJsonValue::Null);
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QQuickWindow::setSceneGraphBackend("software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 4)
        qFatal("spinbox_parity imports output mode [case]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QString mode        = QString::fromLocal8Bit(argv[3]);
    const bool referenceInput = mode != "behavior-widgets";
    const bool widgetsInput   = mode != "behavior-reference";
    const bool separate       = mode.startsWith("behavior-");
    const auto selectedCases  = qEnvironmentVariable("SPINBOX_CASES").split(',');
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, bool matched, QJsonObject details)
    {
        details.insert("case", name);
        details.insert("matched", matched);
        samples.append(details);
        failures += !matched;
    };
    if (mode == "safety")
    {
        if (argc < 5)
            qFatal("safety requires a case");
        const QString name = QString::fromLocal8Bit(argv[4]);
        auto *spin         = new SpinBox;
        spin->setEditable(true);
        QPointer<SpinBox> guard(spin);
        bool matched = false;
        if (name.startsWith("parser-delete"))
        {
            spin->setParser(
                [&](const QString &) -> QVariant
                {
                    delete spin;
                    if (name.endsWith("throw"))
                        throw std::runtime_error("deleted parser");
                    return 2;
                });
            spin->commitInput("2");
            matched = !guard;
        }
        if (name.startsWith("formatter-delete"))
        {
            spin->setFormatter(
                [&](double) -> QString
                {
                    delete spin;
                    if (name.endsWith("throw"))
                        throw std::runtime_error("deleted formatter");
                    return "2";
                });
            matched = !guard;
        }
        if (name == "parser-replace" || name == "formatter-replace")
        {
            auto lifetime = std::make_shared<int>(1);
            const std::weak_ptr<int> weak(lifetime);
            bool alive = false;
            bool armed = false;
            if (name == "parser-replace")
                spin->setParser(
                    [&, token = lifetime](const QString &) -> QVariant
                    {
                        spin->setParser({});
                        alive = !weak.expired();
                        return 2;
                    });
            else
                spin->setFormatter(
                    [&, token = lifetime](double) -> QString
                    {
                        if (!armed)
                            return "0";
                        spin->setFormatter({});
                        alive = !weak.expired();
                        return "2";
                    });
            lifetime.reset();
            armed = true;
            if (name == "parser-replace")
                spin->commitInput("2");
            else
                spin->setValue(2);
            matched = alive;
        }
        if (name == "changed-delete" || name == "business-delete" || name == "step-delete")
        {
            if (name == "business-delete")
                QObject::connect(
                    spin, &EUI::ESpinBox::businessValueModified, spin, [&](const QVariant &) { delete spin; });
            else
                QObject::connect(
                    spin, &EUI::ESpinBox::numberValueChanged, spin, [&](const QVariant &) { delete spin; });
            if (name == "step-delete")
                spin->stepBy(1);
            else
                spin->commitInput("2");
            matched = !guard;
        }
        if (name == "parser-reenter" || name == "formatter-reenter")
        {
            int calls = 0;
            if (name == "parser-reenter")
            {
                spin->setParser(
                    [&](const QString &) -> QVariant
                    {
                        if (++calls < 5)
                            spin->commitInput("3");
                        return 2;
                    });
                spin->commitInput("2");
            }
            else
                spin->setFormatter(
                    [&](double value)
                    {
                        if (++calls < 5)
                            spin->setValue(3);
                        return QString::number(value);
                    });
            matched = calls <= 2;
        }
        if (name.startsWith("clear-delete") || name == "clear-reenter")
        {
            int calls = 0;
            spin->setValueOnClear(std::function<QVariant()>(
                [&]() -> QVariant
                {
                    ++calls;
                    if (name == "clear-reenter")
                        spin->clear();
                    else
                        delete spin;
                    if (name.endsWith("throw"))
                        throw std::runtime_error("deleted clear");
                    return 2;
                }));
            spin->clear();
            matched = name == "clear-reenter" ? guard && calls == 1 : !guard;
        }
        if (name == "rejected-delete")
        {
            QObject::connect(spin, &EUI::ESpinBox::inputRejected, spin, [&](const QString &) { delete spin; });
            spin->commitInput("broken");
            matched = !guard;
        }
        if (name == "formatting-failed-delete")
        {
            QObject::connect(spin, &EUI::ESpinBox::formattingFailed, spin, [&](const QString &) { delete spin; });
            spin->setFormatter([](double) -> QString { throw std::runtime_error("bad"); });
            matched = !guard;
        }
        if (name == "rejected-reenter" || name == "business-reenter")
        {
            int calls = 0;
            if (name == "rejected-reenter")
                QObject::connect(spin,
                                 &EUI::ESpinBox::inputRejected,
                                 spin,
                                 [&](const QString &)
                                 {
                                     if (++calls < 5)
                                         spin->commitInput("broken");
                                 });
            else
                QObject::connect(spin,
                                 &EUI::ESpinBox::businessValueModified,
                                 spin,
                                 [&](const QVariant &)
                                 {
                                     if (++calls < 5)
                                         spin->stepBy(1);
                                 });
            if (name == "rejected-reenter")
                spin->commitInput("broken");
            else
                spin->stepBy(1);
            matched = calls == 1;
        }
        if (name.startsWith("window-"))
        {
            QWidget owner;
            owner.setFocusPolicy(Qt::StrongFocus);
            spin->setParent(&owner);
            spin->resize(spin->sizeHint());
            owner.resize(200, 100);
            owner.show();
            spin->show();
            spin->setFocus();
            QTest::qWait(5);
            if (name == "window-editing-delete")
                QObject::connect(spin, &QAbstractSpinBox::editingFinished, spin, [&] { delete spin; });
            else
                spin->setParser(
                    [&](const QString &) -> QVariant
                    {
                        delete spin;
                        return 2;
                    });
            QTest::keyClick(owner.windowHandle(), Qt::Key_A, Qt::ControlModifier);
            QTest::keyClick(owner.windowHandle(), Qt::Key_2);
            if (name == "window-blur-delete")
                owner.setFocus();
            else
                QTest::keyClick(owner.windowHandle(), Qt::Key_Return);
            matched = !guard;
        }
        if (name.startsWith("slot-"))
        {
            const bool suffix  = name.contains("suffix");
            const auto setSlot = [&](QWidget *widget)
            {
                if (suffix)
                    spin->setSuffixWidget(widget);
                else
                    spin->setPrefixWidget(widget);
            };
            QPointer<SlotWidget> previous(new SlotWidget);
            QPointer<SlotWidget> replacement(new SlotWidget);
            QPointer<SlotWidget> other(new SlotWidget);
            spin->show();
            setSlot(previous);
            if (name == "slot-move")
            {
                const auto width = spin->sizeHint().width();
                spin->setSuffixWidget(previous);
                matched = spin->sizeHint().width() == width;
                spin->setPrefixWidget(nullptr);
                matched = matched && previous && previous->parentWidget() == spin && !previous->isHidden();
            }
            else if (name.contains("property"))
                previous->callback = [&](QEvent::Type type)
                {
                    if (type == QEvent::DynamicPropertyChange)
                    {
                        if (name.contains("self"))
                            delete previous.data();
                        else
                            delete spin;
                    }
                };
            else if (name.contains("hide"))
                previous->callback = [&](QEvent::Type type)
                {
                    if (type != QEvent::Hide)
                        return;
                    if (name.contains("reenter"))
                        setSlot(nullptr);
                    else if (name.contains("later"))
                    {
                        if (name.contains("owner"))
                            spin->deleteLater();
                        else
                            previous->deleteLater();
                    }
                    else if (name.contains("self"))
                        delete previous.data();
                    else
                        delete spin;
                };
            else
                replacement->callback = [&](QEvent::Type type)
                {
                    if (type != (name.contains("parent") ? QEvent::ParentChange : QEvent::Show))
                        return;
                    if (name.contains("reenter"))
                        setSlot(other);
                    else if (name.contains("later"))
                    {
                        if (name.contains("self"))
                            replacement->deleteLater();
                        else
                            spin->deleteLater();
                    }
                    else if (name.contains("self"))
                        delete replacement.data();
                    else
                        delete spin;
                };
            if (name != "slot-move")
                setSlot(replacement);
            if (name.contains("later"))
                QApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            if (name.contains("reenter"))
                matched = guard && previous && !previous->parentWidget() && replacement &&
                          !replacement->parentWidget() && (name.contains("hide") || (other && other->parentWidget() == spin));
            else if (name.contains("self"))
                matched = guard && (name.contains("hide") || name.contains("property") ? !previous : !replacement);
            else if (name != "slot-move")
                matched = !guard;
            if (previous)
                previous->callback = {};
            if (replacement)
                replacement->callback = {};
            delete previous.data();
            delete replacement.data();
            delete other.data();
        }
        if (name.startsWith("native-"))
        {
            auto *owner  = new QWidget;
            auto *widget = new SlotWidget;
            QPointer<QWidget> nativeOwner(owner);
            QPointer<SlotWidget> nativeWidget(widget);
            widget->callback = [&](QEvent::Type type)
            {
                const auto target = name.contains("parent") ? QEvent::ParentChange : name.contains("hide") ? QEvent::Hide : QEvent::Show;
                if (type == target)
                {
                    if (name.contains("self"))
                        delete widget;
                    else
                        delete owner;
                }
            };
            widget->setParent(owner);
            owner->show();
            widget->show();
            if (name.contains("hide"))
                widget->hide();
            matched = name.contains("self") ? !nativeWidget : !nativeOwner;
            delete nativeWidget.data();
            delete nativeOwner.data();
        }
        check(name, matched, {});
        delete guard.data();
    }
    else
    {
        const QStringList behaviorCases{"default",
                                        "precision",
                                        "half-positive",
                                        "half-negative",
                                        "integer-range",
                                        "reverse-range",
                                        "equal-range",
                                        "strict-step",
                                        "integer-step",
                                        "tiny-step",
                                        "clamp-scale",
                                        "set-empty",
                                        "invalid",
                                        "scientific",
                                        "scientific-disabled",
                                        "parser",
                                        "parser-throw",
                                        "formatter",
                                        "formatter-throw",
                                        "clear-null",
                                        "clear-min",
                                        "clear-max",
                                        "clear-factory",
                                        "clear-disabled",
                                        "clear-readonly",
                                        "clear-not-editable",
                                        "reduce-precision",
                                        "reduce-precision-wide",
                                        "reduce-precision-wide-step",
                                        "reduce-precision-wide-commit",
                                        "negative-step",
                                        "zero-step",
                                        "empty-limit",
                                        "scientific-parser",
                                        "parser-space",
                                        "scientific-parser-small",
                                        "scientific-parser-million",
                                        "scientific-parser-exponent",
                                        "parser-bool",
                                        "key-up",
                                        "key-down",
                                        "key-pageup",
                                        "key-pagedown",
                                        "key-readonly",
                                        "key-disabled",
                                        "key-not-editable",
                                        "input-enter",
                                        "input-blur",
                                        "input-invalid-letter",
                                        "input-too-many-decimals",
                                        "input-scientific",
                                        "input-parser",
                                        "input-step",
                                        "click-up",
                                        "click-down",
                                        "repeat",
                                        "wrap",
                                        "empty-step",
                                        "wheel",
                                        "tooltip-error",
                                        "tooltip-success",
                                        "tooltip-disabled",
                                        "tooltip-blur"};
        const QStringList appearanceCases{"default",
                                          "small",
                                          "large",
                                          "right",
                                          "no-controls",
                                          "disabled",
                                          "readonly",
                                          "left",
                                          "right-align",
                                          "placeholder",
                                          "prefix-suffix",
                                          "long",
                                          "custom-indicator",
                                          "primary",
                                          "error",
                                          "hover",
                                          "hover-up",
                                          "focus"};
        for (bool dark : (mode == "appearance" ? QList<bool>{false, true} : QList<bool>{false}))
            for (const QString &name : (mode == "appearance" ? appearanceCases : behaviorCases))
            {
                if (!selectedCases.first().isEmpty() && !selectedCases.contains(name))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus, !separate && name != "focus");
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:scene;width:280;height:90;"
                            "property alias spin:control;property var modified:[];property var business:[];property "
                            "var rejected:[];property var ordered:[];"
                            "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                            "ESpinBox{id:control;x:20;y:20;objectName:'reference';locale:Qt.locale('en_US');"
                            "onNumberModified:function(v){scene.modified=scene.modified.concat([v]);scene.ordered="
                            "scene.ordered.concat([['number',v]])}"
                            "onBusinessValueModified:function(v){scene.business=scene.business.concat([v]);scene."
                            "ordered=scene.ordered.concat([['business',v]])}"
                            "onInputRejected:function(v){scene.rejected=scene.rejected.concat([v]);scene.ordered=scene."
                            "ordered.concat([['rejected',v]])}}}")
                        .arg(dark ? "true" : "false")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(280, 90);
                view.setPosition(0, 0);
                if (referenceInput)
                {
                    view.show();
                    QTest::qWait(5);
                    if (view.size() != QSize(280, 90))
                    {
                        view.resize(280, 90);
                        QTest::qWait(5);
                    }
                }
                const auto evaluate = [&](const QString &script)
                {
                    QQmlExpression expression(qmlContext(root), root, script);
                    const auto result = expression.evaluate();
                    if (expression.hasError())
                        qFatal("%s", qPrintable(expression.error().toString()));
                    return result;
                };
                QWidget owner;
                if (mode == "behavior")
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setFocusPolicy(Qt::StrongFocus);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                owner.resize(280, 90);
                owner.move(0, 160);
                SpinBox spin(&owner);
                spin.setLocale(QLocale("en_US"));
                spin.move(20, 20);
                spin.resize(spin.sizeHint());
                if (widgetsInput)
                {
                    owner.show();
                    spin.show();
                    owner.setFocus();
                }
                auto *editor = spin.findChild<QLineEdit *>("spinBoxEditor");
                QJsonArray modified;
                QJsonArray business;
                QJsonArray rejected;
                QJsonArray ordered;
                QString referenceDraft;
                QString widgetsDraft;
                QJsonArray referenceTooltip;
                QJsonArray widgetsTooltip;
                QObject::connect(&spin,
                                 &EUI::ESpinBox::numberModified,
                                 &owner,
                                 [&](double v)
                                 {
                                     modified.append(v);
                                     ordered.append(QJsonArray{"number", v});
                                 });
                QObject::connect(&spin,
                                 &EUI::ESpinBox::businessValueModified,
                                 &owner,
                                 [&](const QVariant &v)
                                 {
                                     business.append(jsonValue(v));
                                     ordered.append(QJsonArray{"business", jsonValue(v)});
                                 });
                QObject::connect(&spin,
                                 &EUI::ESpinBox::inputRejected,
                                 &owner,
                                 [&](const QString &v)
                                 {
                                     rejected.append(v);
                                     ordered.append(QJsonArray{"rejected", v});
                                 });
                const auto setValue = [&](double value)
                {
                    spin.setValue(value);
                    evaluate("spin.numberValue=" + QString::number(value, 'g', 17));
                };
                const auto precision = [&](int value)
                {
                    spin.setPrecision(value);
                    evaluate("spin.precision=" + QString::number(value));
                };
                const auto range = [&](double from, double to)
                {
                    spin.setNumberFrom(from);
                    spin.setNumberTo(to);
                    evaluate(QString("spin.numberFrom=%1;spin.numberTo=%2").arg(from).arg(to));
                };
                const auto commit = [&](const QString &input)
                {
                    spin.commitInput(input);
                    evaluate("spin.commitInput(" +
                             QString::fromUtf8(QJsonDocument(QJsonArray{input}).toJson(QJsonDocument::Compact))
                                 .mid(1)
                                 .chopped(1) +
                             ")");
                };
                const auto increase = [&]
                {
                    evaluate("spin.forceActiveFocus()");
                    spin.setFocus();
                    if (referenceInput)
                        QTest::keyClick(&view, Qt::Key_Up);
                    if (widgetsInput)
                        QTest::keyClick(owner.windowHandle(), Qt::Key_Up);
                };
                if (mode != "appearance")
                {
                    spin.setEditable(true);
                    evaluate("spin.editable=true");
                }
                if (name != "default")
                    setValue(12);
                if (name == "precision" || name.startsWith("half") || name == "reverse-range" ||
                    name == "equal-range" || name == "strict-step" || name == "tiny-step" || name == "clamp-scale")
                    precision(name == "clamp-scale" || name == "tiny-step" ? 6 : 2);
                if (name == "precision")
                    setValue(12.345);
                if (name.startsWith("reduce-precision"))
                {
                    precision(2);
                    range(name.contains("wide") ? -100 : -10, 10);
                    setValue(-1.25);
                    precision(1);
                    if (name.endsWith("step"))
                        increase();
                    if (name.endsWith("commit"))
                        commit("-1.25");
                }
                if (name == "negative-step" || name == "zero-step")
                {
                    precision(2);
                    spin.setNumberStep(name == "zero-step" ? 0 : -.25);
                    evaluate(name == "zero-step" ? "spin.numberStep=0" : "spin.numberStep=-.25");
                    increase();
                }
                if (name == "empty-limit")
                {
                    setValue(99);
                    spin.setNumberValue({});
                    evaluate("spin.numberValue=null");
                    increase();
                }
                if (name == "scientific-parser")
                {
                    spin.setDisabledScientific(true);
                    spin.setParser([](const QString &) -> QVariant { return 10; });
                    evaluate("spin.disabledScientific=true;spin.parser=function(){return 10}");
                    commit("1e1");
                }
                if (name == "scientific-parser-small" || name == "scientific-parser-million" ||
                    name == "scientific-parser-exponent")
                {
                    const double parsed = name == "scientific-parser-million" ? 10000000
                                          : name == "scientific-parser-small" ? .000001
                                                                              : .0000001;
                    precision(6);
                    spin.setDisabledScientific(true);
                    spin.setParser([parsed](const QString &) -> QVariant { return parsed; });
                    evaluate("spin.disabledScientific=true;spin.parser=function(){return " +
                             QString::number(parsed, 'g', 17) + "}");
                    commit("custom");
                }
                if (name == "parser-bool")
                {
                    spin.setParser([](const QString &) -> QVariant { return true; });
                    evaluate("spin.parser=function(){return true}");
                    commit("custom");
                }
                if (name == "input-parser")
                {
                    spin.setParser([](const QString &) -> QVariant { return 42; });
                    evaluate("spin.parser=function(){return 42}");
                }
                if (name.startsWith("tooltip-"))
                {
                    const int state = name == "tooltip-success" ? 1 : 3;
                    spin.setValidationState(state, "Required");
                    evaluate(QString("spin.validationState=%1;spin.validationMessage='Required'").arg(state));
                    if (name == "tooltip-disabled")
                    {
                        spin.setEnabled(false);
                        evaluate("spin.enabled=false");
                    }
                    evaluate("spin.forceActiveFocus()");
                    spin.setFocus();
                    const auto tooltipSample = [&]
                    {
                        auto *expected = root->findChild<QObject *>("inputValidationTooltip");
                        auto *actual   = spin.findChild<QObject *>("inputValidationTooltip");
                        referenceTooltip.append(expected && expected->property("visible").toBool());
                        widgetsTooltip.append(actual && actual->property("visible").toBool());
                    };
                    tooltipSample();
                    QTest::qWait(200);
                    tooltipSample();
                    if (name == "tooltip-blur")
                    {
                        evaluate("scene.forceActiveFocus()");
                        owner.setFocus();
                    }
                    QTest::qWait(200);
                    tooltipSample();
                }
                if (name == "parser-space")
                {
                    spin.setPrefix("$");
                    spin.setSuffix("!");
                    spin.setParser([](const QString &text) -> QVariant { return text == " 42 " ? 42 : 0; });
                    evaluate("spin.prefix='$';spin.suffix='!';spin.parser=function(v){return v===' 42 '?42:0}");
                    commit("$ 42 !");
                }
                if (name.startsWith("half"))
                {
                    range(-10, 10);
                    setValue(name == "half-negative" ? -1.125 : 1.125);
                }
                if (name == "integer-range")
                {
                    range(-10, 20);
                    setValue(50);
                }
                if (name == "reverse-range")
                {
                    range(10, -10);
                    setValue(2);
                    increase();
                }
                if (name == "equal-range")
                    range(7, 7);
                if (name == "strict-step" || name == "integer-step" || name == "tiny-step")
                {
                    const double step = name == "tiny-step" ? .0000001 : .3;
                    spin.setNumberStep(step);
                    evaluate("spin.numberStep=" + QString::number(step, 'g', 17));
                    spin.setStepStrictly(true);
                    evaluate("spin.stepStrictly=true");
                    setValue(name == "tiny-step" ? .0000014 : 1.1);
                    increase();
                }
                if (name == "clamp-scale")
                {
                    range(-100000, 100000);
                    setValue(90000.123456);
                }
                if (name == "set-empty" || name == "placeholder")
                {
                    spin.setNumberValue({});
                    evaluate("spin.numberValue=null");
                    spin.setPlaceholderText("Number");
                    evaluate("spin.placeholderText='Number'");
                }
                if (name.startsWith("clear"))
                {
                    if (name == "clear-min" || name == "clear-max")
                    {
                        spin.setValueOnClear(name.mid(6));
                        evaluate("spin.valueOnClear='" + name.mid(6) + "'");
                    }
                    if (name == "clear-factory")
                    {
                        spin.setValueOnClear(std::function<QVariant()>([] { return 7; }));
                        evaluate("spin.valueOnClear=function(){return 7}");
                    }
                    if (name == "clear-disabled")
                    {
                        spin.setEnabled(false);
                        evaluate("spin.enabled=false");
                    }
                    if (name == "clear-readonly")
                    {
                        spin.setReadOnly(true);
                        evaluate("spin.readOnly=true");
                    }
                    if (name == "clear-not-editable")
                    {
                        spin.setEditable(false);
                        evaluate("spin.editable=false");
                    }
                    commit("");
                }
                if (name == "invalid")
                    commit("broken");
                if (name == "scientific" || name == "scientific-disabled")
                {
                    spin.setDisabledScientific(name.endsWith("disabled"));
                    evaluate("spin.disabledScientific=" + QString(name.endsWith("disabled") ? "true" : "false"));
                    commit("1e1");
                }
                if (name == "parser" || name == "parser-throw")
                {
                    spin.setParser(
                        [&](const QString &) -> QVariant
                        {
                            if (name == "parser-throw")
                                throw std::runtime_error("bad");
                            return 42;
                        });
                    evaluate(name == "parser-throw" ? "spin.parser=function(){throw new Error('bad')}"
                                                    : "spin.parser=function(){return 42}");
                    commit("custom");
                }
                if (name.startsWith("formatter"))
                {
                    spin.setFormatter(
                        [&](double v)
                        {
                            if (name == "formatter-throw")
                                throw std::runtime_error("bad");
                            return QString::number(v) + "!";
                        });
                    evaluate(name == "formatter-throw" ? "spin.formatter=function(){throw new Error('bad')}"
                                                       : "spin.formatter=function(v){return v+'!'}");
                    setValue(13);
                    setValue(12);
                }
                if (name == "key-not-editable")
                {
                    spin.setEditable(false);
                    evaluate("spin.editable=false");
                }
                if (name == "key-readonly" || name == "readonly")
                {
                    spin.setReadOnly(true);
                    evaluate("spin.readOnly=true");
                }
                if (name == "key-disabled" || name == "disabled")
                {
                    spin.setEnabled(false);
                    evaluate("spin.enabled=false");
                }
                if (name == "small" || name == "large")
                {
                    const int size = name == "small" ? 0 : 2;
                    spin.setSize(EUI::ESize(size));
                    evaluate("spin.size=" + QString::number(size));
                }
                if (name == "right")
                {
                    spin.setControlsPosition("right");
                    evaluate("spin.controlsPosition='right'");
                }
                if (name == "no-controls")
                {
                    spin.setControls(false);
                    evaluate("spin.controls=false");
                }
                if (name == "left" || name == "right-align")
                {
                    spin.setAlign(name == "left" ? "left" : "right");
                    evaluate("spin.align='" + QString(name == "left" ? "left" : "right") + "'");
                }
                if (name == "prefix-suffix")
                {
                    spin.setPrefix("$");
                    spin.setSuffix(" kg");
                    evaluate("spin.prefix='$';spin.suffix=' kg'");
                }
                if (name == "long")
                {
                    spin.setFormatter([](double) { return "12345678901234567890"; });
                    evaluate("spin.formatter=function(){return '12345678901234567890'}");
                }
                if (name == "prefix-suffix" || name == "long")
                {
                    setValue(13);
                    setValue(12);
                }
                if (name == "custom-indicator")
                {
                    spin.setIndicatorWidth(20);
                    spin.setIndicatorHeight(18);
                    spin.setIconSize(10);
                    evaluate("spin.indicatorWidth=20;spin.indicatorHeight=18;spin.iconSize=10");
                }
                if (name == "primary")
                {
                    spin.setStyleType(EUI::EStyle::Primary);
                    evaluate("spin.styleType=EStyle.Primary");
                }
                if (name == "error")
                {
                    spin.setValidationState(3);
                    evaluate("spin.validationState=EValidationState.Error");
                }
                if (mode == "appearance")
                {
                    const auto reference = evaluate("Qt.size(spin.implicitWidth,spin.implicitHeight)").toSize();
                    spin.resize(spin.sizeHint());
                    if (name == "long")
                    {
                        spin.resize(150, 32);
                        evaluate("spin.width=150");
                    }
                    QTest::qWait(30);
                    if (name.startsWith("hover"))
                    {
                        evaluate("spin.hoverEnabled=true");
                        const QPoint point =
                            name == "hover-up" ? QPoint(spin.width() - 15, 15) : QPoint(spin.width() / 2, 15);
                        QEnterEvent quickEnter(
                            point + QPoint(20, 20), point + QPoint(20, 20), view.mapToGlobal(point + QPoint(20, 20)));
                        QApplication::sendEvent(&view, &quickEnter);
                        QTest::mouseMove(&view, point + QPoint(20, 20));
                        QEnterEvent enter(
                            point + QPoint(20, 20), point + QPoint(20, 20), owner.mapToGlobal(point + QPoint(20, 20)));
                        QApplication::sendEvent(owner.windowHandle(), &enter);
                        QTest::mouseMove(owner.windowHandle(), point + QPoint(20, 20));
                    }
                    if (name == "focus")
                    {
                        view.requestActivate();
                        evaluate("spin.forceActiveFocus()");
                    }
                    QTest::qWait(50);
                    const auto original = captureReference(view).convertToFormat(QImage::Format_ARGB32);
                    if (name == "focus")
                    {
                        owner.activateWindow();
                        spin.setFocus();
                        QTest::qWait(20);
                    }
                    const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    int difference    = 0;
                    if (actual.size() != original.size())
                    {
                        QFile sizeReport(output.filePath("capture-size.json"));
                        sizeReport.open(QIODevice::WriteOnly);
                        sizeReport.write(
                            QJsonDocument(QJsonObject{{"originalWidth", original.width()},
                                                      {"originalHeight", original.height()},
                                                      {"actualWidth", actual.width()},
                                                      {"actualHeight", actual.height()},
                                                      {"viewWidth", view.width()},
                                                      {"viewHeight", view.height()},
                                                      {"viewDpr", view.devicePixelRatio()},
                                                      {"backend", QQuickWindow::sceneGraphBackend()},
                                                      {"api", int(view.rendererInterface()->graphicsApi())}})
                                .toJson());
                        sizeReport.close();
                        qFatal("Image size mismatch");
                    }
                    for (int y = 0; y < actual.height(); ++y)
                        for (int x = 0; x < actual.width(); ++x)
                        {
                            const auto a = actual.pixelColor(x, y);
                            const auto b = original.pixelColor(x, y);
                            if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                     qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                                ++difference;
                        }
                    const QString label = QString(dark ? "dark-" : "light-") + name;
                    actual.save(output.filePath(label + "-widgets.png"));
                    original.save(output.filePath(label + "-reference.png"));
                    check(label,
                          !difference,
                          {{"difference", difference},
                           {"widgetsText", editor->text()},
                           {"editorFocus", editor->hasFocus()},
                           {"selectedText", editor->selectedText()},
                           {"referenceText", evaluate("spin.contentItem.text").toString()},
                           {"editorGeometry",
                            QString("%1,%2,%3,%4")
                                .arg(editor->x())
                                .arg(editor->y())
                                .arg(editor->width())
                                .arg(editor->height())},
                           {"widgetsFocus", spin.hasFocus()},
                           {"referenceFocus", evaluate("spin.activeFocus").toBool()},
                           {"widgetsWidth", spin.sizeHint().width()},
                           {"referenceWidth", reference.width()},
                           {"widgetsHeight", spin.sizeHint().height()},
                           {"referenceHeight", reference.height()}});
                }
                else
                {
                    if (name.startsWith("key") || name.startsWith("input"))
                    {
                        evaluate("spin.forceActiveFocus()");
                        spin.setFocus();
                        QTest::qWait(5);
                        if (name.startsWith("input"))
                        {
                            const QString typed = name == "input-invalid-letter"      ? "B"
                                                  : name == "input-too-many-decimals" ? "12.34"
                                                  : name == "input-scientific"        ? "1e1"
                                                  : name == "input-parser"            ? "custom"
                                                                                      : "42";
                            if (referenceInput)
                            {
                                QTest::keyClick(&view, Qt::Key_A, Qt::ControlModifier);
                                for (const auto character : typed)
                                    QTest::keyClick(&view, character.toLatin1());
                                referenceDraft = evaluate("spin.contentItem.text").toString();
                            }
                            if (widgetsInput)
                            {
                                QTest::keyClick(owner.windowHandle(), Qt::Key_A, Qt::ControlModifier);
                                for (const auto character : typed)
                                    QTest::keyClick(owner.windowHandle(), character.toLatin1());
                                widgetsDraft = editor->text();
                            }
                            if (name != "input-blur")
                            {
                                if (referenceInput)
                                    QTest::keyClick(&view, name == "input-step" ? Qt::Key_Up : Qt::Key_Return);
                                if (widgetsInput)
                                    QTest::keyClick(owner.windowHandle(),
                                                    name == "input-step" ? Qt::Key_Up : Qt::Key_Return);
                            }
                            else
                            {
                                if (referenceInput)
                                    evaluate("scene.forceActiveFocus()");
                                if (widgetsInput)
                                    owner.setFocus();
                            }
                        }
                        else
                        {
                            const Qt::Key key = name == "key-down"       ? Qt::Key_Down
                                                : name == "key-pageup"   ? Qt::Key_PageUp
                                                : name == "key-pagedown" ? Qt::Key_PageDown
                                                                         : Qt::Key_Up;
                            if (referenceInput)
                                QTest::keyClick(&view, key);
                            if (widgetsInput)
                                QTest::keyClick(owner.windowHandle(), key);
                        }
                    }
                    if (name == "empty-step")
                    {
                        spin.setNumberValue({});
                        evaluate("spin.numberValue=null");
                        increase();
                    }
                    if (name == "wrap")
                    {
                        spin.setWrapping(true);
                        evaluate("spin.wrap=true");
                        setValue(99);
                        increase();
                    }
                    if (name.startsWith("click") || name == "repeat")
                    {
                        const QPoint p = name == "click-down" ? QPoint(10, 15) : QPoint(spin.width() - 10, 15);
                        const QPoint qp =
                            name == "click-down" ? QPoint(30, 35) : QPoint(evaluate("spin.width").toInt() + 10, 35);
                        if (name == "repeat")
                        {
                            if (referenceInput)
                                QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, qp);
                            if (widgetsInput)
                                QTest::mousePress(
                                    owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, p + QPoint(20, 20));
                            QTest::qWait(610);
                            if (referenceInput)
                                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, qp);
                            if (widgetsInput)
                                QTest::mouseRelease(
                                    owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, p + QPoint(20, 20));
                        }
                        else
                        {
                            if (referenceInput)
                                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, qp);
                            if (widgetsInput)
                                QTest::mouseClick(
                                    owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, p + QPoint(20, 20));
                        }
                    }
                    if (name == "wheel")
                    {
                        QWheelEvent original(QPointF(70, 35),
                                             QPointF(70, 35),
                                             QPoint(),
                                             QPoint(0, 120),
                                             Qt::NoButton,
                                             Qt::NoModifier,
                                             Qt::NoScrollPhase,
                                             false);
                        QWheelEvent actual(QPointF(70, 35),
                                           QPointF(70, 35),
                                           QPoint(),
                                           QPoint(0, 120),
                                           Qt::NoButton,
                                           Qt::NoModifier,
                                           Qt::NoScrollPhase,
                                           false);
                        if (referenceInput)
                            QApplication::sendEvent(&view, &original);
                        if (widgetsInput)
                            QApplication::sendEvent(owner.windowHandle(), &actual);
                    }
                    QTest::qWait(10);
                    auto reference =
                        QJsonDocument::fromJson(
                            evaluate("JSON.stringify({value:spin.numberValue,text:spin.contentItem."
                                     "text,modified:modified,business:business,rejected:rejected,ordered:ordered})")
                                .toString()
                                .toUtf8())
                            .object();
                    QJsonObject actual{{"value", jsonValue(spin.numberValue())},
                                       {"text", editor->text()},
                                       {"modified", modified},
                                       {"business", business},
                                       {"rejected", rejected},
                                       {"ordered", ordered}};
                    if (name.startsWith("input"))
                    {
                        reference.insert("draft", referenceDraft);
                        actual.insert("draft", widgetsDraft);
                    }
                    if (name.startsWith("tooltip-"))
                    {
                        reference.insert("tooltipVisible", referenceTooltip);
                        actual.insert("tooltipVisible", widgetsTooltip);
                    }
                    check(name, separate || actual == reference, {{"widgets", actual}, {"reference", reference}});
                }
            }
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qt", QT_VERSION_STR},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    qInfo("%d/%d failed", failures, samples.size());
    return failures ? 1 : 0;
}
