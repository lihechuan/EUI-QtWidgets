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
#include <QQmlContext>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EFieldset.h"
#include "ETextButton.h"
#include "style/ETheme.h"

class Block : public QWidget
{
public:
    Block(QSize size, QColor color, QWidget *parent) : QWidget(parent), m_size(size), m_color(color)
    {
        setAttribute(Qt::WA_OpaquePaintEvent);
    }

    QSize sizeHint() const override { return m_size; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), m_color);
    }

private:
    QSize m_size;
    QColor m_color;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_HOVER_ENABLED", "1");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("fieldset_images imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant : {QString("normal"),
                                       QString("collapsible"),
                                       QString("collapsed"),
                                       QString("disabled"),
                                       QString("empty-title"),
                                       QString("empty-content"),
                                       QString("long-title"),
                                       QString("narrow"),
                                       QString("custom-margins"),
                                       QString("hover"),
                                       QString("pressed"),
                                       QString("dynamic-theme"),
                                       QString("dynamic-title"),
                                       QString("dynamic-collapse"),
                                       QString("dynamic-expand")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            const bool collapsed   = variant == "collapsed" || variant == "dynamic-expand";
            const bool collapsible = variant != "normal";
            const bool disabled    = variant == "disabled";
            const bool content     = variant != "empty-content";
            const int width        = variant == "narrow" ? 80 : 320;
            const QString title    = variant == "empty-title" ? ""
                                     : variant == "long-title"
                                         ? "Details of this very long settings and configuration panel"
                                         : "Project settings";
            const bool margins     = variant == "custom-margins";
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:360;height:240;"
                        "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1)\n"
                        "EFieldset{objectName:'tested';x:20;y:20;width:%2;title:'%3';"
                        "collapsible:%4;collapsed:%5;enabled:%6;leftPadding:%7;rightPadding:%7;bottomPadding:%8;"
                        "%9}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(title)
                    .arg(collapsible ? "true" : "false", collapsed ? "true" : "false", disabled ? "false" : "true")
                    .arg(margins ? 10 : 16)
                    .arg(margins ? 10 : 16)
                    .arg(content ? "Rectangle{width:parent.width;height:40;color:'#4a78b8'}" : "")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(360, 240);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(360, 240);
            EUI::EFieldset fieldset(&owner);
            fieldset.setTitle(title);
            fieldset.setToggleable(collapsible);
            fieldset.setCollapsed(collapsed);
            fieldset.setEnabled(!disabled);
            if (margins)
                fieldset.layout()->setContentsMargins(10, 28, 10, 10);
            if (content)
                fieldset.setContent(new Block(QSize(180, 40), QColor("#4a78b8"), &fieldset));
            fieldset.setGeometry(20, 20, width, fieldset.sizeHint().height());
            owner.show();
            fieldset.show();
            QTest::qWait(20);
            auto *tested          = root->findChild<QQuickItem *>("tested");
            auto *referenceButton = root->findChild<QQuickItem *>("fieldsetToggle");
            auto *button          = fieldset.findChild<EUI::ETextButton *>("fieldsetToggle");
            if (!tested || !referenceButton || !button)
                qFatal("fieldset child missing");
            if (variant == "dynamic-theme")
            {
                EUI::ETheme::instance()->setDark(!dark);
                QQmlExpression expression(
                    qmlContext(root), root, QString("ETheme.setDark(%1)").arg(!dark ? "true" : "false"));
                expression.evaluate();
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            if (variant == "dynamic-title")
            {
                tested->setProperty("title", "Changed settings");
                fieldset.setTitle("Changed settings");
            }
            if (variant == "dynamic-collapse" || variant == "dynamic-expand")
            {
                const bool next = variant == "dynamic-collapse";
                tested->setProperty("collapsed", next);
                fieldset.setCollapsed(next);
                fieldset.resize(width, fieldset.sizeHint().height());
            }
            QTest::qWait(20);
            const bool pointer    = variant == "hover" || variant == "pressed";
            const bool pressed    = variant == "pressed";
            const QPoint position = referenceButton->mapToScene(QPointF(referenceButton->width() / 2, 13)).toPoint();
            QTest::mouseMove(&view, QPoint(350, 230));
            if (pointer)
            {
                QTest::mouseMove(&view, position);
                if (pressed)
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, position);
            }
            QTest::qWait(20);
            const bool hovered = referenceButton->property("hovered").toBool();
            if (referenceButton->property("pressed").toBool() != pressed || hovered != pointer)
                qFatal("Reference fieldset interaction mismatch");
            button->setAttribute(Qt::WA_UnderMouse, hovered);
            button->setDown(pressed);
            const qreal referenceHeight = tested->height();
            QImage referenceImage;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            {
                QQuickRenderControl rendering;
                QQuickWindow capture(&rendering);
                capture.resize(360, 240);
                auto *item = static_cast<QQuickItem *>(root);
                item->setParentItem(capture.contentItem());
                rendering.initialize(nullptr);
                if (pointer)
                {
                    QMouseEvent move(QEvent::MouseMove, position, Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(&capture, &move);
                    if (pressed)
                    {
                        QMouseEvent press(
                            QEvent::MouseButtonPress, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
                        QApplication::sendEvent(&capture, &press);
                    }
                }
                referenceImage = rendering.grab();
                if (referenceButton->property("pressed").toBool() != pressed ||
                    referenceButton->property("hovered").toBool() != pointer)
                    qFatal("Capture changed fieldset interaction");
                if (pressed)
                {
                    QMouseEvent release(
                        QEvent::MouseButtonRelease, QPoint(350, 230), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(&capture, &release);
                }
                item->setParentItem(view.contentItem());
                rendering.invalidate();
            }
#else
            auto grab = view.contentItem()->grabToImage();
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("Fieldset capture failed");
            referenceImage = grab->image();
#endif
            const auto original = referenceImage.convertToFormat(QImage::Format_ARGB32);
            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (actual.size() != original.size())
                qFatal("Fieldset capture size mismatch");
            int difference = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = actual.pixelColor(x, y);
                    const auto b = original.pixelColor(x, y);
                    if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                        ++difference;
                }
            const bool geometryMatches = qAbs(referenceHeight - fieldset.height()) < 1e-6;
            const bool matched         = !difference && geometryMatches;
            failures += !matched;
            actual.save(output.filePath(name + "-widgets.png"));
            original.save(output.filePath(name + "-reference.png"));
            if (pressed)
                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(350, 230));
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"difference", difference},
                                       {"referenceHeight", referenceHeight},
                                       {"widgetsHeight", fieldset.height()}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write fieldset images report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
