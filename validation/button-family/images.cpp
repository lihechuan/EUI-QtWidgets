#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <cstdio>
#include <QJSValue>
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
#include <QAbstractAnimation>
#include <private/qabstractanimation_p.h>
#define private public
#include <private/qabstractanimationjob_p.h>
#undef private
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EIcon.h"
#include "EIcons.h"
#include "EButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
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

class Swatch : public QWidget
{
public:
    explicit Swatch(QWidget *parent = nullptr) : QWidget(parent) { setAttribute(Qt::WA_OpaquePaintEvent); }
    QSize sizeHint() const override { return {22, 11}; }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#a43880"));
    }
};

int main(int argc, char **argv)
{
    qInstallMessageHandler([](QtMsgType, const QMessageLogContext &, const QString &message)
                           { fprintf(stderr, "%s\n", qPrintable(message)); });
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QV4_FORCE_INTERPRETER", "1");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    const QStringList filter = qEnvironmentVariable("BUTTON_CASES").split(',');
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList variants{
        "default",
        "empty",
        "primary",
        "success",
        "info",
        "warning",
        "danger",
        "plain",
        "round",
        "circle",
        "dashed",
        "link",
        "text",
        "text-bg",
        "open-background",
        "custom-color",
        "icon-left",
        "icon-right",
        "icon-only",
        "large-icon",
        "zero-icon",
        "custom-icon",
        "custom-icon-right",
        "icon-left-initial",
        "icon-right-initial",
        "loading-stable",
        "loading-custom-stable",
        "loading-frame",
        "loading-custom-frame",
        "chinese",
        "auto-space",
        "rich",
        "multiline",
        "unicode",
        "rtl",
        "font",
        "narrow",
        "short",
        "zero-width",
        "zero-height",
        "min-height",
        "negative-height",
        "padding-large",
        "padding-negative",
        "progress-half",
        "progress-full",
        "disabled",
        "hover",
        "pressed",
        "float-square",
        "float-invalid",
        "float-badge",
        "float-badge-dot",
        "float-badge-long",
        "float-change-label",
        "float-resize-height",
    };

    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
        for (bool dark : {false, true})
            for (int size : {0, 1, 2})
                for (const auto &variant : variants)
                {
                    if (size != 1 && variant != "default" && variant != "primary" && variant != "icon-left" &&
                        variant != "chinese" && variant != "font")
                        continue;
                    if (variant.startsWith("float-") && kind != "EFloatButton")
                        continue;
                    if (variant == "open-background" && kind != "ETextButton")
                        continue;
                    if (!filter.first().isEmpty() && !filter.contains(variant) &&
                        !filter.contains(kind + '/' + variant))
                        continue;
                    const QString name =
                        kind + '/' + (dark ? "dark-" : "light-") + QString::number(size) + '-' + variant;
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData(
                        "import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:scene;width:360;height:180;"
                        "property alias control:control;color:ETheme.dark?'#141414':'#ffffff';"
                        "Component{id:customIcon;Rectangle{implicitWidth:22;implicitHeight:11;color:'#a43880'}}"
                        "Component.onCompleted:ETheme.setDark(" +
                            QByteArray(dark ? "true" : "false") + ");" + kind.toUtf8() +
                            "{id:control;objectName:'reference';x:50;y:50;text:'Action';size:" +
                            QByteArray::number(size) +
                            QByteArray(variant == "icon-left-initial"    ? ";iconSource:EIcons.CHECK;leftIcon:true"
                                       : variant == "icon-right-initial" ? ";iconSource:EIcons.CHECK;leftIcon:false"
                                                                         : "") +
                            "}}",
                        QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(360, 180);
                    QWidget owner;
                    owner.resize(360, 180);
                    owner.setAutoFillBackground(true);
                    auto palette = owner.palette();
                    palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                    owner.setPalette(palette);
                    auto *button = kind == "EButton" ? new EUI::EButton("Action", &owner)
                                   : kind == "ETextButton"
                                       ? static_cast<EUI::EButton *>(new EUI::ETextButton("Action", &owner))
                                       : new EUI::EFloatButton(&owner);
                    button->setText("Action");
                    button->setSize(EUI::ESize(size));
                    auto *reference     = root->findChild<QQuickItem *>("reference");
                    const auto evaluate = [&](const QString &source)
                    {
                        QQmlExpression expression(qmlContext(root), root, source);
                        const auto value = expression.evaluate();
                        if (expression.hasError())
                            qFatal("%s", qPrintable(expression.error().toString()));
                        return value;
                    };
                    const auto property = [&](const char *key, const QVariant &value)
                    {
                        reference->setProperty(key, value);
                        button->setProperty(key, value);
                    };
                    const QStringList styles{"default", "primary", "success", "info", "warning", "danger"};
                    if (styles.contains(variant))
                    {
                        reference->setProperty("styleType", styles.indexOf(variant));
                        button->setStyleType(EUI::EStyle(styles.indexOf(variant)));
                    }
                    if (variant == "plain")
                        property("plain", true);
                    if (variant == "round")
                        property("round", true);
                    if (variant == "circle")
                        property("circle", true);
                    if (variant == "dashed")
                        property("dashed", true);
                    if (variant == "link")
                        property("link", true);
                    if (variant == "text" || variant == "text-bg")
                        property("textButton", true);
                    if (variant == "text-bg")
                        property("bg", true);
                    if (variant == "open-background")
                        property("isOpenBackgroundColor", true);
                    if (variant == "custom-color")
                    {
                        reference->setProperty("color", QColor("#b14385"));
                        button->setColor(QColor("#b14385"));
                    }
                    if (variant.startsWith("icon-") || variant == "large-icon" || variant == "zero-icon")
                    {
                        property("iconSource", int(EUI::EIcons::IconType::CHECK));
                        property("leftIcon", variant == "icon-left" || variant == "icon-left-initial");
                        if (variant == "icon-only")
                            property("text", "");
                        if (variant == "large-icon" || variant == "zero-icon")
                        {
                            const int value = variant == "large-icon" ? 27 : 0;
                            reference->setProperty("iconSize", value);
                            button->setIconSize(value);
                        }
                    }
                    if (variant.startsWith("custom-icon"))
                    {
                        button->setIconContent(new Swatch(button));
                        property("leftIcon", variant == "custom-icon");
                        evaluate("control.iconComponent=customIcon");
                    }
                    if (variant.startsWith("loading-"))
                    {
                        property("duration", 1600);
                        if (variant.startsWith("loading-custom-"))
                            property("loadingIconSource", int(EUI::EIcons::IconType::CHECK));
                        property("loading", true);
                    }
                    if (variant == "empty")
                        property("text", "");
                    if (variant == "chinese" || variant == "auto-space")
                    {
                        property("text", QStringLiteral("保存"));
                        property("autoInsertSpace", variant == "auto-space");
                    }
                    if (variant == "rich")
                        property("text", "<b>Bold</b> <i>Italic</i>");
                    if (variant == "multiline")
                        property("text", "First\nSecond");
                    if (variant == "unicode")
                        property("text", QString::fromUtf8("A العربية 中文 👩‍💻"));
                    if (variant == "rtl")
                    {
                        property("text", QString::fromUtf8("العربية A"));
                        button->setLayoutDirection(Qt::RightToLeft);
                        evaluate("control.LayoutMirroring.enabled=true");
                    }
                    if (variant == "font")
                    {
                        auto font = button->font();
                        font.setFamily("Consolas");
                        font.setPixelSize(21);
                        font.setItalic(true);
                        button->setFont(font);
                        reference->setProperty("font", font);
                    }
                    if (variant == "min-height" || variant == "negative-height")
                        property("minHeight", variant == "min-height" ? 43 : -10);
                    if (variant == "padding-large" || variant == "padding-negative")
                    {
                        property("iconSource", int(EUI::EIcons::IconType::CHECK));
                        property("paddingSpacing", variant == "padding-large" ? 19 : -7);
                    }
                    if (variant.startsWith("progress-"))
                        property("progress", variant == "progress-half" ? .43 : 2.);
                    if (variant == "disabled")
                        property("enabled", false);
                    if (variant.startsWith("float-"))
                    {
                        auto *floating = static_cast<EUI::EFloatButton *>(button);
                        if (variant == "float-square" || variant == "float-invalid")
                        {
                            const QString value = variant == "float-square" ? "square" : "invalid";
                            reference->setProperty("shape", value);
                            floating->setShape(value);
                        }
                        else if (variant.startsWith("float-badge"))
                        {
                            const QVariant badge = variant == "float-badge-dot" ? QVariant(QVariantMap{{"isDot", true}})
                                                   : variant == "float-badge-long" ? QVariant("new")
                                                                                   : QVariant(3);
                            reference->setProperty("badge", badge);
                            floating->setBadge(badge);
                        }
                    }
                    const int width  = variant == "narrow"       ? 30
                                       : variant == "zero-width" ? 0
                                                                 : qRound(reference->implicitWidth());
                    const int height = variant == "short"         ? 12
                                       : variant == "zero-height" ? 0
                                                                  : qRound(reference->implicitHeight());
                    button->setGeometry(50, 50, width, height);
                    reference->setWidth(width);
                    reference->setHeight(height);
                    view.show();
                    owner.show();
                    QTest::qWait(5);
                    view.resize(360, 180);
                    owner.resize(360, 180);
                    QApplication::processEvents();
                    if (variant == "float-change-label")
                        property("text", "Expanded action description");
                    if (variant == "float-resize-height")
                    {
                        reference->setHeight(13);
                        button->resize(width, 13);
                    }
                    if (variant == "hover" || variant == "pressed")
                    {
                        const QPoint point(55 + width / 2, 50 + height / 2);
                        QTest::mouseMove(&view, point);
                        QTest::mouseMove(owner.windowHandle(), point);
                        if (variant == "pressed")
                        {
                            QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point);
                            QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point);
                        }
                    }
                    QTest::qWait(5);
                    if (variant.startsWith("loading-"))
                    {
                        QList<QAbstractAnimationJob *> jobs;
                        seekAnimations(jobs, button, variant.endsWith("-frame") ? 200 : 0);
                        QApplication::processEvents();
                    }
                    const auto original = capture(view).convertToFormat(QImage::Format_ARGB32);
                    const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    if (original.size() != actual.size())
                        qFatal("Image sizes differ at %s: Quick %dx%d / view %dx%d DPR %.3f; Widgets %dx%d / owner "
                               "%dx%d DPR %.3f",
                               qPrintable(name),
                               original.width(),
                               original.height(),
                               view.width(),
                               view.height(),
                               view.devicePixelRatio(),
                               actual.width(),
                               actual.height(),
                               owner.width(),
                               owner.height(),
                               owner.devicePixelRatioF());
                    int different = 0;
                    int maximum   = 0;
                    for (int y = 0; y < actual.height(); ++y)
                        for (int x = 0; x < actual.width(); ++x)
                        {
                            const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                            const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                                   qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                            different += delta != 0;
                            maximum = qMax(maximum, delta);
                        }
                    const QJsonArray expectedHint{reference->implicitWidth(), reference->implicitHeight()};
                    const QJsonArray actualHint{button->sizeHint().width(), button->sizeHint().height()};
                    const bool matched = different == 0 && expectedHint == actualHint;
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name},
                                               {"matched", matched},
                                               {"differentPixels", different},
                                               {"largestRgbaDelta", maximum},
                                               {"referenceHint", expectedHint},
                                               {"widgetsHint", actualHint}});
                    QString filename = name;
                    filename.replace('/', '-');
                    original.save(output.filePath(filename + "-reference.png"));
                    actual.save(output.filePath(filename + "-widgets.png"));
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write image report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples},
                                           {"devicePixelRatio", app.devicePixelRatio()}})
                     .toJson());
    return int(failures != 0);
}
