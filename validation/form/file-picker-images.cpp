#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EFilePicker.h"
#include "style/ETheme.h"
#include "EFolderPicker.h"

class PickerBackground : public QWidget
{
public:
    QColor color;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), color);
    }
};

QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Picker software renderer unavailable");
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
    image.setDevicePixelRatio(view.devicePixelRatio());
    return image;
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
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("file_picker_images imports output [filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString type : {"EFilePicker", "EFolderPicker"})
            for (int size : {0, 1, 2})
                for (const QString variant : {"empty", "value", "narrow", "disabled", "custom-title", "chinese"})
                {
                    const auto name = QString("%1-%2-%3-%4").arg(dark ? "dark" : "light", type).arg(size).arg(variant);
                    if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                        continue;
                    const bool chinese  = variant == "chinese";
                    const int width     = variant == "narrow" ? 140 : 320;
                    const int height    = size == 0 ? 24 : size == 2 ? 40 : 32;
                    const QString value = variant == "value" || variant == "narrow"
                                              ? QString("file:///C:/Files/long-file-name.txt")
                                              : QString();
                    const QString title = variant == "custom-title" ? QString("Select custom file") : QString();
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setOpacity(0);
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData(QString(R"QML(import EUI 1.0
import QtQuick 2.15
Rectangle {
    width: 420
    height: 144
    color: ETheme.dark ? "#141414" : "#ffffff"
    Component.onCompleted: { ETheme.setDark(%1); ELocale.language = "%2" }
    %3 {
        objectName: "picker"
        x: 20
        y: 20
        width: %4
        height: %5
        size: %6
        enabled: %7
        value: "%8"
        %9
    }
})QML")
                                          .arg(dark ? "true" : "false", chinese ? "zh" : "en", type)
                                          .arg(width)
                                          .arg(height)
                                          .arg(size)
                                          .arg(variant == "disabled" ? "false" : "true",
                                               value,
                                               title.isEmpty() ? QString() : "dialogTitle: '" + title + "'")
                                          .toUtf8(),
                                      QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(420, 144);
                    view.show();
                    view.resize(420, 144);
                    PickerBackground owner;
                    owner.color = QColor(dark ? "#141414" : "#ffffff");
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.resize(420, 144);
                    auto *picker =
                        type == "EFilePicker" ? new EUI::EFilePicker(&owner) : new EUI::EFolderPicker(&owner);
                    picker->setLocale(QLocale(chinese ? "zh_CN" : "en_US"));
                    picker->setSize(EUI::ESize(size));
                    picker->setValue(value);
                    picker->setEnabled(variant != "disabled");
                    if (!title.isEmpty())
                        picker->setDialogTitle(title);
                    picker->setGeometry(20, 20, width, height);
                    owner.show();
                    picker->show();
                    picker->clearFocus();
                    QTest::qWait(40);
                    const auto expected = capture(view).convertToFormat(QImage::Format_ARGB32);
                    const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    if (expected.isNull() || expected.size() != actual.size())
                        qFatal("Picker captures invalid or mismatched sizes");
                    int differences = 0, maximum = 0;
                    for (int y = 0; y < actual.height(); ++y)
                        for (int x = 0; x < actual.width(); ++x)
                        {
                            const auto a = actual.pixelColor(x, y), b = expected.pixelColor(x, y);
                            const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                                   qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                            differences += delta != 0;
                            maximum = qMax(maximum, delta);
                        }
                    auto *reference        = root->findChild<QQuickItem *>("picker");
                    const bool hintMatched = picker->sizeHint() == QSize(qCeil(reference->implicitWidth()),
                                                                         qCeil(reference->implicitHeight()));
                    const bool stateMatched =
                        picker->text() == reference->property("text").toString() &&
                        picker->placeholderText() == reference->property("placeholderText").toString();
                    const bool matched = !differences && hintMatched && stateMatched;
                    failures += !matched;
                    actual.save(output.filePath(name + "-widgets.png"));
                    expected.save(output.filePath(name + "-reference.png"));
                    samples.append(
                        QJsonObject{{"case", name},
                                    {"matched", matched},
                                    {"differentPixels", differences},
                                    {"maxDelta", maximum},
                                    {"hintMatched", hintMatched},
                                    {"stateMatched", stateMatched},
                                    {"referenceWidth", reference->implicitWidth()},
                                    {"widgetsWidth", picker->sizeHint().width()},
                                    {"referenceHeight", reference->implicitHeight()},
                                    {"widgetsHeight", picker->sizeHint().height()},
                                    {"referencePlaceholder", reference->property("placeholderText").toString()},
                                    {"widgetsPlaceholder", picker->placeholderText()}});
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write picker image report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples},
                                           {"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()}})
                     .toJson());
    return failures || samples.isEmpty() ? 1 : 0;
}
