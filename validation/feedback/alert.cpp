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

#include "EAlert.h"
#include "style/ETheme.h"

class AlertContent : public QWidget
{
public:
    explicit AlertContent(int height);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int m_height;
};
AlertContent::AlertContent(int height) : m_height(height)
{
}
QSize AlertContent::sizeHint() const
{
    return QSize(0, m_height);
}
void AlertContent::paintEvent(QPaintEvent *)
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
        qFatal("Usage: alert_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures        = 0;
    const bool disabled = qEnvironmentVariableIsSet("EUI_ALERT_DISABLED");
    const bool center   = qEnvironmentVariableIsSet("EUI_ALERT_CENTER");
    const bool hideIcon = qEnvironmentVariableIsSet("EUI_ALERT_NO_ICON");
    const int width     = qEnvironmentVariableIsSet("EUI_ALERT_NARROW") ? 220 : 400;
    const bool hover    = qEnvironmentVariableIsSet("EUI_ALERT_HOVER");
    const bool pressed  = qEnvironmentVariableIsSet("EUI_ALERT_PRESSED");
    const bool locked   = qEnvironmentVariableIsSet("EUI_ALERT_LOCKED");
    for (bool dark : {false, true})
        for (int style : {2, 3, 4, 5})
            for (const QString &effect : {QString("light"), QString("dark")})
                for (int mode : {0, 1, 2, 3})
                {
                    const QString name =
                        QString("%1-%2-%3-%4").arg(dark ? "dark" : "light").arg(style).arg(effect).arg(mode);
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
                            "1.0;Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                            "Component.onCompleted:ETheme.setDark(%1);Component{id:iconSlot;Rectangle{color:'#20b080'}}"
                            "Component{id:titleSlot;Rectangle{implicitHeight:39;color:'#20b080'}}Component{id:"
                            "descriptionSlot;Rectangle{implicitHeight:21;color:'#20b080'}}"
                            "EAlert{objectName:'reference';x:100;y:100;width:%2;title:'Saved "
                            "successfully';description:'%3';styleType:%4;effect:'%5';"
                            "closeText:'%6';center:%7;showIcon:%8;enabled:%9;closable:%11;%10}}")
                            .arg(dark ? "true" : "false")
                            .arg(width)
                            .arg(mode == 0 ? "" : "Changes are ready to use")
                            .arg(style)
                            .arg(effect)
                            .arg(mode == 2 ? "Got it" : "")
                            .arg(center ? "true" : "false")
                            .arg(hideIcon ? "false" : "true")
                            .arg(disabled ? "false" : "true")
                            .arg(mode == 3 ? "iconComponent:iconSlot;titleComponent:titleSlot;descriptionComponent:"
                                             "descriptionSlot;"
                                           : "")
                            .arg(locked ? "false" : "true")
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
                    EUI::EAlert alert(&owner);
                    alert.setTitle("Saved successfully");
                    alert.setDescription(mode == 0 ? "" : "Changes are ready to use");
                    alert.setEffect(effect);
                    alert.setStyleType(EUI::EStyle(style));
                    alert.setCloseText(mode == 2 ? "Got it" : "");
                    alert.setCenter(center);
                    alert.setShowIcon(!hideIcon);
                    alert.setEnabled(!disabled);
                    alert.setClosable(!locked);
                    if (mode == 3)
                    {
                        alert.setIconWidget(new AlertContent(20));
                        alert.setTitleWidget(new AlertContent(39));
                        alert.setDescriptionWidget(new AlertContent(21));
                    }
                    auto *reference = root->findChild<QQuickItem *>("reference");
                    QTest::qWait(30);
                    alert.setGeometry(100, 100, width, alert.heightForWidth(width));
                    alert.show();
                    QTest::qWait(30);
                    QQuickItem *originalDismiss = nullptr;
                    QList<QQuickItem *> pending{reference};
                    for (int index = 0; index < pending.size(); ++index)
                    {
                        auto *item = pending[index];
                        if (item->property("pressed").isValid() && item->property("text").isValid())
                            originalDismiss = item;
                        pending.append(item->childItems());
                    }
                    auto *dismiss = alert.findChild<EUI::ETextButton *>();
                    if (!originalDismiss || !dismiss)
                        qFatal("Alert dismiss missing");
                    originalDismiss->setProperty("hoverEnabled", true);
                    if (hover || pressed)
                    {
                        QTest::mouseMove(&view, QPoint(10, 10));
                        QTest::qWait(20);
                        QTest::mouseMove(
                            &view, originalDismiss->mapToScene(QPointF(originalDismiss->width() / 2, 12)).toPoint());
                        dismiss->setAttribute(Qt::WA_UnderMouse);
                        if (pressed)
                        {
                            QTest::mousePress(
                                &view,
                                Qt::LeftButton,
                                Qt::NoModifier,
                                originalDismiss->mapToScene(QPointF(originalDismiss->width() / 2, 12)).toPoint());
                            QTest::mousePress(dismiss, Qt::LeftButton);
                        }
                        QTest::qWait(20);
                    }
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    auto original = capture->image()
                                        .copy(QRect(100, 100, width, qRound(reference->height())))
                                        .convertToFormat(QImage::Format_ARGB32);
                    auto actual   = alert.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    int different = 0, largest = 0;
                    if (actual.size() == original.size())
                        for (int y = 0; y < original.height(); ++y)
                            for (int x = 0; x < original.width(); ++x)
                            {
                                const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                                const int delta = qMax(qAbs(a.red() - b.red()),
                                                       qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                                different += delta > 0;
                                largest = qMax(largest, delta);
                            }
                    const bool matched = different == 0 && actual.size() == original.size() &&
                                         qRound(reference->implicitWidth()) == alert.sizeHint().width();
                    failures += !matched;
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                    samples.append(QJsonObject{{"case", name},
                                               {"differentPixels", different},
                                               {"largestDelta", largest},
                                               {"referenceHeight", reference->height()},
                                               {"widgetsHeight", alert.height()},
                                               {"referenceHovered", originalDismiss->property("hovered").toBool()},
                                               {"referencePressed", originalDismiss->property("pressed").toBool()},
                                               {"matched", matched}});
                    if (!hover && !pressed && !locked)
                    {
                        QSignalSpy originalClosed(reference, SIGNAL(closed()));
                        QSignalSpy actualClosed(&alert, &EUI::EAlert::closed);
                        QTest::mouseClick(
                            &view,
                            Qt::LeftButton,
                            Qt::NoModifier,
                            originalDismiss->mapToScene(QPointF(originalDismiss->width() / 2, 12)).toPoint());
                        QTest::mouseClick(dismiss, Qt::LeftButton);
                        const bool closed = reference->isVisible() == alert.isVisible() &&
                                            originalClosed.size() == actualClosed.size() &&
                                            originalClosed.size() == (disabled ? 0 : 1);
                        failures += !closed;
                        samples.append(QJsonObject{{"case", name + "-close"}, {"matched", closed}});
                    }
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "alert failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
