#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EIcons.h"
#include "EButton.h"
#include "EToolBar.h"
#include "EDropdown.h"
#include "style/ETheme.h"

QQuickItem *visualChild(QQuickItem *root, const QString &name)
{
    if (root->objectName() == name)
        return root;
    for (auto *child : root->childItems())
        if (auto *found = visualChild(child, name))
            return found;
    return nullptr;
}
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_QUICK_CONTROLS_HOVER_ENABLED", "1");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("toolbar_images imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures               = 0;
    const QStringList variants = {"empty",
                                  "single",
                                  "three",
                                  "separators",
                                  "trailing-separator",
                                  "leading-separator",
                                  "only-separator",
                                  "checked",
                                  "disabled-entry",
                                  "disabled",
                                  "icons",
                                  "icons-only",
                                  "small",
                                  "large",
                                  "center",
                                  "right",
                                  "narrow",
                                  "narrow-center",
                                  "narrow-right",
                                  "tiny",
                                  "tall",
                                  "long",
                                  "rich",
                                  "hidden-entry",
                                  "invalid-entry",
                                  "dynamic-width",
                                  "dynamic-text-mode",
                                  "hover",
                                  "pressed",
                                  "empty-entry",
                                  "overflow-separators",
                                  "empty-text",
                                  "odd-height",
                                  "short-height",
                                  "dynamic-size",
                                  "narrow-disabled",
                                  "dynamic-font"};
    for (bool dark : {false, true})
        for (const auto &variant : variants)
        {
            if (!qEnvironmentVariableIsEmpty("EUI_TOOLBAR_FILTER") &&
                qEnvironmentVariable("EUI_TOOLBAR_FILTER") != variant)
                continue;
            const QString name = (dark ? "dark-" : "light-") + variant;
            EUI::ETheme::instance()->setDark(dark);
            QVariantList model{QVariantMap{{"text", "New"}, {"command", "new"}},
                               QVariantMap{{"text", "Save"}, {"command", "save"}},
                               QVariantMap{{"text", "Settings"}, {"command", "settings"}}};
            if (variant == "empty")
                model.clear();
            if (variant == "single" || variant == "hover" || variant == "pressed")
                model = model.mid(0, 1);
            if (variant == "separators")
                model.insert(1, QVariantMap{{"separator", true}});
            if (variant == "trailing-separator")
                model.append(QVariantMap{{"separator", true}});
            if (variant == "leading-separator")
                model.prepend(QVariantMap{{"separator", true}});
            if (variant == "only-separator")
                model = {QVariantMap{{"separator", true}}};
            if (variant == "checked")
            {
                auto entry         = model[0].toMap();
                entry["checkable"] = true;
                entry["checked"]   = true;
                model[0]           = entry;
            }
            if (variant == "disabled-entry")
            {
                auto entry       = model[1].toMap();
                entry["enabled"] = false;
                model[1]         = entry;
            }
            if (variant == "icons" || variant == "icons-only")
                for (int i = 0; i < model.size(); ++i)
                {
                    auto entry          = model[i].toMap();
                    entry["iconSource"] = int(EUI::EIcons::IconType::GEAR);
                    model[i]            = entry;
                }
            if (variant == "empty-text")
                model = {QVariantMap{{"text", ""}}};
            if (variant == "long")
                model = {QVariantMap{{"text", "This is a very long tool command"}}, QVariantMap{{"text", "Next"}}};
            if (variant == "rich")
                model = {QVariantMap{{"text", "<b>New</b> file"}}, QVariantMap{{"text", "Settings"}}};
            if (variant == "hidden-entry")
            {
                auto entry       = model[1].toMap();
                entry["visible"] = false;
                model[1]         = entry;
            }
            if (variant == "empty-entry")
                model.insert(1, QVariantMap{});
            if (variant == "overflow-separators")
                model = {QVariantMap{{"text", "New"}},
                         QVariantMap{{"separator", true}},
                         QVariantMap{{"text", "Save"}},
                         QVariantMap{{"separator", true}},
                         QVariantMap{{"text", "Settings"}}};
            if (variant == "invalid-entry")
                model.insert(1, QString("invalid"));
            const bool compact = variant == "small", large = variant == "large";
            const int size       = compact ? 0 : large ? 2 : 1;
            const int width      = variant.startsWith("narrow") || variant == "overflow-separators" ? 160
                                   : variant == "tiny"                                              ? 20
                                                                                                    : 330;
            const int height     = variant == "tall"           ? 70
                                   : variant == "odd-height"   ? 49
                                   : variant == "short-height" ? 20
                                   : compact                   ? 40
                                   : large                     ? 56
                                                               : 48;
            const auto alignment = variant.endsWith("center")  ? Qt::AlignHCenter
                                   : variant.endsWith("right") ? Qt::AlignRight
                                                               : Qt::AlignLeft;
            const bool showText  = variant != "icons-only";
            const QString data =
                QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact));
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick "
                                      "2.15\nRectangle{width:380;height:160;color:ETheme.dark?'#141414':'#ffffff';"
                                      "Component.onCompleted:ETheme.setDark(%1)\nEToolBar{objectName:'tested';x:20;y:"
                                      "20;width:%2;height:%3;model:%4;size:%5;alignment:%6;showText:%7;enabled:%8}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(width)
                                  .arg(height)
                                  .arg(data)
                                  .arg(size)
                                  .arg(int(alignment))
                                  .arg(showText ? "true" : "false",
                                       variant == "disabled" || variant == "narrow-disabled" ? "false" : "true")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(380, 160);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(380, 160);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EToolBar toolbar(&owner);
            toolbar.setSize(EUI::ESize(size));
            toolbar.setAlignment(alignment);
            toolbar.setShowText(showText);
            toolbar.setModel(model);
            toolbar.setEnabled(variant != "disabled" && variant != "narrow-disabled");
            toolbar.setGeometry(20, 20, width, height);
            owner.show();
            toolbar.show();
            QTest::qWait(40);
            auto *tested            = root->findChild<QQuickItem *>("tested");
            auto *overflow          = toolbar.findChild<EUI::EDropdown *>("toolbarOverflow");
            auto *referenceOverflow = root->findChild<QQuickItem *>("toolbarOverflow");
            if (!tested || !overflow || !referenceOverflow)
                qFatal("Missing toolbar object");
            if (variant == "dynamic-size")
            {
                tested->setProperty("size", 2);
                toolbar.setSize(EUI::ESize::Large);
            }
            if (variant == "font" || variant == "dynamic-font")
            {
                auto font = toolbar.font();
                font.setFamily("Consolas");
                font.setItalic(true);
                tested->setProperty("font", font);
                toolbar.setFont(font);
            }
            if (variant == "dynamic-width")
            {
                tested->setWidth(130);
                toolbar.resize(130, height);
            }
            if (variant == "dynamic-text-mode")
            {
                tested->setProperty("showText", false);
                toolbar.setShowText(false);
            }
            QTest::qWait(30);
            const bool pointer = variant == "hover" || variant == "pressed", pressed = variant == "pressed";
            auto *referenceButton = visualChild(static_cast<QQuickItem *>(root), "toolbarAction0");
            auto *button          = toolbar.findChild<EUI::EButton *>("toolbarAction0");
            QPoint position;
            if (pointer)
            {
                if (!referenceButton || !button)
                    qFatal("Missing toolbar action");
                position =
                    referenceButton->mapToScene(QPointF(referenceButton->width() / 2, referenceButton->height() / 2))
                        .toPoint();
                QTest::mouseMove(&view, QPoint(370, 150));
                QTest::mouseMove(&view, position);
                if (!referenceButton->property("hovered").toBool())
                    qFatal("Toolbar reference hover missing");
                if (pressed)
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, position);
                QTest::qWait(20);
                button->setAttribute(Qt::WA_UnderMouse, referenceButton->property("hovered").toBool());
                button->setDown(pressed);
            }
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(380, 160);
                auto *item = static_cast<QQuickItem *>(root);
                item->setParentItem(capture.contentItem());
                rendering.initialize(nullptr);
                if (pointer)
                {
                    QMouseEvent leave(QEvent::MouseMove, QPoint(370, 150), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(&capture, &leave);
                    QMouseEvent move(QEvent::MouseMove, position, Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(&capture, &move);
                    if (pressed)
                    {
                        QMouseEvent press(
                            QEvent::MouseButtonPress, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
                        QApplication::sendEvent(&capture, &press);
                    }
                }
                referenceImage = rendering.grab();
                if (pointer && referenceButton->property("hovered").toBool() != button->underMouse())
                    qFatal("Toolbar hover replay mismatch");
                item->setParentItem(view.contentItem());
                rendering.invalidate();
            }
#else
            auto grab = view.contentItem()->grabToImage();
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Toolbar capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Toolbar capture mismatch");
            int difference = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y), b = original.pixelColor(x, y);
                    if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                        ++difference;
                }
            const int count = tested->property("visibleCount").toInt();
            const QSize natural(qCeil(tested->implicitWidth()), qCeil(tested->implicitHeight()));
            const auto hint    = toolbar.sizeHint();
            const bool matched = !difference && count == toolbar.visibleCount() && hint == natural &&
                                 referenceOverflow->isVisible() == overflow->isVisible();
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"difference", difference},
                                       {"referenceCount", count},
                                       {"widgetsCount", toolbar.visibleCount()},
                                       {"referenceWidth", natural.width()},
                                       {"widgetsWidth", hint.width()},
                                       {"referenceHeight", natural.height()},
                                       {"widgetsHeight", hint.height()},
                                       {"referenceOverflow", referenceOverflow->isVisible()},
                                       {"widgetsOverflow", overflow->isVisible()}});
            actual.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
        }
    if (samples.isEmpty())
        qFatal("No toolbar cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write toolbar report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
