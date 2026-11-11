#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <algorithm>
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

#include "ESteps.h"
#include "style/ETheme.h"

class StepContent : public QWidget
{
public:
    explicit StepContent(int height);

    QSize sizeHint() const override;
    void setContentHeight(int height);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int m_height;
};
StepContent::StepContent(int height) : m_height(height)
{
}
QSize StepContent::sizeHint() const
{
    return QSize(0, m_height);
}
void StepContent::setContentHeight(int height)
{
    m_height = height;
    updateGeometry();
}
void StepContent::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#20b080"));
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: steps_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures           = 0;
    const bool custom      = qEnvironmentVariableIsSet("EUI_STEPS_CUSTOM");
    const bool interaction = qEnvironmentVariableIsSet("EUI_STEPS_INTERACTION");
    const int slotMode     = qEnvironmentVariableIntValue("EUI_STEPS_SLOT_MODE") > 0
                                 ? qEnvironmentVariableIntValue("EUI_STEPS_SLOT_MODE")
                                 : 4;
    const bool resizeSlots = qEnvironmentVariableIsSet("EUI_STEPS_RESIZE");
    const int width        = qEnvironmentVariableIsSet("EUI_STEPS_ODD") ? 481 : 480;
    for (bool dark : {false, true})
        for (int mode : {0, 1, 2})
            for (bool center : {false, true})
                for (int variant : {0, 1, 2, 3})
                {
                    const QString name =
                        QString("%1-%2-%3-%4").arg(dark ? "dark" : "light").arg(mode).arg(center).arg(variant);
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
                        QString(
                            "import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{id:scene;property int titleHeight:40;property int "
                            "descriptionHeight:30;width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                            "Component.onCompleted:ETheme.setDark(%1);Component{id:iconSlot;Rectangle{color:'#20b080'}}"
                            "Component{id:titleSlot;Rectangle{implicitHeight:scene.titleHeight;color:'#20b080'}}"
                            "Component{id:descriptionSlot;Rectangle{implicitHeight:scene.descriptionHeight;color:'#"
                            "20b080'}}"
                            "ESteps{objectName:'reference';x:100;y:100;width:%7;height:%2;direction:%3;simple:%4;"
                            "alignCenter:%5;clickable:true;"
                            "model:[{title:'First',description:'Details',%6},{title:'Disabled',disabled:true},{title:'"
                            "Third',description:'Done',%6}]}}")
                            .arg(dark ? "true" : "false")
                            .arg(mode == 1 ? 300 : 130)
                            .arg(mode == 1 ? 1 : 0)
                            .arg(mode == 2 ? "true" : "false")
                            .arg(center ? "true" : "false")
                            .arg(custom ? slotMode == 1   ? "iconComponent:iconSlot"
                                          : slotMode == 2 ? "titleComponent:titleSlot"
                                          : slotMode == 3 ? "descriptionComponent:descriptionSlot"
                                                          : "iconComponent:iconSlot,titleComponent:titleSlot,"
                                                            "descriptionComponent:descriptionSlot"
                                        : "")
                            .arg(width)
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
                    EUI::ESteps menu(&owner);
                    menu.setAttribute(Qt::WA_DontShowOnScreen);
                    menu.setModel({QVariantMap{{"title", "First"}, {"description", "Details"}},
                                   QVariantMap{{"title", "Disabled"}, {"disabled", true}},
                                   QVariantMap{{"title", "Third"}, {"description", "Done"}}});
                    menu.setDirection(mode == 1 ? Qt::Vertical : Qt::Horizontal);
                    menu.setSimple(mode == 2);
                    menu.setAlignCenter(center);
                    menu.setClickable(true);
                    QList<StepContent *> titleSlots, descriptionSlots;
                    if (custom)
                        for (int index : {0, 2})
                        {
                            if (slotMode == 1 || slotMode == 4)
                                menu.setIconWidget(index, new StepContent(28));
                            if (slotMode == 2 || slotMode == 4)
                            {
                                auto *slot = new StepContent(40);
                                titleSlots.append(slot);
                                menu.setTitleWidget(index, slot);
                            }
                            if (slotMode == 3 || slotMode == 4)
                            {
                                auto *slot = new StepContent(30);
                                descriptionSlots.append(slot);
                                menu.setDescriptionWidget(index, slot);
                            }
                        }
                    menu.setGeometry(100, 100, width, mode == 1 ? 300 : 130);
                    menu.show();
                    auto *reference = root->findChild<QQuickItem *>("reference");
                    auto markers    = menu.findChildren<QPushButton *>(QString(), Qt::FindDirectChildrenOnly);
                    markers.erase(std::remove_if(markers.begin(),
                                                 markers.end(),
                                                 [](QPushButton *button) { return button->isHidden(); }),
                                  markers.end());
                    QList<QQuickItem *> originalMarkers;
                    QList<QQuickItem *> pending{reference};
                    for (int index = 0; index < pending.size(); ++index)
                    {
                        auto *item = pending[index];
                        if (item->property("pressed").isValid() && item->property("accessibleName").isValid())
                            originalMarkers.append(item);
                        pending.append(item->childItems());
                    }
                    if (markers.size() != 3 || originalMarkers.size() != 3)
                        qFatal("Step markers missing");
                    QSignalSpy originalChanged(reference, SIGNAL(changed(int)));
                    QSignalSpy actualChanged(&menu, &EUI::ESteps::changed);
                    QSignalSpy originalClicked(reference, SIGNAL(stepClicked(int, QVariant)));
                    QSignalSpy actualClicked(&menu, &EUI::ESteps::stepClicked);
                    QTest::qWait(50);
                    if (resizeSlots)
                    {
                        root->setProperty("titleHeight", 61);
                        root->setProperty("descriptionHeight", 45);
                        for (auto *slot : titleSlots)
                            slot->setContentHeight(61);
                        for (auto *slot : descriptionSlots)
                            slot->setContentHeight(45);
                        QTest::qWait(20);
                    }
                    if (variant == 1)
                    {
                        reference->setProperty("active", 2);
                        menu.setActive(2);
                    }
                    if (variant == 2)
                    {
                        originalMarkers.first()->forceActiveFocus(Qt::TabFocusReason);
                        QApplication::setActiveWindow(&owner);
                        markers.first()->setFocus(Qt::TabFocusReason);
                    }
                    if (variant == 3)
                    {
                        reference->setEnabled(false);
                        menu.setEnabled(false);
                    }
                    bool behavior = true;
                    if (interaction)
                    {
                        const QPoint point = originalMarkers.last()->mapToScene(QPointF(14, 14)).toPoint();
                        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mouseClick(markers.last(), Qt::LeftButton, Qt::NoModifier, QPoint(14, 14));
                        behavior = originalClicked.size() == actualClicked.size() &&
                                   originalChanged.size() == actualChanged.size() &&
                                   reference->property("active").toInt() == menu.current();
                    }
                    QTest::qWait(30);
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    auto original = capture->image()
                                        .copy(QRect(100, 100, menu.width(), menu.height()))
                                        .convertToFormat(QImage::Format_ARGB32);
                    auto actual   = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    int different = 0, largest = 0;
                    for (int y = 0; y < original.height(); ++y)
                        for (int x = 0; x < original.width(); ++x)
                        {
                            const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                            const int delta = qMax(qAbs(a.red() - b.red()),
                                                   qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                            different += delta > 0;
                            largest = qMax(largest, delta);
                        }
                    const bool matched = different == 0 && behavior &&
                                         qRound(reference->implicitWidth()) == menu.sizeHint().width() &&
                                         qRound(reference->implicitHeight()) == menu.sizeHint().height();
                    failures += !matched;
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                    samples.append(QJsonObject{{"case", name},
                                               {"differentPixels", different},
                                               {"largestDelta", largest},
                                               {"referenceNaturalHeight", reference->implicitHeight()},
                                               {"widgetsNaturalHeight", menu.sizeHint().height()},
                                               {"referenceNaturalWidth", reference->implicitWidth()},
                                               {"widgetsNaturalWidth", menu.sizeHint().width()},
                                               {"behavior", behavior},
                                               {"matched", matched}});
                }
    EUI::ESteps lifecycle;
    lifecycle.setSteps({"First", "Second"});
    lifecycle.setDirection(Qt::Vertical);
    QPointer<StepContent> title(new StepContent(90));
    lifecycle.setTitleWidget(0, title);
    const int tallHeight = lifecycle.sizeHint().height();
    QPointer<StepContent> replacement(new StepContent(40));
    lifecycle.setTitleWidget(0, replacement);
    bool lifecycleMatched = !title && replacement && replacement->parentWidget() == &lifecycle;
    lifecycle.setTitleWidget(0, replacement);
    lifecycleMatched &= replacement && lifecycle.sizeHint().height() < tallHeight;
    QPointer<StepContent> icon(new StepContent(28));
    lifecycle.setIconWidget(1, icon);
    lifecycle.setSteps({"First"});
    lifecycleMatched &= icon && icon->isHidden();
    lifecycle.setSteps({"First", "Second"});
    lifecycleMatched &= icon && !icon->isHidden() && icon->parentWidget() != &lifecycle;
    lifecycle.setTitleWidget(0, nullptr);
    lifecycleMatched &= !replacement;
    auto *invalid = new StepContent(20);
    lifecycle.setTitleWidget(-1, invalid);
    lifecycle.setDescriptionWidget(2, invalid);
    lifecycleMatched &= !invalid->parentWidget();
    delete invalid;
    auto *removedSlot = new StepContent(100);
    lifecycle.setTitleWidget(0, removedSlot);
    delete removedSlot;
    QTest::qWait(5);
    lifecycleMatched &= lifecycle.sizeHint().height() < tallHeight;
    failures += !lifecycleMatched;
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}, {"lifecycle", lifecycleMatched}})
            .toJson());
    qInfo() << "steps failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
