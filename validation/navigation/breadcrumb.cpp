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

#include "EIcons.h"
#include "EBreadcrumb.h"
#include "style/ETheme.h"

class CrumbContent : public QWidget
{
public:
    explicit CrumbContent(const QSize &size, QWidget *parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QSize m_hint;
};
CrumbContent::CrumbContent(const QSize &size, QWidget *parent) : QWidget(parent), m_hint(size)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}
QSize CrumbContent::sizeHint() const
{
    return m_hint;
}
void CrumbContent::paintEvent(QPaintEvent *)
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
        qFatal("Usage: breadcrumb_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures             = 0;
    const int slotHeight     = qEnvironmentVariableIsSet("EUI_CRUMB_TALL") ? 48 : 20;
    const bool iconSeparator = qEnvironmentVariableIsSet("EUI_CRUMB_ICON");
    const bool clickableLast = qEnvironmentVariableIsSet("EUI_CRUMB_LAST");
    const int width          = qEnvironmentVariableIsSet("EUI_CRUMB_NARROW") ? 120 : 500;
    for (bool dark : {false, true})
        for (int mode : {0, 1, 2, 3, 4})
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
                component.setData(QString("import QtQuick 2.15;import EUI "
                                          "1.0;Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:ETheme.setDark(%1);Component{id:slot;Rectangle{"
                                          "implicitWidth:70;implicitHeight:%2;color:'#20b080'}}"
                                          "EBreadcrumb{objectName:'reference';x:100;y:100;width:%6;height:120;"
                                          "clickableLast:%7;separatorIcon:%8;model:[{"
                                          "text:'Home',%3},{text:'Disabled',disabled:true,%4},{text:'Details',%5}]}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(slotHeight)
                                      .arg(mode == 1 || mode == 4 ? "contentComponent:slot" : "")
                                      .arg(mode == 2 || mode == 4 ? "contentComponent:slot" : "")
                                      .arg(mode == 3 || mode == 4 ? "contentComponent:slot" : "")
                                      .arg(width)
                                      .arg(clickableLast ? "true" : "false")
                                      .arg(iconSeparator ? int(EUI::EIcons::IconType::CHEVRON_RIGHT) : 0)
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
                EUI::EBreadcrumb menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setModel({QVariantMap{{"text", "Home"}},
                               QVariantMap{{"text", "Disabled"}, {"disabled", true}},
                               QVariantMap{{"text", "Details"}}});
                for (int index = 0; index < 3; ++index)
                    if (mode == index + 1 || mode == 4)
                    {
                        auto *slot = new CrumbContent(QSize(70, slotHeight));
                        slot->setFixedWidth(70);
                        menu.setItemWidget(index, slot);
                    }
                menu.setSeparatorIcon(iconSeparator ? int(EUI::EIcons::IconType::CHEVRON_RIGHT) : 0);
                menu.setClickableLast(clickableLast);
                menu.setGeometry(100, 100, width, 120);
                menu.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                if (qEnvironmentVariableIsSet("EUI_CRUMB_FONT"))
                {
                    auto font = menu.font();
                    font.setPixelSize(17);
                    reference->setProperty("font", font);
                    menu.setFont(font);
                }
                QList<QQuickItem *> originalButtons;
                QList<QQuickItem *> pending{reference};
                for (int index = 0; index < pending.size(); ++index)
                {
                    auto *item = pending[index];
                    if (item->property("pressed").isValid() && item->isVisible())
                    {
                        item->setProperty("hoverEnabled", true);
                        originalButtons.append(item);
                    }
                    pending.append(item->childItems());
                }
                QTest::qWait(10);
                auto buttons = menu.findChildren<EUI::ETextButton *>();
                buttons.erase(std::remove_if(buttons.begin(),
                                             buttons.end(),
                                             [&menu](EUI::ETextButton *button) { return !button->isVisibleTo(&menu); }),
                              buttons.end());
                QTest::qWait(60);
                QSignalSpy originalClicked(reference, SIGNAL(clicked(int, QVariant)));
                QSignalSpy actualClicked(&menu, &EUI::EBreadcrumb::clicked);
                if (variant == 2)
                {
                    reference->setEnabled(false);
                    menu.setEnabled(false);
                }
                if ((variant == 1 || variant == 3 || variant == 4) && !originalButtons.isEmpty() && !buttons.isEmpty())
                {
                    auto *originalButton = originalButtons.first();
                    auto *button         = buttons.first();
                    const QPoint point = originalButton->mapToScene(QPointF(originalButton->width() / 2, 16)).toPoint();
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(10);
                    QTest::mouseMove(&view, point);
                    button->setAttribute(Qt::WA_UnderMouse);
                    if (variant == 3)
                    {
                        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mousePress(button, Qt::LeftButton);
                    }
                    if (variant == 4)
                    {
                        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mouseClick(button, Qt::LeftButton);
                        button->setAttribute(Qt::WA_UnderMouse);
                    }
                }
                QTest::qWait(30);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference capture timed out");
                auto original = capture->image()
                                    .copy(QRect(reference->mapToScene(QPointF()).toPoint(), reference->size().toSize()))
                                    .convertToFormat(QImage::Format_ARGB32);
                auto actual   = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0;
                int largest   = 0;
                if (original.size() == actual.size())
                    for (int y = 0; y < original.height(); ++y)
                        for (int x = 0; x < original.width(); ++x)
                        {
                            const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                            const int delta = qMax(qAbs(a.red() - b.red()),
                                                   qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                            different += delta > 0;
                            largest = qMax(largest, delta);
                        }
                const bool matched = different == 0 && original.size() == actual.size() &&
                                     qRound(reference->implicitWidth()) == menu.sizeHint().width() &&
                                     qRound(reference->implicitHeight()) == menu.sizeHint().height() &&
                                     originalClicked.size() == actualClicked.size();
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"differentPixels", different},
                                           {"largestDelta", largest},
                                           {"referenceNaturalWidth", reference->implicitWidth()},
                                           {"referenceNaturalHeight", reference->implicitHeight()},
                                           {"widgetsNaturalWidth", menu.sizeHint().width()},
                                           {"widgetsNaturalHeight", menu.sizeHint().height()},
                                           {"referenceClicked", originalClicked.size()},
                                           {"widgetsClicked", actualClicked.size()},
                                           {"matched", matched}});
            }
    EUI::EBreadcrumb lifecycle;
    lifecycle.setItems({"Home", "Details"});
    const int plainWidth = lifecycle.sizeHint().width();
    auto *first          = new CrumbContent(QSize(70, 48));
    first->setFixedWidth(70);
    QPointer<CrumbContent> originalSlot(first);
    lifecycle.setItemWidget(0, first);
    auto *second = new CrumbContent(QSize(80, 20));
    second->setFixedWidth(80);
    QPointer<CrumbContent> replacement(second);
    lifecycle.setItemWidget(0, second);
    bool lifecycleMatched = !originalSlot && replacement && lifecycle.isAncestorOf(second);
    lifecycle.setItemWidget(0, second);
    lifecycleMatched &= replacement && lifecycle.isAncestorOf(second);
    lifecycle.setModel({});
    lifecycleMatched &= replacement && replacement->isHidden();
    lifecycle.setItems({"Home", "Details"});
    lifecycleMatched &= replacement && !replacement->isHidden() && lifecycle.isAncestorOf(second);
    lifecycle.setItemWidget(0, nullptr);
    lifecycleMatched &= !replacement && lifecycle.sizeHint().width() == plainWidth;
    auto *removedSlot = new CrumbContent(QSize(100, 40));
    removedSlot->setFixedWidth(100);
    lifecycle.setItemWidget(0, removedSlot);
    QTest::qWait(5);
    delete removedSlot;
    QTest::qWait(5);
    lifecycleMatched &= lifecycle.sizeHint().width() == plainWidth;
    lifecycle.contentLayout()->setContentsMargins(28, 6, 4, 6);
    lifecycle.setItems({"Home", "Details"});
    lifecycle.resize(plainWidth + 32, 44);
    lifecycle.setAttribute(Qt::WA_DontShowOnScreen);
    lifecycle.show();
    QCoreApplication::processEvents();
    lifecycleMatched &= lifecycle.sizeHint() == QSize(plainWidth + 32, 44) &&
                        lifecycle.contentLayout()->itemAt(0)->widget()->pos() == QPoint(28, 6);
    failures += !lifecycleMatched;
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(
        QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}, {"lifecycle", lifecycleMatched}})
            .toJson());
    qInfo() << "breadcrumb failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
