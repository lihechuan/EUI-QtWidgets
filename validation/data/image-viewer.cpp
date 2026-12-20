#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QPainter>
#include <QLineEdit>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QApplication>
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EText.h"
#include "EImageViewer.h"
#include "style/ETheme.h"

class PreviewSlot : public QWidget
{
public:
    explicit PreviewSlot(bool text);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    EUI::EText *m_label = nullptr;
};
PreviewSlot::PreviewSlot(bool text)
{
    if (text)
    {
        m_label = new EUI::EText("Custom 0", this);
        m_label->setColor(Qt::white);
        m_label->setAlignment(Qt::AlignCenter);
        m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    else
        setFixedSize(180, 28);
}
bool PreviewSlot::event(QEvent *event)
{
    const bool handled = QWidget::event(event);
    if (m_label && event->type() == QEvent::DynamicPropertyChange)
        m_label->setText(QString("Custom %1").arg(property("currentIndex").toInt()));
    return handled;
}
void PreviewSlot::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor(96, 128, 176, 128));
}
void PreviewSlot::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (m_label)
        m_label->setGeometry(rect());
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: image_viewer_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QStringList files;
    for (int index = 0; index < 3; ++index)
    {
        QImage image(index == 1 ? QSize(90, 150) : QSize(150, 90), QImage::Format_ARGB32_Premultiplied);
        image.fill(QColor(index == 1 ? "#60b080" : "#e08050"));
        QPainter painter(&image);
        painter.fillRect(QRect(7, 13, 60, 50), QColor("#5080e0"));
        painter.fillRect(QRect(image.width() - 40, image.height() - 50, 40, 50), QColor(80, 180, 110, 140));
        painter.end();
        const QString path = output.absoluteFilePath(QString("source-%1.png").arg(index));
        image.save(path);
        files.append(QUrl::fromLocalFile(path).toString());
    }
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QSize &initialSize : {QSize(640, 480), QSize(421, 321)})
            for (const QString &variant : {QString("single"),
                                           QString("multi"),
                                           QString("thumbnails"),
                                           QString("no-download"),
                                           QString("no-progress"),
                                           QString("selected"),
                                           QString("switched"),
                                           QString("zoom"),
                                           QString("rotate"),
                                           QString("flip"),
                                           QString("transform"),
                                           QString("custom-viewer"),
                                           QString("custom-toolbar"),
                                           QString("error"),
                                           QString("click-center"),
                                           QString("click-letterbox"),
                                           QString("click-padding"),
                                           QString("click-padding-disabled"),
                                           QString("key-next"),
                                           QString("key-plus"),
                                           QString("key-rotate"),
                                           QString("key-escape"),
                                           QString("key-escape-disabled"),
                                           QString("drag-small"),
                                           QString("drag-long"),
                                           QString("reopen-index"),
                                           QString("hidden-actions"),
                                           QString("underlay-change"),
                                           QString("owner-resize"),
                                           QString("button-next"),
                                           QString("button-previous"),
                                           QString("button-zoom-in"),
                                           QString("button-zoom-out"),
                                           QString("button-rotate"),
                                           QString("button-flip-horizontal"),
                                           QString("button-flip-vertical"),
                                           QString("button-reset"),
                                           QString("button-close"),
                                           QString("thumbnail-select"),
                                           QString("wheel-up"),
                                           QString("wheel-down"),
                                           QString("thumbnails-many"),
                                           QString("thumbnails-grow"),
                                           QString("thumbnails-shrink"),
                                           QString("thumbnails-last"),
                                           QString("thumbnails-switch-last"),
                                           QString("thumbnails-return-first")})
            {
                const QSize size   = initialSize;
                const QString name = QString("%1-%2x%3-%4")
                                         .arg(dark ? "dark" : "light")
                                         .arg(size.width())
                                         .arg(size.height())
                                         .arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QStringList sources = variant == "single" ? QStringList{files.first()} : files;
                if (variant.startsWith("thumbnails-"))
                    for (int index = 3; index < 8; ++index)
                        sources.append(files[index % 3]);
                QStringList replacement;
                if (variant == "thumbnails-grow")
                {
                    replacement = sources;
                    sources     = files;
                }
                if (variant == "thumbnails-shrink")
                    replacement = files;
                if (variant == "error")
                    sources = QStringList{files[0], files[1] + ".missing"};
                QJsonArray urls;
                for (const QString &file : sources)
                    urls.append(file);
                const int initialIndex = variant == "selected"                                                  ? 1
                                         : variant == "thumbnails-last" || variant == "thumbnails-return-first" ? 7
                                                                                                                : 0;
                const bool thumbnails =
                    variant == "thumbnails" || variant == "thumbnail-select" || variant.startsWith("thumbnails-");
                const bool download = variant != "no-download";
                const bool progress = variant != "no-progress";
                const QString custom =
                    variant == "custom-viewer" ? "viewerDelegate:Component{Rectangle{color:'#806080b0';EText{anchors."
                                                 "fill:parent;color:'white';"
                                                 "horizontalAlignment:Text.AlignHCenter;verticalAlignment:Text."
                                                 "AlignVCenter;text:'Custom '+parent.parent.currentIndex}}}"
                    : variant == "custom-toolbar"
                        ? "toolbarDelegate:Component{Rectangle{width:180;height:28;color:'#806080b0'}}"
                        : "";
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:%1;height:%2;"
                            "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%3);"
                            "EImageViewer{objectName:'reference';urlList:%4;initialIndex:%5;showThumbnails:%6;"
                            "allowDownload:%7;showProgress:%8;errorText:'Failed to load';%9}}")
                        .arg(size.width())
                        .arg(size.height())
                        .arg(dark ? "true" : "false")
                        .arg(QString::fromUtf8(QJsonDocument(urls).toJson(QJsonDocument::Compact)))
                        .arg(initialIndex)
                        .arg(thumbnails ? "true" : "false",
                             download ? "true" : "false",
                             progress ? "true" : "false",
                             custom)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(size);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                for (int wait = 0; wait < 100 && !reference->property("previewVisible").toBool(); ++wait)
                    QTest::qWait(10);
                if (!reference->property("previewVisible").toBool())
                    qFatal("Reference preview did not open");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(size);
                owner.setAutoFillBackground(true);
                const QColor background(dark ? "#141414" : "#ffffff");
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, background);
                owner.setPalette(palette);
                owner.show();
                EUI::EImageViewer viewer(&owner);
                viewer.setAttribute(Qt::WA_DontShowOnScreen);
                if (!qEnvironmentVariableIsSet("EUI_VIEWER_AUTOFIT"))
                {
                    viewer.resize(size);
                    viewer.move(owner.mapToGlobal(QPoint()));
                }
                viewer.setInitialIndex(initialIndex);
                viewer.setShowThumbnails(thumbnails);
                viewer.setAllowDownload(download);
                viewer.setShowProgress(progress);
                viewer.image()->setErrorText("Failed to load");
                viewer.setUrlList(sources);
                if (variant == "custom-viewer")
                    viewer.setViewerWidget(new PreviewSlot(true));
                if (variant == "custom-toolbar")
                    viewer.setToolbarWidget(new PreviewSlot(false));
                QSignalSpy nativeSwitched(&viewer, &EUI::EImageViewer::previewSwitched);
                QSignalSpy originalSwitched(reference, SIGNAL(previewSwitched(int)));
                const bool opened = viewer.openPreview();
                const auto invoke = [reference](const char *method, const QVariant &value)
                {
                    QVariant result;
                    if (!QMetaObject::invokeMethod(
                            reference, method, Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, value)))
                        qFatal("Cannot invoke preview method");
                    return result.toBool();
                };
                bool actions = true;
                if (variant == "switched" || variant == "custom-viewer" || variant == "error")
                    actions = invoke("setActiveItem", 1) && viewer.setActiveItem(1);
                if (variant == "zoom" || variant == "transform")
                    actions = invoke("zoomPreview", 1.4) && viewer.zoomPreview(1.4) && actions;
                if (variant == "rotate" || variant == "transform")
                    actions = invoke("rotatePreview", 90) && viewer.rotatePreview(90) && actions;
                if (variant == "flip" || variant == "transform")
                    actions = invoke("flipPreview", false) && viewer.flipPreview(false) && actions;
                if (!replacement.isEmpty())
                {
                    // In Qt 5 a QStringList does not pass the QML Array.isArray check.
                    auto list = view.engine()->newArray();
                    for (int index = 0; index < replacement.size(); ++index)
                        list.setProperty(index, replacement[index]);
                    actions = reference->setProperty("urlList", QVariant::fromValue(list));
                    viewer.setUrlList(replacement);
                }
                if (variant == "thumbnails-switch-last")
                    actions = invoke("setActiveItem", 7) && viewer.setActiveItem(7);
                if (variant == "thumbnails-return-first")
                    actions = invoke("setActiveItem", 0) && viewer.setActiveItem(0);
                if (variant == "reopen-index" || variant == "hidden-actions")
                {
                    QMetaObject::invokeMethod(reference, "closePreview");
                    viewer.close();
                    if (variant == "reopen-index")
                        actions = invoke("openPreview", 1) && viewer.openPreview(1);
                    else
                    {
                        const bool refSelect    = invoke("setActiveItem", 1);
                        const bool nativeSelect = viewer.setActiveItem(1);
                        const bool refZoom      = invoke("zoomPreview", 1.4);
                        const bool nativeZoom   = viewer.zoomPreview(1.4);
                        const bool refRotate    = invoke("rotatePreview", 90);
                        const bool nativeRotate = viewer.rotatePreview(90);
                        const bool refFlip      = invoke("flipPreview", false);
                        const bool nativeFlip   = viewer.flipPreview(false);
                        actions = !refSelect && !nativeSelect && !refZoom && !nativeZoom && !refRotate &&
                                  !nativeRotate && !refFlip && !nativeFlip;
                    }
                }
                if (variant == "click-padding-disabled")
                {
                    reference->setProperty("hideOnClickModal", false);
                    viewer.setHideOnClickModal(false);
                }
                if (variant == "key-escape-disabled")
                {
                    reference->setProperty("closeOnPressEscape", false);
                    viewer.setCloseOnPressEscape(false);
                }
                if (variant.startsWith("click-"))
                {
                    const QPoint point = variant.startsWith("click-padding") ? QPoint(12, 12)
                                         : variant == "click-letterbox"      ? QPoint(size.width() / 2, 50)
                                                                        : QPoint(size.width() / 2, size.height() / 2);
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                    auto *target = viewer.childAt(point);
                    if (!target)
                        target = &viewer;
                    QTest::mouseClick(target, Qt::LeftButton, Qt::NoModifier, target->mapFrom(&viewer, point));
                }
                if (variant.startsWith("drag-"))
                {
                    const QPoint start(size.width() / 2, size.height() / 2);
                    auto *target = viewer.childAt(start);
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, start);
                    QTest::mousePress(target, Qt::LeftButton, Qt::NoModifier, target->mapFrom(&viewer, start));
                    for (int distance : {3, 18, 35, 60})
                    {
                        if (variant == "drag-small" && distance != 3)
                            continue;
                        const QPoint point = start + QPoint(distance, distance / 3);
                        QTest::mouseMove(&view, point, 20);
                        const QPoint local = target->mapFrom(&viewer, point);
                        QMouseEvent move(QEvent::MouseMove,
                                         local,
                                         target->mapToGlobal(local),
                                         Qt::NoButton,
                                         Qt::LeftButton,
                                         Qt::NoModifier);
                        QApplication::sendEvent(target, &move);
                        app.processEvents();
                    }
                    const QPoint end = start + (variant == "drag-small" ? QPoint(3, 1) : QPoint(60, 20));
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, end);
                    QTest::mouseRelease(target, Qt::LeftButton, Qt::NoModifier, target->mapFrom(&viewer, end));
                }
                if (variant.startsWith("key-"))
                {
                    const auto key = variant == "key-next"     ? Qt::Key_Right
                                     : variant == "key-plus"   ? Qt::Key_Plus
                                     : variant == "key-rotate" ? Qt::Key_R
                                                               : Qt::Key_Escape;
                    QTest::keyClick(&view, key);
                    QTest::keyClick(viewer.focusWidget() ? viewer.focusWidget() : &viewer, key);
                }
                if (variant.startsWith("button-"))
                {
                    QString objectName, caption;
                    if (variant == "button-next")
                    {
                        objectName = "imagePreviewNext";
                        caption    = QString(QChar(0x203a));
                    }
                    else if (variant == "button-previous")
                    {
                        objectName = "imagePreviewPrevious";
                        caption    = QString(QChar(0x2039));
                    }
                    else if (variant == "button-zoom-in")
                    {
                        objectName = "imagePreviewZoomIn";
                        caption    = "+";
                    }
                    else if (variant == "button-zoom-out")
                    {
                        objectName = "imagePreviewZoomOut";
                        caption    = QString(QChar(0x2212));
                    }
                    else if (variant == "button-rotate")
                    {
                        objectName = "imagePreviewRotate";
                        caption    = QString(QChar(0x21b6));
                    }
                    else if (variant == "button-flip-horizontal")
                    {
                        objectName = "imagePreviewFlipHorizontal";
                        caption    = QString(QChar(0x2194));
                    }
                    else if (variant == "button-flip-vertical")
                    {
                        objectName = "imagePreviewFlipVertical";
                        caption    = QString(QChar(0x2195));
                    }
                    else if (variant == "button-close")
                    {
                        objectName = "imagePreviewClose";
                        caption    = QString(QChar(0xd7));
                    }
                    else
                    {
                        objectName = "imagePreviewReset";
                        caption    = "1:1";
                        invoke("zoomPreview", 1.4);
                        viewer.zoomPreview(1.4);
                    }
                    auto *originalButton       = root->findChild<QQuickItem *>(objectName);
                    EUI::EButton *nativeButton = nullptr;
                    for (auto *button : viewer.findChildren<EUI::EButton *>())
                        if (button->text() == caption)
                            nativeButton = button;
                    if (!originalButton || !nativeButton)
                        qFatal("Cannot find preview button");
                    const QPoint point =
                        originalButton->mapToScene(QPointF(originalButton->width() / 2., originalButton->height() / 2.))
                            .toPoint();
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                    auto *target = viewer.childAt(point);
                    if (!target)
                        target = &viewer;
                    QTest::mouseClick(target, Qt::LeftButton, Qt::NoModifier, target->mapFrom(&viewer, point));
                }
                if (variant == "thumbnail-select")
                {
                    auto *list = root->findChild<QQuickItem *>("imagePreviewThumbnails");
                    for (int wait = 0; wait < 100; ++wait)
                    {
                        int delegates = 0;
                        if (auto *content = list->property("contentItem").value<QQuickItem *>())
                            for (auto *child : content->childItems())
                                delegates += qRound(child->width()) == 72 && qRound(child->height()) == 56;
                        if (delegates >= 3)
                            break;
                        QTest::qWait(10);
                    }
                    const QPoint point = list->mapToScene(QPointF(116, 28)).toPoint();
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                    EUI::EImage *nativeThumbnail = nullptr;
                    for (auto *image : viewer.findChildren<EUI::EImage *>())
                        if (image->property("previewThumbnail").toBool() && image->property("index").toInt() == 1)
                            nativeThumbnail = image;
                    if (!nativeThumbnail)
                        qFatal("Cannot find preview thumbnail");
                    QTest::mouseClick(
                        nativeThumbnail, Qt::LeftButton, Qt::NoModifier, nativeThumbnail->rect().center());
                }
                if (variant.startsWith("wheel-"))
                {
                    const QPoint point(size.width() / 2, size.height() / 2);
                    const QPoint delta(0, variant == "wheel-up" ? 120 : -120);
                    QWheelEvent originalWheel(point,
                                              view.mapToGlobal(point),
                                              QPoint(),
                                              delta,
                                              Qt::NoButton,
                                              Qt::NoModifier,
                                              Qt::NoScrollPhase,
                                              false);
                    QApplication::sendEvent(&view, &originalWheel);
                    auto *target = viewer.childAt(point);
                    QWheelEvent nativeWheel(target->mapFrom(&viewer, point),
                                            target->mapToGlobal(target->mapFrom(&viewer, point)),
                                            QPoint(),
                                            delta,
                                            Qt::NoButton,
                                            Qt::NoModifier,
                                            Qt::NoScrollPhase,
                                            false);
                    QApplication::sendEvent(target, &nativeWheel);
                }
                if (variant == "underlay-change")
                {
                    const QColor liveBackground("#f3c487");
                    root->setProperty("color", liveBackground);
                    auto livePalette = owner.palette();
                    livePalette.setColor(QPalette::Window, liveBackground);
                    owner.setPalette(livePalette);
                }
                if (variant == "owner-resize")
                {
                    view.resize(size + QSize(83, 57));
                    root->setProperty("width", size.width() + 83);
                    root->setProperty("height", size.height() + 57);
                    owner.resize(size + QSize(83, 57));
                    app.processEvents();
                    view.resize(size);
                    root->setProperty("width", size.width());
                    root->setProperty("height", size.height());
                    owner.resize(size);
                }
                QTest::qWait(qMax(80, qEnvironmentVariableIntValue("EUI_VIEWER_WAIT")));
                auto capture = view.contentItem()->grabToImage();
                if (!capture)
                    qFatal("Reference capture failed");
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference capture timed out");
                const QImage original = capture->image().convertToFormat(QImage::Format_ARGB32);
                QImage actual(size, QImage::Format_ARGB32);
                actual.fill(background);
                {
                    QPainter painter(&actual);
                    painter.drawImage(0, 0, owner.grab().toImage());
                }
                auto *originalClose = root->findChild<QQuickItem *>("imagePreviewClose");
                QRect referenceClose;
                if (originalClose)
                {
                    const auto position = originalClose->mapToScene(QPointF());
                    referenceClose      = QRect(qRound(position.x()),
                                           qRound(position.y()),
                                           qRound(originalClose->width()),
                                           qRound(originalClose->height()));
                }
                auto *popup                  = root->findChild<QObject *>("imagePreview");
                const QColor referenceShadow = QQmlProperty(popup, "palette.shadow").read().value<QColor>();
                QColor dimmer;
                if (auto *content = popup->property("contentItem").value<QQuickItem *>())
                    if (content->parentItem() && content->parentItem()->parentItem())
                        for (auto *child : content->parentItem()->parentItem()->childItems())
                            if (child->property("color").isValid())
                                dimmer = child->property("color").value<QColor>();
                QRect nativeClose;
                for (auto *button : viewer.findChildren<EUI::EButton *>())
                    if (button->text() == QString(QChar(0xd7)))
                        nativeClose = QRect(button->mapTo(&viewer, QPoint()), button->size());
                const bool geometry = viewer.size() == size && referenceClose == nativeClose;
                int different       = 0;
                int maximum         = 0;
                for (int y = 0; y < size.height(); ++y)
                    for (int x = 0; x < size.width(); ++x)
                    {
                        const QColor a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const int expectedIndex = variant == "selected" || variant == "switched" ||
                                                  variant == "custom-viewer" || variant == "error" ||
                                                  variant == "key-next" || variant == "reopen-index" ||
                                                  variant == "button-next" || variant == "thumbnail-select"
                                              ? 1
                                          : variant == "thumbnails-last" || variant == "thumbnails-switch-last" ? 7
                                          : variant == "button-previous"                                        ? 2
                                                                                                                : 0;
                QPointF referencePan;
                for (auto *item : root->findChildren<QQuickItem *>())
                    if (item->inherits("QQuickImage") && qRound(item->width()) == size.width() - 96)
                        referencePan = QPointF(item->x(), item->y());
                QPointF widgetsPan;
                for (auto *item : viewer.findChildren<QWidget *>())
                    if (item->property("imagePan").isValid())
                        widgetsPan = item->property("imagePan").toPointF();
                const bool matched =
                    opened && actions && geometry && !different &&
                    reference->property("previewVisible").toBool() == viewer.isVisible() &&
                    reference->property("previewIndex").toInt() == expectedIndex &&
                    viewer.currentIndex() == expectedIndex &&
                    qAbs(reference->property("previewScale").toReal() - viewer.scale()) < 1e-9 &&
                    qAbs(reference->property("previewRotation").toReal() - viewer.rotation()) < 1e-9 &&
                    reference->property("previewFlippedHorizontal").toBool() == viewer.flippedHorizontal() &&
                    reference->property("previewFlippedVertical").toBool() == viewer.flippedVertical() &&
                    nativeSwitched.count() == originalSwitched.count();
                failures += !matched;
                samples.append(QJsonObject{
                    {"case", name},
                    {"matched", matched},
                    {"geometry", geometry},
                    {"referenceThumbnailIndex",
                     root->findChild<QObject *>("imagePreviewThumbnails")->property("currentIndex").toInt()},
                    {"referenceThumbnailX",
                     root->findChild<QObject *>("imagePreviewThumbnails")->property("contentX").toDouble()},
                    {"widgetsThumbnailX", viewer.findChild<QScrollArea *>()->horizontalScrollBar()->value()},
                    {"referencePanX", referencePan.x()},
                    {"referencePanY", referencePan.y()},
                    {"widgetsPanX", widgetsPan.x()},
                    {"widgetsPanY", widgetsPan.y()},
                    {"referenceVisible", reference->property("previewVisible").toBool()},
                    {"widgetsVisible", viewer.isVisible()},
                    {"differentPixels", different},
                    {"maxDelta", maximum},
                    {"referenceCloseX", referenceClose.x()},
                    {"referenceCloseY", referenceClose.y()},
                    {"widgetsCloseX", nativeClose.x()},
                    {"widgetsCloseY", nativeClose.y()},
                    {"referenceCorner", original.pixelColor(0, 0).name(QColor::HexArgb)},
                    {"widgetsCorner", actual.pixelColor(0, 0).name(QColor::HexArgb)},
                    {"referenceShadow", referenceShadow.name(QColor::HexArgb)},
                    {"widgetsShadow", viewer.palette().color(QPalette::Shadow).name(QColor::HexArgb)},
                    {"referenceDimmer", dimmer.name(QColor::HexArgb)},
                    {"referenceSwitched", originalSwitched.count()},
                    {"widgetsSwitched", nativeSwitched.count()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                viewer.close();
                QMetaObject::invokeMethod(reference, "closePreview");
                view.hide();
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Viewer guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(640, 480);
        owner.show();
        EUI::EImageViewer viewer(&owner);
        viewer.setUrlList(files);
        viewer.openPreview();
        auto *first = new PreviewSlot(true);
        viewer.setViewerWidget(first);
        auto *nested = new PreviewSlot(true);
        QObject::connect(first, &QObject::destroyed, &viewer, [&] { viewer.setViewerWidget(nested); });
        QPointer<QWidget> candidate(new PreviewSlot(true));
        viewer.setViewerWidget(candidate);
        check("viewer-reentrant-replacement", !candidate && nested->isVisibleTo(&viewer));
        if (!failures)
        {
            auto *grandchild = new PreviewSlot(true);
            grandchild->setParent(nested);
            viewer.setViewerWidget(grandchild);
            check("nested-content-is-preserved", grandchild->isVisibleTo(&viewer));
            viewer.setToolbarWidget(grandchild);
            check("content-alias-is-rejected",
                  grandchild->isVisibleTo(&viewer) && grandchild->size() == QSize(544, 384));
            viewer.setViewerWidget(&viewer);
            viewer.setToolbarWidget(&owner);
            check("self-and-ancestor-are-rejected", viewer.parentWidget() == &owner && !owner.parentWidget());
            delete grandchild;
            QTest::qWait(1);
            auto *replacement = new PreviewSlot(true);
            viewer.setViewerWidget(replacement);
            check("content-restored-after-destruction", replacement->isVisibleTo(&viewer));
            QPointer<QWidget> removed(replacement);
            viewer.setViewerWidget(nullptr);
            check("clear-destroys-content", !removed);
            first = new PreviewSlot(false);
            viewer.setToolbarWidget(first);
            auto *toolbar = new PreviewSlot(false);
            QObject::connect(first, &QObject::destroyed, &viewer, [&] { viewer.setToolbarWidget(toolbar); });
            QPointer<QWidget> replaced(new PreviewSlot(false));
            viewer.setToolbarWidget(replaced);
            check("toolbar-reentrant-replacement", !replaced && toolbar->isVisibleTo(&viewer));
            auto *doomed = new EUI::EImageViewer(&owner);
            QPointer<EUI::EImageViewer> doomedGuard(doomed);
            first = new PreviewSlot(true);
            doomed->setViewerWidget(first);
            QObject::connect(first, &QObject::destroyed, &owner, [&] { delete doomedGuard.data(); });
            QPointer<QWidget> doomedContent(new PreviewSlot(true));
            doomed->setViewerWidget(doomedContent);
            check("viewer-destroyed-during-replacement", !doomedGuard && !doomedContent);
            auto *image = new EUI::EImage(&owner);
            image->setSource(files[0]);
            image->setPreview(true);
            image->openPreview();
            QPointer<EUI::EImageViewer> imageViewer;
            for (auto *child : owner.findChildren<EUI::EImageViewer *>())
                if (child != &viewer)
                    imageViewer = child;
            delete image;
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("logical-owner-destroys-overlay", !imageViewer);
            viewer.close();
            QLineEdit firstInput(&owner), secondInput(&owner);
            firstInput.setGeometry(0, 0, 100, 24);
            secondInput.setGeometry(0, 26, 100, 24);
            firstInput.show();
            secondInput.show();
            QApplication::setActiveWindow(&owner);
            secondInput.setFocus();
            app.processEvents();
            const bool startedFocused = secondInput.hasFocus();
            viewer.openPreview();
            bool trapped = startedFocused;
            for (int count = 0; count < 20; ++count)
            {
                QTest::keyClick(viewer.focusWidget() ? viewer.focusWidget() : &viewer, Qt::Key_Tab);
                trapped = trapped && viewer.focusWidget() && viewer.isAncestorOf(viewer.focusWidget());
            }
            check("tab-focus-stays-in-overlay", trapped);
            viewer.close();
            check("close-restores-previous-focus", secondInput.hasFocus());
        }
    }
    if (samples.isEmpty())
        qFatal("No validation cases matched");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Image viewer: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
