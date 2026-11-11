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
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EMegaMenu.h"
#include "EIcons.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: mega_menu_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    QVariantList model{QVariantMap{{"index", "a"}, {"text", "Overview"}},
                       QVariantMap{{"index", "b"}, {"text", "Disabled"}, {"disabled", true}},
                       QVariantMap{{"index", "c"},
                                   {"text", "Settings"},
                                   {"children",
                                    QVariantList{QVariantMap{{"index", "c-1"}, {"text", "Profile"}},
                                                 QVariantMap{{"index", "c-2"}, {"text", "Security"}}}}},
                       QVariantMap{{"index", "d"}, {"text", "Final entry"}}};
    if (qEnvironmentVariableIsSet("EUI_BAR_GROUP"))
        model.append(QVariantMap{{"index", "group"},
                                 {"text", "Group title"},
                                 {"group", true},
                                 {"children", QVariantList{QVariantMap{{"index", "g-1"}, {"text", "Grouped child"}}}}});
    if (qEnvironmentVariableIsSet("EUI_MEGA_POPUP"))
    {
        QVariantList groups{QVariantMap{{"text", "Workspace"},
                                        {"children",
                                         QVariantList{QVariantMap{{"text", "Open project"}, {"command", "open"}},
                                                      QVariantMap{{"text", "Disabled command"}, {"disabled", true}},
                                                      QVariantMap{{"text", "Save changes"}, {"command", "save"}}}}},
                            QVariantMap{{"text", "Account"},
                                        {"children",
                                         QVariantList{QVariantMap{{"text", "Profile"}, {"command", "profile"}},
                                                      QVariantMap{{"text", "Sign out"}, {"command", "exit"}}}}}};
        auto first = model.first().toMap();
        first.insert("children", groups);
        model[0] = first;
    }
    const auto modelJson = QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact);
    for (bool dark : {false, true})
        for (int mode : {0, 1})
            for (int variant : {0, 1, 2, 3, 4})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(mode).arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                          "Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:ETheme.setDark(%1);EMegaMenu{objectName:'reference';"
                                          "x:100;y:100;vertical:%3;model:%2}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(QString::fromUtf8(modelJson))
                                      .arg(mode == 1 ? "true" : "false")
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
                EUI::EMegaMenu menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setVertical(mode == 1);
                menu.setModel(model);
                menu.move(100, 100);
                menu.resize(menu.sizeHint());
                menu.show();
                auto *reference       = root->findChild<QQuickItem *>("reference");
                const int columnWidth = qEnvironmentVariableIntValue("EUI_MEGA_COLUMN");
                if (columnWidth > 0)
                {
                    reference->setProperty("columnWidth", columnWidth);
                    menu.setColumnWidth(columnWidth);
                    menu.resize(menu.sizeHint());
                }
                const int menuWidth = qEnvironmentVariableIntValue("EUI_INLINE_WIDTH");
                if (menuWidth > 0)
                {
                    reference->setWidth(menuWidth);
                    menu.resize(menuWidth, menu.height());
                }
                std::function<void(QQuickItem *)> enableHover = [&](QQuickItem *item)
                {
                    if (item->property("hovered").isValid())
                        item->setProperty("hoverEnabled", true);
                    for (auto *child : item->childItems())
                        enableHover(child);
                };
                enableHover(reference);
                QTest::qWait(100);
                const auto buttons = menu.findChildren<QPushButton *>(QString(), Qt::FindDirectChildrenOnly);
                auto *first        = buttons.first();
                if (variant == 1 || variant == 3)
                {
                    menu.open(variant == 1 ? 0 : 2);
                    QMetaObject::invokeMethod(reference, "open", Q_ARG(QVariant, variant == 1 ? 0 : 2));
                }
                if (variant == 2)
                {
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(20);
                    QTest::mouseMove(&view, QPoint(120, 120));
                    const QPoint point = first->rect().center();
                    QMouseEvent move(QEvent::MouseMove, QPointF(point), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(first, &move);
                    first->setAttribute(Qt::WA_UnderMouse);
                }
                if (variant == 4)
                {
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(120, 120));
                    QTest::mousePress(first, Qt::LeftButton, Qt::NoModifier, first->rect().center());
                }
                QTest::qWait(100);
                auto capture = reference->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference menu capture timed out");
                QImage original = capture->image().convertToFormat(QImage::Format_ARGB32);
                QImage actual   = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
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
                const bool matched =
                    different == 0 && reference->width() == menu.width() && reference->height() == menu.height();
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"differentPixels", different},
                                           {"largestDelta", largest},
                                           {"referenceWidth", reference->width()},
                                           {"referenceHeight", reference->height()},
                                           {"widgetsWidth", menu.width()},
                                           {"widgetsHeight", menu.height()},
                                           {"referenceActive", reference->property("activeIndex").toInt()},
                                           {"widgetsActive", menu.activeIndex()},
                                           {"matched", matched}});
                if (variant == 1 && qEnvironmentVariableIsSet("EUI_MEGA_POPUP"))
                {
                    QObject *originalMenu = nullptr;
                    for (auto *child : reference->children())
                        if (!qobject_cast<QQuickItem *>(child) && child->property("closePolicy").isValid())
                            originalMenu = child;
                    if (!originalMenu)
                        qFatal("Menu bar popup missing");
                    auto *background = originalMenu->property("background").value<QQuickItem *>();
                    auto *popup      = background->parentItem();
                    auto *actualMenu = menu.popupWidget();
                    auto whole       = view.contentItem()->grabToImage();
                    QSignalSpy complete(whole.data(), &QQuickItemGrabResult::ready);
                    if (whole->image().isNull() && !complete.wait(1000))
                        qFatal("Popup capture timed out");
                    const QPointF origin = popup->mapToScene(QPointF());
                    QImage before =
                        whole->image()
                            .copy(QRect(origin.toPoint(), QSize(qRound(popup->width()), qRound(popup->height()))))
                            .convertToFormat(QImage::Format_ARGB32);
                    QImage after = actualMenu->grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    const QSize extent(qMax(before.width(), after.width()), qMax(before.height(), after.height()));
                    const auto composite = [&](const QImage &image)
                    {
                        QImage canvas(extent, QImage::Format_ARGB32);
                        canvas.fill(EUI::ETheme::instance()->background());
                        QPainter painter(&canvas);
                        painter.drawImage(0, 0, image);
                        return canvas;
                    };
                    before          = composite(before);
                    QImage backdrop = owner.grab(QRect(actualMenu->pos() - owner.mapToGlobal(QPoint()), extent))
                                          .toImage()
                                          .convertToFormat(QImage::Format_ARGB32);
                    {
                        QPainter painter(&backdrop);
                        painter.drawImage(0, 0, after);
                    }
                    after       = backdrop;
                    int outside = 0, difference = 0, deltaMax = 0;
                    for (int y = 0; y < extent.height(); ++y)
                        for (int x = 0; x < extent.width(); ++x)
                        {
                            const auto a = before.pixel(x, y), b = after.pixel(x, y);
                            const int delta = qMax(qAbs(qRed(a) - qRed(b)),
                                                   qMax(qAbs(qGreen(a) - qGreen(b)), qAbs(qBlue(a) - qBlue(b))));
                            outside += delta > 1;
                            difference += delta > 0;
                            deltaMax = qMax(deltaMax, delta);
                        }
                    const QPoint position = actualMenu->pos() - owner.mapToGlobal(QPoint());
                    const bool same       = outside == 0 && qAbs(position.x() - origin.x()) <= .5 &&
                                      qAbs(position.y() - origin.y()) <= .5 && popup->width() == actualMenu->width() &&
                                      popup->height() == actualMenu->height();
                    failures += !same;
                    before.save(output.filePath(name + "-popup-reference.png"));
                    after.save(output.filePath(name + "-popup-widgets.png"));
                    samples.append(QJsonObject{{"case", name},
                                               {"phase", "popup"},
                                               {"differentPixels", difference},
                                               {"outsideTolerance", outside},
                                               {"largestDelta", deltaMax},
                                               {"referenceWidth", popup->width()},
                                               {"referenceHeight", popup->height()},
                                               {"widgetsWidth", actualMenu->width()},
                                               {"widgetsHeight", actualMenu->height()},
                                               {"referenceX", origin.x()},
                                               {"referenceY", origin.y()},
                                               {"widgetsX", position.x()},
                                               {"widgetsY", position.y()},
                                               {"matched", same}});
                    QSignalSpy originalCommand(reference, SIGNAL(command(QVariant, QVariant)));
                    QSignalSpy widgetsCommand(&menu, &EUI::EMegaMenu::command);
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, (origin + QPointF(40, 65)).toPoint());
                    const auto commandButtons = actualMenu->findChildren<EUI::ETextButton *>();
                    QTest::mouseClick(commandButtons.first(), Qt::LeftButton);
                    const bool clicked = originalCommand.count() == 1 && widgetsCommand.count() == 1 &&
                                         originalCommand.first().first() == widgetsCommand.first().first() &&
                                         reference->property("activeIndex").toInt() == -1 && menu.activeIndex() == -1;
                    failures += !clicked;
                    samples.append(QJsonObject{{"case", name},
                                               {"phase", "command"},
                                               {"referenceCommands", originalCommand.count()},
                                               {"widgetsCommands", widgetsCommand.count()},
                                               {"matched", clicked}});
                }
                if (variant == 4)
                {
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(120, 120));
                    QTest::mouseRelease(first, Qt::LeftButton, Qt::NoModifier, first->rect().center());
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "mega menu failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
