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
#include <QQmlExpression>
#include <QQuickItemGrabResult>

#include "EIcons.h"
#include "EAvatarGroup.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: avatar_group_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const bool guardsOnly    = qEnvironmentVariableIsSet("EUI_AVATAR_GROUP_GUARDS");
    const bool popupMode     = qEnvironmentVariableIsSet("EUI_AVATAR_GROUP_POPUP");
    const int viewport       = qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_WIDTH") > 0
                                   ? qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_WIDTH")
                                   : 600;
    const int viewportHeight = qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_HEIGHT") > 0
                                   ? qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_HEIGHT")
                                   : 320;
    const int childCount     = qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_COUNT") > 0
                                   ? qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_COUNT")
                                   : 5;
    const int groupX =
        qEnvironmentVariableIsSet("EUI_AVATAR_GROUP_X") ? qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_X") : 40;
    const int groupY =
        qEnvironmentVariableIsSet("EUI_AVATAR_GROUP_Y") ? qEnvironmentVariableIntValue("EUI_AVATAR_GROUP_Y") : 30;
    for (int index = 0; index < 3; ++index)
    {
        QImage image(90, 45, QImage::Format_ARGB32);
        image.fill(QColor(index == 0 ? "#e08050" : index == 1 ? "#5080e0" : "#60b080"));
        QPainter painter(&image);
        painter.fillRect(QRect(0, 0, 30, 45), QColor("#8050b0"));
        painter.end();
        image.save(output.filePath(QString("source-%1.png").arg(index)));
    }
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &shape : {QString("circle"), QString("square")})
            for (int size : {24, 40, 65})
                for (const QString &variant : {QString("empty"),
                                               QString("one"),
                                               QString("normal"),
                                               QString("collapse"),
                                               QString("collapse-zero"),
                                               QString("collapse-all"),
                                               QString("overlap-zero"),
                                               QString("overlap-large"),
                                               QString("disabled"),
                                               QString("collapse-disabled")})
                {
                    if (guardsOnly)
                        continue;
                    const int count     = variant == "empty" ? 0 : variant == "one" ? 1 : childCount;
                    const int maximum   = variant == "collapse-zero" ? 0 : variant == "collapse-all" ? count : 3;
                    const int overlap   = variant == "overlap-zero" ? 0 : variant == "overlap-large" ? 20 : 8;
                    const bool collapse = variant.startsWith("collapse");
                    const bool enabled  = !variant.endsWith("disabled");
                    if (popupMode && (!collapse || !enabled || maximum >= count))
                        continue;
                    const QString name =
                        QString("%1-%2-%3-%4").arg(dark ? "dark" : "light", shape).arg(size).arg(variant);
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    QString children;
                    for (int i = 0; i < count; ++i)
                        children += QString("EAvatar{objectName:'avatar-%1';text:'%2';backgroundColor:'%3'}")
                                        .arg(i)
                                        .arg(QChar('A' + i))
                                        .arg(i % 2 ? "#e08050" : "#5080e0");
                    component.setData(
                        QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:%1;height:320;"
                                "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%2);"
                                "EAvatarGroup{objectName:'reference';x:40;y:30;size:%3;shape:'%4';overlap:%5;"
                                "maxCollapseAvatars:%6;collapseAvatars:%7;enabled:%8;collapseAvatarsTooltip:true;%9}}")
                            .arg(viewport)
                            .arg(dark ? "true" : "false")
                            .arg(size)
                            .arg(shape)
                            .arg(overlap)
                            .arg(maximum)
                            .arg(collapse ? "true" : "false")
                            .arg(enabled ? "true" : "false", children)
                            .toUtf8(),
                        QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    root->setProperty("height", viewportHeight);
                    view.resize(viewport, viewportHeight);
                    view.show();
                    auto *reference = root->findChild<QQuickItem *>("reference");
                    reference->setX(groupX);
                    reference->setY(groupY);
                    QWidget owner;
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.resize(viewport, viewportHeight);
                    owner.setAutoFillBackground(true);
                    auto palette = owner.palette();
                    const QColor background(dark ? "#141414" : "#ffffff");
                    palette.setColor(QPalette::Window, background);
                    owner.setPalette(palette);
                    EUI::EAvatarGroup widget(&owner);
                    widget.setAvatarSize(size);
                    widget.setShape(shape);
                    widget.setOverlap(overlap);
                    widget.setMaxCollapseAvatars(maximum);
                    widget.setCollapseAvatars(collapse);
                    widget.setCollapseAvatarsTooltip(true);
                    widget.setEnabled(enabled);
                    for (int i = 0; i < count; ++i)
                    {
                        auto *avatar = new EUI::EAvatar;
                        avatar->setText(QString(QChar('A' + i)));
                        avatar->setBackgroundColor(QColor(i % 2 ? "#e08050" : "#5080e0"));
                        widget.addWidget(avatar);
                    }
                    widget.resize(widget.sizeHint());
                    widget.move(groupX, groupY);
                    auto *popup = widget.findChild<QWidget *>("avatarGroupPopup");
                    popup->setAttribute(Qt::WA_DontShowOnScreen);
                    const QString mutation = qEnvironmentVariable("EUI_AVATAR_GROUP_MUTATE");
                    if (mutation == "source" || mutation == "fill")
                    {
                        const QString source = QUrl::fromLocalFile(output.absoluteFilePath("source-0.png")).toString();
                        const QString alternate =
                            QUrl::fromLocalFile(output.absoluteFilePath("source-1.png")).toString();
                        reference->findChild<QQuickItem *>("avatar-0")->setProperty("source", QUrl(source));
                        reference->findChild<QQuickItem *>("avatar-0")->setProperty("srcset", alternate + " 1x");
                        widget.avatars().first()->setSource(source);
                        widget.avatars().first()->setSrcset(alternate + " 1x");
                    }
                    owner.show();
                    QTest::qWait(60);
                    bool geometry = widget.count() == reference->property("count").toInt() &&
                                    widget.collapsedCount() == reference->property("collapsedCount").toInt() &&
                                    widget.sizeHint() ==
                                        QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
                    const auto avatars = widget.avatars();
                    for (int i = 0; i < count; ++i)
                    {
                        auto *original = reference->findChild<QQuickItem *>(QString("avatar-%1").arg(i));
                        geometry       = geometry && original->isVisible() == avatars[i]->isVisibleTo(&widget);
                        if (original->isVisible())
                            geometry = geometry && avatars[i]->geometry() == QRect(qRound(original->x()),
                                                                                   qRound(original->y()),
                                                                                   qRound(original->width()),
                                                                                   qRound(original->height()));
                    }
                    QImage original;
                    QImage actual;
                    QRect referencePopup;
                    QRect nativePopup;
                    bool referenceClosed      = false;
                    bool nativeClosed         = false;
                    bool referenceActiveFocus = false;
                    if (popupMode)
                    {
                        QVariant opened;
                        const bool invoked =
                            QMetaObject::invokeMethod(reference, "openCollapsed", Q_RETURN_ARG(QVariant, opened));
                        const bool nativeOpened = widget.openCollapsed();
                        geometry                = geometry && invoked && opened.toBool() && nativeOpened;
                        QTest::qWait(40);
                        if (mutation == "pending-close")
                        {
                            QMetaObject::invokeMethod(reference->findChild<QObject *>("avatarGroupHover"), "exited");
                            QEvent leave(QEvent::Leave);
                            QApplication::sendEvent(widget.findChild<QWidget *>("avatarGroupCollapsed"), &leave);
                        }
                        if (!mutation.isEmpty())
                        {
                            auto *first  = reference->findChild<QQuickItem *>("avatar-0");
                            auto *native = widget.avatars().first();
                            if (mutation == "source")
                            {
                                const QString source =
                                    QUrl::fromLocalFile(output.absoluteFilePath("source-2.png")).toString();
                                first->setProperty("source", QUrl(source));
                                native->setSource(source);
                            }
                            else if (mutation == "fill")
                            {
                                first->setProperty("fillMode", 0);
                                native->setFillMode(EUI::EAvatar::Stretch);
                            }
                            else if (mutation == "icon")
                            {
                                first->setProperty("iconSource", int(EUI::EIcons::IconType::PERSON));
                                native->setIconSource(int(EUI::EIcons::IconType::PERSON));
                            }
                            else if (mutation == "model")
                            {
                                delete reference->findChild<QQuickItem *>("avatar-2");
                                delete widget.avatars()[2];
                            }
                            else if (mutation == "resize")
                            {
                                root->setProperty("width", 320);
                                view.resize(320, viewportHeight);
                                owner.resize(320, viewportHeight);
                            }
                            else if (mutation == "size")
                            {
                                reference->setProperty("size", size + 11);
                                widget.setAvatarSize(size + 11);
                            }
                            else if (mutation == "shape")
                            {
                                const QString updated = shape == "circle" ? "square" : "circle";
                                reference->setProperty("shape", updated);
                                widget.setShape(updated);
                            }
                            else if (mutation == "theme")
                            {
                                QQmlExpression expression(
                                    qmlContext(root), root, dark ? "ETheme.setDark(false)" : "ETheme.setDark(true)");
                                expression.evaluate();
                                if (expression.hasError())
                                    qFatal("%s", qPrintable(expression.error().toString()));
                                EUI::ETheme::instance()->setDark(!dark);
                            }
                            else if (mutation == "move")
                            {
                                reference->setX(viewport - 20);
                                widget.move(viewport - 20, groupY);
                            }
                            else
                            {
                                if (mutation == "move-text")
                                {
                                    reference->setX(viewport - 20);
                                    widget.move(viewport - 20, groupY);
                                }
                                first->setProperty("text", "EU");
                                first->setProperty("backgroundColor", QColor("#60b080"));
                                native->setText("EU");
                                native->setBackgroundColor(QColor("#60b080"));
                            }
                            QTest::qWait(80);
                        }
                        auto *originalPopup    = root->findChild<QObject *>("avatarGroupPopup");
                        referenceActiveFocus   = originalPopup->property("activeFocus").toBool();
                        auto *content          = originalPopup->property("contentItem").value<QQuickItem *>();
                        auto *item             = content->parentItem();
                        const QPointF position = item->mapToScene(QPointF());
                        referencePopup         = QRect(
                            qRound(position.x()), qRound(position.y()), qRound(item->width()), qRound(item->height()));
                        nativePopup  = QRect(owner.mapFromGlobal(popup->pos()), popup->size());
                        geometry     = geometry && referencePopup == nativePopup;
                        auto capture = item->grabToImage();
                        if (!capture)
                            qFatal("Reference item is not attached to a window");
                        QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                        if (capture->image().isNull() && !ready.wait(1000))
                            qFatal("Reference popup capture timed out");
                        original = capture->image();
                        actual   = popup->grab().toImage();
                        if (mutation == "escape" || mutation == "outside" || mutation == "pending-close")
                        {
                            if (mutation == "pending-close")
                                QTest::qWait(150);
                            else
                            {
                                qApp->removeEventFilter(&widget);
                                if (mutation == "escape")
                                    QTest::keyClick(&view, Qt::Key_Escape);
                                else
                                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(1, 1));
                                qApp->installEventFilter(&widget);
                                if (mutation == "escape")
                                    QTest::keyClick(&owner, Qt::Key_Escape);
                                else
                                    QTest::mouseClick(&owner, Qt::LeftButton, Qt::NoModifier, QPoint(1, 1));
                            }
                            QTest::qWait(40);
                            referenceClosed = !originalPopup->property("visible").toBool();
                            nativeClosed    = !popup->isVisible();
                            geometry        = geometry && referenceClosed == nativeClosed;
                        }
                    }
                    else
                    {
                        auto capture = view.contentItem()->grabToImage();
                        if (!capture)
                            qFatal("Reference item is not attached to a window");
                        QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                        if (capture->image().isNull() && !ready.wait(1000))
                            qFatal("Reference capture timed out");
                        original = capture->image().copy(0, 0, viewport, 100);
                        actual   = owner.grab(QRect(0, 0, viewport, 100)).toImage();
                    }
                    const QColor canvasBackground(EUI::ETheme::instance()->dark() ? "#141414" : "#ffffff");
                    const auto flatten = [canvasBackground](const QImage &image)
                    {
                        QImage result(image.size(), QImage::Format_ARGB32);
                        result.fill(canvasBackground);
                        QPainter painter(&result);
                        painter.drawImage(0, 0, image);
                        return result;
                    };
                    original         = flatten(original);
                    actual           = flatten(actual);
                    int different    = 0;
                    int maximumDelta = 0;
                    if (original.size() == actual.size())
                        for (int y = 0; y < original.height(); ++y)
                            for (int x = 0; x < original.width(); ++x)
                            {
                                const QColor a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                                const int delta = qMax(qAbs(a.red() - b.red()),
                                                       qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                                different += delta > 1;
                                maximumDelta = qMax(maximumDelta, delta);
                            }
                    const bool matched = geometry && original.size() == actual.size() && !different;
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name},
                                               {"matched", matched},
                                               {"geometry", geometry},
                                               {"referenceClosed", referenceClosed},
                                               {"referenceActiveFocus", referenceActiveFocus},
                                               {"widgetsClosed", nativeClosed},
                                               {"differentPixels", different},
                                               {"maxDelta", maximumDelta},
                                               {"referenceWidth", reference->implicitWidth()},
                                               {"widgetsWidth", widget.sizeHint().width()},
                                               {"referencePopupX", referencePopup.x()},
                                               {"referencePopupY", referencePopup.y()},
                                               {"referencePopupWidth", referencePopup.width()},
                                               {"referencePopupHeight", referencePopup.height()},
                                               {"widgetsPopupX", nativePopup.x()},
                                               {"widgetsPopupY", nativePopup.y()},
                                               {"widgetsPopupWidth", nativePopup.width()},
                                               {"widgetsPopupHeight", nativePopup.height()}});
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                    widget.closeCollapsed();
                    view.hide();
                }
    if (guardsOnly)
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("AvatarGroup guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EAvatarGroup widget(&owner);
        widget.setNames({"AB", "CD"});
        widget.addWidget(widget.findChild<QWidget *>("avatarGroupCollapsed"));
        check("internal-avatar-is-excluded", widget.count() == 2);
        if (!failures)
        {
            widget.addWidget(&widget);
            widget.addWidget(&owner);
            check("self-and-ancestor-are-rejected", widget.parentWidget() == &owner && !owner.parentWidget());
            auto *first = widget.avatars().first();
            widget.addWidget(first);
            check("same-avatar-is-not-duplicated", widget.count() == 2);
            auto *direct = new EUI::EAvatar(&widget);
            QTest::qWait(1);
            check("direct-avatar-is-detected", widget.count() == 3 && direct->avatarSize() == 40);
            delete direct;
            QTest::qWait(1);
            check("external-destruction-updates-count", widget.count() == 2);
            first->setParent(&owner);
            QTest::qWait(1);
            check("external-reparent-updates-count", widget.count() == 1);
            widget.setNames({"EU", "QT", "CPP"});
            QTest::qWait(1);
            check("set-names-replaces-content", widget.count() == 3 && widget.avatars()[0]->text() == "EU");
            check("popup-open-guards", !widget.openCollapsed());
        }
    }
    if (samples.isEmpty())
        qFatal("No validation cases matched");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("AvatarGroup: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
