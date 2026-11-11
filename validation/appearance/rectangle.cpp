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
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EUI.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("eui_rectangle_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    EUI::ETheme::instance()->apply();
    QJsonArray samples;
    int failures = 0;
    for (bool advanced : {false, true})
        for (bool dark : {false, true})
            for (const QString variant : {"default",
                                          "color",
                                          "alpha",
                                          "transparent",
                                          "radius",
                                          "fractional-radius",
                                          "negative-radius",
                                          "large-radius",
                                          "odd",
                                          "tiny",
                                          "zero-width",
                                          "zero-height",
                                          "border",
                                          "fractional-border",
                                          "thick-border",
                                          "transparent-border",
                                          "alpha-border",
                                          "default-border",
                                          "negative-border",
                                          "radii-short",
                                          "radii-mixed",
                                          "radii-overlap",
                                          "radii-negative",
                                          "radii-empty",
                                          "radii-three",
                                          "radii-excess",
                                          "radii-change",
                                          "radii-clear",
                                          "dash",
                                          "dot",
                                          "custom-dash",
                                          "dash-dot",
                                          "dash-dot-dot",
                                          "no-pen",
                                          "gradient",
                                          "resize",
                                          "move",
                                          "color-change",
                                          "theme-change",
                                          "disabled",
                                          "hidden",
                                          "child",
                                          "child-negative",
                                          "child-move",
                                          "child-resize",
                                          "child-remove",
                                          "child-hidden",
                                          "child-color",
                                          "child-nested",
                                          "child-stacked",
                                          "child-clipped",
                                          "child-zero-width",
                                          "child-zero-height",
                                          "child-inside",
                                          "child-alpha",
                                          "child-transparent",
                                          "gradient-border"})
            {
                if (argc == 4 && variant != QString::fromLocal8Bit(argv[3]))
                    continue;
                if ((advanced && variant.startsWith("gradient")) ||
                    (!advanced && (variant.startsWith("radii-") || variant.startsWith("dash") || variant == "no-pen" ||
                                   variant == "dot" || variant == "custom-dash")))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const int width      = variant == "tiny"                                          ? 1
                                       : variant == "zero-width" || variant == "child-zero-width" ? 0
                                                                                                  : 91;
                const int height     = variant == "tiny"                                            ? 1
                                       : variant == "zero-height" || variant == "child-zero-height" ? 0
                                                                                                    : 73;
                const qreal radius   = variant == "fractional-radius"               ? 12.75
                                       : variant == "negative-radius"               ? -4
                                       : variant == "large-radius"                  ? 100
                                       : variant == "default" || variant == "color" ? 0
                                                                                    : 12;
                const qreal border   = variant == "fractional-border"    ? 1.5
                                       : variant == "thick-border"       ? 100
                                       : variant == "transparent-border" ? 10
                                       : variant == "negative-border"    ? -2
                                       : variant.contains("border") || variant.startsWith("dash") ||
                                             variant == "no-pen" || variant == "dot" || variant == "custom-dash"
                                           ? 2
                                           : 0;
                const QString fill   = variant == "alpha"         ? "#80409eff"
                                       : variant == "transparent" ? "transparent"
                                                                  : "#409eff";
                const QString stroke = variant == "transparent-border" ? "transparent"
                                       : variant == "alpha-border"     ? "#80f56c6c"
                                                                       : "#f56c6c";
                QList<int> radii     = variant == "radii-empty"     ? QList<int>{}
                                       : variant == "radii-three"   ? QList<int>{4, 12, 20}
                                       : variant == "radii-excess"  ? QList<int>{4, 12, 20, 0, 50}
                                       : variant == "radii-short"   ? QList<int>{20}
                                       : variant == "radii-mixed"   ? QList<int>{4, 12, 20, 0}
                                       : variant == "radii-overlap" ? QList<int>{100, 60, 90, 50}
                                       : variant == "radii-negative"
                                           ? QList<int>{-10, 20, -4, 12}
                                           : QList<int>{int(radius), int(radius), int(radius), int(radius)};
                QStringList numbers;
                for (int value : radii)
                    numbers.append(QString::number(value));
                QString settings;
                if (variant != "default" && variant != "theme-change")
                    settings += QString("color:'%1';").arg(fill);
                settings += advanced ? QString("radius:[%1];borderWidth:%2;").arg(numbers.join(',')).arg(border)
                                     : QString("radius:%1;border.width:%2;").arg(radius).arg(border);
                if (variant != "default-border")
                    settings += QString(advanced ? "borderColor:'%1';" : "border.color:'%1';").arg(stroke);
                const auto penStyle = variant == "dot"            ? Qt::DotLine
                                      : variant == "dash-dot"     ? Qt::DashDotLine
                                      : variant == "dash-dot-dot" ? Qt::DashDotDotLine
                                      : variant == "no-pen"       ? Qt::NoPen
                                      : variant == "custom-dash"  ? Qt::CustomDashLine
                                                                  : Qt::DashLine;
                if (variant.startsWith("dash") || variant == "dot" || variant == "custom-dash" || variant == "no-pen")
                    settings += QString("borderStyle:Qt.%1;")
                                    .arg(penStyle == Qt::DotLine          ? "DotLine"
                                         : penStyle == Qt::DashDotLine    ? "DashDotLine"
                                         : penStyle == Qt::DashDotDotLine ? "DashDotDotLine"
                                         : penStyle == Qt::NoPen          ? "NoPen"
                                         : penStyle == Qt::CustomDashLine ? "CustomDashLine"
                                                                          : "DashLine");
                if (variant == "custom-dash")
                    settings += "dashPattern:[2,1,4,1];";
                if (variant.startsWith("gradient"))
                    settings += "gradient:Gradient{GradientStop{position:0;color:'#ef5350'}GradientStop{position:1;"
                                "color:'#42a5f5'}}";
                if (variant.startsWith("child"))
                    settings +=
                        variant == "child-nested"
                            ? "ERectangle{x:60;y:40;width:30;height:30;color:'transparent';"
                              "ERectangle{objectName:'child';x:10;y:10;width:50;height:40;color:'#50c080'}}"
                            : QString("ERectangle{objectName:'child';x:%1;y:%2;width:50;height:40;color:'#50c080'}")
                                  .arg(variant == "child-negative" ? -15 : 70)
                                  .arg(variant == "child-negative" ? -10 : 50);
                if (variant == "child-inside")
                    settings.replace("x:70;y:50", "x:10;y:10");
                if (variant == "child-alpha" || variant == "child-transparent")
                    settings.replace("#50c080", variant == "child-alpha" ? "#8050c080" : "transparent");
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                {
                    QQmlComponent theme(view.engine());
                    theme.setData(
                        QString("import EUI 1.0\nimport QtQuick 2.15\nItem{Component.onCompleted:ETheme.setDark(%1)}")
                            .arg(dark ? "true" : "false")
                            .toUtf8(),
                        QUrl());
                    auto *initial = theme.create();
                    if (!initial)
                        qFatal("Cannot initialize reference theme");
                    delete initial;
                }
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:240;height:160;"
                            "color:'%1';Component.onCompleted:ETheme.setDark(%2);"
                            "function switchTheme(){ETheme.setDark(%3)}"
                            "%9%4{objectName:'tested';x:30;y:30;width:%5;height:%6;%7}%10%8}")
                        .arg(dark ? "#202024" : "#eeeeee",
                             dark ? "true" : "false",
                             dark ? "false" : "true",
                             advanced ? "EAdvancedRectangle" : "ERectangle")
                        .arg(width)
                        .arg(height)
                        .arg(settings)
                        .arg(variant == "child-stacked" ? "Rectangle{x:110;y:90;width:30;height:30;color:'#8080c0'}"
                                                        : "")
                        .arg(variant == "child-clipped" ? "EClip{x:20;y:20;width:100;height:80;radius:8;" : "")
                        .arg(variant == "child-clipped" ? "}" : "")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(240, 160);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(240, 160);
                auto *referenceItem = static_cast<QQuickItem *>(root);
                if (variant == "child-clipped")
                    view.show();
                else
                    referenceItem->setParentItem(capture.contentItem());
                rendering.initialize(nullptr);
                rendering.grab();
#else
                view.show();
#endif
                auto *tested = root->findChild<QQuickItem *>("tested");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(240, 160);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#202024" : "#eeeeee"));
                owner.setPalette(palette);
                QWidget *rectangleParent = &owner;
                if (variant == "child-clipped")
                {
                    auto *clip = new EUI::EClip(&owner);
                    clip->setGeometry(20, 20, 100, 80);
                    clip->setRadius(8);
                    rectangleParent = clip;
                }
                EUI::ERectangle *rectangle =
                    advanced ? new EUI::EAdvancedRectangle(rectangleParent) : new EUI::ERectangle(rectangleParent);
                rectangle->setGeometry(30, 30, width, height);
                rectangle->setRadius(int(radius));
                rectangle->setBorderWidth(border);
                if (variant != "default" && variant != "theme-change")
                    rectangle->setColor(QColor(fill));
                if (variant != "default-border")
                    rectangle->setBorderColor(QColor(stroke));
                if (advanced)
                {
                    auto *shape = static_cast<EUI::EAdvancedRectangle *>(rectangle);
                    shape->setRadius(radii);
                    if (variant.startsWith("dash") || variant == "dot" || variant == "custom-dash" ||
                        variant == "no-pen")
                        shape->setBorderStyle(penStyle);
                    if (variant == "custom-dash")
                        shape->setDashPattern({2, 1, 4, 1});
                }
                if (variant.startsWith("gradient"))
                    rectangle->setGradient(QColor("#ef5350"), QColor("#42a5f5"));
                QPointer<EUI::ERectangle> child;
                if (variant.startsWith("child"))
                {
                    QWidget *parent = rectangle;
                    if (variant == "child-nested")
                    {
                        auto *nested = new EUI::ERectangle(rectangle);
                        nested->setColor(Qt::transparent);
                        nested->setGeometry(60, 40, 30, 30);
                        parent = nested;
                    }
                    child = new EUI::ERectangle(parent);
                    child->setColor(QColor("#50c080"));
                    child->setGeometry(variant == "child-negative" ? -15
                                       : variant == "child-nested" ? 10
                                                                   : 70,
                                       variant == "child-negative" ? -10
                                       : variant == "child-nested" ? 10
                                                                   : 50,
                                       50,
                                       40);
                    if (variant == "child-inside")
                        child->move(10, 10);
                    if (variant == "child-alpha" || variant == "child-transparent")
                        child->setColor(QColor(variant == "child-alpha" ? "#8050c080" : "transparent"));
                }
                if (variant == "child-stacked")
                {
                    auto *cover = new EUI::ERectangle(&owner);
                    cover->setGeometry(110, 90, 30, 30);
                    cover->setColor(QColor("#8080c0"));
                }
                owner.show();
                QTest::qWait(20);
                if (child)
                {
                    auto *referenceChild = tested->findChild<QQuickItem *>("child");
                    if (variant == "child-move")
                    {
                        referenceChild->setPosition(QPointF(-15, -10));
                        child->move(-15, -10);
                    }
                    if (variant == "child-resize")
                    {
                        referenceChild->setSize(QSizeF(80, 60));
                        child->resize(80, 60);
                    }
                    if (variant == "child-remove")
                    {
                        delete referenceChild;
                        delete child.data();
                    }
                    if (variant == "child-hidden")
                    {
                        referenceChild->setVisible(false);
                        child->hide();
                    }
                    if (variant == "child-color")
                    {
                        referenceChild->setProperty("color", QColor("#c06080"));
                        child->setColor(QColor("#c06080"));
                    }
                }
                if (variant == "resize")
                {
                    tested->setSize(QSizeF(123, 51));
                    rectangle->resize(123, 51);
                }
                if (variant == "move")
                {
                    tested->setPosition(QPointF(31, 41));
                    rectangle->move(31, 41);
                }
                if (variant == "color-change")
                {
                    tested->setProperty("color", QColor("#70a0c0"));
                    rectangle->setColor(QColor("#70a0c0"));
                }
                if (variant == "radii-change" || variant == "radii-clear")
                {
                    const QList<int> next = variant == "radii-clear" ? QList<int>{} : QList<int>{3, 9};
                    tested->setProperty("radius", QVariant::fromValue(next));
                    static_cast<EUI::EAdvancedRectangle *>(rectangle)->setRadius(next);
                }
                if (variant == "theme-change")
                {
                    QMetaObject::invokeMethod(root, "switchTheme");
                    EUI::ETheme::instance()->setDark(!dark);
                }
                if (variant == "disabled")
                {
                    tested->setEnabled(false);
                    rectangle->setEnabled(false);
                }
                if (variant == "hidden")
                {
                    tested->setVisible(false);
                    rectangle->hide();
                }
                QTest::qWait(20);
                if (variant == "child-clipped")
                {
                    QTest::qWait(250);
                    bool ready = false;
                    for (auto *item : root->findChildren<QQuickItem *>())
                        if (item->inherits("EBackdropRenderer"))
                            ready = item->property("ready").toBool();
                    if (!ready)
                        qFatal("Rectangle clip reference did not become ready");
                }
                QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                if (variant == "child-clipped")
                    referenceItem->setParentItem(capture.contentItem());
                reference = rendering.grab();
                referenceItem->setParentItem(view.contentItem());
                rendering.invalidate();
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Rectangle capture failed");
                reference = grab->image();
#endif
                reference         = reference.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (reference.size() != actual.size())
                    qFatal("Rectangle capture size mismatch");
                int difference = 0, largest = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = reference.pixelColor(x, y);
                        const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                               qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                        difference += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const bool natural =
                    rectangle->sizeHint() == QSize(qRound(tested->implicitWidth()), qRound(tested->implicitHeight()));
                const auto name =
                    QString("%1-%2-%3").arg(advanced ? "advanced" : "rectangle", dark ? "dark" : "light", variant);
                const bool matched = difference == 0 && natural;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"difference", difference},
                                           {"largestDelta", largest},
                                           {"natural", natural}});
                if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
                {
                    actual.save(output.filePath(name + "-widgets.png"));
                    reference.save(output.filePath(name + "-reference.png"));
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rectangle report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
