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
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "ETabs.h"
#include <QTabBar>
#include <QTextLayout>
#include "EIcons.h"
#include "style/ETheme.h"

class TabPane : public QWidget
{
public:
    explicit TabPane(QWidget *parent);

    QSize sizeHint() const override;
};
TabPane::TabPane(QWidget *parent) : QWidget(parent)
{
    setAutoFillBackground(true);
    auto colors = palette();
    colors.setColor(QPalette::Window, QColor("#e6a23c"));
    setPalette(colors);
}
QSize TabPane::sizeHint() const
{
    return QSize(0, 80);
}

class TabLabel : public QWidget
{
public:
    explicit TabLabel(QWidget *parent = nullptr);

    QSize sizeHint() const override;
};
TabLabel::TabLabel(QWidget *parent) : QWidget(parent)
{
    setAutoFillBackground(true);
    auto colors = palette();
    colors.setColor(QPalette::Window, QColor("#67c23a"));
    setPalette(colors);
}
QSize TabLabel::sizeHint() const
{
    return QSize(70, 14);
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: tabs_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &type : {QString("line"), QString("card"), QString("border-card")})
            for (const QString &position : {QString("top"), QString("bottom"), QString("left"), QString("right")})
                for (int variant : {0, 1, 2, 3, 4})
                {
                    if (qEnvironmentVariableIsSet("EUI_TABS_INTERACTION") &&
                        (type != "line" || position != "top" || variant != 0))
                        continue;
                    const QString name =
                        QString("%1-%2-%3-%4").arg(dark ? "dark" : "light", type, position).arg(variant);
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
                        QString("import QtQuick 2.15; import EUI 1.0; Rectangle "
                                "{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:"
                                "ETheme.setDark(%1); Component{id:body;Rectangle{implicitHeight:80;color:'#e6a23c'}} "
                                "Component{id:label;Rectangle{implicitWidth:70;implicitHeight:14;color:'#67c23a'}} "
                                "ETabs{objectName:'reference';x:100;y:100;width:420;height:240;type:'%2';tabPosition:'%"
                                "3';model:[{name:'a',text:'%5',closable:%4,labelComponent:%6,contentComponent:body},{"
                                "name:'b',text:"
                                "'Disabled',"
                                "disabled:true},{name:'c',text:'Settings',contentComponent:body}]}}")
                            .arg(dark ? "true" : "false", type, position)
                            .arg(qEnvironmentVariableIntValue("EUI_TABS_OPTION") == 4 ? "true" : "false")
                            .arg(qEnvironmentVariableIsSet("EUI_TABS_LONG")
                                     ? "Overview of workspace and account settings with a very long label"
                                     : "Overview")
                            .arg(qEnvironmentVariableIntValue("EUI_TABS_OPTION") == 5 ? "label" : "null")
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
                    EUI::ETabs menu(&owner);
                    menu.setAttribute(Qt::WA_DontShowOnScreen);
                    menu.setType(type);
                    menu.setTabPosition(position);
                    menu.setModel(
                        {QVariantMap{{"name", "a"},
                                     {"text",
                                      qEnvironmentVariableIsSet("EUI_TABS_LONG")
                                          ? "Overview of workspace and account settings with a very long label"
                                          : "Overview"},
                                     {"closable", qEnvironmentVariableIntValue("EUI_TABS_OPTION") == 4}},
                         QVariantMap{{"name", "b"}, {"text", "Disabled"}, {"disabled", true}},
                         QVariantMap{{"name", "c"}, {"text", "Settings"}}});
                    if (qEnvironmentVariableIntValue("EUI_TABS_OPTION") == 5)
                        menu.setLabelWidget(0, new TabLabel);
                    for (int index : {0, 2})
                        menu.setPaneFactory(index, [](QWidget *parent) { return new TabPane(parent); });
                    menu.move(100, 100);
                    menu.resize(420, 240);
                    menu.show();
                    auto *reference  = root->findChild<QQuickItem *>("reference");
                    const int option = qEnvironmentVariableIntValue("EUI_TABS_OPTION");
                    if (option == 1)
                    {
                        reference->setProperty("closable", true);
                        menu.setClosable(true);
                    }
                    if (option == 2)
                    {
                        reference->setProperty("editable", true);
                        menu.setEditable(true);
                    }
                    if (option == 3)
                    {
                        reference->setProperty("stretch", true);
                        menu.setStretch(true);
                    }
                    const int controlSize =
                        qEnvironmentVariableIsSet("EUI_TABS_SIZE") ? qEnvironmentVariableIntValue("EUI_TABS_SIZE") : 1;
                    reference->setProperty("size", controlSize);
                    menu.setSize(EUI::ESize(controlSize));
                    if (qEnvironmentVariableIsSet("EUI_TABS_NARROW"))
                    {
                        reference->setWidth(220);
                        menu.resize(220, 240);
                    }
                    if (qEnvironmentVariableIsSet("EUI_TABS_EMPTY"))
                    {
                        reference->setProperty("model", QVariantList());
                        menu.setModel({});
                    }
                    QTest::qWait(100);
                    auto *bar = menu.findChild<QTabBar *>();
                    if (variant == 1)
                    {
                        reference->setProperty("currentIndex", 2);
                        menu.setCurrentIndex(2);
                    }
                    QList<QQuickItem *> references;
                    std::function<void(QQuickItem *)> visit = [&](QQuickItem *item)
                    {
                        if (item->property("tabIndex").isValid())
                        {
                            references.append(item);
                            item->setProperty("hoverEnabled", true);
                        }
                        for (auto *child : item->childItems())
                            visit(child);
                    };
                    visit(reference);
                    if (variant == 2 && !references.isEmpty())
                    {
                        auto *tab = references.at(2);
                        QTest::mouseMove(&view, QPoint(10, 10));
                        QTest::qWait(20);
                        QTest::mouseMove(&view, tab->mapToScene(QPointF(10, 20)).toPoint());
                        bar->setAttribute(Qt::WA_UnderMouse);
                        QMouseEvent move(QEvent::MouseMove,
                                         QPointF(bar->tabRect(2).center()),
                                         Qt::NoButton,
                                         Qt::NoButton,
                                         Qt::NoModifier);
                        QApplication::sendEvent(bar, &move);
                    }
                    if (variant == 3 && !references.isEmpty())
                    {
                        references.first()->forceActiveFocus();
                        QApplication::setActiveWindow(&owner);
                        bar->setFocus();
                    }
                    if (variant == 4)
                    {
                        reference->setEnabled(false);
                        menu.setEnabled(false);
                    }
                    QTest::qWait(100);
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference menu capture timed out");
                    QImage original =
                        capture->image()
                            .copy(QRect(reference->mapToScene(QPointF()).toPoint(), reference->size().toSize()))
                            .convertToFormat(QImage::Format_ARGB32);
                    QImage actual = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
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
                    const bool natural = !qEnvironmentVariableIsSet("EUI_TABS_NATURAL") ||
                                         (qRound(reference->implicitWidth()) == menu.sizeHint().width() &&
                                          qRound(reference->implicitHeight()) == menu.sizeHint().height());
                    const bool matched = natural && different == 0 && reference->width() == menu.width() &&
                                         reference->height() == menu.height();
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
                                               {"referenceImplicitWidth", reference->implicitWidth()},
                                               {"referenceImplicitHeight", reference->implicitHeight()},
                                               {"widgetsImplicitWidth", menu.sizeHint().width()},
                                               {"widgetsImplicitHeight", menu.sizeHint().height()},
                                               {"matched", matched}});
                    if (qEnvironmentVariableIsSet("EUI_TABS_INTERACTION"))
                    {
                        QSignalSpy originalChanged(reference, SIGNAL(tabChanged(QVariant)));
                        QSignalSpy widgetsChanged(&menu, &EUI::ETabs::tabChanged);
                        QSignalSpy originalClicked(reference, SIGNAL(tabClicked(int, QVariant)));
                        QSignalSpy widgetsClicked(&menu, &EUI::ETabs::tabClicked);
                        const auto input = [&](int index)
                        {
                            QTest::mouseClick(&view,
                                              Qt::LeftButton,
                                              Qt::NoModifier,
                                              references.at(index)->mapToScene(QPointF(10, 20)).toPoint());
                            QTest::mouseClick(bar, Qt::LeftButton, Qt::NoModifier, bar->tabRect(index).center());
                            QTest::qWait(30);
                        };
                        input(2);
                        const bool clicked = reference->property("currentIndex").toInt() == menu.currentIndex() &&
                                             menu.currentIndex() == 2 &&
                                             originalChanged.count() == widgetsChanged.count() &&
                                             originalClicked.count() == widgetsClicked.count();
                        failures += !clicked;
                        samples.append(QJsonObject{{"case", name}, {"phase", "click"}, {"matched", clicked}});
                        const int changes = originalChanged.count(), clicks = originalClicked.count();
                        input(1);
                        const bool disabled = menu.currentIndex() == 2 &&
                                              reference->property("currentIndex").toInt() == 2 &&
                                              originalChanged.count() == changes && widgetsChanged.count() == changes &&
                                              originalClicked.count() == clicks && widgetsClicked.count() == clicks;
                        failures += !disabled;
                        samples.append(QJsonObject{{"case", name}, {"phase", "disabled"}, {"matched", disabled}});
                        QKeyEvent press(QEvent::KeyPress, Qt::Key_Left, Qt::NoModifier),
                            release(QEvent::KeyRelease, Qt::Key_Left, Qt::NoModifier);
                        QApplication::sendEvent(references.at(2), &press);
                        QApplication::sendEvent(references.at(2), &release);
                        QTest::keyClick(bar, Qt::Key_Left);
                        QTest::qWait(30);
                        const bool moved = menu.currentIndex() == 0 &&
                                           reference->property("currentIndex").toInt() == 0 &&
                                           originalChanged.count() == widgetsChanged.count() &&
                                           originalClicked.count() == widgetsClicked.count();
                        failures += !moved;
                        samples.append(QJsonObject{{"case", name},
                                                   {"phase", "key-left"},
                                                   {"referenceClicks", originalClicked.count()},
                                                   {"widgetsClicks", widgetsClicked.count()},
                                                   {"matched", moved}});
                        menu.setEditable(true);
                        reference->setProperty("editable", true);
                        QTest::qWait(50);
                        QSignalSpy originalAdd(reference, SIGNAL(tabAddRequested()));
                        QSignalSpy widgetsAdd(&menu, &EUI::ETabs::tabAddRequested);
                        QTest::mouseClick(
                            &view, Qt::LeftButton, Qt::NoModifier, reference->mapToScene(QPointF(404, 20)).toPoint());
                        auto *add = menu.findChild<EUI::ETextButton *>(QString(), Qt::FindDirectChildrenOnly);
                        QTest::mouseClick(add, Qt::LeftButton);
                        const bool added = originalAdd.count() == 1 && widgetsAdd.count() == 1;
                        failures += !added;
                        samples.append(QJsonObject{{"case", name}, {"phase", "add"}, {"matched", added}});
                        QSignalSpy originalClose(reference, SIGNAL(tabClosed(int, QVariant)));
                        QSignalSpy widgetsClose(&menu, &EUI::ETabs::tabClosed);
                        QQuickItem *originalButton = nullptr;
                        for (auto *item : references.at(2)->childItems())
                            if (item->property("iconSource").toInt() == int(EUI::EIcons::IconType::XMARK))
                                originalButton = item;
                        if (!originalButton)
                            qFatal("Close button missing");
                        QTest::mouseClick(&view,
                                          Qt::LeftButton,
                                          Qt::NoModifier,
                                          originalButton->mapToScene(QPointF(12, 12)).toPoint());
                        QTest::mouseClick(bar->tabButton(2, QTabBar::RightSide), Qt::LeftButton);
                        const bool closed = originalClose.count() == 1 && widgetsClose.count() == 1 &&
                                            reference->property("count").toInt() == menu.count();
                        failures += !closed;
                        samples.append(QJsonObject{{"case", name}, {"phase", "close"}, {"matched", closed}});
                    }
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "tabs failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
