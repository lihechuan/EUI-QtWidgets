#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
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
#include "EInput.h"
#include "EInputGroup.h"
#include "style/ETheme.h"

#ifdef EUI_INPUT_GROUP_LAYOUT_PROPOSAL
#include "../../../build/input-group-layout-proposal.h"
using InputGroupUnderTest = InputGroupProposal;
#else
using InputGroupUnderTest = EUI::EInputGroup;
#endif

static QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Input group software renderer unavailable");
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
        qFatal("Input group window capture failed");
    image.setDevicePixelRatio(view.devicePixelRatio());
    return image;
#endif
}

static void evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('A')))
        qFatal("input_group_images imports output [filter]; offscreen and real font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("natural"),
                                           QString("wide"),
                                           QString("narrow"),
                                           QString("zero-width"),
                                           QString("zero-height"),
                                           QString("tall"),
                                           QString("fixed-input"),
                                           QString("fractional-gap"),
                                           QString("negative-gap"),
                                           QString("rtl"),
                                           QString("hidden"),
                                           QString("disabled"),
                                           QString("focused"),
                                           QString("unicode"),
                                           QString("dynamic-hide"),
                                           QString("dynamic-text")})
            {
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const qreal spacing  = variant == "fractional-gap" ? 2.5 : variant == "negative-gap" ? -3.5 : 8;
                const int width      = variant == "zero-width" ? 0
                                       : variant == "narrow"   ? 75
                                       : variant == "natural"  ? -1
                                                               : 360;
                const int height     = variant == "zero-height" ? 0 : variant == "tall" ? 95 : -1;
                const bool fill      = variant != "fixed-input";
                const QString suffix = variant == "unicode" ? QString::fromUtf8("联系 é 🙂") : QString(".cn");
                const auto encoded =
                    QString::fromUtf8(QJsonDocument(QJsonArray{suffix}).toJson(QJsonDocument::Compact));
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nimport QtQuick.Layouts 1.15\n"
                            "Rectangle{width:420;height:252;focus:true;color:ETheme.dark?'#141414':'white';"
                            "Component.onCompleted:{ETheme.setDark(%1);ELocale.language='en'}"
                            "EInputGroup{objectName:'group';x:20;y:40;spacing:%2;width:%3;height:%4;"
                            "EText{objectName:'prefix';text:'https://';size:%5}"
                            "EInput{objectName:'field';text:'easy-ui';size:%5;Layout.fillWidth:%6}"
                            "EText{objectName:'suffix';text:(%7)[0];size:%5}}}")
                        .arg(dark ? "true" : "false",
                             QString::number(spacing),
                             width < 0 ? "implicitWidth" : QString::number(width),
                             height < 0 ? "implicitHeight" : QString::number(height),
                             QString::number(size),
                             fill ? "true" : "false",
                             encoded)
                        .toUtf8(),
                    QUrl());
                auto *scene = component.create();
                if (!scene)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, scene);
                auto *group       = scene->findChild<QQuickItem *>("group");
                auto *sourceField = scene->findChild<QQuickItem *>("field");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                owner.resize(420, 252);
                InputGroupUnderTest native(&owner);
                native.contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
                native.setSpacing(spacing);
                auto *prefix = new EUI::EText("https://");
                prefix->setObjectName("prefix");
                prefix->setSize(EUI::ESize(size));
                prefix->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                auto *field = new EUI::EInput;
                field->setObjectName("field");
                field->setSize(EUI::ESize(size));
                field->setText("easy-ui");
                field->setSizePolicy(fill ? QSizePolicy::Expanding : QSizePolicy::Fixed, QSizePolicy::Fixed);
                auto *ending = new EUI::EText(suffix);
                ending->setObjectName("suffix");
                ending->setSize(EUI::ESize(size));
                ending->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                native.addWidget(prefix);
                native.addWidget(field, fill ? 1 : 0);
                native.addWidget(ending);
                native.setGeometry(20,
                                   40,
                                   width < 0 ? native.sizeHint().width() : width,
                                   height < 0 ? native.sizeHint().height() : height);
                if (variant == "hidden")
                {
                    scene->findChild<QQuickItem *>("suffix")->setVisible(false);
                    ending->hide();
                }
                if (variant == "disabled")
                {
                    group->setEnabled(false);
                    native.setEnabled(false);
                }
                if (variant == "rtl")
                {
                    group->childItems().first()->setProperty("layoutDirection", Qt::RightToLeft);
                    native.setLayoutDirection(Qt::RightToLeft);
                }
                view.resize(420, 252);
                view.show();
                owner.show();
                native.show();
                QTest::qWait(30);
                field->clearFocus();
                evaluate(scene, "forceActiveFocus()");
                if (variant == "focused")
                {
                    QApplication::setActiveWindow(&owner);
                    field->setFocus();
                    evaluate(sourceField, "forceActiveFocus()");
                }
                if (variant == "dynamic-hide")
                {
                    scene->findChild<QQuickItem *>("prefix")->setVisible(false);
                    prefix->hide();
                }
                if (variant == "dynamic-text")
                {
                    sourceField->setProperty("text", "updated-name");
                    field->setText("updated-name");
                }
                native.contentLayout()->invalidate();
                native.contentLayout()->activate();
                QTest::qWait(180);
                view.resize(420, 252);
                const auto expected = capture(view).convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (expected.size() != actual.size() || expected.devicePixelRatio() != actual.devicePixelRatio())
                    qFatal("Input group physical dimensions/DPR differ");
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
                bool state = qAbs(group->implicitWidth() - native.sizeHint().width()) < .000001 &&
                             qAbs(group->implicitHeight() - native.sizeHint().height()) < .000001;
                QJsonArray children;
                for (QWidget *child :
                     {static_cast<QWidget *>(prefix), static_cast<QWidget *>(field), static_cast<QWidget *>(ending)})
                {
                    auto *item         = scene->findChild<QQuickItem *>(child->objectName());
                    const bool matched = item->isVisible() == !child->isHidden() &&
                                         (!item->isVisible() || (qAbs(item->x() - child->x()) < .000001 &&
                                                                 qAbs(item->y() - child->y()) < .000001 &&
                                                                 qAbs(item->width() - child->width()) < .000001 &&
                                                                 qAbs(item->height() - child->height()) < .000001));
                    state &= matched;
                    children.append(QJsonObject{{"child", child->objectName()},
                                                {"matched", matched},
                                                {"referenceX", item->x()},
                                                {"referenceY", item->y()},
                                                {"referenceWidth", item->width()},
                                                {"referenceHeight", item->height()},
                                                {"widgetsX", child->x()},
                                                {"widgetsY", child->y()},
                                                {"widgetsWidth", child->width()},
                                                {"widgetsHeight", child->height()}});
                }
                const bool passed = state && !different;
                failures += !passed;
                samples.append(QJsonObject{{"case", name},
                                           {"passed", passed},
                                           {"statePassed", state},
                                           {"differentPixels", different},
                                           {"maxRgbaDelta", maximum},
                                           {"children", children},
                                           {"referenceImplicitWidth", group->implicitWidth()},
                                           {"referenceImplicitHeight", group->implicitHeight()},
                                           {"widgetsHintWidth", native.sizeHint().width()},
                                           {"widgetsHintHeight", native.sizeHint().height()}});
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
