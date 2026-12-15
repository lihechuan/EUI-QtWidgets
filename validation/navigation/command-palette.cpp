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
#include "style/ETheme.h"
#include "ECommandPalette.h"
#include "EConfigProvider.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: command_palette_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures          = 0;
    const bool narrow     = qEnvironmentVariableIsSet("EUI_COMMAND_NARROW");
    const bool longText   = qEnvironmentVariableIsSet("EUI_COMMAND_LONG");
    const bool many       = qEnvironmentVariableIsSet("EUI_COMMAND_MANY");
    const int ownerWidth  = narrow ? 300 : 800;
    const int ownerHeight = narrow ? 260 : 600;
    const QString title = longText ? QStringLiteral("Open project with a very long title 中文文字 and more settings")
                                   : QStringLiteral("Open project");
    const QString description =
        longText ? QStringLiteral("Choose workspace with very long content 中文文字 and extra details")
                 : QStringLiteral("Choose workspace");
    for (bool dark : {false, true})
        for (int variant : {0, 1, 2, 3, 4, 5})
        {
            if (qEnvironmentVariableIsSet("EUI_COMMAND_INTERACTION") && variant != 0)
                continue;
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light").arg(variant);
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
                        "1.0;Rectangle{width:%2;height:%3;color:ETheme.dark?'#141414':'#ffffff';"
                        "Component.onCompleted:ETheme.setDark(%1);ECommandPalette{objectName:'reference';"
                        "placeholderText:'Search commands';visibleRows:2;model:"
                        "[{text:'%4',description:'%5',keywords:'folder "
                        "file',iconSource:EIcons.FOLDER,command:'open'},"
                        "{text:'Disabled',description:'Unavailable',enabled:false},{text:'Save',command:'save'},"
                        "{text:'Hidden',visible:false},{separator:true}];function appendCommands(){let "
                        "entries=model.slice();for(let i=0;i<12;i++)entries.push({text:'Command "
                        "'+i,description:'Description '+i,command:i});model=entries}}}")
                    .arg(dark ? "true" : "false")
                    .arg(ownerWidth)
                    .arg(ownerHeight)
                    .arg(title, description)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(ownerWidth, ownerHeight);
            view.show();
            EUI::EConfigProvider owner;
            owner.setLocale("en");
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(ownerWidth, ownerHeight);
            owner.show();
            EUI::ECommandPalette dialog(&owner);
            dialog.setAttribute(Qt::WA_DontShowOnScreen);
            dialog.setPlaceholderText("Search commands");
            dialog.setVisibleRows(2);
            dialog.setCommands({QVariantMap{{"text", title},
                                            {"description", description},
                                            {"keywords", "folder file"},
                                            {"iconSource", int(EUI::EIcons::IconType::FOLDER)},
                                            {"command", "open"}},
                                QVariantMap{{"text", "Disabled"}, {"description", "Unavailable"}, {"enabled", false}},
                                QVariantMap{{"text", "Save"}, {"command", "save"}},
                                QVariantMap{{"text", "Hidden"}, {"visible", false}},
                                QVariantMap{{"separator", true}}});
            QTest::qWait(40);
            auto *reference = root->findChild<QObject *>("reference");
            if (many)
            {
                QMetaObject::invokeMethod(reference, "appendCommands");
                auto commands = dialog.filteredItems();
                for (int index = 0; index < 12; ++index)
                    commands.append(QVariantMap{{"text", QString("Command %1").arg(index)},
                                                {"description", QString("Description %1").arg(index)},
                                                {"command", index}});
                dialog.setCommands(commands);
            }
            dialog.open();
            QMetaObject::invokeMethod(reference, "open");
            QTest::qWait(100);
            if (variant == 1 || variant == 2 || variant == 3)
            {
                const QString query = variant == 1 ? "file workspace" : variant == 2 ? "missing" : "disabled";
                reference->setProperty("query", query);
                dialog.setQuery(query);
            }
            if (variant == 4)
            {
                for (int step = 0; step < (many ? 13 : 1); ++step)
                {
                    QMetaObject::invokeMethod(reference, "moveSelection", Q_ARG(QVariant, 1));
                    dialog.moveSelection(1);
                }
            }
            if (variant == 5)
            {
                reference->setProperty("visibleRows", 1);
                dialog.setVisibleRows(1);
            }
            auto *search = root->findChild<QQuickItem *>("commandSearch");
            if (!search)
                qFatal("Reference search missing");
            search->setProperty("focus", false);
            dialog.searchInput()->clearFocus();
            QTest::qWait(50);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Reference capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
            auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            {
                QPainter painter(&actual);
                painter.drawPixmap(dialog.pos() - owner.mapToGlobal(QPoint()), dialog.grab());
            }
            int different = 0, largest = 0;
            for (int y = 0; y < original.height(); ++y)
                for (int x = 0; x < original.width(); ++x)
                {
                    const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    const int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 0;
                    largest = qMax(largest, delta);
                }
            const bool matched = different == 0 && qRound(reference->property("width").toReal()) == dialog.width() &&
                                 qRound(reference->property("height").toReal()) == dialog.height() &&
                                 reference->property("currentIndex").toInt() == dialog.currentIndex();
            failures += !matched;
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
            samples.append(QJsonObject{{"case", name},
                                       {"differentPixels", different},
                                       {"largestDelta", largest},
                                       {"referenceWidth", reference->property("width").toReal()},
                                       {"referenceHeight", reference->property("height").toReal()},
                                       {"widgetsWidth", dialog.width()},
                                       {"widgetsHeight", dialog.height()},
                                       {"referenceY", reference->property("y").toReal()},
                                       {"widgetsY", dialog.y() - owner.y()},
                                       {"referenceCurrent", reference->property("currentIndex").toInt()},
                                       {"widgetsCurrent", dialog.currentIndex()},
                                       {"matched", matched}});
            if (qEnvironmentVariableIsSet("EUI_COMMAND_INTERACTION"))
            {
                const auto check = [&](const QString &phase, bool matched)
                {
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name + "-" + phase}, {"matched", matched}});
                };
                const auto invoke = [&](const char *method, int index)
                {
                    QVariant result;
                    return QMetaObject::invokeMethod(
                               reference, method, Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, index)) &&
                           result.toBool();
                };
                const auto key = [&](int value)
                {
                    QKeyEvent press(QEvent::KeyPress, value, Qt::NoModifier),
                        release(QEvent::KeyRelease, value, Qt::NoModifier);
                    QApplication::sendEvent(search, &press);
                    QApplication::sendEvent(search, &release);
                    QTest::keyClick(dialog.searchInput(), Qt::Key(value));
                };
                reference->setProperty("query", "");
                dialog.setQuery("");
                QMetaObject::invokeMethod(reference, "resetSelection");
                dialog.resetSelection();
                key(Qt::Key_Down);
                check("key-down", reference->property("currentIndex").toInt() == 2 && dialog.currentIndex() == 2);
                key(Qt::Key_Up);
                check("key-up", reference->property("currentIndex").toInt() == 0 && dialog.currentIndex() == 0);
                check("disabled", !invoke("trigger", 1) && !dialog.trigger(1));
                check("invalid-negative", !invoke("trigger", -1) && !dialog.trigger(-1));
                check("invalid-range", !invoke("trigger", 1000) && !dialog.trigger(1000));
                reference->setProperty("closeOnTrigger", false);
                dialog.setCloseOnTrigger(false);
                QSignalSpy originalCommand(reference, SIGNAL(command(QVariant, QVariant)));
                QSignalSpy actualCommand(&dialog, &EUI::ECommandPalette::command);
                key(Qt::Key_Return);
                check("enter-command",
                      originalCommand.size() == 1 && actualCommand.size() == 1 &&
                          originalCommand[0][0] == actualCommand[0][0]);
                check("keep-open", reference->property("visible").toBool() && dialog.isVisible());
                auto *referenceList = root->findChild<QQuickItem *>("commandList");
                auto *actualList    = dialog.findChild<QListWidget *>();
                auto *actualScroll  = dialog.findChild<EUI::EScrollbar *>();
                if (!referenceList || !actualList || !actualScroll)
                    qFatal("Command list missing");
                QTest::mouseClick(
                    &view, Qt::LeftButton, Qt::NoModifier, referenceList->mapToScene(QPointF(60, 26)).toPoint());
                const auto rowArea = actualList->visualItemRect(actualList->item(0));
                QTest::mouseClick(actualList->viewport(), Qt::LeftButton, Qt::NoModifier, rowArea.center());
                check("pointer-command",
                      originalCommand.size() == 2 && actualCommand.size() == 2 &&
                          originalCommand[1][0] == actualCommand[1][0]);
                reference->setProperty("query", "folder workspace");
                dialog.setQuery("folder workspace");
                if (!qEnvironmentVariableIsSet("EUI_COMMAND_BATCH"))
                    QTest::qWait(30);
                check("filter-words",
                      dialog.filteredItems().size() == 1 &&
                          dialog.currentIndex() == reference->property("currentIndex").toInt());
                reference->setProperty("query", "nothing found");
                dialog.setQuery("nothing found");
                if (!qEnvironmentVariableIsSet("EUI_COMMAND_BATCH"))
                    QTest::qWait(30);
                check("empty-results",
                      dialog.filteredItems().isEmpty() && reference->property("currentIndex").toInt() == -1 &&
                          dialog.currentIndex() == -1);
                view.resize(360, 280);
                qobject_cast<QQuickItem *>(root)->setSize(QSizeF(360, 280));
                owner.resize(360, 280);
                QTest::qWait(100);
                auto resizedCapture = view.contentItem()->grabToImage();
                QSignalSpy resizedReady(resizedCapture.data(), &QQuickItemGrabResult::ready);
                if (resizedCapture->image().isNull() && !resizedReady.wait(1000))
                    qFatal("Resized reference capture timed out");
                check("owner-resize",
                      dialog.width() == qRound(reference->property("width").toReal()) &&
                          dialog.height() == qRound(reference->property("height").toReal()) &&
                          qAbs(dialog.y() - owner.y() - reference->property("y").toReal()) <= .5);
                QMetaObject::invokeMethod(reference, "close");
                dialog.close();
                QTest::qWait(20);
                QMetaObject::invokeMethod(reference, "open");
                dialog.open();
                QTest::qWait(30);
                check("reopen-query", reference->property("query").toString().isEmpty() && dialog.query().isEmpty());
                check("reopen-selection",
                      reference->property("currentIndex").toInt() == 0 && dialog.currentIndex() == 0);
                reference->setProperty("closeOnTrigger", true);
                dialog.setCloseOnTrigger(true);
                check("trigger-close", invoke("trigger", 2) && dialog.trigger(2));
                QTest::qWait(20);
                auto *overlay = owner.findChild<QWidget *>("euiCommandOverlay");
                check("closed-overlay",
                      !reference->property("visible").toBool() && !dialog.isVisible() && overlay &&
                          overlay->isHidden());
                QMetaObject::invokeMethod(reference, "open");
                dialog.open();
                QTest::qWait(30);
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(5, 5));
                QTest::mouseClick(overlay, Qt::LeftButton, Qt::NoModifier, QPoint(5, 5));
                QTest::qWait(20);
                check("outside-close",
                      !reference->property("visible").toBool() && !dialog.isVisible() && overlay->isHidden());
            }
        }
    auto *deletedOwner = new QWidget;
    deletedOwner->setAttribute(Qt::WA_DontShowOnScreen);
    deletedOwner->resize(500, 400);
    deletedOwner->show();
    QPointer<EUI::ECommandPalette> deletedPalette(new EUI::ECommandPalette(deletedOwner));
    deletedPalette->setAttribute(Qt::WA_DontShowOnScreen);
    deletedPalette->setCommands({QVariantMap{{"text", "One"}}});
    deletedPalette->open();
    QTest::qWait(10);
    delete deletedOwner;
    const bool lifecycle = !deletedPalette;
    failures += !lifecycle;
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}, {"lifecycle", lifecycle}}).toJson());
    qInfo() << "command palette failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
