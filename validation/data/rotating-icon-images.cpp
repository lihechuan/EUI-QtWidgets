#include <QDir>
#include <QFile>
#include <QTest>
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
#include <QQmlListReference>
#include <QVariantAnimation>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#include <QGraphicsOpacityEffect>
#include <private/qquickanimation_p.h>

#include "EIcons.h"
#include "style/ETheme.h"
#include "ERotatingIcon.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("rotating_icon_images imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString variant :
             {"glyph",          "dot",           "graphic",       "empty",        "zero-icon",       "negative-icon",
              "small-icon",     "large-icon",    "odd-size",      "tiny-size",    "zero-width",      "zero-height",
              "natural",        "padding",       "left",          "bottom-right", "color",           "alpha",
              "custom-text",    "font",          "bold",          "origin-zero",  "origin-negative", "origin-fraction",
              "origin-outside", "resize",        "origin-resize", "disabled",     "hidden",          "child",
              "clip",           "foreign-effect"})
        {
            if (argc == 4 && variant != QString::fromLocal8Bit(argv[3]))
                continue;
            const int size   = variant == "zero-icon"       ? 0
                               : variant == "negative-icon" ? -4
                               : variant == "small-icon"    ? 1
                               : variant == "large-icon"    ? 70
                                                            : 20;
            const int source = variant == "empty"     ? 0
                               : variant == "graphic" ? int(EUI::EIcons::IconType::GIT)
                               : variant == "dot"     ? int(EUI::EIcons::IconType::BELL_DOT)
                                                      : int(EUI::EIcons::IconType::HOUSE);
            const QSize extent(variant == "zero-width"  ? 0
                               : variant == "tiny-size" ? 1
                               : variant == "odd-size"  ? 81
                                                        : 80,
                               variant == "zero-height" ? 0
                               : variant == "tiny-size" ? 1
                               : variant == "odd-size"  ? 51
                                                        : 50);
            QString settings = QString("iconSource:%1;iconSize:%2;duration:1000;").arg(source).arg(size);
            if (variant != "natural")
                settings += QString("width:%1;height:%2;").arg(extent.width()).arg(extent.height());
            if (variant == "padding")
                settings += "leftPadding:9;rightPadding:3;topPadding:5;bottomPadding:1;";
            if (variant == "left")
                settings += "horizontalAlignment:Text.AlignLeft;verticalAlignment:Text.AlignTop;";
            if (variant == "bottom-right")
                settings += "horizontalAlignment:Text.AlignRight;verticalAlignment:Text.AlignBottom;";
            if (variant == "color")
                settings += "color:'#d1495b';";
            if (variant == "alpha")
                settings += "color:'#806080c0';";
            if (variant == "font" || variant == "custom-text")
                settings += "font.family:'Arial';";
            if (variant == "custom-text")
                settings += "text:'EUI';";
            if (variant == "bold")
                settings += "font.bold:true;";
            if (variant == "origin-zero")
                settings += "originX:0;originY:0;";
            if (variant == "origin-negative")
                settings += "originX:-12;originY:-8;";
            if (variant == "origin-fraction")
                settings += "originX:12.5;originY:18.25;";
            if (variant == "origin-outside")
                settings += "originX:100;originY:70;";
            if (variant == "origin-resize")
                settings += "originX:3;originY:5;";
            if (variant == "disabled")
                settings += "enabled:false;";
            if (variant == "hidden")
                settings += "visible:false;";
            if (variant == "clip")
                settings += "clip:true;";
            if (variant == "foreign-effect")
                settings += "opacity:0.6;";
            if (variant == "child")
                settings += "Rectangle{x:70;y:35;width:30;height:20;color:'#ffd060'}";
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:280;height:200;"
                                      "color:'%1';Component.onCompleted:ETheme.setDark(%2)\n"
                                      "ERotatingIcon{objectName:'tested';x:80;y:60;%3}}")
                                  .arg(dark ? "#141414" : "white", dark ? "true" : "false", settings)
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QQuickItem *>("tested");
            auto *clock     = reference->findChild<QQuickAbstractAnimation *>();
            if (!clock)
                qFatal("Missing actual reference rotation clock");
            QQmlListReference transforms(reference, "transform");
            auto *rotation = transforms.at(0);
            view.setContent(QUrl(), &component, root);
            view.resize(280, 200);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(280, 200);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            EUI::ERotatingIcon icon(&owner);
            icon.setIconSource(source);
            icon.setIconSize(size);
            icon.setDuration(1000);
            icon.setGeometry(QRect(QPoint(80, 60), variant == "natural" ? icon.sizeHint() : extent));
            if (variant == "padding")
                icon.setContentsMargins(9, 5, 3, 1);
            if (variant == "left")
                icon.setAlignment(Qt::AlignLeft | Qt::AlignTop);
            if (variant == "bottom-right")
                icon.setAlignment(Qt::AlignRight | Qt::AlignBottom);
            if (variant == "color" || variant == "alpha")
                icon.setColor(QColor(variant == "color" ? "#d1495b" : "#806080c0"));
            if (variant == "font" || variant == "custom-text" || variant == "bold")
            {
                auto font = icon.font();
                if (variant == "bold")
                    font.setBold(true);
                else
                    font.setFamily("Arial");
                icon.setFont(font);
            }
            if (variant == "custom-text")
                icon.setText("EUI");
            if (variant.startsWith("origin-"))
                icon.setOrigin(variant == "origin-zero"       ? QPointF(0, 0)
                               : variant == "origin-negative" ? QPointF(-12, -8)
                               : variant == "origin-fraction" ? QPointF(12.5, 18.25)
                               : variant == "origin-outside"  ? QPointF(100, 70)
                                                              : QPointF(3, 5));
            if (variant == "disabled")
                icon.setEnabled(false);
            if (variant == "foreign-effect")
            {
                auto *effect = new QGraphicsOpacityEffect(&icon);
                effect->setOpacity(.6);
                icon.setGraphicsEffect(effect);
            }
            if (variant == "child")
            {
                auto *child = new QWidget(&icon);
                child->setGeometry(70, 35, 30, 20);
                child->setAutoFillBackground(true);
                auto childPalette = child->palette();
                childPalette.setColor(QPalette::Window, QColor("#ffd060"));
                child->setPalette(childPalette);
            }
            owner.show();
            if (variant == "hidden")
                icon.hide();
            QTest::qWait(20);
            reference->setProperty("running", true);
            icon.setRunning(true);
            clock->pause();
            auto *nativeClock = icon.findChild<QVariantAnimation *>();
            if (!nativeClock)
                qFatal("Missing actual native rotation clock");
            nativeClock->pause();
            if (variant == "resize" || variant == "origin-resize")
            {
                reference->setSize(QSizeF(65, 41));
                icon.resize(65, 41);
            }
            for (int time : {0, 125, 250, 375, 500, 625, 750, 875, 1000, 1125})
            {
                clock->setCurrentTime(time);
                nativeClock->setCurrentTime(time);
                const bool clockMatched =
                    qAbs(rotation->property("angle").toDouble() - nativeClock->currentValue().toDouble()) < .0001;
                QImage original;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(280, 200);
                    auto *item = static_cast<QQuickItem *>(root);
                    item->setParentItem(capture.contentItem());
                    rendering.initialize(nullptr);
                    original = rendering.grab();
                    item->setParentItem(view.contentItem());
                    rendering.invalidate();
                }
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Rotating icon capture failed");
                original = grab->image();
#endif
                original          = original.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != original.size())
                    qFatal("Rotating icon capture sizes differ");
                int difference = 0, largest = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = original.pixelColor(x, y);
                        const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                               qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                        difference += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const bool natural = icon.sizeHint().width() == qRound(reference->width()) &&
                                     icon.sizeHint().height() == qRound(reference->height());
                const bool matched = clockMatched && difference == 0 && (variant != "natural" || natural);
                const auto name    = QString("%1-%2-%3").arg(dark ? "dark" : "light", variant).arg(time);
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"clockMatched", clockMatched},
                                           {"difference", difference},
                                           {"largestDelta", largest}});
                failures += !matched;
                if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
                {
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                }
            }
            reference->setProperty("running", false);
            icon.setRunning(false);
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rotating icon image report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
