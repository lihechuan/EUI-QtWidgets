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
#include <QQuickItemGrabResult>

#include "EMenu.h"
#include "EIcons.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: inline_menu_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    QVariantList model{
        QVariantMap{{"index", "a"}, {"text", "Overview"}, {"iconSource", int(EUI::EIcons::IconType::CHECK)}},
        QVariantMap{{"index", "b"}, {"text", "Disabled"}, {"disabled", true}},
        QVariantMap{{"index", "c"},
                    {"text", "Settings"},
                    {"children",
                     QVariantList{QVariantMap{{"index", "c-1"}, {"text", "Profile"}},
                                  QVariantMap{{"index", "c-2"}, {"text", "Security"}}}}},
        QVariantMap{{"index", "d"}, {"text", "Final entry"}}};
    if (qEnvironmentVariableIsSet("EUI_INLINE_GROUP"))
        model.append(QVariantMap{{"index", "group"},
                                 {"text", "Group title"},
                                 {"group", true},
                                 {"children", QVariantList{QVariantMap{{"index", "g-1"}, {"text", "Grouped child"}}}}});
    const auto modelJson = QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact);
    for (bool dark : {false, true})
        for (int mode : {0, 1, 2})
            for (int variant : {0, 1, 2, 3})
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
                                          "Component.onCompleted:ETheme.setDark(%1);EMenu{objectName:'reference';"
                                          "x:100;y:100;direction:%2;collapse:%3;model:%4}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(mode == 1 ? 0 : 1)
                                      .arg(mode == 2 ? "true" : "false", QString::fromUtf8(modelJson))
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
                EUI::EMenu menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setDirection(mode == 1 ? Qt::Horizontal : Qt::Vertical);
                menu.setCollapse(mode == 2);
                menu.setModel(model);
                menu.move(100, 100);
                menu.resize(menu.sizeHint());
                menu.show();
                auto *reference      = root->findChild<QQuickItem *>("reference");
                const int itemHeight = qEnvironmentVariableIntValue("EUI_INLINE_HEIGHT");
                if (itemHeight > 0)
                {
                    reference->setProperty("itemHeight", itemHeight);
                    menu.setItemHeight(itemHeight);
                    menu.resize(menu.sizeHint());
                }
                const int menuWidth = qEnvironmentVariableIntValue("EUI_INLINE_WIDTH");
                if (menuWidth > 0)
                {
                    reference->setWidth(menuWidth);
                    menu.resize(menuWidth, menu.height());
                }
                QTest::qWait(100);
                if (variant == 1)
                {
                    reference->setProperty("currentIndex", "a");
                    menu.setCurrentIndex("a");
                }
                if (variant == 2)
                {
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(20);
                    QTest::mouseMove(&view, QPoint(120, 120));
                    auto buttons = menu.findChildren<QPushButton *>(QString(), Qt::FindDirectChildrenOnly);
                    auto *first  = buttons.first();
                    QEvent enter(QEvent::Enter);
                    QApplication::sendEvent(first, &enter);
                    first->setAttribute(Qt::WA_UnderMouse);
                }
                if (variant == 3 && mode == 0)
                {
                    QMetaObject::invokeMethod(reference, "open", Q_ARG(QVariant, "c"));
                    menu.open("c");
                    menu.resize(menuWidth > 0 ? menuWidth : menu.sizeHint().width(), menu.sizeHint().height());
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
                                           {"matched", matched}});
                QSignalSpy originalSelection(reference, SIGNAL(itemSelected(QString, QVariant, QVariant)));
                QSignalSpy widgetsSelection(&menu, &EUI::EMenu::itemSelected);
                const auto rowButtons = menu.findChildren<QPushButton *>(QString(), Qt::FindDirectChildrenOnly);
                auto *first           = rowButtons.first();
                QTest::mouseClick(&view,
                                  Qt::LeftButton,
                                  Qt::NoModifier,
                                  reference->mapToScene(QPointF(20, first->height() / 2.)).toPoint());
                QTest::mouseClick(first, Qt::LeftButton);
                const bool selected = originalSelection.count() == 1 && widgetsSelection.count() == 1 &&
                                      reference->property("currentIndex").toString() == menu.currentIndex();
                failures += !selected;
                samples.append(QJsonObject{{"case", name}, {"phase", "click"}, {"matched", selected}});
                const QString previous = menu.currentIndex();
                QTest::mouseClick(&view,
                                  Qt::LeftButton,
                                  Qt::NoModifier,
                                  reference->mapToScene(rowButtons.at(1)->geometry().center()).toPoint());
                QTest::mouseClick(rowButtons.at(1), Qt::LeftButton);
                const bool ignored = originalSelection.count() == 1 && widgetsSelection.count() == 1 &&
                                     reference->property("currentIndex").toString() == previous &&
                                     menu.currentIndex() == previous;
                failures += !ignored;
                samples.append(QJsonObject{{"case", name}, {"phase", "disabled-click"}, {"matched", ignored}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "inline menu failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
