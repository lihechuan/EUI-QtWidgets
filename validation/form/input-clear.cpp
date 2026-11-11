#include <QDir>
#include <QFile>
#include <QTest>
#include <QWindow>
#include <QFileInfo>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EInput.h"
#include "EFilePicker.h"
#include "style/ETheme.h"

template <typename Input> class ClearProbe : public Input
{
public:
    explicit ClearProbe(QWidget *parent) : Input(parent) {}
    QRect clearRect() const { return this->suffixRect(); }
};

QQuickItem *clearItem(QQuickItem *parent, int icon)
{
    if (parent->property("iconSource").toInt() == icon && parent->width() > 0 && parent->isVisible())
        return parent;
    for (auto *item : parent->childItems())
        if (auto *found = clearItem(item, icon))
            return found;
    return nullptr;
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
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 4)
        qFatal("input_clear imports output reference|widgets");
    const bool reference = QString::fromLocal8Bit(argv[3]) == "reference";
    const QString file =
        QUrl::fromLocalFile(QFileInfo(QString::fromLocal8Bit(argv[0])).absoluteFilePath()).toString(QUrl::FullyEncoded);
    QJsonArray samples;
    for (const QString type : {"EInput", "EFilePicker"})
        for (bool readOnly : {false, true})
            for (const QString action : {"click", "cancel", "disable", "right"})
            {
                const auto name = type + (readOnly ? "-readonly-" : "-editable-") + action;
                if (argc > 4 && !name.contains(QString::fromLocal8Bit(argv[4])))
                    continue;
                QQuickView view;
                QWidget owner;
                QScopedPointer<QQmlComponent> component;
                QPointer<EUI::EInput> input;
                QObject *scene = nullptr;
                QWindow *window;
                QPoint point;
                int cleared = 0, values = 0;
                if (reference)
                {
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    component.reset(new QQmlComponent(view.engine()));
                    component->setData(QString(R"QML(import EUI 1.0
import QtQuick 2.15
Item {
    id: scene
    property int clears: 0
    property int values: 0
    width: 420
    height: 120
    function snapshot() {
        return JSON.stringify({text: input.text, cleared: clears, values: values,
            value: typeof input.value === "undefined" ? null : input.value})
    }
    %1 {
        id: input
        objectName: "input"
        x: 20
        y: 20
        width: 320
        height: 32
        readOnly: %2
        clearable: true
        %3
        onCleared: scene.clears++
    }
    Connections {
        target: input
        ignoreUnknownSignals: true
        function onValueChanged() { scene.values++ }
    }
})QML")
                                           .arg(type,
                                                readOnly ? "true" : "false",
                                                type == "EFilePicker" ? "value: '" + file + "'" : "text: 'old text'")
                                           .toUtf8(),
                                       QUrl());
                    scene = component->create();
                    if (!scene)
                        qFatal("%s", qPrintable(component->errorString()));
                    view.setContent(QUrl(), component.data(), scene);
                    view.resize(420, 120);
                    view.show();
                    auto *control = scene->findChild<QQuickItem *>("input");
                    QTest::qWait(30);
                    auto *icon = clearItem(control, control->property("clearIcon").toInt());
                    if (!icon)
                        qFatal("Reference clear icon unavailable");
                    point = icon->mapToScene(QPointF(icon->width() / 2., icon->height() / 2.)).toPoint();
                    scene->setProperty("clears", 0);
                    scene->setProperty("values", 0);
                    window = &view;
                }
                else
                {
                    owner.setWindowFlag(Qt::Tool);
                    owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
                    owner.setAttribute(Qt::WA_ShowWithoutActivating);
                    owner.setWindowOpacity(0);
                    owner.resize(420, 120);
                    if (type == "EFilePicker")
                    {
                        auto *picker = new ClearProbe<EUI::EFilePicker>(&owner);
                        picker->setValue(file);
                        input = picker;
                        QObject::connect(picker, &EUI::EFilePicker::valueChanged, [&] { ++values; });
                    }
                    else
                    {
                        input = new ClearProbe<EUI::EInput>(&owner);
                        input->setText("old text");
                    }
                    input->setReadOnly(readOnly);
                    input->setClearable(true);
                    input->setGeometry(20, 20, 320, 32);
                    QObject::connect(input, &EUI::EInput::cleared, [&] { ++cleared; });
                    owner.show();
                    input->show();
                    QTest::qWait(30);
                    point = input->pos() + (type == "EFilePicker"
                                                ? static_cast<ClearProbe<EUI::EFilePicker> *>(input.data())->clearRect()
                                                : static_cast<ClearProbe<EUI::EInput> *>(input.data())->clearRect())
                                               .center();
                    window = owner.windowHandle();
                }
                QJsonArray states;
                const auto record = [&]
                {
                    if (reference)
                    {
                        QVariant result;
                        if (!QMetaObject::invokeMethod(scene, "snapshot", Q_RETURN_ARG(QVariant, result)))
                            qFatal("Cannot snapshot clear input");
                        states.append(QJsonDocument::fromJson(result.toString().toUtf8()).object());
                    }
                    else
                    {
                        const auto *picker = qobject_cast<EUI::EFilePicker *>(input.data());
                        states.append(QJsonObject{
                            {"text", input->text()},
                            {"cleared", cleared},
                            {"values", values},
                            {"value",
                             picker ? QJsonValue::fromVariant(picker->value()) : QJsonValue(QJsonValue::Null)}});
                    }
                };
                const auto button = action == "right" ? Qt::RightButton : Qt::LeftButton;
                QTest::mouseMove(window, QPoint(10, 10));
                QTest::mouseMove(window, point);
                QTest::mousePress(window, button, Qt::NoModifier, point);
                record();
                if (action == "disable")
                {
                    if (reference)
                        scene->findChild<QQuickItem *>("input")->setEnabled(false);
                    else
                        input->setEnabled(false);
                }
                if (action == "cancel")
                    point = QPoint(5, 5);
                QTest::mouseMove(window, point);
                QTest::mouseRelease(window, button, Qt::NoModifier, point);
                QTest::qWait(10);
                record();
                samples.append(QJsonObject{{"case", name}, {reference ? "reference" : "widgets", states}});
            }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write input clear report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", 0}, {"samples", samples}}).toJson());
    return samples.isEmpty() ? 1 : 0;
}
