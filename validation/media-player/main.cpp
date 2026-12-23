#include <QDir>
#include <QFile>
#include <QTest>
#include <QLabel>
#include <QLocale>
#include <QFontInfo>
#include <QKeyEvent>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <functional>
#include <QDataStream>
#include <QWheelEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EMediaPlayer.h"
#include "style/ETheme.h"
#include "controls/basic/EBasic.h"
#include "controls/form/EFormControls.h"

static bool waitUntil(const std::function<bool()> &condition, int milliseconds = 5000)
{
    for (int elapsed = 0; elapsed < milliseconds && !condition(); elapsed += 20)
        QTest::qWait(20);
    return condition();
}

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto result = call.evaluate();
    if (call.hasError())
        qFatal("QML expression: %s", qPrintable(call.error().toString()));
    return result;
}

static QJsonObject geometry(const QRectF &rect)
{
    return {{"x", rect.x()}, {"y", rect.y()}, {"width", rect.width()}, {"height", rect.height()}};
}

static void keyClick(QQuickItem *item, int key)
{
    QKeyEvent press(QEvent::KeyPress, key, Qt::NoModifier);
    QKeyEvent release(QEvent::KeyRelease, key, Qt::NoModifier);
    QCoreApplication::sendEvent(item, &press);
    QCoreApplication::sendEvent(item, &release);
}

static void wheel(QObject *target)
{
    QWheelEvent event(QPointF(25, 11), QPointF(25, 11), QPoint(), QPoint(0, 120), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(target, &event);
}

static QList<QQuickItem *> controls(QQuickItem *root, const char *property)
{
    QList<QQuickItem *> result;
    for (auto *object : root->findChildren<QQuickItem *>())
        if (object->property(property).isValid() && QByteArray(object->metaObject()->className()).startsWith(qstrcmp(property, "iconSource") == 0 ? "ETextButton_" : "ESlider_"))
            result.append(object);
    std::sort(result.begin(), result.end(), [root](QQuickItem *a, QQuickItem *b)
              { return a->mapToItem(root, QPointF()).x() < b->mapToItem(root, QPointF()).x(); });
    return result;
}

static QObject *backend(QObject *root)
{
    for (auto *object : root->findChildren<QObject *>())
        if (object->property("seekable").isValid() && object->property("duration").isValid())
            return object;
    qFatal("Reference media backend not found");
    return nullptr;
}

static QJsonObject state(QObject *reference, EUI::EMediaPlayer &widget)
{
    return {{"referenceState", reference->property("playbackState").toInt()},
            {"widgetsState", widget.playbackState()},
            {"referenceDuration", reference->property("duration").toDouble()},
            {"widgetsDuration", double(widget.duration())},
            {"referencePosition", reference->property("position").toDouble()},
            {"widgetsPosition", double(widget.position())},
            {"referenceError", reference->property("errorString").toString()},
            {"widgetsError", widget.errorString()}};
}

int main(int argc, char **argv)
{
#ifdef Q_OS_WIN
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
    qputenv("QT_QUICK_BACKEND", "software");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("Usage: media_player_parity imports output [images|behavior]");
    EUI::ETheme::instance()->apply();
    if (!QFontMetrics(app.font()).inFont(QChar('P')))
        qFatal("Media comparison requires working text glyphs");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray images, checks;
    int failures = 0;
    auto check = [&](const QString &name, bool passed, QJsonObject details = {})
    {
        details.insert("case", name);
        details.insert("passed", passed);
        checks.append(details);
        failures += !passed;
        qInfo().noquote() << name << (passed ? "PASS" : "FAIL");
    };
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle {width:560;height:360;"
                      "color:ETheme.dark?'#141414':'white';EMediaPlayer {objectName:'reference';"
                      "x:20;y:20;width:480;height:300}}", QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("QML: %s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(560, 360);
    view.show();
    auto *reference = scene->findChild<QQuickItem *>("reference");
    auto *native = backend(reference);
    const auto buttons = controls(reference, "iconSource");
    const auto sliders = controls(reference, "stepSize");
    if (buttons.size() != 2 || sliders.size() != 2)
        qFatal("Unexpected reference controls");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.setAutoFillBackground(true);
    owner.resize(560, 360);
    EUI::EMediaPlayer widget(&owner);
    widget.setGeometry(20, 20, 480, 300);
    owner.show();
    QTest::qWait(100);
    auto *widgetControls = owner.findChild<EUI::ESpace *>("mediaControls");
    auto widgetButtons = widgetControls->findChildren<EUI::ETextButton *>();
    auto widgetSliders = widgetControls->findChildren<EUI::ESlider *>();
    if (widgetButtons.size() != 2 || widgetSliders.size() != 2)
        qFatal("Unexpected Widgets controls");
    const QString mode = argc > 3 ? QString::fromLocal8Bit(argv[3]) : QString();
    if (mode != "behavior")
        for (bool dark : {false, true})
            for (const QString &variant : {QString("default"), QString("hidden"), QString("muted"),
                                           QString("quarter-volume"), QString("narrow"), QString("tiny"),
                                           QString("odd"), QString("theme-change"), QString("disabled"),
                                           QString("zero-width"), QString("zero-height"), QString("short")})
            {
                const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
                EUI::ETheme::instance()->setDark(dark);
                evaluate(reference, QString("ETheme.setDark(%1)").arg(dark ? "true" : "false"));
                QPalette palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                const int width = variant == "zero-width" ? 0 : variant == "narrow" ? 200 : variant == "tiny" ? 120 : variant == "odd" ? 481 : 480;
                const int height = variant == "zero-height" ? 0 : variant == "short" ? 16 : variant == "odd" ? 301 : 300;
                reference->setWidth(width);
                reference->setHeight(height);
                widget.resize(width, height);
                reference->setEnabled(variant != "disabled");
                widget.setEnabled(variant != "disabled");
                reference->setProperty("controlsVisible", variant != "hidden");
                widget.setControlsVisible(variant != "hidden");
                reference->setProperty("muted", variant == "muted");
                widget.setMuted(variant == "muted");
                reference->setProperty("volume", variant == "quarter-volume" ? .25 : 1.);
                widget.setVolume(variant == "quarter-volume" ? .25 : 1.);
                if (variant == "theme-change")
                {
                    EUI::ETheme::instance()->setDark(!dark);
                    evaluate(reference, QString("ETheme.setDark(%1)").arg(!dark ? "true" : "false"));
                    palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                    owner.setPalette(palette);
                }
                QTest::qWait(80);
                QImage expected;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(560, 360);
                    auto *item = static_cast<QQuickItem *>(scene);
                    item->setParentItem(capture.contentItem());
                    rendering.initialize(nullptr);
                    expected = rendering.grab();
                    item->setParentItem(view.contentItem());
                    rendering.invalidate();
                }
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1500))
                    qFatal("Reference capture timed out");
                expected = grab->image();
#endif
                expected = expected.convertToFormat(QImage::Format_ARGB32);
                auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maxDelta = 0;
                if (expected.size() != actual.size())
                    qFatal("Capture dimensions differ");
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maxDelta = qMax(maxDelta, delta);
                    }
                QJsonArray referenceControls, widgetsControls;
                bool layout = true;
                for (int index = 0; index < 4; ++index)
                {
                    auto *item = index == 0 ? buttons[0] : index == 1 ? sliders[0] : index == 2 ? buttons[1] : sliders[1];
                    QWidget *control = index == 0 ? static_cast<QWidget *>(widgetButtons[0]) : index == 1 ? static_cast<QWidget *>(widgetSliders[0]) : index == 2 ? static_cast<QWidget *>(widgetButtons[1]) : static_cast<QWidget *>(widgetSliders[1]);
                    const QRectF a(item->mapToItem(reference, QPointF()), item->size());
                    const QRectF b(control->mapTo(&owner, QPoint()) - widget.pos(), control->size());
                    referenceControls.append(geometry(a));
                    widgetsControls.append(geometry(b));
                    layout = layout && a == b;
                }
                const bool passed = !different && (variant == "hidden" || layout);
                failures += !passed;
                images.append(QJsonObject{{"case", name}, {"passed", passed}, {"differentPixels", different},
                                          {"maxDelta", maxDelta}, {"layoutMatched", layout},
                                          {"referenceControls", referenceControls}, {"widgetsControls", widgetsControls}});
                expected.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    if (mode != "images")
    {
        reference->setEnabled(true);
        widget.setEnabled(true);
        reference->setSize(QSizeF(480, 300));
        widget.resize(480, 300);
        check("defaults", widget.sizeHint() == QSize(480, 300) && reference->implicitWidth() == 480 && reference->implicitHeight() == 300 && widget.available());
        for (double value : {.37, -.5, 2., 0., 1.})
        {
            reference->setProperty("volume", value);
            widget.setVolume(value);
            check(QString("volume-%1").arg(value), qAbs(reference->property("volume").toDouble() - widget.volume()) < .000001,
                  {{"reference", reference->property("volume").toDouble()}, {"widgets", widget.volume()}});
        }
        reference->setProperty("volume", .5);
        widget.setVolume(.5);
        keyClick(sliders[1], Qt::Key_Right);
        QTest::keyClick(widgetSliders[1], Qt::Key_Right);
        check("volume-keyboard-step", qAbs(reference->property("volume").toDouble() - widget.volume()) < .000001,
              {{"reference", reference->property("volume").toDouble()}, {"widgets", widget.volume()},
               {"referenceWheelEnabled", sliders[1]->property("wheelEnabled").toBool()}});
        for (const auto &entry : QList<QPair<QString, int>>{{"left", Qt::Key_Left}, {"right", Qt::Key_Right},
                                                           {"up", Qt::Key_Up}, {"down", Qt::Key_Down},
                                                           {"home", Qt::Key_Home}, {"end", Qt::Key_End},
                                                           {"page-up", Qt::Key_PageUp}, {"page-down", Qt::Key_PageDown}})
        {
            reference->setProperty("volume", .5);
            widget.setVolume(.5);
            keyClick(sliders[1], entry.second);
            QTest::keyClick(widgetSliders[1], Qt::Key(entry.second));
            check("volume-key-" + entry.first, qAbs(reference->property("volume").toDouble() - widget.volume()) < .000001,
                  {{"reference", reference->property("volume").toDouble()}, {"widgets", widget.volume()}});
        }
        reference->setProperty("volume", .5);
        widget.setVolume(.5);
        wheel(sliders[1]);
        wheel(widgetSliders[1]);
        check("volume-wheel-disabled", reference->property("volume").toDouble() == .5 && widget.volume() == .5,
              {{"reference", reference->property("volume").toDouble()}, {"widgets", widget.volume()}});
        reference->setProperty("volume", .5);
        widget.setVolume(.5);
        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, sliders[1]->mapToScene(QPointF(25, sliders[1]->height() / 2)).toPoint());
        QTest::mouseClick(widgetSliders[1], Qt::LeftButton, Qt::NoModifier, QPoint(25, widgetSliders[1]->height() / 2));
        check("volume-pointer-continuous", qAbs(reference->property("volume").toDouble() - widget.volume()) < .000001,
              {{"reference", reference->property("volume").toDouble()}, {"widgets", widget.volume()}});
        reference->setProperty("controlsVisible", true);
        widget.setControlsVisible(true);
        reference->setProperty("muted", false);
        widget.setMuted(false);
        QTest::qWait(20);
        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, buttons[1]->mapToScene(QPointF(buttons[1]->width() / 2, buttons[1]->height() / 2)).toPoint());
        QTest::mouseClick(widgetButtons[1], Qt::LeftButton);
        check("mute-click", reference->property("muted").toBool() && widget.muted());
        QFile wave(output.filePath("silence.wav"));
        if (!wave.open(QIODevice::WriteOnly))
            qFatal("Cannot create WAV");
        QDataStream stream(&wave);
        stream.setByteOrder(QDataStream::LittleEndian);
        const QByteArray silence(8000 * 2 * 8, 0);
        stream.writeRawData("RIFF", 4);
        stream << quint32(36 + silence.size());
        stream.writeRawData("WAVEfmt ", 8);
        stream << quint32(16) << quint16(1) << quint16(1) << quint32(8000) << quint32(16000) << quint16(2) << quint16(16);
        stream.writeRawData("data", 4);
        stream << quint32(silence.size());
        stream.writeRawData(silence.constData(), silence.size());
        wave.close();
        const auto source = QUrl::fromLocalFile(wave.fileName());
        reference->setProperty("autoPlay", false);
        widget.setAutoPlay(false);
        reference->setProperty("source", source);
        widget.setSource(source);
        const bool loaded = waitUntil([&] { return reference->property("duration").toInt() > 0 && widget.duration() > 0; });
        check("load-local-pcm-wav", loaded && reference->property("duration").toInt() == widget.duration() && native->property("seekable").toBool() == widget.seekable(), state(reference, widget));
        auto playClick = [&]
        {
            QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, buttons[0]->mapToScene(QPointF(buttons[0]->width() / 2, buttons[0]->height() / 2)).toPoint());
            QTest::mouseClick(widgetButtons[0], Qt::LeftButton);
        };
        playClick();
        check("play-click", waitUntil([&] { return reference->property("playbackState").toInt() == 1 && widget.playbackState() == 1; }), state(reference, widget));
        check("position-advances", waitUntil([&] { return reference->property("position").toInt() > 100 && widget.position() > 100; }, 2000), state(reference, widget));
        playClick();
        check("pause-click", waitUntil([&] { return reference->property("playbackState").toInt() == 2 && widget.playbackState() == 2; }), state(reference, widget));
        evaluate(reference, "seek(2500)");
        const bool seekResult = widget.seek(2500);
        QTest::qWait(120);
        check("seek-paused", seekResult && reference->property("position").toInt() == 2500 && widget.position() == 2500, state(reference, widget));
        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, sliders[0]->mapToScene(QPointF(150, sliders[0]->height() / 2)).toPoint());
        QTest::mouseClick(widgetSliders[0], Qt::LeftButton, Qt::NoModifier, QPoint(150, widgetSliders[0]->height() / 2));
        QTest::qWait(100);
        check("seek-pointer", reference->property("position").toLongLong() == widget.position(), state(reference, widget));
        evaluate(reference, "seek(2500)");
        widget.seek(2500);
        QTest::qWait(60);
        keyClick(sliders[0], Qt::Key_Right);
        QTest::keyClick(widgetSliders[0], Qt::Key_Right);
        QTest::qWait(100);
        check("seek-keyboard-relative-step", reference->property("position").toLongLong() == widget.position(), state(reference, widget));
        evaluate(reference, "stop()");
        widget.stop();
        QTest::qWait(80);
        check("stop", reference->property("playbackState").toInt() == 0 && widget.playbackState() == 0 && reference->property("position").toInt() == 0 && widget.position() == 0, state(reference, widget));
        reference->setProperty("autoPlay", true);
        widget.setAutoPlay(true);
        QTest::qWait(150);
        check("autoplay-enabled-after-source", reference->property("playbackState").toInt() == widget.playbackState(), state(reference, widget));
        reference->setProperty("source", QUrl());
        widget.setSource(QUrl());
        reference->setProperty("source", source);
        widget.setSource(source);
        check("autoplay-source", waitUntil([&] { return reference->property("playbackState").toInt() == 1 && widget.playbackState() == 1; }), state(reference, widget));
        reference->setVisible(false);
        widget.hide();
        QTest::qWait(100);
        check("hidden-playback", reference->property("playbackState").toInt() == 1 && widget.playbackState() == 1, state(reference, widget));
        reference->setVisible(true);
        widget.show();
        reference->setProperty("controlsVisible", false);
        widget.setControlsVisible(false);
        QTest::qWait(20);
        check("controls-hidden", !buttons[0]->isVisible() && !widgetButtons[0]->isVisible());
        QSignalSpy referenceErrors(reference, SIGNAL(failed(QString)));
        QSignalSpy widgetErrors(&widget, &EUI::EMediaPlayer::failed);
        const QUrl missing = QUrl::fromLocalFile(output.filePath("missing-file.wav"));
        reference->setProperty("source", missing);
        widget.setSource(missing);
        const bool errorsReported = waitUntil([&] { return !referenceErrors.isEmpty() && !widgetErrors.isEmpty(); });
        auto errorDetails = state(reference, widget);
        errorDetails.insert("referenceFailureSignals", referenceErrors.count());
        errorDetails.insert("widgetsFailureSignals", widgetErrors.count());
        const auto message = reference->property("errorString").toString();
        check("missing-local-file-error",
              errorsReported && !message.isEmpty() && !widget.errorString().isEmpty() &&
                  referenceErrors.first().first().toString() == message &&
                  widgetErrors.first().first().toString() == widget.errorString(),
              errorDetails);
        reference->setProperty("autoPlay", false);
        widget.setAutoPlay(false);
        reference->setProperty("source", source);
        widget.setSource(source);
        check("error-recovery", waitUntil([&] { return reference->property("duration").toInt() > 0 && widget.duration() > 0; }) && reference->property("errorString").toString().isEmpty() && widget.errorString().isEmpty(), state(reference, widget));
        const auto propertySignal = [reference](const char *name)
        {
            return reference->metaObject()->property(reference->metaObject()->indexOfProperty(name)).notifySignal();
        };
        {
            QSignalSpy original(reference, propertySignal("volume"));
            QSignalSpy actual(&widget, &EUI::EMediaPlayer::volumeChanged);
            reference->setProperty("volume", .42);
            widget.setVolume(.42);
            reference->setProperty("volume", .42);
            widget.setVolume(.42);
            check("volume-notify-idempotent", original.count() == 1 && actual.count() == 1,
                  {{"referenceSignals", original.count()}, {"widgetsSignals", actual.count()}});
        }
        reference->setProperty("muted", false);
        widget.setMuted(false);
        {
            QSignalSpy original(reference, propertySignal("muted"));
            QSignalSpy actual(&widget, &EUI::EMediaPlayer::mutedChanged);
            reference->setProperty("muted", true);
            widget.setMuted(true);
            reference->setProperty("muted", true);
            widget.setMuted(true);
            check("mute-notify-idempotent", original.count() == 1 && actual.count() == 1,
                  {{"referenceSignals", original.count()}, {"widgetsSignals", actual.count()}});
        }
        {
            QSignalSpy original(reference, propertySignal("source"));
            QSignalSpy actual(&widget, &EUI::EMediaPlayer::sourceChanged);
            reference->setProperty("source", source);
            widget.setSource(source);
            check("same-source-idempotent", original.isEmpty() && actual.isEmpty());
        }
        reference->setProperty("source", missing);
        widget.setSource(missing);
        reference->setProperty("source", source);
        widget.setSource(source);
        QTest::qWait(200);
        check("rapid-source-replacement", waitUntil([&] { return reference->property("duration").toInt() > 0 && widget.duration() > 0; }) && reference->property("source").toUrl() == source && widget.source() == source && reference->property("errorString").toString().isEmpty() && widget.errorString().isEmpty(), state(reference, widget));
        {
            QLabel durationText(QString::number(widget.duration()));
            QObject::connect(&widget, &EUI::EMediaPlayer::durationChanged, &durationText,
                             [&](qint64 duration) { durationText.setText(QString::number(duration)); });
            QSignalSpy changed(&widget, &EUI::EMediaPlayer::durationChanged);
            QSignalSpy referenceChanged(reference, propertySignal("duration"));
            reference->setProperty("source", QUrl());
            widget.setSource(QUrl());
            QTest::qWait(100);
            check("clear-source", reference->property("source").toUrl().isEmpty() && widget.source().isEmpty() && reference->property("playbackState").toInt() == 0 && widget.playbackState() == 0 && reference->property("duration").toInt() == 0 && widget.duration() == 0, state(reference, widget));
            check("clear-source-notifies-subscriber",
                  widget.duration() == 0 && durationText.text() == "0" && changed.count() == 1 && referenceChanged.count() == 1,
                  {{"widgetsSignals", changed.count()}, {"widgetsTimeText", durationText.text()},
                   {"referenceSignals", referenceChanged.count()}});
        }
        reference->setProperty("controlsVisible", true);
        widget.setControlsVisible(true);
        widget.setEnabled(false);
        check("disabled-controls", !widgetButtons[0]->isEnabled() && !widgetButtons[1]->isEnabled() && !widgetSliders[1]->isEnabled());
        widget.setEnabled(true);
        widget.hide();
        check("hide-cleans-control-layer", !widgetControls->isVisible());
        widget.show();
        check("show-restores-control-layer", widgetControls->isVisible());
        widget.move(43, 37);
        check("move-follows-player", widgetControls->pos() == QPoint(43, 37 + widget.height() - 48));
        {
            QWidget host;
            host.setAttribute(Qt::WA_DontShowOnScreen);
            host.setAttribute(Qt::WA_ShowWithoutActivating);
            host.resize(560, 360);
            host.show();
            widget.setParent(&host);
            widget.show();
            check("reparent-follows-player", widgetControls->parentWidget() == &host && widgetControls->isVisible());
            host.hide();
            check("parent-hidden", !widgetControls->isVisible());
            widget.setParent(&owner);
            widget.show();
            check("reparent-restores-owner", widgetControls->parentWidget() == &owner && widgetControls->isVisible());
        }
        const int layers = owner.findChildren<EUI::ESpace *>("mediaControls").size();
        auto *childPlayer = new EUI::EMediaPlayer(&owner);
        childPlayer->show();
        childPlayer->setSource(source);
        childPlayer->setAutoPlay(true);
        delete childPlayer;
        check("destroy-cleans-sibling-layer", owner.findChildren<EUI::ESpace *>("mediaControls").size() == layers);
        for (int n = 0; n < 12; ++n)
        {
            auto *removed = new EUI::EMediaPlayer;
            removed->setSource(n % 2 ? source : missing);
            removed->setAutoPlay(true);
            delete removed;
            auto *removedReference = component.create();
            auto *child = removedReference->findChild<QQuickItem *>("reference");
            child->setProperty("source", n % 2 ? source : missing);
            child->setProperty("autoPlay", true);
            delete removedReference;
        }
        QTest::qWait(150);
        check("destroy-loading-and-playing", true, {{"cyclesPerImplementation", 12}});
    }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"dpr", view.devicePixelRatio()},
                                           {"fontDirectory", QString::fromLocal8Bit(qgetenv("QT_QPA_FONTDIR"))},
                                           {"fontFamily", QFontInfo(app.font()).family()}, {"fontPixelSize", app.font().pixelSize()},
                                           {"fontGlyphVerified", QFontMetrics(app.font()).inFont(QChar('P'))},
                                           {"imageTolerance", 1}, {"failures", failures}, {"checks", checks}, {"images", images}}).toJson());
    qInfo() << "images" << images.size() << "behavior" << checks.size() << "failures" << failures;
    return failures ? 1 : 0;
}
