#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QLocale>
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
#include <QQuickItemGrabResult>
#include <private/qquicktext_p_p.h>
#include <private/qsgadaptationlayer_p.h>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "ERate.h"
#include "EIcons.h"
#include "style/ETheme.h"
#include "style/EControlStyle.h"

QJsonArray glyphs(const QTextLayout &layout)
{
    QJsonArray result;
    for (const auto &run : layout.glyphRuns())
    {
        QJsonArray indexes, positions;
        for (auto glyph : run.glyphIndexes())
            indexes.append(int(glyph));
        for (auto point : run.positions())
            positions.append(QJsonArray{point.x(), point.y()});
        result.append(QJsonObject{{"family", run.rawFont().familyName()},
                                  {"size", run.rawFont().pixelSize()},
                                  {"indexes", indexes},
                                  {"positions", positions},
                                  {"flags", int(run.flags())}});
    }
    return result;
}

QJsonArray glyphNodes(QQuickText *label)
{
    QJsonArray result;
    QList<QSGNode *> nodes{QQuickItemPrivate::get(label)->paintNode};
    for (int index = 0; index < nodes.size(); ++index)
    {
        auto *node = nodes[index];
        if (!node)
            continue;
        if (auto *glyph = dynamic_cast<QSGGlyphNode *>(node))
        {
            const auto box = glyph->boundingRect();
            result.append(QJsonArray{box.x(), box.y(), box.width(), box.height()});
        }
        for (auto *child = node->firstChild(); child; child = child->nextSibling())
            nodes.append(child);
    }
    return result;
}

QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto value = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return value;
}

QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Rate software renderer unavailable");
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
    auto grab = view.contentItem()->grabToImage();
    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
    if (grab->image().isNull() && !ready.wait(1500))
        qFatal("Rate capture failed");
    return grab->image();
#endif
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("rate_images imports output [filter]; working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString variant : {"default",
                                          "full",
                                          "half",
                                          "fraction",
                                          "zero",
                                          "readonly",
                                          "disabled",
                                          "disabled-half",
                                          "hover",
                                          "hover-half",
                                          "score",
                                          "score-long",
                                          "score-precision",
                                          "text",
                                          "text-rtl",
                                          "text-unicode",
                                          "text-alpha",
                                          "text-transparent",
                                          "color",
                                          "color-alpha",
                                          "color-transparent",
                                          "void-color",
                                          "disabled-void-color",
                                          "icons",
                                          "half-icon",
                                          "void-icon",
                                          "disabled-void-icon",
                                          "colors",
                                          "color-map",
                                          "spacing-zero",
                                          "spacing-negative",
                                          "spacing-fractional",
                                          "spacing-overlap",
                                          "max-zero",
                                          "max-negative",
                                          "max-one",
                                          "max-eight",
                                          "narrow",
                                          "short",
                                          "zero-width",
                                          "zero-height",
                                          "font-family",
                                          "font-large",
                                          "rtl",
                                          "theme-switch"})
            {
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const QColor background(dark ? "#141414" : "white");
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:500;height:180;color:'%1';"
                            "Component.onCompleted:ETheme.setDark(%2);"
                            "function switchTheme(){ETheme.setDark(%3)}"
                            "ERate{objectName:'rate';x:20;y:30;size:%4;value:2.5}}")
                        .arg(background.name(), dark ? "true" : "false", dark ? "false" : "true")
                        .arg(size)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                auto *reference = root->findChild<QQuickItem *>("rate");
                view.setContent(QUrl(), &component, root);
                view.resize(500, 180);
                view.show();
                view.resize(500, 180);
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(500, 180);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, background);
                owner.setPalette(palette);
                EUI::ERate rate(&owner);
                rate.setSize(EUI::ESize(size));
                rate.setValue(2.5);
                if (variant == "default" || variant == "zero")
                {
                    reference->setProperty("value", 0);
                    rate.setValue(0);
                }
                if (variant == "full" || variant == "half" || variant == "fraction")
                {
                    const qreal value = variant == "full" ? 5 : variant == "half" ? .5 : 2.3;
                    reference->setProperty("value", value);
                    rate.setValue(value);
                }
                if (variant == "readonly")
                {
                    reference->setProperty("readOnly", true);
                    rate.setReadOnly(true);
                }
                if (variant.startsWith("disabled") && !variant.startsWith("disabled-void"))
                {
                    reference->setProperty("enabled", false);
                    rate.setEnabled(false);
                    if (variant == "disabled-half")
                    {
                        reference->setProperty("value", .5);
                        rate.setValue(.5);
                    }
                }
                if (variant.startsWith("score"))
                {
                    reference->setProperty("showScore", true);
                    rate.setShowScore(true);
                    if (variant == "score-long")
                    {
                        reference->setProperty("scoreTemplate", "{value} of {value} very good");
                        rate.setScoreTemplate("{value} of {value} very good");
                    }
                    if (variant == "score-precision")
                    {
                        reference->setProperty("value", 2.123456789);
                        rate.setValue(2.123456789);
                    }
                }
                if (variant.startsWith("text"))
                {
                    const QString text = variant == "text-rtl"       ? QString::fromUtf8("مرحبا بالعالم")
                                         : variant == "text-unicode" ? QString::fromUtf8("Hello 中文 é 🙂")
                                                                     : QString("Very good");
                    reference->setProperty("texts", QStringList{text, text, text, text, text});
                    reference->setProperty("showText", true);
                    rate.setTexts({text, text, text, text, text});
                    rate.setShowText(true);
                    if (variant == "text-alpha" || variant == "text-transparent")
                    {
                        const QColor color(variant == "text-alpha" ? "#806080c0" : "transparent");
                        reference->setProperty("textColor", color);
                        rate.setTextColor(color);
                    }
                }
                if (variant.startsWith("color") && variant != "colors" && variant != "color-map")
                {
                    const QColor color(variant == "color-alpha"         ? "#806080c0"
                                       : variant == "color-transparent" ? "transparent"
                                                                        : "#d1495b");
                    reference->setProperty("activeColor", color);
                    rate.setActiveColor(color);
                }
                if (variant == "void-color" || variant == "disabled-void-color")
                {
                    reference->setProperty("voidColor", QColor("#d1495b"));
                    rate.setVoidColor(QColor("#d1495b"));
                    if (variant == "disabled-void-color")
                    {
                        reference->setProperty("disabledVoidColor", QColor("#806080c0"));
                        reference->setProperty("readOnly", true);
                        rate.setDisabledVoidColor(QColor("#806080c0"));
                        rate.setReadOnly(true);
                    }
                }
                if (variant == "icons" || variant == "half-icon" || variant == "void-icon" ||
                    variant == "disabled-void-icon")
                {
                    const int icon = int(EUI::EIcons::IconType::HEART);
                    if (variant == "icons")
                    {
                        reference->setProperty("icons", QVariantList{icon, icon, icon});
                        rate.setIcons({icon, icon, icon});
                    }
                    else if (variant == "half-icon")
                    {
                        reference->setProperty("halfIcon", icon);
                        rate.setHalfIcon(icon);
                    }
                    else if (variant == "void-icon")
                    {
                        reference->setProperty("voidIcon", icon);
                        rate.setVoidIcon(icon);
                    }
                    else
                    {
                        reference->setProperty("disabledVoidIcon", icon);
                        reference->setProperty("readOnly", true);
                        rate.setDisabledVoidIcon(icon);
                        rate.setReadOnly(true);
                    }
                }
                if (variant == "colors" || variant == "color-map")
                {
                    const QVariant settings = variant == "colors"
                                                  ? QVariant(QVariantList{"red", "green", "blue"})
                                                  : QVariant(QVariantMap{{"2", "red"}, {"4", "green"}, {"5", "blue"}});
                    reference->setProperty("colors", settings);
                    rate.setColorSettings(settings);
                }
                if (variant.startsWith("spacing"))
                {
                    const qreal spacing = variant == "spacing-zero" ? 0 : variant == "spacing-fractional" ? 2.5 : variant == "spacing-overlap" ? -30 : -2;
                    reference->setProperty("spacing", spacing);
                    rate.setSpacing(spacing);
                }
                if (variant.startsWith("max"))
                {
                    const int maximum = variant == "max-zero"       ? 0
                                        : variant == "max-negative" ? -2
                                        : variant == "max-one"      ? 1
                                                                    : 8;
                    reference->setProperty("max", maximum);
                    rate.setMaximum(maximum);
                }
                if (variant.startsWith("font"))
                {
                    auto font = rate.font();
                    if (variant == "font-family")
                        font.setFamily("Arial");
                    else
                        font.setPixelSize(26);
                    rate.setFont(font);
                    QQmlProperty::write(reference, "font", font);
                }
                if (variant == "rtl")
                {
                    rate.setLayoutDirection(Qt::RightToLeft);
                    QQmlProperty::write(reference, "LayoutMirroring.enabled", true);
                    QQmlProperty::write(reference, "LayoutMirroring.childrenInherit", true);
                }
                auto *content = reference->property("contentItem").value<QQuickItem *>();
                QMetaObject::invokeMethod(content, "forceLayout");
                QSize dimensions(qCeil(reference->implicitWidth()), qCeil(reference->implicitHeight()));
                if (variant == "narrow")
                    dimensions.setWidth(55);
                if (variant == "short")
                    dimensions.setHeight(9);
                if (variant == "zero-width")
                    dimensions.setWidth(0);
                if (variant == "zero-height")
                    dimensions.setHeight(0);
                reference->setWidth(dimensions.width());
                reference->setHeight(dimensions.height());
                rate.setGeometry(QRect(QPoint(20, 30), dimensions));
                owner.show();
                QTest::qWait(15);
                QTest::mouseMove(&view, QPoint(490, 170));
                if (reference->property("hoverValue").toDouble() != -1)
                    evaluate(reference, "resetCurrentValue()");
                if (variant.startsWith("hover"))
                {
                    const qreal score = variant == "hover-half" ? 3.5 : 4;
                    evaluate(reference, QString("setCurrentValue(%1)").arg(score));
                    rate.setCurrentValue(score);
                }
                if (variant == "theme-switch")
                {
                    evaluate(root, "switchTheme()");
                    EUI::ETheme::instance()->setDark(!dark);
                }
                QTest::qWait(5);
                const auto original = capture(view).convertToFormat(QImage::Format_ARGB32);
                const auto native   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (original.size() != native.size())
                    qFatal("Rate capture extent mismatch");
                int difference = 0, maxDelta = 0;
                for (int y = 0; y < original.height(); ++y)
                    for (int x = 0; x < original.width(); ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = native.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.alpha() - b.alpha()),
                                               qMax(qAbs(a.red() - b.red()),
                                                    qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                        difference += delta != 0;
                        maxDelta = qMax(maxDelta, delta);
                    }
                const bool geometry = qCeil(reference->implicitWidth()) == rate.sizeHint().width() &&
                                      qCeil(reference->implicitHeight()) == rate.sizeHint().height();
                const bool state   = reference->property("currentScore").toDouble() == rate.currentScore();
                const bool matched = difference == 0 && geometry && state;
                QFont referenceFont;
                QQuickText *label = nullptr;
                for (auto *child : reference->childItems())
                    if (child->metaObject()->indexOfProperty("font") >= 0)
                    {
                        referenceFont = child->property("font").value<QFont>();
                        label         = qobject_cast<QQuickText *>(child);
                    }
                const auto nativeFont = EUI::EControlStyle::font(1);
                QJsonArray referenceGlyphs, nativeGlyphs;
                if (label && (variant == "text-rtl" || variant == "text-unicode"))
                {
                    referenceGlyphs = glyphs(static_cast<QQuickTextPrivate *>(QQuickItemPrivate::get(label))->layout);
                    QTextLayout layout(label->text(), nativeFont);
                    QTextOption option;
                    option.setUseDesignMetrics(true);
                    option.setWrapMode(QTextOption::NoWrap);
                    option.setAlignment(Qt::AlignLeft);
                    layout.setTextOption(option);
                    layout.beginLayout();
                    auto line = layout.createLine();
                    line.setLineWidth(EUI::EControlStyle::textSize(label->text(), nativeFont).width());
                    layout.endLayout();
                    nativeGlyphs = glyphs(layout);
                }
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                native.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", difference},
                                           {"maxDelta", maxDelta},
                                           {"geometryMatched", geometry},
                                           {"stateMatched", state},
                                           {"referenceWidth", reference->implicitWidth()},
                                           {"widgetsWidth", rate.sizeHint().width()},
                                           {"referenceHeight", reference->implicitHeight()},
                                           {"widgetsHeight", rate.sizeHint().height()},
                                           {"referenceScore", reference->property("currentScore").toDouble()},
                                           {"referenceFont", referenceFont.toString()},
                                           {"widgetsFont", nativeFont.toString()},
                                           {"referenceFontStrategy", int(referenceFont.styleStrategy())},
                                           {"widgetsFontStrategy", int(nativeFont.styleStrategy())},
                                           {"referenceFontHinting", int(referenceFont.hintingPreference())},
                                           {"widgetsFontHinting", int(nativeFont.hintingPreference())},
                                           {"referenceGlyphs", referenceGlyphs},
                                           {"widgetsGlyphs", nativeGlyphs},
                                           {"referenceLabelAlignment", label ? int(label->hAlign()) : -1},
                                           {"referenceGlyphNodes", label ? glyphNodes(label) : QJsonArray()},
                                           {"widgetsScore", rate.currentScore()}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rate image report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", qApp->devicePixelRatio()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    return failures ? 1 : 0;
}
