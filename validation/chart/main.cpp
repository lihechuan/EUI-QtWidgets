#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QLocale>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickPaintedItem>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EChart.h"
#include "style/ETheme.h"

namespace
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
class ReferenceRenderControl : public QQuickRenderControl
{
public:
    explicit ReferenceRenderControl(QWindow *window) : m_window(window) {}

    QWindow *renderWindow(QPoint *offset) override
    {
        if (offset)
            *offset = QPoint();
        return m_window;
    }

private:
    QWindow *m_window;
};
#endif
QVariantList modelFor(const QString &variant)
{
    if (variant == "empty")
        return {};
    if (variant == "single")
        return {5};
    if (variant == "single-negative")
        return {-5};
    if (variant == "zero")
        return {0, 0, 0};
    if (variant == "flat")
        return {7, 7, 7, 7};
    if (variant == "negative")
        return {-16, -28, -21, -35, -30};
    if (variant == "mixed")
        return {-16, 28, -21, 35, -30};
    if (variant == "decimal")
        return {.03, .001, .02, -.009};
    if (variant == "extremes")
        return {-1e308, 1e308};
    if (variant == "nonfinite")
        return {qQNaN(), qInf(), -qInf(), 17, -5};
    if (variant == "tiny-values")
        return {-1e-308, 1e-308};
    if (variant == "invalid")
        return {QVariant(), QString("oops"), QVariantMap{{"label", "missing"}}, QVariantMap{{"value", "bad"}}};
    if (variant == "numeric-strings")
        return {QString("3.5"), QString("-2"), QString(""), QString("0x10"), true, false};
    if (variant == "skipped")
        return {1, QString("bad"), -3, QVariant(), QVariantMap{{"value", 6}, {"label", "last"}}};
    if (variant == "labels")
        return {QVariantMap{{"label", QString::fromUtf8("一月")}, {"value", 9}},
                QVariantMap{{"label", "Long label over the cell width"}, {"value", 17}},
                QVariantMap{{"label", "<b>plain</b>"}, {"value", -4}}};
    if (variant == "many" || variant == "many-negative")
    {
        QVariantList model;
        for (int i = 0; i < 1664; ++i)
            model.append((i % 2 ? 100 : 0) - (variant == "many-negative" ? 50 : 0));
        return model;
    }
    return {QVariantMap{{"label", "Mon"}, {"value", 16}},
            QVariantMap{{"label", "Tue"}, {"value", 28}},
            QVariantMap{{"label", "Wed"}, {"value", 21}},
            QVariantMap{{"label", "Thu"}, {"value", 35}},
            QVariantMap{{"label", "Fri"}, {"value", 30}}};
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("chart_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int type : {0, 1, 2})
            for (const QString variant : {"default",
                                          "empty",
                                          "single",
                                          "single-negative",
                                          "zero",
                                          "flat",
                                          "negative",
                                          "mixed",
                                          "decimal",
                                          "extremes",
                                          "nonfinite",
                                          "tiny-values",
                                          "invalid",
                                          "numeric-strings",
                                          "skipped",
                                          "labels",
                                          "many",
                                          "many-negative",
                                          "color",
                                          "alpha",
                                          "transparent",
                                          "grid-color",
                                          "text-color",
                                          "no-grid",
                                          "no-text",
                                          "clear-color",
                                          "clear-grid",
                                          "clear-text",
                                          "disabled",
                                          "hidden",
                                          "hover",
                                          "pressed",
                                          "right-click",
                                          "outside-click",
                                          "disabled-click",
                                          "keyboard",
                                          "odd",
                                          "small",
                                          "narrow",
                                          "tiny",
                                          "zero-size",
                                          "resize",
                                          "replace",
                                          "clear",
                                          "type-change",
                                          "invalid-type-negative",
                                          "invalid-type-high",
                                          "theme-change",
                                          "color-theme",
                                          "clear-color-theme",
                                          "same-color-theme",
                                          "property-type",
                                          "locale",
                                          "font",
                                          "same-model"})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(type).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                QLocale::setDefault(QLocale(variant == "locale" ? "de_DE" : "en_US"));
                EUI::ETheme::instance()->setDark(dark);
                QSize extent(480, 260);
                if (variant == "odd")
                    extent = QSize(481, 261);
                if (variant == "small")
                    extent = QSize(160, 90);
                if (variant == "narrow")
                    extent = QSize(65, 64);
                if (variant == "tiny")
                    extent = QSize(64, 44);
                if (variant == "zero-size")
                    extent = QSize(0, 0);
                auto model = modelFor(variant);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                QQmlEngine referenceEngine;
                QWindow renderHost;
                renderHost.setFlag(Qt::Tool);
                renderHost.setFlag(Qt::WindowDoesNotAcceptFocus);
                renderHost.setScreen(QGuiApplication::primaryScreen());
                renderHost.resize(560, 336);
                renderHost.show();
                ReferenceRenderControl rendering(&renderHost);
                QQuickWindow view(&rendering);
                auto *engine = &referenceEngine;
#else
                QQuickView view;
                view.setOpacity(0);
                auto *engine = view.engine();
#endif
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                engine->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(engine);
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:560;height:336;"
                            "color:'%1';Component.onCompleted:ETheme.setDark(%2);"
                            "EChart{objectName:'tested';x:24;y:24;width:%3;height:%4;type:%5;model:%6}}")
                        .arg(dark ? "#141414" : "white", dark ? "true" : "false")
                        .arg(extent.width())
                        .arg(extent.height())
                        .arg(type)
                        .arg(QString::fromUtf8(
                            QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact)))
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                auto *reference = root->findChild<QQuickPaintedItem *>("tested");
                if (!reference)
                    qFatal("Missing actual EChart renderer");
                reference->setProperty("model", model);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                auto *rootItem = qobject_cast<QQuickItem *>(root);
                rootItem->setParent(view.contentItem());
                rootItem->setParentItem(view.contentItem());
                rendering.initialize(nullptr);
#else
                view.setContent(QUrl(), &component, root);
#endif
                view.resize(560, 336);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(560, 336);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::EChart widget(&owner);
                widget.setGeometry(QRect(QPoint(24, 24), extent));
                widget.setType(type);
                widget.setModel(model);
                QSignalSpy originalChanged(reference, SIGNAL(changed()));
                QSignalSpy nativeChanged(&widget, &EUI::EChart::changed);
                QSignalSpy clicked(&widget, &EUI::EChart::pointClicked);
                const auto setColor = [&](const QString &property, const QColor &value)
                {
                    QQmlProperty::write(reference, property, value);
                    if (property == "color")
                        widget.setColor(value);
                    else if (property == "gridColor")
                        widget.setGridColor(value);
                    else
                        widget.setTextColor(value);
                };
                if (variant == "color" || variant == "alpha" || variant == "transparent")
                    setColor("color",
                             QColor(variant == "color"   ? "#c14158"
                                    : variant == "alpha" ? "#806080c0"
                                                         : "transparent"));
                if (variant == "grid-color" || variant == "no-grid")
                    setColor("gridColor", QColor(variant == "grid-color" ? "#40a060" : "transparent"));
                if (variant == "text-color" || variant == "no-text")
                    setColor("textColor", QColor(variant == "text-color" ? "#c05090" : "transparent"));
                if (variant.startsWith("clear-"))
                {
                    const QString property = variant.startsWith("clear-color") ? "color"
                                             : variant == "clear-grid"         ? "gridColor"
                                                                               : "textColor";
                    setColor(property, QColor("#c14158"));
                    setColor(property, QColor());
                }
                if (variant == "color-theme")
                    setColor("color", QColor("#c14158"));
                if (variant == "same-color-theme")
                    setColor("gridColor", reference->property("gridColor").value<QColor>());
                if (variant == "disabled" || variant == "disabled-click")
                {
                    reference->setEnabled(false);
                    widget.setEnabled(false);
                }
                if (variant == "hidden")
                    reference->setVisible(false);
                if (variant == "font")
                {
                    auto font = widget.font();
                    font.setFamily("Arial");
                    font.setBold(true);
                    widget.setFont(font);
                }
                owner.show();
                widget.setVisible(variant != "hidden");
                QTest::qWait(20);
                if (view.size() != QSize(560, 336))
                    view.resize(560, 336);
                if (variant == "resize")
                {
                    reference->setSize(QSizeF(359, 183));
                    widget.resize(359, 183);
                }
                if (variant == "replace" || variant == "clear" || variant == "same-model")
                {
                    model = variant == "clear"        ? QVariantList{}
                            : variant == "same-model" ? model
                                                      : QVariantList{17, -8, 40};
                    reference->setProperty("model", model);
                    widget.setModel(model);
                }
                if (variant == "type-change" || variant.startsWith("invalid-type-"))
                {
                    const int changedType = variant == "invalid-type-negative" ? -4
                                            : variant == "invalid-type-high"   ? 9
                                                                               : (type + 1) % 3;
                    reference->setProperty("type", changedType);
                    widget.setType(changedType);
                }
                if (variant == "property-type")
                {
                    reference->setProperty("type", (type + 1) % 3);
                    widget.setProperty("type", (type + 1) % 3);
                }
                if (variant.endsWith("theme") || variant == "theme-change")
                {
                    QQmlExpression change(
                        qmlContext(reference), reference, QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                    change.evaluate();
                    EUI::ETheme::instance()->setDark(!dark);
                }
                if (variant == "hover" || variant == "pressed")
                {
                    QTest::mouseMove(&view, QPoint(24, 24) + widget.rect().center());
                    QTest::mouseMove(&widget, widget.rect().center());
                    if (variant == "pressed")
                    {
                        QTest::mouseClick(
                            &view, Qt::LeftButton, Qt::NoModifier, QPoint(24, 24) + widget.rect().center());
                        QTest::mouseClick(&widget, Qt::LeftButton, Qt::NoModifier, widget.rect().center());
                    }
                }
                if (variant == "right-click" || variant == "outside-click" || variant == "disabled-click")
                {
                    const auto position = variant == "outside-click" ? QPoint(1, 1) : widget.rect().center();
                    const auto button   = variant == "right-click" ? Qt::RightButton : Qt::LeftButton;
                    QTest::mouseClick(&view, button, Qt::NoModifier, QPoint(24, 24) + position);
                    QTest::mouseClick(&widget, button, Qt::NoModifier, position);
                }
                if (variant == "keyboard")
                {
                    QTest::keyClick(&view, Qt::Key_Right);
                    QTest::keyClick(&widget, Qt::Key_Right);
                }
                QTest::qWait(10);
                QImage original;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                original = rendering.grab();
#else
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timeout");
                original = capture->image();
#endif
                original          = original.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (original.size() != actual.size())
                    qFatal("Capture dimensions mismatch");
                int different = 0, maximum = 0;
                for (int y = 0; y < original.height(); ++y)
                {
                    const auto *expected = reinterpret_cast<const QRgb *>(original.constScanLine(y));
                    const auto *pixels   = reinterpret_cast<const QRgb *>(actual.constScanLine(y));
                    for (int x = 0; x < original.width(); ++x)
                    {
                        const auto a = expected[x], b = pixels[x];
                        if (a == b)
                            continue;
                        const int delta = qMax(qAbs(qAlpha(a) - qAlpha(b)),
                                               qMax(qAbs(qRed(a) - qRed(b)),
                                                    qMax(qAbs(qGreen(a) - qGreen(b)), qAbs(qBlue(a) - qBlue(b)))));
                        ++different;
                        maximum = qMax(maximum, delta);
                    }
                }
                const bool state =
                    int(widget.type()) == reference->property("type").toInt() &&
                    widget.color() == reference->property("color").value<QColor>() &&
                    widget.gridColor() == reference->property("gridColor").value<QColor>() &&
                    widget.textColor() == reference->property("textColor").value<QColor>() &&
                    QJsonArray::fromVariantList(widget.model()) ==
                        QJsonArray::fromVariantList(reference->property("model").toList()) &&
                    widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
                const bool signalsMatched = originalChanged.size() == nativeChanged.size();
                const bool clickExtension =
                    clicked.size() == (variant == "pressed" ? 1 : 0) &&
                    (clicked.isEmpty() || (clicked.first()[0].toInt() == 2 && clicked.first()[1] == model[2]));
                const bool propertyType =
                    variant != "property-type" || widget.metaObject()->indexOfProperty("type") >= 0;
                int referenceTextPixels = 0, widgetsTextPixels = 0;
                if (variant == "default")
                {
                    const auto area       = QRect(24, 24, 44, extent.height() - 16);
                    const qreal dpr       = owner.devicePixelRatioF();
                    const auto background = QColor(dark ? "#141414" : "white");
                    for (int y = qRound(area.top() * dpr); y < qRound((area.y() + area.height()) * dpr); ++y)
                        for (int x = qRound(area.left() * dpr); x < qRound((area.x() + area.width()) * dpr); ++x)
                        {
                            referenceTextPixels += original.pixelColor(x, y) != background;
                            widgetsTextPixels += actual.pixelColor(x, y) != background;
                        }
                }
                const bool textVisible = variant != "default" || referenceTextPixels > 0 && widgetsTextPixels > 0;
                const bool matched =
                    !different && state && signalsMatched && clickExtension && propertyType && textVisible;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"stateMatched", state},
                                           {"signalsMatched", signalsMatched},
                                           {"clickExtensionMatched", clickExtension},
                                           {"typeAliasMatched", propertyType},
                                           {"axisTextVisible", textVisible},
                                           {"referenceAxisTextPixels", referenceTextPixels},
                                           {"widgetsAxisTextPixels", widgetsTextPixels},
                                           {"referenceChanges", originalChanged.size()},
                                           {"widgetsChanges", nativeChanged.size()},
                                           {"nativePointClicks", clicked.size()},
                                           {"referenceAcceptsMouse", int(reference->acceptedMouseButtons())}});
                auto sample = samples.last().toObject();
                sample.insert("typePropertyExists", widget.metaObject()->indexOfProperty("type") >= 0);
                sample.insert("gridColorMatched",
                              widget.gridColor() == reference->property("gridColor").value<QColor>());
                sample.insert("textColorMatched",
                              widget.textColor() == reference->property("textColor").value<QColor>());
                sample.insert("colorMatched", widget.color() == reference->property("color").value<QColor>());
                samples[samples.size() - 1] = sample;
                if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
                {
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"fontDirectory", qEnvironmentVariable("QT_QPA_FONTDIR")},
                                           {"fontDpi", qEnvironmentVariable("QT_FONT_DPI")},
                                           {"dpr", app.devicePixelRatio()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
