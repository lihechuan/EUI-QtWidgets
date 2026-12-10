#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QKeyEvent>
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

#include "EIcons.h"
#include "EDropdown.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: menu_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "teardown")
    {
        for (const auto *mode : {"click", "hover", "contextmenu"})
        {
            QPointer<EUI::EDropdown> dropdown;
            {
                QWidget owner;
                dropdown = new EUI::EDropdown(&owner);
                dropdown->setModel({QStringLiteral("Action")});
                dropdown->setTrigger(QString::fromLatin1(mode));
                if (dropdown->trigger() == "contextmenu")
                    dropdown->setReference(&owner);
                QApplication::processEvents();
            }
            if (dropdown)
                qFatal("Owner did not destroy its dropdown");
        }
        qInfo("Click, hover and context menu dropdowns passed owner teardown");
        return 0;
    }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool inverse : {false, true})
            for (int variant : {0, 1, 2, 3, 4, 5})
                for (const QString &placement : {QString("bottom-start"), QString("top-end")})
                {
                    const QString name = QString("%1-%2-%3-%4")
                                             .arg(dark ? "dark" : "light", inverse ? "inverse" : "normal")
                                             .arg(variant)
                                             .arg(placement);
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
                        QString("import QtQuick 2.15\nimport EUI "
                                "1.0\nRectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';Component."
                                "onCompleted:ETheme.setDark(%1);EDropdown{"
                                "objectName:'reference';x:300;y:240;width:120;height:32;text:'Options';effect:'%2';"
                                "placement:%3;model:[{text:'%5',command:'open',iconSource:%6},{text:'Disabled',"
                                "disabled:true},{"
                                "text:'Selected',checkable:true,checked:true},{text:'Remove',divided:%4}]}}")
                            .arg(dark ? "true" : "false", inverse ? "dark" : "light")
                            .arg(placement.startsWith("top") ? 2 : 6)
                            .arg(variant == 2 ? "true" : "false")
                            .arg(variant == 5 ? "Long menu item which should be elided" : "Open")
                            .arg(variant == 4 ? int(EUI::EIcons::IconType::CHECK) : 0)
                            .toUtf8(),
                        QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    const int anchorX = qEnvironmentVariableIsSet("EUI_MENU_EDGE") ? 680 : 300;
                    const int anchorY =
                        qEnvironmentVariableIsSet("EUI_MENU_EDGE") ? (placement.startsWith("top") ? 0 : 568) : 240;
                    view.resize(800, 600);
                    view.show();
                    QWidget owner;
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.resize(800, 600);
                    owner.show();
                    EUI::EDropdown dropdown(&owner);
                    dropdown.setAttribute(Qt::WA_DontShowOnScreen);
                    dropdown.setGeometry(anchorX, anchorY, 120, 32);
                    dropdown.setText("Options");
                    dropdown.setEffect(inverse ? "dark" : "light");
                    dropdown.setPlacement(placement);
                    dropdown.setModel(
                        {QVariantMap{{"text", variant == 5 ? "Long menu item which should be elided" : "Open"},
                                     {"command", "open"},
                                     {"iconSource", variant == 4 ? int(EUI::EIcons::IconType::CHECK) : 0}},
                         QVariantMap{{"text", "Disabled"}, {"disabled", true}},
                         QVariantMap{{"text", "Selected"}, {"checkable", true}, {"checked", true}},
                         QVariantMap{{"text", "Remove"}, {"divided", variant == 2}}});
                    const int maximumHeight = qEnvironmentVariableIntValue("EUI_MENU_MAX_HEIGHT");
                    dropdown.setMaxHeight(maximumHeight);
                    dropdown.show();
                    auto *reference = root->findChild<QObject *>("reference");
                    reference->setProperty("x", anchorX);
                    reference->setProperty("y", anchorY);
                    reference->setProperty("maxHeight", maximumHeight);
                    auto *menu = reference->property("menu").value<QObject *>();
                    if (!menu)
                        qFatal("Reference dropdown menu missing");
                    menu->setProperty("objectName", "referenceMenu");
                    QTest::qWait(50);
                    QMetaObject::invokeMethod(reference, "open");
                    if (!dropdown.open())
                        qFatal("Widgets dropdown did not open");
                    QTest::qWait(250);
                    if (variant == 1)
                    {
                        menu->setProperty("currentIndex", 0);
                        dropdown.popupMenu()->setActiveAction(dropdown.popupMenu()->actions().first());
                    }
                    if (variant == 3 && qEnvironmentVariableIsSet("EUI_MENU_INTERACTION"))
                    {
                        menu->setProperty("currentIndex", -1);
                        dropdown.popupMenu()->setActiveAction(nullptr);
                        auto *item = qvariant_cast<QQuickItem *>(menu->property("background"))->parentItem();
                        for (int index = 0; index < 2; ++index)
                        {
                            QKeyEvent press(QEvent::KeyPress, Qt::Key_Down, Qt::NoModifier);
                            QKeyEvent release(QEvent::KeyRelease, Qt::Key_Down, Qt::NoModifier);
                            QApplication::sendEvent(item, &press);
                            QApplication::sendEvent(item, &release);
                        }
                        QTest::keyClick(dropdown.popupMenu(), Qt::Key_Down);
                        QTest::keyClick(dropdown.popupMenu(), Qt::Key_Down);
                    }
                    else if (variant == 3)
                    {
                        menu->setProperty("currentIndex", 2);
                        dropdown.popupMenu()->setActiveAction(dropdown.popupMenu()->actions().at(2));
                    }
                    QTest::qWait(200);
                    auto *background = qvariant_cast<QQuickItem *>(menu->property("background"));
                    if (!background)
                        qFatal("Menu background missing");
                    auto *popup  = background->parentItem();
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference menu capture timed out");
                    QImage original = capture->image()
                                          .copy(QRect(popup->mapToScene(QPointF()).toPoint(),
                                                      QSize(qRound(popup->width()), qRound(popup->height()))))
                                          .convertToFormat(QImage::Format_ARGB32);
                    QImage actual = dropdown.popupMenu()->grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    const QSize size(qMax(original.width(), actual.width()), qMax(original.height(), actual.height()));
                    const auto flatten = [&](const QImage &image)
                    {
                        QImage canvas(size, QImage::Format_ARGB32);
                        canvas.fill(EUI::ETheme::instance()->background());
                        QPainter painter(&canvas);
                        painter.drawImage(0, 0, image);
                        return canvas;
                    };
                    original                  = flatten(original);
                    const QPoint actualOrigin = dropdown.popupMenu()->pos() - owner.mapToGlobal(QPoint());
                    QImage composite =
                        owner.grab(QRect(actualOrigin, size)).toImage().convertToFormat(QImage::Format_ARGB32);
                    {
                        QPainter painter(&composite);
                        painter.drawImage(0, 0, actual);
                    }
                    actual               = composite;
                    int different        = 0;
                    int outsideTolerance = 0;
                    int largest          = 0;
                    for (int y = 0; y < size.height(); ++y)
                        for (int x = 0; x < size.width(); ++x)
                        {
                            const auto before = original.pixel(x, y);
                            const auto after  = actual.pixel(x, y);
                            const int delta =
                                qMax(qAbs(qRed(before) - qRed(after)),
                                     qMax(qAbs(qGreen(before) - qGreen(after)), qAbs(qBlue(before) - qBlue(after))));
                            different += delta > 0;
                            outsideTolerance += delta > 1;
                            largest = qMax(largest, delta);
                        }
                    const QPointF expected      = popup->mapToScene(QPointF());
                    const QPoint actualPosition = dropdown.popupMenu()->pos() - owner.mapToGlobal(QPoint());
                    const bool matched = outsideTolerance == 0 && qAbs(expected.x() - actualPosition.x()) <= .5 &&
                                         qAbs(expected.y() - actualPosition.y()) <= .5;
                    failures += !matched;
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                    samples.append(QJsonObject{{"case", name},
                                               {"differentPixels", different},
                                               {"outsideTolerance", outsideTolerance},
                                               {"largestDelta", largest},
                                               {"referenceWidth", popup->width()},
                                               {"referenceHeight", popup->height()},
                                               {"widgetsWidth", dropdown.popupMenu()->width()},
                                               {"widgetsHeight", dropdown.popupMenu()->height()},
                                               {"referenceX", expected.x()},
                                               {"referenceY", expected.y()},
                                               {"widgetsX", actualPosition.x()},
                                               {"widgetsY", actualPosition.y()},
                                               {"matched", matched}});
                    if (variant == 3 && qEnvironmentVariableIsSet("EUI_MENU_INTERACTION"))
                    {
                        QSignalSpy originalCommand(reference, SIGNAL(command(QVariant, QVariant)));
                        QSignalSpy widgetsCommand(&dropdown, &EUI::EDropdown::command);
                        QTest::mouseClick(
                            &view, Qt::LeftButton, Qt::NoModifier, (expected + QPointF(50, 60)).toPoint());
                        QTest::mouseClick(dropdown.popupMenu(), Qt::LeftButton, Qt::NoModifier, QPoint(50, 60));
                        const bool clicked = originalCommand.count() == 1 && widgetsCommand.count() == 1 &&
                                             originalCommand.first().first() == widgetsCommand.first().first();
                        failures += !clicked;
                        samples.append(QJsonObject{{"case", name},
                                                   {"phase", "command"},
                                                   {"referenceCommands", originalCommand.count()},
                                                   {"widgetsCommands", widgetsCommand.count()},
                                                   {"matched", clicked}});
                    }
                    dropdown.close();
                    QMetaObject::invokeMethod(reference, "close");
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "menu failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
