#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QPushButton>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EInput.h"
#include "EInputGroup.h"
#include "style/ETheme.h"

#ifdef EUI_INPUT_GROUP_LAYOUT_PROPOSAL
#include "../../../build/input-group-layout-proposal.h"
using InputGroupUnderTest = InputGroupProposal;
#else
using InputGroupUnderTest = EUI::EInputGroup;
#endif

class FixedButton : public QPushButton
{
public:
    QSize sizeHint() const override { return QSize(80, 32); }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
};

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
    if (argc < 4 || QGuiApplication::platformName() != "offscreen")
        qFatal("input_group_input imports output reference|widgets; offscreen required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const bool widgets = QString::fromLocal8Bit(argv[3]) == "widgets";
    QJsonArray actions;
    for (const QString &variant : {QString("natural"),
                                   QString("narrow"),
                                   QString("zero-width"),
                                   QString("zero-height"),
                                   QString("rtl"),
                                   QString("negative-gap"),
                                   QString("disabled"),
                                   QString("readonly"),
                                   QString("hidden-field"),
                                   QString("dynamic-gap"),
                                   QString("dynamic-resize"),
                                   QString("hide-show")})
    {
        const int width  = variant == "zero-width" ? 0 : variant == "narrow" ? 50 : 220;
        const int height = variant == "zero-height" ? 0 : 32;
        const qreal gap  = variant == "negative-gap" ? -3.5 : 8;
        QQuickView view;
        QWidget owner;
        owner.setWindowFlag(Qt::Tool);
        owner.setWindowOpacity(0);
        owner.resize(420, 252);
        QQmlComponent component(view.engine());
        QQuickItem *sourceGroup = nullptr, *sourceField = nullptr, *sourceButton = nullptr;
        QObject *scene                   = nullptr;
        InputGroupUnderTest *nativeGroup = nullptr;
        EUI::EInput *nativeField         = nullptr;
        FixedButton *nativeButton        = nullptr;
        int clicked                      = 0;
        QWindow *window;
        if (!widgets)
        {
            view.setFlag(Qt::Tool);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nimport QtQuick.Layouts 1.15\n"
                                      "Item{id:root;width:420;height:252;focus:true;property int clickCount:0;"
                                      "EInputGroup{objectName:'group';x:20;y:40;width:%1;height:%2;spacing:%3;"
                                      "EInput{objectName:'field';text:'abc'}"
                                      "Rectangle{objectName:'button';implicitWidth:80;implicitHeight:32;color:'red';"
                                      "MouseArea{anchors.fill:parent;onClicked:root.clickCount++}}}}")
                                  .arg(width)
                                  .arg(height)
                                  .arg(gap)
                                  .toUtf8(),
                              QUrl());
            scene = component.create();
            if (!scene)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, scene);
            sourceGroup  = scene->findChild<QQuickItem *>("group");
            sourceField  = scene->findChild<QQuickItem *>("field");
            sourceButton = scene->findChild<QQuickItem *>("button");
            if (variant == "rtl")
                sourceGroup->childItems().first()->setProperty("layoutDirection", Qt::RightToLeft);
            if (variant == "disabled")
                sourceGroup->setEnabled(false);
            if (variant == "readonly")
                sourceField->setProperty("readOnly", true);
            if (variant == "hidden-field")
                sourceField->setVisible(false);
            view.resize(420, 252);
            view.show();
            view.requestActivate();
            window = &view;
            QTest::qWait(40);
            evaluate(scene, "forceActiveFocus()");
        }
        else
        {
            nativeGroup = new InputGroupUnderTest(&owner);
            nativeGroup->contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
            nativeGroup->setSpacing(gap);
            nativeField = new EUI::EInput;
            nativeField->setText("abc");
            nativeField->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            nativeButton = new FixedButton;
            nativeButton->setFocusPolicy(Qt::NoFocus);
            nativeButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            nativeGroup->addWidget(nativeField);
            nativeGroup->addWidget(nativeButton);
            nativeGroup->setGeometry(20, 40, width, height);
            if (variant == "rtl")
                nativeGroup->setLayoutDirection(Qt::RightToLeft);
            if (variant == "disabled")
                nativeGroup->setEnabled(false);
            if (variant == "readonly")
                nativeField->setReadOnly(true);
            if (variant == "hidden-field")
                nativeField->hide();
            QObject::connect(nativeButton, &QPushButton::clicked, &owner, [&] { ++clicked; });
            owner.show();
            nativeGroup->show();
            QTest::qWait(40);
            owner.windowHandle()->requestActivate();
            QTest::qWait(10);
            QApplication::setActiveWindow(&owner);
            nativeField->clearFocus();
            window = owner.windowHandle();
        }
        if (!window)
            qFatal("Missing input window");
        const auto point = [&](bool button)
        {
            if (!button && variant == "hidden-field")
                return widgets ? nativeGroup->mapTo(&owner, QPoint(25, 16))
                               : sourceGroup->mapToScene(QPointF(25, 16)).toPoint();
            if (widgets)
            {
                auto *child = button ? static_cast<QWidget *>(nativeButton) : static_cast<QWidget *>(nativeField);
                return child->mapTo(&owner, QPoint(qRound(child->width() / 2.), qRound(child->height() / 2.)));
            }
            auto *child = button ? sourceButton : sourceField;
            return child->mapToScene(QPointF(child->width() / 2, child->height() / 2)).toPoint();
        };
        const auto record = [&](const QString &name)
        {
            const QString text = widgets ? nativeField->text() : sourceField->property("text").toString();
            const QString selected =
                widgets ? nativeField->selectedText() : sourceField->property("selectedText").toString();
            actions.append(QJsonObject{
                {"case", variant + '-' + name},
                {"text", text},
                {"selectedText", selected},
                {"cursor", widgets ? nativeField->cursorPosition() : sourceField->property("cursorPosition").toInt()},
                {"focused", widgets ? nativeField->hasFocus() : sourceField->hasActiveFocus()},
                {"clicked", widgets ? clicked : scene->property("clickCount").toInt()},
                {"visible", widgets ? nativeField->isVisible() : sourceField->isVisible()},
                {"enabled", widgets ? nativeField->isEnabled() : sourceField->isEnabled()}});
        };
        record("initial");
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, point(false));
        QCoreApplication::processEvents();
        record("field-click");
        QTest::keyClick(window, Qt::Key_X);
        QCoreApplication::processEvents();
        record("key-x");
        QTest::keyClick(window, Qt::Key_A, Qt::ControlModifier);
        QCoreApplication::processEvents();
        record("select-all");
        QTest::keyClick(window, Qt::Key_Y);
        QCoreApplication::processEvents();
        record("replace-selection");
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, point(true));
        QCoreApplication::processEvents();
        record("button-click");
        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, point(true));
        QTest::mouseMove(window, QPoint(390, 220));
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, QPoint(390, 220));
        QCoreApplication::processEvents();
        record("button-cancel");
        if (variant == "dynamic-gap")
        {
            if (widgets)
                nativeGroup->setSpacing(-2.5);
            else
                sourceGroup->setProperty("spacing", -2.5);
        }
        if (variant == "dynamic-resize")
        {
            if (widgets)
                nativeGroup->resize(0, 0);
            else
            {
                sourceGroup->setWidth(0);
                sourceGroup->setHeight(0);
            }
        }
        if (variant == "hide-show")
        {
            if (widgets)
            {
                nativeGroup->hide();
                nativeGroup->show();
            }
            else
            {
                sourceGroup->setVisible(false);
                sourceGroup->setVisible(true);
            }
        }
        QTest::qWait(30);
        QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, point(true));
        QCoreApplication::processEvents();
        record("button-after-update");
    }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                         {"dpr", app.devicePixelRatio()},
                                         {"backend", widgets ? "widgets" : "reference"},
                                         {"actions", actions},
                                         {"total", actions.size()}})
                   .toJson());
    return 0;
}
