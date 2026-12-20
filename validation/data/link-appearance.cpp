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
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "ELink.h"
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
        qFatal("link_appearance imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("normal"),
                                           QString("fits"),
                                           QString("narrow"),
                                           QString("tiny"),
                                           QString("no-space"),
                                           QString("rich-no-space"),
                                           QString("empty"),
                                           QString("rich"),
                                           QString("chinese"),
                                           QString("always"),
                                           QString("never"),
                                           QString("hover"),
                                           QString("color"),
                                           QString("rich-lines"),
                                           QString("rich-narrow"),
                                           QString("primary"),
                                           QString("success"),
                                           QString("warning"),
                                           QString("info"),
                                           QString("danger")})
                for (const QString &state :
                     {QString("normal"), QString("hover"), QString("pressed"), QString("disabled")})
                {
                    const auto name = QString("%1-%2-%3-%4").arg(dark ? "dark" : "light").arg(size).arg(variant, state);
                    if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                        continue;
                    const QString text    = variant == "empty"           ? QString()
                                            : variant == "fits"          ? "EUI Home"
                                            : variant.startsWith("rich") ? "<b>Read</b> <i>more</i>"
                                            : variant == "chinese"       ? QString::fromUtf8("查看详细文档")
                                                                         : "Read documentation";
                    const QString content = variant == "rich-lines" ? "<b>Read</b><br><i>more</i>" : text;
                    const QStringList styles{"default", "primary", "success", "info", "warning", "danger"};
                    const int style          = qMax(0, styles.indexOf(variant));
                    const int width          = variant == "fits"                              ? 100
                                               : variant == "narrow" || variant == "rich-narrow" ? 65
                                               : variant == "tiny"                             ? 10
                                               : variant.endsWith("no-space")                  ? 22 + size * 8
                                                                                               : 180;
                    const int height         = size == 0 ? 24 : size == 2 ? 40 : 32;
                    const QVariant underline = variant == "always" || variant == "never" || variant == "hover"
                                                   ? QVariant(variant)
                                                   : QVariant(true);
                    const QString qmlUnderline =
                        underline.type() == QVariant::Bool ? "true" : "'" + underline.toString() + "'";
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData(
                        QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:220;height:128;"
                                "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1)\n"
                                "ELink{objectName:'tested';x:20;y:20;width:%2;height:%3;size:%4;text:'%5';"
                                "underline:%6;enabled:%7;%8}}")
                            .arg(dark ? "true" : "false")
                            .arg(width)
                            .arg(height)
                            .arg(size)
                            .arg(content,
                                 qmlUnderline,
                                 state == "disabled" ? "false" : "true",
                                 QString("styleType:%1;").arg(style) + (variant == "color" ? "color:'#d1495b';" : ""))
                            .toUtf8(),
                        QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    auto *reference = root->findChild<QQuickItem *>("tested");
                    view.setContent(QUrl(), &component, root);
                    view.resize(220, 128);
                    view.show();
                    QTest::mouseMove(&view, QPoint(215, 120));
                    if (state == "hover" || state == "pressed")
                        QTest::mouseMove(&view, QPoint(20 + width / 2, 20 + height / 2));
                    if (state == "pressed")
                        QTest::mousePress(
                            &view, Qt::LeftButton, Qt::NoModifier, QPoint(20 + width / 2, 20 + height / 2));
                    EUI::EContainer owner;
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.setAutoFillBackground(true);
                    auto palette = owner.palette();
                    palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                    owner.setPalette(palette);
                    owner.resize(220, 128);
                    EUI::ELink link(&owner);
                    link.setText(content);
                    link.setStyleType(EUI::EStyle(style));
                    link.setSize(EUI::ESize(size));
                    link.setUnderline(underline);
                    link.setEnabled(state != "disabled");
                    link.setGeometry(20, 20, width, height);
                    if (variant == "color")
                        link.setColor(QColor("#d1495b"));
                    owner.show();
                    link.show();
                    link.clearFocus();
                    link.setAttribute(Qt::WA_UnderMouse, reference->property("hovered").toBool());
                    link.setDown(reference->property("pressed").toBool());
                    QTest::qWait(30);
                    if (view.size() != QSize(220, 128))
                    {
                        view.resize(220, 128);
                        QTest::qWait(30);
                    }
                    QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    {
                        const bool hovered = reference->property("hovered").toBool();
                        const bool pressed = reference->property("pressed").toBool();
                        QQuickRenderControl rendering;
                        QQuickWindow capture(&rendering);
                        capture.resize(220, 128);
                        auto *item = static_cast<QQuickItem *>(root);
                        item->setParentItem(capture.contentItem());
                        rendering.initialize(nullptr);
                        if (hovered)
                        {
                            const QPointF position(20 + width / 2., 20 + height / 2.);
                            QMouseEvent move(QEvent::MouseMove, position, Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                            QApplication::sendEvent(&capture, &move);
                            if (pressed)
                            {
                                QMouseEvent press(
                                    QEvent::MouseButtonPress, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
                                QApplication::sendEvent(&capture, &press);
                            }
                        }
                        referenceImage       = rendering.grab();
                        const bool sameState = hovered == reference->property("hovered").toBool() &&
                                               pressed == reference->property("pressed").toBool();
                        item->setParentItem(view.contentItem());
                        rendering.invalidate();
                        if (!sameState)
                            qFatal("Capture changed link interaction state");
                    }
#else
                    auto grab = view.contentItem()->grabToImage();
                    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                    if (grab->image().isNull() && !ready.wait(1000))
                        qFatal("Link capture failed");
                    referenceImage = grab->image();
#endif
                    const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
                    const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    if (actual.size() != original.size())
                        qFatal("Link capture size mismatch: reference %dx%d, native %dx%d, window DPR %g",
                               original.width(),
                               original.height(),
                               actual.width(),
                               actual.height(),
                               view.devicePixelRatio());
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
                    const bool matched = !difference;
                    failures += !matched;
                    actual.save(output.filePath(name + "-widgets.png"));
                    original.save(output.filePath(name + "-reference.png"));
                    samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"difference", difference}});
                    if (state == "pressed")
                        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(215, 120));
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write link appearance report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
