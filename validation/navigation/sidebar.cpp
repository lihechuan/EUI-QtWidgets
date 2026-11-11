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

#include "ESidebar.h"
#include "EDrawer.h"
#include "EIcons.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: sidebar_parity original-import-directory output-directory [case-filter]");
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
        for (int mode : {0, 1, 2, 3})
            for (int variant : {0, 1, 2, 3})
            {
                const bool responsiveTest = qEnvironmentVariableIsSet("EUI_SIDEBAR_RESPONSIVE");
                const bool overlayTest    = qEnvironmentVariableIsSet("EUI_SIDEBAR_OVERLAY") || responsiveTest;
                if (overlayTest && variant != 0)
                    continue;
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
                component.setData(
                    QString("import QtQuick 2.15\nimport EUI 1.0\n"
                            "Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                            "Component.onCompleted:ETheme.setDark(%1);ESidebar{objectName:'reference';"
                            "x:100;y:100;responsive:false;collapsed:%2;variant:'%3';title:'Workspace';model:%4}}")
                        .arg(dark ? "true" : "false")
                        .arg(mode == 1 ? "true" : "false")
                        .arg(mode == 2   ? "floating"
                             : mode == 3 ? "inset"
                                         : "sidebar",
                             QString::fromUtf8(modelJson))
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
                EUI::ESidebar menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setResponsive(false);
                menu.setCollapsed(mode == 1);
                menu.setVariant(mode == 2 ? "floating" : mode == 3 ? "inset" : "sidebar");
                menu.setTitle("Workspace");
                menu.setModel(model);
                menu.move(100, 100);
                menu.resize(menu.sizeHint());
                menu.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                if (qEnvironmentVariableIsSet("EUI_SIDEBAR_LONG_TITLE"))
                {
                    const QString title = "Workspace settings and navigation with a very long title";
                    reference->setProperty("title", title);
                    menu.setTitle(title);
                }
                const bool customSlots = qEnvironmentVariableIsSet("EUI_SIDEBAR_SLOTS");
                if (customSlots)
                {
                    QQmlComponent slotComponent(view.engine());
                    const auto createSlot = [&](const QByteArray &source, int height, const QColor &color)
                    {
                        slotComponent.setData(source, QUrl());
                        auto *component = slotComponent.create();
                        if (!component)
                            qFatal("Cannot create sidebar slot");
                        auto *widget = new QWidget;
                        widget->setFixedHeight(height);
                        widget->setMinimumWidth(0);
                        widget->setAutoFillBackground(true);
                        auto palette = widget->palette();
                        palette.setColor(QPalette::Window, color);
                        widget->setPalette(palette);
                        return qMakePair(component, widget);
                    };
                    const int headerHeight = qEnvironmentVariableIsSet("EUI_SIDEBAR_ZERO_HEADER") ? 0 : 45;
                    auto header            = createSlot(QByteArray("import QtQuick 2.15; Component { ") +
                                                 QByteArray("Rectangle{width:parent?parent.width:240;height:") +
                                                 QByteArray::number(headerHeight) + ";color:'#e6a23c'} }",
                                             headerHeight,
                                             QColor("#e6a23c"));
                    auto footer            = createSlot("import QtQuick 2.15; Component { "
                                             "Rectangle{width:parent?parent.width:240;height:37;color:'#67c23a'} }",
                                             37,
                                             QColor("#67c23a"));
                    reference->setProperty("headerComponent", QVariant::fromValue(header.first));
                    reference->setProperty("footerComponent", QVariant::fromValue(footer.first));
                    menu.setHeaderWidget(header.second);
                    menu.setFooterWidget(footer.second);
                }
                const int menuWidth = qEnvironmentVariableIntValue("EUI_INLINE_WIDTH");
                if (menuWidth > 0)
                {
                    reference->setWidth(menuWidth);
                    menu.resize(menuWidth, menu.height());
                }
                QQuickItem *originalMenu                  = nullptr;
                std::function<void(QQuickItem *)> prepare = [&](QQuickItem *item)
                {
                    if (item->property("openedIndexes").isValid())
                        originalMenu = item;
                    if (item->property("hovered").isValid())
                        item->setProperty("hoverEnabled", true);
                    for (auto *child : item->childItems())
                        prepare(child);
                };
                prepare(reference);
                if (!originalMenu)
                    qFatal("Sidebar menu missing");
                if (overlayTest)
                {
                    menu.setOpen(false);
                    reference->setProperty("open", false);
                    if (responsiveTest)
                    {
                        menu.setResponsive(true);
                        reference->setProperty("responsive", true);
                        owner.resize(600, 600);
                        view.resize(600, 600);
                        root->setProperty("width", 600);
                    }
                    else
                        menu.setOverlay(true);
                    menu.setSide(mode == 1 ? "right" : "left");
                    reference->setProperty("overlay", !responsiveTest);
                    reference->setProperty("side", mode == 1 ? "right" : "left");
                    menu.resize(menu.sizeHint());
                    menu.setOpen(true);
                    reference->setProperty("open", true);
                    QTest::qWait(350);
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
                    QPushButton *first =
                        menu.panel()->findChild<EUI::ETextButton *>(QString(), Qt::FindDirectChildrenOnly);
                    if (customSlots && qEnvironmentVariableIsSet("EUI_SIDEBAR_ZERO_HEADER"))
                        first = menu.menu()->findChildren<QPushButton *>(QString(), Qt::FindDirectChildrenOnly).first();
                    QEvent enter(QEvent::Enter);
                    QApplication::sendEvent(first, &enter);
                    first->setAttribute(Qt::WA_UnderMouse);
                }
                if (variant == 3 && mode != 1)
                {
                    QMetaObject::invokeMethod(originalMenu, "open", Q_ARG(QVariant, "c"));
                    menu.menu()->open("c");
                    menu.resize(menuWidth > 0 ? menuWidth : menu.sizeHint().width(), menu.sizeHint().height());
                }
                QTest::qWait(100);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference menu capture timed out");
                QImage original = overlayTest
                                      ? capture->image().convertToFormat(QImage::Format_ARGB32)
                                      : capture->image()
                                            .copy(QRect(reference->mapToScene(QPointF()).toPoint(),
                                                        QSize(qRound(reference->width()), qRound(reference->height()))))
                                            .convertToFormat(QImage::Format_ARGB32);
                QImage actual =
                    (overlayTest ? owner.grab() : menu.grab()).toImage().convertToFormat(QImage::Format_ARGB32);
                if (overlayTest)
                {
                    QPainter painter(&actual);
                    for (auto *drawer : menu.findChildren<EUI::EDrawer *>())
                        if (drawer->isVisible())
                            painter.drawPixmap(drawer->pos() - owner.mapToGlobal(QPoint()), drawer->grab());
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
                int outside   = 0;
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
                        outside += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const bool matched =
                    outside == 0 && reference->width() == menu.width() && reference->height() == menu.height();
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"differentPixels", different},
                                           {"outsideTolerance", outside},
                                           {"largestDelta", largest},
                                           {"referenceWidth", reference->width()},
                                           {"referenceHeight", reference->height()},
                                           {"widgetsWidth", menu.width()},
                                           {"widgetsHeight", menu.height()},
                                           {"matched", matched}});
                QSignalSpy originalSelection(reference, SIGNAL(selected(QString, QVariant)));
                QSignalSpy widgetsSelection(&menu, &EUI::ESidebar::itemSelected);
                const auto rowButtons = menu.menu()->findChildren<QPushButton *>(QString(), Qt::FindDirectChildrenOnly);
                auto *first           = rowButtons.first();
                QTest::mouseClick(&view,
                                  Qt::LeftButton,
                                  Qt::NoModifier,
                                  originalMenu->mapToScene(QPointF(20, first->height() / 2.)).toPoint());
                QTest::mouseClick(first, Qt::LeftButton);
                const bool selected = originalSelection.count() == 1 && widgetsSelection.count() == 1 &&
                                      reference->property("currentIndex").toString() == menu.currentIndex();
                failures += !selected;
                samples.append(QJsonObject{{"case", name}, {"phase", "click"}, {"matched", selected}});
                const QString previous = menu.currentIndex();
                QTest::mouseClick(&view,
                                  Qt::LeftButton,
                                  Qt::NoModifier,
                                  originalMenu->mapToScene(rowButtons.at(1)->geometry().center()).toPoint());
                QTest::mouseClick(rowButtons.at(1), Qt::LeftButton);
                const bool ignored = originalSelection.count() == 1 && widgetsSelection.count() == 1 &&
                                     reference->property("currentIndex").toString() == previous &&
                                     menu.currentIndex() == previous;
                failures += !ignored;
                samples.append(QJsonObject{{"case", name}, {"phase", "disabled-click"}, {"matched", ignored}});
                if (overlayTest)
                {
                    reference->setProperty("open", true);
                    menu.setOpen(true);
                    QTest::qWait(40);
                    reference->setProperty("open", false);
                    menu.setOpen(false);
                    QTest::qWait(40);
                    reference->setProperty("open", true);
                    menu.setOpen(true);
                    QTest::qWait(350);
                    auto *drawer        = menu.findChild<EUI::EDrawer *>();
                    const bool reopened = drawer && drawer->isVisible() && drawer->position() > .999 && menu.isOpen();
                    failures += !reopened;
                    samples.append(QJsonObject{{"case", name}, {"phase", "reopen-during-exit"}, {"matched", reopened}});
                    menu.setOpen(false);
                    reference->setProperty("open", false);
                    QTest::qWait(350);
                    const bool closed =
                        !drawer->isVisible() && (!menu.overlayWidget() || !menu.overlayWidget()->isVisible());
                    failures += !closed;
                    samples.append(QJsonObject{{"case", name}, {"phase", "closed"}, {"matched", closed}});
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "sidebar failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
