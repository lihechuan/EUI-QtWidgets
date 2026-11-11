#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QFontInfo>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QTextBlock>
#include <QJsonObject>
#include <QTextCursor>
#include <QApplication>
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QTextDocument>
#include <QQmlExpression>
#include <QTextCharFormat>
#include <QInputMethodEvent>
#include <QQuickTextDocument>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "style/ETheme.h"
#ifdef EUI_LABELS_BASELINE
#include "../../build/labels-before/BaselineFormControls.h"
#else
#include "EInput.h"
#include "ELabel.h"
#include "EIftaLabel.h"
#include "EFloatLabel.h"
#endif

static QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Text area software renderer unavailable");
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
    auto image = view.grabWindow();
    if (image.isNull())
        qFatal("Label window capture failed");
    image.setDevicePixelRatio(view.devicePixelRatio());
    return image;
#endif
}

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto value = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return value;
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('A')))
        qFatal("labels_parity imports output [filter]; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString &kind : {QString("ELabel"), QString("EFloatLabel"), QString("EIftaLabel")})
        for (bool dark : {false, true})
            for (int size : {0, 1, 2})
#ifdef EUI_LABELS_INHERITED
                for (const QString &variant :
                     {QString("align-right"), QString("align-center"), QString("italic-overflow")})
#else
                for (const QString &variant : {QString("default"),
                                               QString("filled"),
                                               QString("focused"),
                                               QString("disabled-target"),
                                               QString("disabled-wrapper"),
                                               QString("readonly"),
                                               QString("password"),
                                               QString("placeholder"),
                                               QString("unicode"),
                                               QString("long-label"),
                                               QString("narrow"),
                                               QString("zero-width"),
                                               QString("zero-height"),
                                               QString("tall"),
                                               QString("fixed"),
                                               QString("no-control"),
                                               QString("target-none"),
                                               QString("filled-override-true"),
                                               QString("filled-override-false"),
                                               QString("theme-change")})
#endif
                {
#ifdef EUI_LABELS_INHERITED
                    if (kind != "ELabel")
                        continue;
#endif
                    const auto name = QString("%1-%2-%3-%4").arg(kind, dark ? "dark" : "light").arg(size).arg(variant);
                    if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                        continue;
                    EUI::ETheme::instance()->setDark(dark);
                    QString labelText = variant == "unicode" ? QString::fromUtf8("联系 é 🙂")
                                        : variant == "long-label" || variant == "narrow" || variant.startsWith("align-")
                                            ? QString("A long account label that crosses its field")
                                        : variant == "italic-overflow" ? QString("ffff italic text")
                                                                       : QString("Account");
                    const QString fieldText =
                        variant == "filled" || variant == "target-none" || variant == "filled-override-false" ? "Value"
                                                                                                              : "";
                    const QString hint = variant == "placeholder" ? "Enter account" : "";
                    const auto labelJson =
                        QString::fromUtf8(QJsonDocument(QJsonArray{labelText}).toJson(QJsonDocument::Compact));
                    const auto textJson =
                        QString::fromUtf8(QJsonDocument(QJsonArray{fieldText}).toJson(QJsonDocument::Compact));
                    const bool fixedLabelWidth = variant == "zero-width" || variant == "narrow" ||
                                                 variant.startsWith("align-") || variant == "italic-overflow";
                    const int width = variant == "zero-width" ? 0 : fixedLabelWidth ? 65 : 220;
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    QString body;
                    if (kind == "ELabel")
                        body = QString("ELabel{objectName:'reference';x:20;y:40;text:(%1)[0];size:%2;target:field}"
                                       "EInput{id:field;objectName:'field';x:20;y:100;width:%3;size:%2;text:(%4)[0]}")
                                   .arg(labelJson)
                                   .arg(size)
                                   .arg(width)
                                   .arg(textJson);
                    else
                        body = QString("%1{objectName:'reference';x:20;y:40;width:%2;text:(%3)[0];"
                                       "EInput{id:field;objectName:'field';width:parent.width;size:%4;text:(%5)[0]}}")
                                   .arg(kind)
                                   .arg(width)
                                   .arg(labelJson)
                                   .arg(size)
                                   .arg(textJson);
                    if (variant == "no-control")
                        body = kind == "ELabel"
                                   ? QString("ELabel{objectName:'reference';x:20;y:40;text:(%1)[0];size:%2}")
                                         .arg(labelJson)
                                         .arg(size)
                                   : QString("%1{objectName:'reference';x:20;y:40;width:%2;text:(%3)[0]}")
                                         .arg(kind)
                                         .arg(width)
                                         .arg(labelJson);
                    component.setData(
                        QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:420;height:252;focus:true;"
                                "color:ETheme.dark?'#141414':'white';Component.onCompleted:{ETheme.setDark(%1);ELocale."
                                "language='en'}%2}")
                            .arg(dark ? "true" : "false", body)
                            .toUtf8(),
                        QUrl());
                    auto *scene = component.create();
                    if (!scene)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, scene);
                    view.resize(420, 252);
                    view.show();
                    auto *reference = scene->findChild<QQuickItem *>("reference");
                    auto *field     = scene->findChild<QQuickItem *>("field");
                    if (kind == "ELabel" && fixedLabelWidth)
                        reference->setWidth(width);
                    if (variant == "align-right")
                        evaluate(reference, "horizontalAlignment=Text.AlignRight");
                    if (variant == "align-center")
                        evaluate(reference, "horizontalAlignment=Text.AlignHCenter");
                    if (variant == "italic-overflow")
                        evaluate(reference, "font.italic=true");
                    QWidget owner;
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.setAttribute(Qt::WA_ShowWithoutActivating);
                    owner.setAutoFillBackground(true);
                    owner.resize(420, 252);
                    auto palette = owner.palette();
                    palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                    owner.setPalette(palette);
                    QWidget *wrapper;
                    EUI::EFloatLabel *floating = nullptr;
                    EUI::ELabel *nativeLabel   = nullptr;
                    if (kind == "ELabel")
                    {
                        nativeLabel = new EUI::ELabel(&owner);
                        nativeLabel->setSize(EUI::ESize(size));
                        nativeLabel->setText(labelText);
                        if (variant == "align-right")
                            nativeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
                        if (variant == "align-center")
                            nativeLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
                        if (variant == "italic-overflow")
                        {
                            auto font = nativeLabel->font();
                            font.setItalic(true);
                            nativeLabel->setFont(font);
                        }
                        wrapper = nativeLabel;
                    }
                    else
                    {
                        floating = kind == "EIftaLabel" ? new EUI::EIftaLabel(&owner) : new EUI::EFloatLabel(&owner);
                        floating->setLabel(labelText);
                        wrapper     = floating;
                        nativeLabel = floating->findChild<EUI::ELabel *>();
                    }
                    EUI::EInput *nativeField = nullptr;
                    if (variant != "no-control")
                    {
                        nativeField = new EUI::EInput(&owner);
                        nativeField->setSize(EUI::ESize(size));
                        nativeField->setText(fieldText);
                        if (floating)
                            floating->setControl(nativeField);
                        else
                        {
                            nativeField->setGeometry(20, 100, width, nativeField->sizeHint().height());
                            nativeLabel->setTarget(nativeField);
                        }
                    }
                    wrapper->setGeometry(20,
                                         40,
                                         kind == "ELabel" && !fixedLabelWidth ? wrapper->sizeHint().width() : width,
                                         wrapper->sizeHint().height());
                    if (variant == "disabled-wrapper")
                    {
                        reference->setEnabled(false);
                        wrapper->setEnabled(false);
                    }
                    if (field)
                    {
                        if (variant == "disabled-target")
                        {
                            field->setEnabled(false);
                            nativeField->setEnabled(false);
                        }
                        if (variant == "readonly")
                        {
                            field->setProperty("readOnly", true);
                            nativeField->setReadOnly(true);
                        }
                        if (variant == "password")
                        {
                            evaluate(field, "echoMode=TextInput.Password;text='secret'");
                            nativeField->setEchoMode(QLineEdit::Password);
                            nativeField->setText("secret");
                        }
                        if (variant == "placeholder")
                        {
                            field->setProperty("placeholderText", hint);
                            nativeField->setPlaceholderText(hint);
                        }
                    }
                    if (variant == "fixed" && floating)
                    {
                        reference->setProperty("fixed", true);
                        floating->setFixed(true);
                    }
                    if (variant.startsWith("filled-override") && floating)
                    {
                        const bool value = variant.endsWith("true");
                        reference->setProperty("filled", value);
                        floating->setProperty("filled", value);
                    }
                    if (variant == "target-none")
                    {
                        reference->setProperty("target", QVariant::fromValue<QQuickItem *>(nullptr));
                        if (floating)
                            floating->setProperty("target", QVariant::fromValue<QWidget *>(nullptr));
                        else
                            nativeLabel->setTarget(nullptr);
                    }
                    if (variant == "zero-height" || variant == "tall")
                    {
                        const int height = variant == "tall" ? 95 : 0;
                        reference->setHeight(height);
                        wrapper->resize(wrapper->width(), height);
                    }
                    else
                        wrapper->setGeometry(20,
                                             40,
                                             kind == "ELabel" && !fixedLabelWidth ? wrapper->sizeHint().width() : width,
                                             wrapper->sizeHint().height());
                    owner.show();
                    QTest::qWait(30);
                    view.resize(420, 252);
                    if (variant == "focused" && field)
                    {
                        QApplication::setActiveWindow(&owner);
                        nativeField->setFocus();
                        evaluate(field, "forceActiveFocus()");
                    }
                    else
                    {
                        if (nativeField)
                            nativeField->clearFocus();
                        evaluate(scene, "forceActiveFocus()");
                    }
                    if (variant == "theme-change")
                    {
                        evaluate(scene, "ETheme.setDark(!ETheme.dark);ETheme.setDark(!ETheme.dark)");
                        EUI::ETheme::instance()->setDark(!dark);
                        EUI::ETheme::instance()->setDark(dark);
                    }
                    QQuickItem *referenceLabel = kind == "ELabel" ? reference : nullptr;
                    if (!referenceLabel)
                        for (auto *child : reference->findChildren<QQuickItem *>())
                            if (child->metaObject()->className() == QByteArray("ELabel_QMLTYPE_0") ||
                                QString(child->metaObject()->className()).startsWith("ELabel_QMLTYPE"))
                            {
                                referenceLabel = child;
                                break;
                            }
                    if (!referenceLabel)
                        qFatal("Reference label unavailable");
                    QTest::qWait(180);
                    int settledAfter   = 180;
                    const auto settled = [&]
                    {
                        if (!floating)
                            return true;
                        const bool raised   = reference->property("raised").toBool();
                        const bool fixed    = reference->property("fixed").toBool();
                        const int pixelSize = QQmlProperty::read(referenceLabel, "font").value<QFont>().pixelSize();
                        const qreal y       = raised ? fixed ? 5 : 0
                                                     : 18 + (qMax(qreal(0), reference->height() - (fixed ? 0 : 18)) -
                                                       referenceLabel->height()) /
                                                          2;
                        return pixelSize == (raised ? 11 : 14) && qAbs(referenceLabel->y() - y) < .000001;
                    };
                    while (!settled() && settledAfter < 480)
                    {
                        QTest::qWait(20);
                        settledAfter += 20;
                    }
                    const auto expected = capture(view).convertToFormat(QImage::Format_ARGB32);
                    const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    if (expected.size() != actual.size() || expected.devicePixelRatio() != actual.devicePixelRatio())
                        qFatal("Labels physical dimensions/DPR differ");
                    int different = 0, maximum = 0;
                    for (int y = 0; y < actual.height(); ++y)
                        for (int x = 0; x < actual.width(); ++x)
                        {
                            const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                            const int delta = qMax(qAbs(a.alpha() - b.alpha()),
                                                   qMax(qAbs(a.red() - b.red()),
                                                        qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                            different += delta != 0;
                            maximum = qMax(maximum, delta);
                        }
                    const auto referenceFont = QQmlProperty::read(referenceLabel, "font").value<QFont>();
                    bool state = settled() && qRound(reference->implicitWidth()) == wrapper->sizeHint().width() &&
                                 qRound(reference->implicitHeight()) == wrapper->sizeHint().height() &&
                                 qRound(reference->height()) == wrapper->height();
                    if (floating)
                        state = state && reference->property("raised").toBool() == floating->raised() &&
                                reference->property("filled").toBool() == floating->filled();
                    const bool passed = state && !different;
                    failures += !passed;
                    samples.append(QJsonObject{
                        {"case", name},
                        {"passed", passed},
                        {"statePassed", state},
                        {"differentPixels", different},
                        {"maxRgbaDelta", maximum},
                        {"settledAfter", settledAfter},
                        {"referenceImplicitWidth", reference->implicitWidth()},
                        {"referenceImplicitHeight", reference->implicitHeight()},
                        {"widgetsHintWidth", wrapper->sizeHint().width()},
                        {"widgetsHintHeight", wrapper->sizeHint().height()},
                        {"referenceHeight", reference->height()},
                        {"widgetsHeight", wrapper->height()},
                        {"referenceLabelX", referenceLabel->x()},
                        {"referenceLabelY", referenceLabel->y()},
                        {"widgetsLabelX", nativeLabel->x()},
                        {"widgetsLabelY", nativeLabel->y()},
                        {"referenceLabelWidth", referenceLabel->width()},
                        {"referenceLabelHeight", referenceLabel->height()},
                        {"widgetsLabelWidth", nativeLabel->width()},
                        {"widgetsLabelHeight", nativeLabel->height()},
                        {"referenceFont", QFontInfo(referenceFont).family()},
                        {"referencePixelSize", referenceFont.pixelSize()},
                        {"widgetsFont", QFontInfo(nativeLabel->font()).family()},
                        {"widgetsPixelSize", nativeLabel->font().pixelSize()},
                        {"referenceRaised", reference->property("raised").toBool()},
                        {"widgetsRaised", floating && floating->raised()},
                        {"referenceFilled", reference->property("filled").toBool()},
                        {"widgetsFilled", floating && floating->filled()},
                        {"referenceFieldY", field ? field->mapToItem(reference, QPointF()).y() : 0},
                        {"widgetsFieldY",
                         nativeField ? wrapper->mapFromGlobal(nativeField->mapToGlobal(QPoint())).y() : 0},
                        {"referenceFieldHeight", field ? field->height() : 0},
                        {"widgetsFieldHeight", nativeField ? nativeField->height() : 0},
                        {"referencePadding", field ? field->property("topPadding").toReal() : 0},
                        {"widgetsPadding", nativeField ? nativeField->property("euiLabelPadding").toInt() : 0}});
                    expected.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"imageTolerance", 0},
                                           {"fontGlyphVerified", true},
                                           {"samples", samples},
                                           {"total", samples.size()},
                                           {"failures", failures}})
                     .toJson());
    return failures ? 1 : 0;
}
