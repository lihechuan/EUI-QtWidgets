#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QDialog>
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
#include <QQuickItemGrabResult>

#include "EDock.h"
#include "EIcons.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: dock_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures           = 0;
    const bool interaction = qEnvironmentVariableIsSet("EUI_DOCK_INTERACTION");
    const bool frames      = qEnvironmentVariableIsSet("EUI_DOCK_FRAMES");
    const int itemSize =
        qEnvironmentVariableIntValue("EUI_DOCK_ITEM") > 0 ? qEnvironmentVariableIntValue("EUI_DOCK_ITEM") : 48;
    const int iconSize        = itemSize == 48 ? 24 : 16;
    const qreal magnification = qEnvironmentVariableIsSet("EUI_DOCK_MAGNIFY") ? 2 : 1.35;
    for (bool dark : {false, true})
        for (const auto &placement :
             {QStringLiteral("bottom"), QStringLiteral("top"), QStringLiteral("left"), QStringLiteral("right")})
            for (int variant : {0, 1, 2, 3, 4, 5})
            {
                if (frames && variant != 1 && variant != 2)
                    continue;
                if (interaction && variant != 0)
                    continue;
                const QString name  = QString("%1-%2-%3").arg(dark ? "dark" : "light", placement).arg(variant);
                const bool vertical = placement == "left" || placement == "right";
                const int width     = vertical ? 80 : qEnvironmentVariableIsSet("EUI_DOCK_ODD") ? 241 : 240;
                const int height    = vertical ? 240 : 80;
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);EDock{objectName:'reference';x:100;y:100;width:%2;height:%"
                            "3;placement:'%4';itemSize:%5;iconSize:%6;magnification:%7;model:[{label:'Home',iconSource:"
                            "EIcons.HOUSE},{label:'Disabled',iconSource:EIcons.HOUSE,disabled:true},{label:'Go',"
                            "command:'go'}]}}")
                        .arg(dark ? "true" : "false")
                        .arg(width)
                        .arg(height)
                        .arg(placement)
                        .arg(itemSize)
                        .arg(iconSize)
                        .arg(magnification)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(800, 600);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(800, 600);
                owner.show();
                EUI::EDock menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setPlacement(placement);
                menu.setItemSize(itemSize);
                menu.setIconSize(iconSize);
                menu.setMagnification(magnification);
                menu.setModel({QVariantMap{{"label", "Home"}, {"iconSource", int(EUI::EIcons::IconType::HOUSE)}},
                               QVariantMap{{"label", "Disabled"},
                                           {"iconSource", int(EUI::EIcons::IconType::HOUSE)},
                                           {"disabled", true}},
                               QVariantMap{{"label", "Go"}, {"command", "go"}}});
                menu.setGeometry(100, 100, width, height);
                menu.show();
                for (auto *popup : menu.findChildren<QDialog *>())
                    popup->setAttribute(Qt::WA_DontShowOnScreen);
                auto *reference = root->findChild<QQuickItem *>("reference");
                QList<QQuickItem *> referenceButtons;
                std::function<void(QQuickItem *)> findButtons = [&](QQuickItem *item)
                {
                    if (item->property("pressed").isValid() && item->property("text").isValid())
                        referenceButtons.append(item);
                    for (auto *child : item->childItems())
                        findButtons(child);
                };
                findButtons(reference);
                const auto buttons = menu.findChildren<EUI::ETextButton *>();
                if (referenceButtons.size() != 3 || buttons.size() != 3)
                    qFatal("Dock buttons missing");
                QTest::qWait(50);
                if (variant == 1 || variant == 2 || variant == 4)
                {
                    const int index      = variant == 1 ? 0 : 2;
                    auto *originalButton = referenceButtons[index];
                    const auto point =
                        originalButton->mapToScene(QPointF(originalButton->width() / 2, originalButton->height() / 2))
                            .toPoint();
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(20);
                    QTest::mouseMove(&view, point);
                    buttons[index]->setAttribute(Qt::WA_UnderMouse);
                    QEvent enter(QEvent::Enter);
                    QApplication::sendEvent(buttons[index], &enter);
                    QTest::qWait(160);
                    if (variant == 4)
                    {
                        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mousePress(buttons[index], Qt::LeftButton);
                    }
                }
                if (variant == 3)
                {
                    referenceButtons.first()->forceActiveFocus(Qt::TabFocusReason);
                    QApplication::setActiveWindow(&owner);
                    buttons.first()->clearFocus();
                    buttons.first()->setFocus(Qt::TabFocusReason);
                }
                if (variant == 5)
                {
                    reference->setEnabled(false);
                    menu.setEnabled(false);
                }
                QTest::qWait(30);
                if (frames || qEnvironmentVariableIsSet("EUI_DOCK_HIDE_TIP"))
                {
                    for (auto *button : referenceButtons)
                        for (auto *object : button->findChildren<QObject *>())
                            if (object->property("referenceHovered").isValid() &&
                                object->property("showArrow").isValid())
                                QMetaObject::invokeMethod(object, "close");
                    for (auto *popup : menu.findChildren<QDialog *>())
                        popup->hide();
                    QTest::qWait(100);
                }
                const auto captureFrame = [&](const QString &sampleName)
                {
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference menu capture timed out");
                    QImage original =
                        capture->image()
                            .copy(QRect(reference->mapToScene(QPointF()).toPoint(), reference->size().toSize()))
                            .convertToFormat(QImage::Format_ARGB32);
                    QImage actual = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    {
                        QPainter painter(&actual);
                        for (auto *popup : menu.findChildren<QDialog *>())
                            if (popup->isVisible())
                                painter.drawPixmap(popup->pos() - menu.mapToGlobal(QPoint()), popup->grab());
                    }
                    const QSize size(qMax(original.width(), actual.width()), qMax(original.height(), actual.height()));
                    const auto flatten = [&](const QImage &image)
                    {
                        QImage canvas(size, QImage::Format_ARGB32);
                        canvas.fill(EUI::ETheme::instance()->background());
                        QPainter painter(&canvas);
                        painter.drawImage(0, 0, image);
                        return canvas;
                    };
                    original      = flatten(original);
                    actual        = flatten(actual);
                    int different = 0;
                    int largest   = 0;
                    for (int y = 0; y < size.height(); ++y)
                        for (int x = 0; x < size.width(); ++x)
                        {
                            const auto before = original.pixel(x, y);
                            const auto after  = actual.pixel(x, y);
                            const int delta =
                                qMax(qAbs(qRed(before) - qRed(after)),
                                     qMax(qAbs(qGreen(before) - qGreen(after)), qAbs(qBlue(before) - qBlue(after))));
                            different += delta > 0;
                            largest = qMax(largest, delta);
                        }
                    const bool matched = different == 0 && reference->width() == menu.width() &&
                                         reference->height() == menu.height() &&
                                         qCeil(reference->implicitWidth()) == menu.sizeHint().width() &&
                                         qCeil(reference->implicitHeight()) == menu.sizeHint().height();
                    failures += !matched;
                    original.save(output.filePath(sampleName + "-reference.png"));
                    actual.save(output.filePath(sampleName + "-widgets.png"));
                    samples.append(QJsonObject{{"case", sampleName},
                                               {"differentPixels", different},
                                               {"largestDelta", largest},
                                               {"referenceWidth", reference->width()},
                                               {"referenceHeight", reference->height()},
                                               {"widgetsWidth", menu.width()},
                                               {"widgetsHeight", menu.height()},
                                               {"referenceNaturalWidth", reference->implicitWidth()},
                                               {"referenceNaturalHeight", reference->implicitHeight()},
                                               {"widgetsNaturalWidth", menu.sizeHint().width()},
                                               {"widgetsNaturalHeight", menu.sizeHint().height()},
                                               {"matched", matched}});
                };
                if (frames)
                {
                    const int index = variant == 1 ? 0 : 2;
                    auto *button    = buttons[index];
                    auto *animation = button->findChild<QVariantAnimation *>("dockScaleAnimation");
                    if (!animation)
                        qFatal("Dock animation missing");
                    if (animation->state() == QAbstractAnimation::Running)
                        animation->pause();
                    for (auto *object : referenceButtons[index]->findChildren<QObject *>())
                        if (QByteArray(object->metaObject()->className()).contains("Behavior"))
                            object->setProperty("enabled", false);
                    for (int elapsed : {0, 30, 60, 90, 120})
                    {
                        animation->setCurrentTime(elapsed);
                        referenceButtons[index]->setScale(1 + (magnification - 1) * elapsed / 120.);
                        captureFrame(name + "-enter-" + QString::number(elapsed));
                    }
                    QTest::mouseMove(&view, QPoint(10, 10));
                    button->setAttribute(Qt::WA_UnderMouse, false);
                    QEvent leave(QEvent::Leave);
                    QApplication::sendEvent(button, &leave);
                    app.processEvents();
                    if (animation->state() == QAbstractAnimation::Running)
                        animation->pause();
                    for (int elapsed : {0, 30, 60, 90, 120})
                    {
                        animation->setCurrentTime(elapsed);
                        referenceButtons[index]->setScale(magnification - (magnification - 1) * elapsed / 120.);
                        captureFrame(name + "-leave-" + QString::number(elapsed));
                    }
                }
                else
                    captureFrame(name);
                if (interaction)
                {
                    QSignalSpy originalCommand(reference, SIGNAL(command(QVariant, QVariant)));
                    QSignalSpy actualCommand(&menu, &EUI::EDock::command);
                    const auto check = [&](const QString &phase, bool condition)
                    {
                        failures += !condition;
                        samples.append(QJsonObject{{"case", name + "-" + phase}, {"matched", condition}});
                    };
                    const auto click = [&](int index)
                    {
                        auto *originalButton = referenceButtons[index];
                        const QPoint point =
                            originalButton
                                ->mapToScene(QPointF(originalButton->width() / 2, originalButton->height() / 2))
                                .toPoint();
                        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mouseClick(buttons[index], Qt::LeftButton);
                    };
                    click(2);
                    check("click-command",
                          originalCommand.size() == 1 && actualCommand.size() == 1 &&
                              originalCommand.last().first() == QVariant("go") &&
                              actualCommand.last().first() == QVariant("go"));
                    click(1);
                    check("disabled-item", originalCommand.size() == 1 && actualCommand.size() == 1);
                    const auto invoke = [&](int index)
                    {
                        QVariant result;
                        const bool called = QMetaObject::invokeMethod(
                            reference, "trigger", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, index));
                        return called && result.toBool();
                    };
                    for (int index : {-1, 1, 3})
                        check(QString("invalid-%1").arg(index), !invoke(index) && !menu.trigger(index));
                    check("trigger-default",
                          invoke(0) && menu.trigger(0) && originalCommand.size() == 2 && actualCommand.size() == 2 &&
                              originalCommand.last().first().toInt() == 0 && actualCommand.last().first().toInt() == 0);
                    reference->setEnabled(false);
                    menu.setEnabled(false);
                    check("disabled-control", !invoke(0) && !menu.trigger(0));
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "dock failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
