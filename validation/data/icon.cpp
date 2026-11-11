#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EIcon.h"
#include "EText.h"
#include "EIcons.h"
#include "EContainer.h"
#include "style/ETheme.h"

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
        qFatal("icon_parity imports output [case filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList variants{"glyph",
                               "dot",
                               "graphic",
                               "empty",
                               "zero",
                               "negative",
                               "small",
                               "large",
                               "natural-glyph",
                               "natural-graphic",
                               "natural-dot",
                               "natural-empty",
                               "natural-zero",
                               "natural-negative",
                               "natural-small",
                               "natural-large",
                               "padding",
                               "left",
                               "bottom-right",
                               "graphic-padding",
                               "graphic-left",
                               "graphic-bottom-right",
                               "custom-text",
                               "graphic-text",
                               "bold",
                               "font",
                               "color",
                               "disabled",
                               "circle-dot",
                               "gear-dot",
                               "graphic-zero",
                               "graphic-negative",
                               "graphic-small",
                               "graphic-odd",
                               "graphic-large",
                               "natural-graphic-odd",
                               "natural-padding",
                               "dot-left",
                               "overflow",
                               "custom-rich",
                               "custom-wrap",
                               "custom-truncated",
                               "base-wrap",
                               "base-zero",
                               "base-short",
                               "base-tall",
                               "base-line-height",
                               "base-word-start",
                               "base-double-space",
                               "base-no-space",
                               "resize-zero",
                               "resize-negative",
                               "resize-positive",
                               "resize-custom",
                               "graphic-glyph",
                               "glyph-graphic",
                               "cleared-text",
                               "cleared-resize",
                               "natural-default"};
    for (bool dark : {false, true})
        for (const auto &variant : variants)
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const bool base    = variant.startsWith("base-");
            const bool natural = variant.startsWith("natural-");
            const bool graphic = variant.contains("graphic");
            const bool dot     = variant.contains("dot");
            const bool empty   = variant.contains("empty") || variant == "natural-default";
            const int size     = variant.contains("zero")       ? 0
                                 : variant.contains("negative") ? -4
                                 : variant.contains("small")    ? 1
                                 : variant.contains("large")    ? 44
                                 : variant.contains("odd")      ? 21
                                                                : 20;
            const int source   = empty     ? 0
                                 : graphic ? int(EUI::EIcons::IconType::GIT)
                                 : dot     ? int(variant == "circle-dot" ? EUI::EIcons::IconType::CIRCLE_QUESTION_DOT
                                                 : variant == "gear-dot" ? EUI::EIcons::IconType::GEAR_DOT
                                                                         : EUI::EIcons::IconType::BELL_DOT)
                                           : int(EUI::EIcons::IconType::HOUSE);
            const bool padding = variant.contains("padding") || variant == "left" || variant == "bottom-right";
            const bool left    = variant.endsWith("left");
            const bool right   = variant.endsWith("bottom-right");
            QString settings   = QString("iconSource:%1;iconSize:%2;").arg(source).arg(size);
            QSize extent(80, 65);
            if (variant == "overflow")
                extent = QSize(10, 10);
            else if (base)
            {
                const bool tall = variant == "base-tall" || variant == "base-double-space" ||
                                  variant == "base-no-space" || variant == "base-word-start";
                const int height = variant == "base-zero" ? 0 : variant == "base-short" ? 12 : tall ? 80 : 40;
                extent           = QSize(variant == "base-word-start" ? 50 : 40, height);
            }
            else if (variant == "custom-wrap" || variant == "custom-truncated")
                extent = QSize(40, 40);
            if (base)
                settings =
                    "font.pixelSize:20;font.family:'Arial';text:'Hello "
                    "world';lineClamp:2;verticalAlignment:Text.AlignVCenter;horizontalAlignment:Text.AlignHCenter;";
            if (variant == "base-word-start")
                settings = settings.replace("Hello world", "Hi world").replace("lineClamp:2", "lineClamp:1");
            if (variant == "base-double-space")
                settings.replace("Hello world", "Hello  world");
            if (variant == "base-no-space")
                settings.replace("Hello world", "Helloworld");
            if (variant == "base-line-height")
                settings += "lineHeight:1.5;";
            if (!natural)
                settings += QString("width:%1;height:%2;").arg(extent.width()).arg(extent.height());
            if (padding)
                settings += "leftPadding:9;rightPadding:3;topPadding:5;bottomPadding:1;";
            if (left)
                settings += "horizontalAlignment:Text.AlignLeft;verticalAlignment:Text.AlignTop;";
            if (right)
                settings += "horizontalAlignment:Text.AlignRight;verticalAlignment:Text.AlignBottom;";
            if (variant == "custom-text" || variant == "graphic-text")
                settings += "text:'Hi';font.family:'Arial';";
            if (variant == "custom-rich")
                settings += "text:'<b>Hi</b>';font.family:'Arial';";
            if (variant == "custom-wrap" || variant == "custom-truncated")
                settings += "text:'Hello world';font.family:'Arial';";
            if (variant == "custom-wrap")
                settings += "lineClamp:2;";
            if (variant == "custom-truncated")
                settings += "truncated:true;";
            if (variant == "bold")
                settings += "font.bold:true;";
            if (variant == "font")
                settings += "font.family:'Arial';";
            if (variant == "color")
                settings += "color:'#d1495b';";
            if (variant == "disabled")
                settings += "enabled:false;";
            QString commands;
            if (variant == "resize-zero")
                commands = "iconSize=0;";
            if (variant == "resize-negative")
                commands = "iconSize=-4;";
            if (variant == "resize-positive")
                commands = "iconSize=0;iconSize=32;";
            if (variant == "resize-custom")
                commands = "text='Hi';font.family='Arial';iconSize=0;iconSize=24;";
            if (variant == "graphic-glyph")
                commands = QString("iconSource=%1;").arg(int(EUI::EIcons::IconType::HOUSE));
            if (variant == "glyph-graphic")
                commands = QString("iconSource=%1;iconSource=%2;")
                               .arg(int(EUI::EIcons::IconType::HOUSE))
                               .arg(int(EUI::EIcons::IconType::GIT));
            if (variant == "cleared-text")
                commands = "text='';";
            if (variant == "cleared-resize")
                commands = "text='';iconSize=0;iconSize=20;";
            if (!commands.isEmpty())
                settings += "Component.onCompleted:{" + commands + "}";
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:220;height:128;"
                                      "color:ETheme.dark?'#141414':'#ffffff';"
                                      "Component.onCompleted:ETheme.setDark(%1)\n"
                                      "%3{objectName:'tested';x:20;y:20;%2}}")
                                  .arg(dark ? "true" : "false", settings, base ? "EText" : "EIcon")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QQuickItem *>("tested");
            view.setContent(QUrl(), &component, root);
            view.resize(220, 128);
            view.show();
            EUI::EContainer owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(220, 128);
            EUI::EText *control = base ? new EUI::EText(&owner) : new EUI::EIcon(&owner);
            auto &icon          = *control;
            if (base)
            {
                auto font = icon.font();
                font.setFamily("Arial");
                font.setPixelSize(20);
                icon.setFont(font);
                icon.setText("Hello world");
                icon.setLineClamp(2);
                if (variant == "base-word-start")
                {
                    icon.setText("Hi world");
                    icon.setLineClamp(1);
                }
                if (variant == "base-double-space")
                    icon.setText("Hello  world");
                if (variant == "base-no-space")
                    icon.setText("Helloworld");
                icon.setAlignment(Qt::AlignCenter);
                if (variant == "base-line-height")
                    icon.setLineHeight(1.5);
            }
            else
            {
                static_cast<EUI::EIcon *>(control)->setIconSource(source);
                static_cast<EUI::EIcon *>(control)->setIconSize(size);
            }
            if (padding)
                icon.setContentsMargins(9, 5, 3, 1);
            if (left)
                icon.setAlignment(Qt::AlignLeft | Qt::AlignTop);
            if (right)
                icon.setAlignment(Qt::AlignRight | Qt::AlignBottom);
            if (variant == "custom-text" || variant == "graphic-text")
                icon.setText("Hi");
            if (variant == "custom-rich")
                icon.setText("<b>Hi</b>");
            if (variant == "custom-wrap" || variant == "custom-truncated")
                icon.setText("Hello world");
            if (variant == "custom-wrap")
                icon.setLineClamp(2);
            if (variant == "custom-truncated")
                icon.setTruncated(true);
            if (variant.startsWith("custom-") || variant == "graphic-text" || variant == "bold" || variant == "font")
            {
                auto font = icon.font();
                if (variant == "bold")
                    font.setBold(true);
                else
                    font.setFamily("Arial");
                icon.setFont(font);
            }
            if (variant == "color")
                icon.setColor(QColor("#d1495b"));
            if (variant == "disabled")
                icon.setEnabled(false);
            if (variant == "resize-zero" || variant == "resize-negative" || variant == "resize-positive")
            {
                auto *native = static_cast<EUI::EIcon *>(control);
                native->setIconSize(variant == "resize-negative" ? -4 : 0);
                if (variant == "resize-positive")
                    native->setIconSize(32);
            }
            if (variant == "resize-custom")
            {
                auto *native = static_cast<EUI::EIcon *>(control);
                icon.setText("Hi");
                auto font = icon.font();
                font.setFamily("Arial");
                icon.setFont(font);
                native->setIconSize(0);
                native->setIconSize(24);
            }
            if (variant == "graphic-glyph")
                static_cast<EUI::EIcon *>(control)->setIconSource(int(EUI::EIcons::IconType::HOUSE));
            if (variant == "glyph-graphic")
            {
                static_cast<EUI::EIcon *>(control)->setIconSource(int(EUI::EIcons::IconType::HOUSE));
                static_cast<EUI::EIcon *>(control)->setIconSource(int(EUI::EIcons::IconType::GIT));
            }
            if (variant == "cleared-text" || variant == "cleared-resize")
                icon.setText("");
            if (variant == "cleared-resize")
            {
                static_cast<EUI::EIcon *>(control)->setIconSize(0);
                static_cast<EUI::EIcon *>(control)->setIconSize(20);
            }
            icon.setGeometry(QRect(QPoint(20, 20), natural ? icon.sizeHint() : extent));
            owner.show();
            icon.show();
            QTest::qWait(30);
            if (view.size() != QSize(220, 128))
            {
                view.resize(220, 128);
                QTest::qWait(30);
            }
            const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
            auto grab = view.contentItem()->grabToImage(QSize(qRound(220 * captureScale), qRound(128 * captureScale)));
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Icon capture failed");
            const auto original = grab->image().convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Icon capture size mismatch");
            int difference = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y);
                    const auto b = original.pixelColor(x, y);
                    if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                        ++difference;
                }
            const bool dimensions =
                !natural || (icon.width() == qCeil(reference->width()) && icon.height() == qRound(reference->height()));
            const bool matched = !difference && dimensions;
            failures += !matched;
            actual.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"difference", difference},
                                       {"dimensions", dimensions},
                                       {"referenceWidth", reference->width()},
                                       {"referenceHeight", reference->height()},
                                       {"widgetsWidth", icon.width()},
                                       {"widgetsHeight", icon.height()}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write icon report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
