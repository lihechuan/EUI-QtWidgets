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

#include "ETag.h"
#include "EChip.h"
#include "EIcons.h"
#include "EContainer.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: tag_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QImage avatar(30, 20, QImage::Format_ARGB32);
    avatar.fill(QColor("#60b080"));
    {
        QPainter painter(&avatar);
        painter.fillRect(0, 0, 15, 12, QColor("#5070d0"));
    }
    const QString path = output.absoluteFilePath("avatar.png");
    avatar.save(path);
    QJsonArray samples;
    int failures         = 0;
    const QString effect = qEnvironmentVariable("EUI_TAG_EFFECT", "light");
    const bool chip      = qEnvironmentVariableIsSet("EUI_TAG_CHIP");
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("default"),       QString("large-height"),
                                           QString("long"),          QString("icon"),
                                           QString("avatar"),        QString("avatar-remove"),
                                           QString("close"),         QString("close-hover"),
                                           QString("close-pressed"), QString("click"),
                                           QString("close-click"),   QString("check-click"),
                                           QString("disabled"),      QString("hit-round"),
                                           QString("custom-color"),  QString("close-disabled"),
                                           QString("close-tall"),    QString("close-narrow"),
                                           QString("close-empty"),   QString("font"),
                                           QString("newline"),       QString("rich")})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const bool closable  = variant.startsWith("close");
                const bool checkable = variant == "check-click";
                const bool icon      = variant == "icon";
                const bool hasAvatar = variant.startsWith("avatar");
                const QString text   = variant == "newline"       ? QString("Line 1\nLine 2")
                                       : variant == "rich"        ? "<b>Tag</b>"
                                       : variant == "close-empty" ? ""
                                       : variant == "long" ? QString::fromUtf8("Long tag 中文内容 that should be elided")
                                                           : "Tag";
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:400;height:180;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);%14{objectName:'reference';x:40;y:40;size:%2;text:%3;"
                            "closable:%4;checkable:%5;effect:'%6';iconSource:%7;avatarSource:%8;enabled:%9;hit:%10;"
                            "round:(%10||%15);%11%12%13}}")
                        .arg(dark ? "true" : "false")
                        .arg(size)
                        .arg(QString::fromUtf8(QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact))
                                 .mid(1)
                                 .chopped(1))
                        .arg(closable ? "true" : "false", checkable ? "true" : "false", effect)
                        .arg(icon ? int(EUI::EIcons::IconType::CHECK) : 0)
                        .arg(QString::fromUtf8(
                                 QJsonDocument(QJsonArray{hasAvatar ? QUrl::fromLocalFile(path).toString() : QString()})
                                     .toJson(QJsonDocument::Compact))
                                 .mid(1)
                                 .chopped(1))
                        .arg(variant == "disabled" || variant == "close-disabled" ? "false" : "true",
                             variant == "hit-round" ? "true" : "false",
                             variant == "long"           ? "width:90;"
                             : variant == "close-narrow" ? "width:31;"
                                                         : "",
                             variant == "large-height" || variant == "close-tall" ? "height:47;" : "",
                             variant == "custom-color" ? "color:'#805080c0';"
                             : variant == "font"       ? "font.bold:true;font.italic:true;"
                                                       : "")
                        .arg(chip ? "EChip" : "ETag")
                        .arg(chip ? "true" : "false")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(400, 180);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(400, 180);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                auto *tag         = chip ? new EUI::EChip(&owner) : new EUI::ETag(&owner);
                EUI::ETag &widget = *tag;
                widget.setText(text);
                widget.setSize(EUI::ESize(size));
                widget.setClosable(closable);
                widget.setCheckable(checkable);
                widget.setEffect(effect);
                widget.setEnabled(variant != "disabled" && variant != "close-disabled");
                if (icon)
                    widget.setIconSource(int(EUI::EIcons::IconType::CHECK));
                if (hasAvatar)
                    widget.setAvatarSource(QUrl::fromLocalFile(path).toString());
                if (variant == "hit-round")
                {
                    widget.setHit(true);
                    widget.setRound(true);
                }
                if (variant == "custom-color")
                    widget.setColor(QColor("#805080c0"));
                if (variant == "font")
                {
                    auto font = widget.font();
                    font.setBold(true);
                    font.setItalic(true);
                    widget.setFont(font);
                }
                widget.resize(variant == "long"           ? 90
                              : variant == "close-narrow" ? 31
                                                          : widget.sizeHint().width(),
                              variant == "large-height" || variant == "close-tall" ? 47 : widget.sizeHint().height());
                widget.move(40, 40);
                owner.show();
                QSignalSpy nativeClicked(&widget, &EUI::ETag::clicked), nativeClosed(&widget, &EUI::ETag::closed),
                    nativeChanged(&widget, &EUI::ETag::changed);
                QSignalSpy originalClicked(reference, SIGNAL(clicked())), originalClosed(reference, SIGNAL(closed())),
                    originalChanged(reference, SIGNAL(changed(bool)));
                QTest::qWait(40);
                QTest::mouseMove(&view, QPoint(350, 150));
                if (variant == "avatar-remove")
                {
                    reference->setProperty("avatarSource", QUrl());
                    widget.setAvatarSource("");
                    widget.adjustSize();
                }
                const QPoint local = variant.startsWith("close") ? QPoint(widget.width() - 16, widget.height() / 2)
                                                                 : QPoint(widget.width() / 2, widget.height() / 2);
                if (variant == "close-hover" || variant == "close-pressed")
                {
                    QTest::mouseMove(&view, local + QPoint(40, 40));
                    auto *target = widget.childAt(local);
                    if (!target)
                        target = &widget;
                    target->setAttribute(Qt::WA_UnderMouse, true);
                    QEvent enter(QEvent::Enter);
                    QApplication::sendEvent(target, &enter);
                    if (variant == "close-pressed")
                    {
                        QTest::mousePress(&view, Qt::LeftButton, {}, local + QPoint(40, 40));
                        QTest::mousePress(target, Qt::LeftButton, {}, target->mapFrom(&widget, local));
                    }
                }
                if (variant == "click" || variant == "close-click" || variant == "check-click")
                {
                    QTest::mouseClick(&view, Qt::LeftButton, {}, local + QPoint(40, 40));
                    auto *target = widget.childAt(local);
                    if (!target)
                        target = &widget;
                    QTest::mouseClick(target, Qt::LeftButton, {}, target->mapFrom(&widget, local));
                    QTest::mouseMove(&view, QPoint(350, 150));
                    target->setAttribute(Qt::WA_UnderMouse, false);
                    QEvent leave(QEvent::Leave);
                    QApplication::sendEvent(target, &leave);
                }
                QTest::qWait(80);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timeout");
                const QSize extent(qRound(reference->width()) + 8, qRound(reference->height()) + 8);
                const QImage original =
                    capture->image().copy(QRect(QPoint(36, 36), extent)).convertToFormat(QImage::Format_ARGB32);
                const QImage actual =
                    owner.grab(QRect(QPoint(36, 36), extent)).toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maximum = 0;
                for (int y = 0; y < extent.height(); ++y)
                    for (int x = 0; x < extent.width(); ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool geometry =
                    widget.size() == QSize(qRound(reference->width()), qRound(reference->height())) &&
                    widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
                bool referenceHovered = false;
                for (auto *item : reference->findChildren<QQuickItem *>())
                    if (qRound(item->width()) == 16 && item->property("textButton").toBool())
                    {
                        referenceHovered = item->property("hovered").toBool();
                    }
                const bool nativeHovered =
                    widget.findChild<EUI::ETextButton *>() && widget.findChild<EUI::ETextButton *>()->underMouse();
                const bool matched = !different && geometry && nativeClicked.count() == originalClicked.count() &&
                                     nativeClosed.count() == originalClosed.count() &&
                                     nativeChanged.count() == originalChanged.count() &&
                                     widget.checked() == reference->property("checked").toBool();
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"geometry", geometry},
                                           {"referenceHovered", referenceHovered},
                                           {"widgetsHovered", nativeHovered},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"referenceWidth", reference->implicitWidth()},
                                           {"widgetsWidth", widget.sizeHint().width()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                if (variant == "close-pressed")
                {
                    QTest::mouseRelease(&view, Qt::LeftButton, {}, local + QPoint(40, 40));
                    auto *target = widget.childAt(local);
                    if (!target)
                        target = &widget;
                    QTest::mouseRelease(target, Qt::LeftButton, {}, target->mapFrom(&widget, local));
                }
                view.hide();
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(300, 150);
        owner.show();
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
        };
        auto *tag = new EUI::ETag(&owner);
        tag->setCheckable(true);
        tag->setText("Tag");
        tag->resize(tag->sizeHint());
        tag->show();
        QPointer<EUI::ETag> guard(tag);
        QObject::connect(tag, &EUI::ETag::clicked, &owner, [&] { delete guard.data(); });
        QTest::mouseClick(tag, Qt::LeftButton, {}, QPoint(8, 8));
        check("clicked-may-destroy-tag", !guard);
        tag   = new EUI::ETag(&owner);
        guard = tag;
        tag->setClosable(true);
        tag->setText("Tag");
        tag->resize(tag->sizeHint());
        tag->show();
        owner.grab();
        QObject::connect(tag, &EUI::ETag::closed, &owner, [&] { delete guard.data(); });
        auto *close = tag->findChild<EUI::ETextButton *>();
        QTest::mouseClick(close, Qt::LeftButton, {}, close->rect().center());
        check("closed-may-destroy-tag", !guard);
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Tag: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
