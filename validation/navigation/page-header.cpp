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

#include "EPageHeader.h"
#include "style/ETheme.h"

class HeaderContent : public QWidget
{
public:
    explicit HeaderContent(const QSize &size, QWidget *parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QSize m_hint;
};
HeaderContent::HeaderContent(const QSize &size, QWidget *parent) : QWidget(parent), m_hint(size)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}
QSize HeaderContent::sizeHint() const
{
    return m_hint;
}
void HeaderContent::paintEvent(QPaintEvent *)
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
        qFatal("Usage: page_header_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures           = 0;
    const bool longContent = qEnvironmentVariableIsSet("EUI_HEADER_LONG");
    const int width        = qEnvironmentVariableIsSet("EUI_HEADER_NARROW") ? 240 : 500;
    const QString contentText =
        longContent ? QStringLiteral("A very long page header content with 中文文字 and account settings")
                    : QStringLiteral("Account");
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
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);Component{id:crumb;Rectangle{implicitHeight:20;color:'#"
                            "20b080'}}Component{id:body;Rectangle{implicitHeight:70;color:'#20b080'}}Component{id:"
                            "iconSlot;Rectangle{implicitWidth:18;implicitHeight:18;color:'#20b080'}}Component{id:"
                            "titleSlot;Rectangle{implicitWidth:70;implicitHeight:22;color:'#20b080'}}Component{id:"
                            "contentSlot;Rectangle{implicitWidth:140;implicitHeight:26;color:'#20b080'}}EPageHeader{"
                            "objectName:'reference';x:100;y:100;width:%9;height:200;title:'Back';content:'%10';"
                            "showBack:%2;breadcrumbComponent:%3;bodyComponent:%4;iconComponent:%5;titleComponent:%6;"
                            "contentComponent:%7;%8}}")
                        .arg(dark ? "true" : "false")
                        .arg(mode == 1 ? "false" : "true")
                        .arg(mode == 2 ? "crumb" : "null")
                        .arg(mode == 2 ? "body" : "null")
                        .arg(mode == 3 ? "iconSlot" : "null")
                        .arg(mode == 3 ? "titleSlot" : "null")
                        .arg(mode == 4 ? "contentSlot" : "null")
                        .arg(mode == 4 ? "Rectangle{width:56;height:32;color:'#20b080'}" : "")
                        .arg(width)
                        .arg(contentText)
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
                EUI::EPageHeader menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setTitle("Back");
                menu.setContent(contentText);
                menu.setShowBack(mode != 1);
                if (mode == 2)
                {
                    menu.setBreadcrumbWidget(new HeaderContent(QSize(0, 20)));
                    menu.setBodyWidget(new HeaderContent(QSize(0, 70)));
                }
                HeaderContent *customTitle = nullptr;
                if (mode == 3)
                {
                    menu.setIconWidget(new HeaderContent(QSize(18, 18)));
                    customTitle = new HeaderContent(QSize(70, 22));
                    menu.setTitleWidget(customTitle);
                }
                if (mode == 4)
                {
                    auto *content = new HeaderContent(QSize(140, 26));
                    content->setFixedWidth(140);
                    menu.setContentWidget(content);
                    auto *extra = new HeaderContent(QSize(56, 32));
                    extra->setFixedWidth(56);
                    menu.setExtraWidget(extra);
                }
                menu.setGeometry(100, 100, width, 200);
                menu.show();
                auto *reference             = root->findChild<QQuickItem *>("reference");
                QQuickItem *referenceButton = nullptr;
                QList<QQuickItem *> pending{reference};
                for (int index = 0; index < pending.size(); ++index)
                {
                    auto *item = pending[index];
                    if (item->property("pressed").isValid() && item->property("text").isValid())
                    {
                        item->setProperty("hoverEnabled", true);
                        referenceButton = item;
                    }
                    pending.append(item->childItems());
                }
                auto *button = menu.findChild<EUI::ETextButton *>();
                if (!referenceButton || !button)
                    qFatal("Header button missing");
                QTest::qWait(60);
                const QPoint point =
                    referenceButton->mapToScene(QPointF(referenceButton->width() / 2, referenceButton->height() / 2))
                        .toPoint();
                if (variant == 1 && mode != 1)
                {
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(20);
                    QTest::mouseMove(&view, point);
                    button->setAttribute(Qt::WA_UnderMouse);
                }
                if (variant == 2)
                {
                    reference->setEnabled(false);
                    menu.setEnabled(false);
                }
                QSignalSpy originalBack(reference, SIGNAL(back()));
                QSignalSpy actualBack(&menu, &EUI::EPageHeader::back);
                if ((variant == 3 || variant == 4) && mode != 1)
                {
                    QTest::mouseMove(&view, QPoint(10, 10));
                    QTest::qWait(20);
                    QTest::mouseMove(&view, point);
                    QTest::qWait(20);
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                    QWidget *clickTarget = button;
                    if (variant == 4)
                    {
                        if (customTitle)
                            clickTarget = customTitle;
                        else
                            for (auto *text : menu.findChildren<EUI::EText *>())
                                if (text->text() == "Back")
                                    clickTarget = text;
                    }
                    QTest::mouseClick(clickTarget, Qt::LeftButton);
                    button->setAttribute(Qt::WA_UnderMouse);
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
                                     originalBack.size() == actualBack.size() && !button->isDown();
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
                                           {"referenceBack", originalBack.size()},
                                           {"widgetsBack", actualBack.size()},
                                           {"matched", matched}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "page header failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
