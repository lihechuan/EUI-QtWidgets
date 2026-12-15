#include <QDir>
#include <QFile>
#include <QTest>
#include <QBuffer>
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

#include "EIcons.h"
#include "EAvatar.h"
#include "style/ETheme.h"

class AvatarFallback : public QWidget
{
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#60b080"));
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: avatar_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QImage image(150, 90, QImage::Format_ARGB32_Premultiplied);
    image.fill(QColor(224, 128, 80, 200));
    {
        QPainter painter(&image);
        painter.fillRect(QRect(7, 13, 80, 50), QColor("#5080e0"));
        painter.fillRect(QRect(110, 25, 40, 65), QColor(80, 180, 110, 140));
    }
    const QString imageKind = qEnvironmentVariable("EUI_AVATAR_IMAGE_KIND");
    if (imageKind == "small")
        image = image.scaled(7, 3);
    else if (imageKind == "portrait")
        image = image.scaled(64, 128);
    image.save(output.filePath("source.png"));
    QString file = QUrl::fromLocalFile(output.absoluteFilePath("source.png")).toString();
    if (imageKind == "svg")
    {
        QFile svg(output.filePath("source.svg"));
        if (!svg.open(QIODevice::WriteOnly))
            qFatal("Cannot create SVG fixture");
        svg.write("<svg xmlns='http://www.w3.org/2000/svg' width='120' height='80'><rect width='120' height='80' "
                  "fill='#e08050'/><circle cx='60' cy='40' r='30' fill='#5080e0'/></svg>");
        svg.close();
        file = QUrl::fromLocalFile(svg.fileName()).toString();
    }
    else if (imageKind == "data" || imageKind == "data-percent")
    {
        QByteArray bytes;
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::WriteOnly);
        image.save(&buffer, "PNG");
        file = imageKind == "data" ? "data:image/png;base64," + QString::fromLatin1(bytes.toBase64())
                                   : "data:image/png," + QString::fromLatin1(bytes.toPercentEncoding());
    }
    else if (imageKind == "qrc")
        file = "qrc:/eui/mark.svg";
    if (qEnvironmentVariableIsSet("EUI_AVATAR_SOURCE"))
        file = qEnvironmentVariable("EUI_AVATAR_SOURCE");
    QJsonArray samples;
    int failures            = 0;
    const bool textOnly     = qEnvironmentVariableIsSet("EUI_AVATAR_TEXT");
    const QString textValue = qEnvironmentVariable("EUI_AVATAR_TEXT", "AB");
    for (bool dark : {false, true})
        for (const QString &shape : {QString("circle"), QString("square")})
            for (int size : {24, 40, 65})
                for (int fill : {0, 1, 2})
                    for (bool enabled : {true, false})
                        for (const QString &kind : {QString("text"),
                                                    QString("icon"),
                                                    QString("image"),
                                                    QString("invalid"),
                                                    QString("fallback")})
                        {
                            if (textOnly && (shape != "circle" || fill != 0 || kind != "text"))
                                continue;
                            const QString name = QString("%1-%2-%3-%4-%5-%6")
                                                     .arg(dark ? "dark" : "light", shape)
                                                     .arg(size)
                                                     .arg(fill)
                                                     .arg(enabled)
                                                     .arg(kind);
                            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                                continue;
                            EUI::ETheme::instance()->setDark(dark);
                            QQuickView view;
                            view.setFlag(Qt::Tool);
                            view.setFlag(Qt::WindowDoesNotAcceptFocus);
                            view.setOpacity(0);
                            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                            QQmlComponent component(view.engine());
                            QString properties = QString("shape:'%1';size:%2;fillMode:%3;enabled:%4;text:'AB';")
                                                     .arg(shape)
                                                     .arg(size)
                                                     .arg(fill)
                                                     .arg(enabled ? "true" : "false");
                            if (kind == "icon")
                                properties += "iconSource:EIcons.PERSON;";
                            if (kind == "fallback")
                                properties +=
                                    "Rectangle{objectName:'fallback-slot';anchors.fill:parent;color:'#60b080'}";
                            component.setData(
                                QString(
                                    "import QtQuick 2.15;import EUI 1.0;Rectangle{width:180;height:140;"
                                    "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                                    "EAvatar{objectName:'reference';x:40;y:30;%2}}")
                                    .arg(dark ? "true" : "false", properties)
                                    .toUtf8(),
                                QUrl());
                            auto *root = component.create();
                            if (!root)
                                qFatal("%s", qPrintable(component.errorString()));
                            view.setContent(QUrl(), &component, root);
                            view.resize(180, 140);
                            view.show();
                            auto *reference = root->findChild<QQuickItem *>("reference");
                            reference->setProperty("text", textValue);
                            QWidget owner;
                            owner.setAttribute(Qt::WA_DontShowOnScreen);
                            owner.resize(180, 140);
                            owner.setAutoFillBackground(true);
                            auto palette = owner.palette();
                            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                            owner.setPalette(palette);
                            EUI::EAvatar widget(&owner);
                            widget.setAvatarSize(size);
                            widget.setShape(shape);
                            widget.setFillMode(EUI::EAvatar::FillMode(fill));
                            widget.setEnabled(enabled);
                            widget.setText(textValue);
                            widget.move(40, 30);
                            if (kind == "icon")
                                widget.setIconSource(int(EUI::EIcons::IconType::PERSON));
                            QPointer<QWidget> custom;
                            if (kind == "fallback")
                            {
                                custom = new AvatarFallback;
                                widget.setFallbackWidget(custom);
                            }
                            QSignalSpy error(&widget, &EUI::EAvatar::loadError);
                            QSignalSpy originalError(reference, SIGNAL(loadError()));
                            if (kind == "image" || kind == "invalid")
                            {
                                const QString source = file + (kind == "invalid" ? ".missing" : "");
                                reference->setProperty("source", QUrl(source));
                                widget.setSource(source);
                            }
                            owner.show();
                            if (kind == "image" && qEnvironmentVariableIsSet("EUI_AVATAR_CANCEL"))
                            {
                                QTest::qWait(20);
                                const QString replacement =
                                    QUrl::fromLocalFile(output.absoluteFilePath("source.png")).toString();
                                reference->setProperty("source", QUrl(replacement));
                                widget.setSource(replacement);
                            }
                            const bool expectedLoaded = kind == "image" && imageKind != "http-error";
                            for (int wait = 0;
                                 kind == "image" && wait < 100 &&
                                 (expectedLoaded ? !reference->property("loaded").toBool() : !originalError.count());
                                 ++wait)
                                QTest::qWait(10);
                            bool canvasReady = !expectedLoaded;
                            if (expectedLoaded)
                                for (auto *item : reference->findChildren<QQuickItem *>())
                                    if (item->property("canvasSize").isValid())
                                    {
                                        for (int wait = 0; !canvasReady && wait < 100; ++wait)
                                        {
                                            QMetaObject::invokeMethod(item,
                                                                      "isImageLoaded",
                                                                      Q_RETURN_ARG(bool, canvasReady),
                                                                      Q_ARG(QUrl, QUrl(widget.effectiveSource())));
                                            if (!canvasReady)
                                                QTest::qWait(10);
                                        }
                                    }
                            if (kind == "fallback" && qEnvironmentVariableIsSet("EUI_AVATAR_DESTROY"))
                            {
                                delete reference->findChild<QQuickItem *>("fallback-slot");
                                delete custom.data();
                            }
                            QTest::qWait(40);
                            auto capture = view.contentItem()->grabToImage();
                            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                            if (capture->image().isNull() && !ready.wait(1000))
                                qFatal("Reference capture timed out");
                            const QImage original =
                                capture->image().copy(40, 30, size, size).convertToFormat(QImage::Format_ARGB32);
                            const QImage actual =
                                owner.grab(QRect(40, 30, size, size)).toImage().convertToFormat(QImage::Format_ARGB32);
                            QImage rendered(owner.size(), QImage::Format_ARGB32_Premultiplied);
                            owner.render(&rendered);
                            const bool renderMatches =
                                rendered.copy(widget.geometry()).convertToFormat(QImage::Format_ARGB32) == actual;
                            int different = 0;
                            int maximum   = 0;
                            for (int y = 0; y < size; ++y)
                                for (int x = 0; x < size; ++x)
                                {
                                    const QColor a = original.pixelColor(x, y);
                                    const QColor b = actual.pixelColor(x, y);
                                    const int delta =
                                        qMax(qAbs(a.red() - b.red()),
                                             qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                                    different += delta > 1;
                                    maximum = qMax(maximum, delta);
                                }
                            QQuickItem *sourceImage = nullptr;
                            for (auto *item : reference->findChildren<QQuickItem *>())
                                if (item->property("asynchronous").isValid() && item->objectName() != "eIconGraphic")
                                    sourceImage = item;
                            const bool matched =
                                !different && renderMatches && canvasReady && widget.loaded() == expectedLoaded &&
                                reference->property("loaded").toBool() == widget.loaded() &&
                                originalError.count() == error.count() && widget.sizeHint() == QSize(size, size);
                            failures += !matched;
                            samples.append(
                                QJsonObject{{"case", name},
                                            {"matched", matched},
                                            {"renderMatches", renderMatches},
                                            {"differentPixels", different},
                                            {"maxDelta", maximum},
                                            {"referenceLoaded", reference->property("loaded").toBool()},
                                            {"canvasReady", canvasReady},
                                            {"widgetsLoaded", widget.loaded()},
                                            {"sourceImplicitWidth", sourceImage ? sourceImage->implicitWidth() : 0},
                                            {"sourceImplicitHeight", sourceImage ? sourceImage->implicitHeight() : 0},
                                            {"referenceErrors", originalError.count()},
                                            {"widgetsErrors", error.count()}});
                            original.save(output.filePath(name + "-reference.png"));
                            actual.save(output.filePath(name + "-widgets.png"));
                            view.hide();
                        }
    if (qEnvironmentVariableIsSet("EUI_AVATAR_LIFECYCLE"))
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Avatar lifecycle %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EAvatar widget(&owner);
        widget.setText("AB");
        auto *first = new AvatarFallback;
        widget.setFallbackWidget(first);
        widget.setFallbackWidget(first);
        widget.setFallbackWidget(&widget);
        widget.setFallbackWidget(&owner);
        check("fallback-invalid-and-repeat", first->isVisibleTo(&widget) && !owner.parentWidget());
        QPointer<QWidget> old(first);
        auto *second = new AvatarFallback;
        widget.setFallbackWidget(second);
        check("fallback-replacement-destroys-old", !old && second->isVisibleTo(&widget));
        delete second;
        QTest::qWait(1);
        auto *label = widget.findChild<EUI::EText *>();
        check("fallback-destroy-restores-text", label && label->isVisibleTo(&widget));
        widget.setIconSource(int(EUI::EIcons::IconType::PERSON));
        check("icon-hides-text", label && !label->isVisibleTo(&widget));
        widget.setIconSource(0);
        widget.setSource(file);
        check("loaded-hides-text", widget.loaded() && label && !label->isVisibleTo(&widget));
        widget.setSource(QString());
        check("cleared-restores-text", !widget.loaded() && label && label->isVisibleTo(&widget));
        first = new AvatarFallback;
        widget.setFallbackWidget(first);
        auto *nested = new AvatarFallback;
        QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setFallbackWidget(nested); });
        auto *replaced = new AvatarFallback;
        QPointer<QWidget> replacedGuard(replaced);
        widget.setFallbackWidget(replaced);
        check("fallback-reentrant-replacement", !replacedGuard && nested->isVisibleTo(&widget));
        auto *grandchild = new AvatarFallback;
        grandchild->setParent(nested);
        widget.setFallbackWidget(grandchild);
        check("fallback-preserves-nested-replacement", grandchild->isVisibleTo(&widget));
        auto *doomed = new EUI::EAvatar(&owner);
        QPointer<EUI::EAvatar> doomedGuard(doomed);
        first = new AvatarFallback;
        doomed->setFallbackWidget(first);
        QObject::connect(first, &QObject::destroyed, &owner, [&] { delete doomedGuard.data(); });
        QPointer<QWidget> candidate(new AvatarFallback);
        doomed->setFallbackWidget(candidate);
        check("fallback-owner-destroyed-during-replace", !doomedGuard && !candidate);
    }
    if (samples.isEmpty())
        qFatal("No validation cases matched");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Avatar: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
