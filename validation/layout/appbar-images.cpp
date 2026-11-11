#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QMouseEvent>
#include <QQmlContext>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EIcons.h"
#include "EAppBar.h"
#include "ETextButton.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_HOVER_ENABLED", "1");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("appbar_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),         QString("no-title"),
                                       QString("long-title"),     QString("icon"),
                                       QString("one-action"),     QString("two-actions"),
                                       QString("hidden-action"),  QString("no-close"),
                                       QString("no-minimize"),    QString("no-maximize"),
                                       QString("no-buttons"),     QString("custom-colors"),
                                       QString("narrow"),         QString("tall"),
                                       QString("hover-close"),    QString("pressed-close"),
                                       QString("hover-minimize"), QString("pressed-minimize"),
                                       QString("hover-maximize"), QString("pressed-maximize"),
                                       QString("disabled"),       QString("dynamic-title"),
                                       QString("dynamic-buttons")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const int width       = variant == "narrow" ? 100 : 400;
            const int height      = variant == "tall" ? 54 : 40;
            const QString title   = variant == "no-title" ? ""
                                    : variant == "long-title"
                                        ? "Long project window title that should be elided correctly"
                                        : "Project settings";
            const bool custom     = variant == "custom-colors";
            const bool close      = variant != "no-close" && variant != "no-buttons";
            const bool minimize   = variant != "no-minimize" && variant != "no-buttons";
            const bool maximize   = variant != "no-maximize" && variant != "no-buttons";
            const bool actions    = variant.contains("action");
            const bool twoActions = variant == "two-actions" || variant == "hidden-action";
            const bool icon       = variant == "icon";
            QString children;
            if (actions)
                children = "Rectangle{width:24;height:16;color:'#4a78b8'}";
            if (twoActions)
                children += QString("Rectangle{width:32;height:20;color:'#278c78';visible:%1}")
                                .arg(variant == "hidden-action" ? "false" : "true");
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:440;height:180;"
                                      "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                                      "EAppBar{objectName:'tested';x:20;y:20;width:%2;height:%3;title:'%4';"
                                      "showClose:%5;showMinimize:%6;showMaximize:%7;enabled:%8;iconSource:%9;%10%11}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(width)
                                  .arg(height)
                                  .arg(title)
                                  .arg(close ? "true" : "false",
                                       minimize ? "true" : "false",
                                       maximize ? "true" : "false",
                                       variant == "disabled" ? "false" : "true")
                                  .arg(icon ? "EIcons.GEAR" : "0")
                                  .arg(custom ? "textColor:'#c04070';backgroundColor:'#d4e1ef';" : "", children)
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(440, 180);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(440, 180);
            EUI::EAppBar bar(&owner);
            bar.setTitle(title);
            bar.setShowClose(close);
            bar.setShowMinimize(minimize);
            bar.setShowMaximize(maximize);
            bar.setEnabled(variant != "disabled");
            if (icon)
                bar.setIconSource(int(EUI::EIcons::IconType::GEAR));
            if (custom)
            {
                bar.setTextColor(QColor("#c04070"));
                bar.setBackgroundColor(QColor("#d4e1ef"));
            }
            if (actions)
            {
                auto *action = new QWidget;
                action->setFixedSize(24, 16);
                action->setAutoFillBackground(true);
                auto p = action->palette();
                p.setColor(QPalette::Window, QColor("#4a78b8"));
                action->setPalette(p);
                bar.addActionWidget(action);
            }
            if (twoActions)
            {
                auto *action = new QWidget;
                action->setFixedSize(32, 20);
                action->setAutoFillBackground(true);
                auto p = action->palette();
                p.setColor(QPalette::Window, QColor("#278c78"));
                action->setPalette(p);
                bar.addActionWidget(action);
                action->setVisible(variant != "hidden-action");
            }
            bar.setGeometry(20, 20, width, height);
            owner.show();
            bar.show();
            QTest::qWait(20);
            auto *tested = root->findChild<QQuickItem *>("tested");
            if (variant == "dynamic-title")
            {
                tested->setProperty("title", "Changed title");
                bar.setTitle("Changed title");
            }
            if (variant == "dynamic-buttons")
            {
                tested->setProperty("showMinimize", false);
                bar.setShowMinimize(false);
            }
            QTest::qWait(10);
            const bool pointer       = variant.startsWith("hover") || variant.startsWith("pressed");
            const bool pressed       = variant.startsWith("pressed");
            const QString buttonName = variant.endsWith("minimize")   ? "eAppBarMinimizeButton"
                                       : variant.endsWith("maximize") ? "eAppBarMaximizeButton"
                                                                      : "eAppBarCloseButton";
            auto *referenceButton    = root->findChild<QQuickItem *>(buttonName);
            auto *button             = bar.findChild<EUI::ETextButton *>(buttonName);
            const QPoint position =
                referenceButton->mapToScene(QPointF(referenceButton->width() / 2, referenceButton->height() / 2))
                    .toPoint();
            QTest::mouseMove(&view, QPoint(430, 170));
            if (pointer)
            {
                QTest::mouseMove(&view, position);
                if (pressed)
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, position);
            }
            QTest::qWait(10);
            const bool hovered = referenceButton->property("hovered").toBool();
            if (hovered != pointer || referenceButton->property("pressed").toBool() != pressed)
                qFatal("reference appbar state mismatch");
            button->setAttribute(Qt::WA_UnderMouse, hovered);
            button->setDown(pressed);
            const qreal referenceHeight = tested->height();
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(440, 180);
                auto *item = static_cast<QQuickItem *>(root);
                item->setParentItem(capture.contentItem());
                rendering.initialize(nullptr);
                if (pointer)
                {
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
                if (referenceButton->property("pressed").toBool() != pressed ||
                    referenceButton->property("hovered").toBool() != pointer)
                    qFatal("Capture changed appbar interaction");
                if (pressed)
                {
                    QMouseEvent release(
                        QEvent::MouseButtonRelease, QPoint(430, 170), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(&capture, &release);
                }
                item->setParentItem(view.contentItem());
                rendering.invalidate();
            }
#else
            auto grab = view.contentItem()->grabToImage();
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Appbar capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Appbar capture size mismatch");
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
            const bool geometryMatches = qAbs(referenceHeight - bar.height()) < 1e-6;
            const bool matched         = !difference && geometryMatches;
            failures += !matched;
            actual.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
            if (pressed)
                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(430, 170));
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"difference", difference},
                                       {"referenceHeight", referenceHeight},
                                       {"widgetsHeight", bar.height()}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write appbar images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
