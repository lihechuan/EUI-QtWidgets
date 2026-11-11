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
    for (const QString &kind : {QString("EFloatLabel"), QString("EIftaLabel")})
        for (bool dark : {false, true})
            for (int size : {0, 1, 2})
                for (const QString &variant : {QString("select-empty"),
                                               QString("select-filled"),
                                               QString("textarea-empty"),
                                               QString("textarea-filled")})
                {
                    const auto name = QString("%1-%2-%3-%4").arg(kind, dark ? "dark" : "light").arg(size).arg(variant);
                    if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                        continue;
                    EUI::ETheme::instance()->setDark(dark);
                    QString labelText       = variant == "unicode" ? QString::fromUtf8("联系 é 🙂")
                                              : variant == "long-label"
                                                  ? QString("A long account label that crosses its field")
                                                  : QString("Account");
                    const QString fieldText = variant.endsWith("filled") ? "Value" : "";
                    const QString hint      = variant == "placeholder" ? "Enter account" : "";
                    const auto labelJson =
                        QString::fromUtf8(QJsonDocument(QJsonArray{labelText}).toJson(QJsonDocument::Compact));
                    const auto textJson =
                        QString::fromUtf8(QJsonDocument(QJsonArray{fieldText}).toJson(QJsonDocument::Compact));
                    const int width = variant == "zero-width" ? 0 : variant == "narrow" ? 65 : 220;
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
                    if (variant.startsWith("select-"))
                        body.replace(
                            QString("EInput{id:field;objectName:'field';width:parent.width;size:%1;text:(%2)[0]}")
                                .arg(size)
                                .arg(textJson),
                            QString("ESelect{id:field;objectName:'field';width:parent.width;size:%1;placeholderText:'';"
                                    "textRole:'label';valueRole:'value';model:[{label:'Value',value:'v'}];value:%2}")
                                .arg(size)
                                .arg(fieldText.isEmpty() ? "undefined" : "'v'"));
                    if (variant.startsWith("textarea-"))
                        body.replace("EInput{id:field;", "ETextArea{id:field;");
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
                        wrapper = nativeLabel;
                    }
                    else
                    {
                        floating = kind == "EIftaLabel" ? new EUI::EIftaLabel(&owner) : new EUI::EFloatLabel(&owner);
                        floating->setLabel(labelText);
                        wrapper     = floating;
                        nativeLabel = floating->findChild<EUI::ELabel *>();
                    }
                    QWidget *nativeField = nullptr;
                    if (variant != "no-control")
                    {
                        if (variant.startsWith("select-"))
                        {
                            auto *select = new EUI::ESelect(&owner);
                            select->setSize(EUI::ESize(size));
                            select->setPlaceholderText("");
                            select->setOptions({QVariantMap{{"label", "Value"}, {"value", "v"}}});
                            if (!fieldText.isEmpty())
                                select->setValue("v");
                            nativeField = select;
                        }
                        else
                        {
                            auto *area = new EUI::ETextArea(&owner);
                            area->setSize(EUI::ESize(size));
                            area->setPlainText(fieldText);
                            nativeField = area;
                        }
                        if (floating)
                            floating->setControl(nativeField);
                        else
                        {
                            nativeField->setGeometry(20, 100, width, nativeField->sizeHint().height());
                            nativeLabel->setTarget(nativeField);
                        }
                    }
                    wrapper->setGeometry(
                        20, 40, kind == "ELabel" ? wrapper->sizeHint().width() : width, wrapper->sizeHint().height());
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
                            nativeField->setProperty("readOnly", true);
                        }
                        if (variant == "password")
                        {
                            evaluate(field, "echoMode=TextInput.Password;text='secret'");
                            nativeField->setProperty("echoMode", QLineEdit::Password);
                            nativeField->setProperty("text", "secret");
                        }
                        if (variant == "placeholder")
                        {
                            field->setProperty("placeholderText", hint);
                            nativeField->setProperty("placeholderText", hint);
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
                            floating->setControl(nullptr);
                        else
                            nativeLabel->setTarget(nullptr);
                    }
                    if (variant == "zero-height" || variant == "tall")
                    {
                        const int height = variant == "tall" ? 95 : 0;
                        reference->setHeight(height);
                        wrapper->resize(wrapper->width(), height);
                    }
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
                    QTest::qWait(180);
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
                    const auto referenceFont = QQmlProperty::read(referenceLabel, "font").value<QFont>();
                    bool state               = qRound(reference->implicitWidth()) == wrapper->sizeHint().width() &&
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
