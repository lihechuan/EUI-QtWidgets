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
#include <QJsonDocument>
#include <QQmlComponent>

#include "EInput.h"
#include "ELabel.h"
#include "EIftaLabel.h"
#include "EFloatLabel.h"
#include "style/ETheme.h"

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
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('A')))
        qFatal("labels_input imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray checks;
    int failures = 0;
    for (const QString &kind : {QString("ELabel"), QString("EFloatLabel"), QString("EIftaLabel")})
        for (const QString &shape : {QString("wide"), QString("narrow"), QString("zero-width"), QString("zero-height")})
            for (bool outside : {false, true})
            {
                const int width  = shape == "zero-width" ? 0 : shape == "narrow" ? 65 : 220;
                const int height = shape == "zero-height" ? 0 : kind == "ELabel" ? 20 : 52;
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                const auto body = kind == "ELabel"
                                      ? QString("ELabel{objectName:'wrapper';x:20;y:40;width:%1;height:%2;"
                                                "text:'A long account label that crosses its field';target:field}"
                                                "EInput{id:field;objectName:'field';x:20;y:100;width:220}")
                                            .arg(width)
                                            .arg(height)
                                      : QString("%1{objectName:'wrapper';x:20;y:40;width:%2;height:%3;"
                                                "text:'A long account label that crosses its field';"
                                                "EInput{objectName:'field';width:parent.width}}")
                                            .arg(kind)
                                            .arg(width)
                                            .arg(height);
                component.setData(
                    ("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:420;height:252;focus:true;" + body + '}')
                        .toUtf8(),
                    QUrl());
                auto *scene = component.create();
                if (!scene)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, scene);
                auto *wrapper           = scene->findChild<QQuickItem *>("wrapper");
                QQuickItem *sourceLabel = kind == "ELabel" ? wrapper : nullptr;
                if (!sourceLabel)
                    for (auto *item : wrapper->findChildren<QQuickItem *>())
                        if (item->metaObject()->indexOfSignal("activated()") >= 0)
                        {
                            sourceLabel = item;
                            break;
                        }
                if (!sourceLabel)
                    qFatal("Source label unavailable");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.resize(420, 252);
                auto *field = new EUI::EInput;
                EUI::ELabel *nativeLabel;
                QWidget *nativeWrapper;
                if (kind == "ELabel")
                {
                    nativeLabel   = new EUI::ELabel(&owner);
                    nativeWrapper = nativeLabel;
                    field->setParent(&owner);
                    field->setGeometry(20, 100, 220, 32);
                    nativeLabel->setTarget(field);
                }
                else
                {
                    auto *floating = kind == "EIftaLabel" ? new EUI::EIftaLabel(&owner) : new EUI::EFloatLabel(&owner);
                    nativeWrapper  = floating;
                    floating->setControl(field);
                    nativeLabel = floating->findChild<EUI::ELabel *>();
                }
                nativeLabel->setText("A long account label that crosses its field");
                nativeWrapper->setGeometry(20, 40, width, height);
                view.resize(420, 252);
                view.show();
                owner.show();
                QTest::qWait(300);
                QSignalSpy sourceActivated(sourceLabel, SIGNAL(activated()));
                QSignalSpy nativeActivated(nativeLabel, &EUI::ELabel::activated);
                if (!sourceActivated.isValid())
                    qFatal("Source activation signal unavailable");
                const qreal x      = outside ? width + 24 : 16;
                const qreal localX = x;
                const auto sourcePoint =
                    sourceLabel->mapToScene(QPointF(localX, qMax(1., sourceLabel->height() / 2))).toPoint();
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, sourcePoint);
                const int expected = sourceActivated.size();
                QApplication::setActiveWindow(&owner);
                const auto nativePoint =
                    nativeLabel->mapTo(&owner, QPoint(qRound(localX), qMax(1, nativeLabel->height() / 2)));
                auto *receiver = owner.childAt(nativePoint);
                if (!receiver)
                    receiver = &owner;
                QTest::mouseClick(receiver, Qt::LeftButton, Qt::NoModifier, receiver->mapFrom(&owner, nativePoint));
                const int actual  = nativeActivated.size();
                const bool passed = expected == actual;
                failures += !passed;
                checks.append(QJsonObject{{"case", kind + '-' + shape + (outside ? "-outside" : "-inside")},
                                          {"passed", passed},
                                          {"reference", expected},
                                          {"widgets", actual},
                                          {"pointX", sourcePoint.x()},
                                          {"pointY", sourcePoint.y()},
                                          {"nativeReceiver", QString(receiver->metaObject()->className())}});
            }
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:420;height:252;focus:true;"
                          "EFloatLabel{objectName:'first';x:20;y:40;width:0;height:0;filled:true;"
                          "text:'First overlapping account label';EInput{width:parent.width}}"
                          "EFloatLabel{objectName:'second';x:20;y:40;width:0;height:0;filled:true;"
                          "text:'Second overlapping account label';EInput{width:parent.width}}}",
                          QUrl());
        auto *scene = component.create();
        if (!scene)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, scene);
        auto *first            = scene->findChild<QQuickItem *>("first");
        auto *second           = scene->findChild<QQuickItem *>("second");
        const auto sourceLabel = [](QQuickItem *wrapper)
        {
            for (auto *item : wrapper->findChildren<QQuickItem *>())
                if (item->metaObject()->indexOfSignal("activated()") >= 0)
                    return item;
            qFatal("Source overflow label unavailable");
            return static_cast<QQuickItem *>(nullptr);
        };
        QSignalSpy sourceFirst(sourceLabel(first), SIGNAL(activated()));
        QSignalSpy sourceSecond(sourceLabel(second), SIGNAL(activated()));
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(420, 252);
        const auto createNative = [&](const QString &text)
        {
            auto *floating = new EUI::EFloatLabel(&owner);
            floating->setLabel(text);
            floating->setFilled(true);
            floating->setControl(new EUI::EInput);
            floating->setGeometry(20, 40, 0, 0);
            return floating;
        };
        auto *nativeFirst  = createNative("First overlapping account label");
        auto *nativeSecond = createNative("Second overlapping account label");
        QSignalSpy firstActivated(nativeFirst->findChild<EUI::ELabel *>(), &EUI::ELabel::activated);
        QSignalSpy secondActivated(nativeSecond->findChild<EUI::ELabel *>(), &EUI::ELabel::activated);
        view.resize(420, 252);
        view.show();
        owner.show();
        QTest::qWait(300);
        const auto point = sourceLabel(first)->mapToScene(QPointF(100, sourceLabel(first)->height() / 2)).toPoint();
        const auto recordStack = [&](const QString &name)
        {
            const bool passed =
                sourceFirst.size() == firstActivated.size() && sourceSecond.size() == secondActivated.size();
            failures += !passed;
            checks.append(QJsonObject{{"case", name},
                                      {"passed", passed},
                                      {"referenceFirst", sourceFirst.size()},
                                      {"referenceSecond", sourceSecond.size()},
                                      {"widgetsFirst", firstActivated.size()},
                                      {"widgetsSecond", secondActivated.size()}});
        };
        const auto resetStack = [&]
        {
            sourceFirst.clear();
            sourceSecond.clear();
            firstActivated.clear();
            secondActivated.clear();
        };
        for (bool raised : {false, true})
        {
            if (raised)
            {
                first->setZ(1);
                nativeFirst->raise();
            }
            QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
            QApplication::setActiveWindow(&owner);
            auto *receiver = owner.childAt(point);
            if (!receiver)
                receiver = &owner;
            QTest::mouseClick(receiver, Qt::LeftButton, Qt::NoModifier, receiver->mapFrom(&owner, point));
            recordStack(raised ? "overflow-raised-sibling" : "overflow-later-sibling");
        }
        resetStack();
        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, point);
        QTest::mouseRelease(&owner, Qt::LeftButton, Qt::NoModifier, point);
        recordStack("overflow-release-without-press");
        resetStack();
        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point);
        QTest::mousePress(&owner, Qt::LeftButton, Qt::NoModifier, point);
        first->setVisible(false);
        nativeFirst->hide();
        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, point);
        QTest::mouseRelease(&owner, Qt::LeftButton, Qt::NoModifier, point);
        recordStack("overflow-hidden-grab-cancelled");
        resetStack();
        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
        QTest::mouseClick(&owner, Qt::LeftButton, Qt::NoModifier, point);
        recordStack("overflow-hidden-sibling");
        first->setVisible(true);
        nativeFirst->show();
        qobject_cast<QQuickItem *>(scene)->forceActiveFocus();
        first->property("target").value<QQuickItem *>()->setFocus(false);
        second->property("target").value<QQuickItem *>()->setFocus(false);
        nativeFirst->findChild<EUI::EInput *>()->clearFocus();
        nativeSecond->findChild<EUI::EInput *>()->clearFocus();
        QTest::qWait(300);
        if (sourceLabel(second)->width() <= sourceLabel(first)->width())
            qFatal("Expected the second label to have a visible tail");
        const auto tail = sourceLabel(second)->mapToScene(QPointF(sourceLabel(second)->width() - 2, 9)).toPoint();
        QJsonObject tailGeometry{
            {"referenceFirstWidth", sourceLabel(first)->width()},
            {"referenceSecondWidth", sourceLabel(second)->width()},
            {"referenceFirstText", sourceLabel(first)->property("text").toString()},
            {"referenceFirstFilled", first->property("filled").toBool()},
            {"referenceFirstRaised", first->property("raised").toBool()},
            {"referenceFirstFocus", first->property("target").value<QQuickItem *>()->hasActiveFocus()},
            {"referenceFirstPixelSize", sourceLabel(first)->property("font").value<QFont>().pixelSize()},
            {"widgetsFirstWidth", nativeFirst->findChild<EUI::ELabel *>()->width()},
            {"widgetsSecondWidth", nativeSecond->findChild<EUI::ELabel *>()->width()},
            {"widgetsFirstFocused", nativeFirst->findChild<EUI::EInput *>()->hasFocus()},
            {"widgetsSecondFocused", nativeSecond->findChild<EUI::EInput *>()->hasFocus()},
            {"pointX", tail.x()},
            {"pointY", tail.y()}};
        resetStack();
        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, tail);
        QTest::mouseClick(&owner, Qt::LeftButton, Qt::NoModifier, tail);
        recordStack("overflow-restored-sibling-tail");
        auto tailResult = checks.last().toObject();
        for (auto it = tailGeometry.begin(); it != tailGeometry.end(); ++it)
            tailResult.insert(it.key(), it.value());
        checks.replace(checks.size() - 1, tailResult);
    }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"checks", checks},
                                           {"total", checks.size()},
                                           {"failures", failures}})
                     .toJson());
    return failures ? 1 : 0;
}
