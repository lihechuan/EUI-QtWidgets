#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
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

#include "EQRCode.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3 || argc > 4)
        qFatal("Usage: qrcode_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QString filter = argc == 4 ? QString::fromLocal8Bit(argv[3]) : QString();
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const auto &variant : {QString("empty"),
                                    QString("default"),
                                    QString("unicode"),
                                    QString("binary"),
                                    QString("long"),
                                    QString("over-limit"),
                                    QString("exact-limit"),
                                    QString("narrow"),
                                    QString("tall"),
                                    QString("odd"),
                                    QString("tiny"),
                                    QString("zero"),
                                    QString("large"),
                                    QString("foreground"),
                                    QString("background"),
                                    QString("transparent"),
                                    QString("disabled"),
                                    QString("quiet-low"),
                                    QString("quiet-max"),
                                    QString("quiet-high"),
                                    QString("ecc-low"),
                                    QString("ecc-quarter"),
                                    QString("ecc-high"),
                                    QString("ecc-clamp-low"),
                                    QString("ecc-clamp-high"),
                                    QString("clear"),
                                    QString("replace"),
                                    QString("valid-after-invalid"),
                                    QString("resize"),
                                    QString("theme-change"),
                                    QString("same-value"),
                                    QString("reentrant"),
                                    QString("max-low"),
                                    QString("high-overflow"),
                                    QString("empty-correction"),
                                    QString("zero-width"),
                                    QString("zero-height"),
                                    QString("position-phase")})
        {
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (!filter.isEmpty() && !name.contains(filter))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle "
                                      "{color:ETheme.dark?'#141414':'#ffffff';width:400;height:400;Component."
                                      "onCompleted:ETheme.setDark(%1); EQRCode {objectName:'reference'; x:20;y:20}} ")
                                  .arg(dark ? "true" : "false")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(400, 400);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(400, 400);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EQRCode widget(&owner);
            int width = 180, height = 180;
            if (variant == "narrow")
            {
                width  = 77;
                height = 181;
            }
            if (variant == "tall")
            {
                width  = 240;
                height = 79;
            }
            if (variant == "odd")
            {
                width  = 181;
                height = 179;
            }
            if (variant == "tiny")
            {
                width  = 1;
                height = 1;
            }
            if (variant == "zero-width")
                width = 0;
            if (variant == "zero-height")
                height = 0;
            if (variant == "zero")
            {
                width  = 0;
                height = 0;
            }
            if (variant == "large")
            {
                width  = 351;
                height = 299;
            }
            if (variant == "position-phase")
                reference->setPosition(QPointF(21, 23));
            reference->setSize(QSizeF(width, height));
            widget.setGeometry(
                variant == "position-phase" ? 21 : 20, variant == "position-phase" ? 23 : 20, width, height);
            QSignalSpy originalChanged(reference, SIGNAL(changed())), actualChanged(&widget, &EUI::EQRCode::changed);
            bool returnMatched = true;
            const auto setText = [&](const QString &text)
            {
                reference->setProperty("text", text);
                const bool result = widget.setText(text);
                returnMatched     = returnMatched && result == reference->property("valid").toBool();
            };
            setText((variant == "empty" || variant == "empty-correction") ? QString()
                    : variant == "unicode"                                ? QStringLiteral("你好，世界 😀")
                    : variant == "binary"                                 ? QString::fromUtf8("AB\0CD", 5)
                    : variant == "long"                                   ? QString(350, 'x')
                    : variant == "over-limit"                             ? QString(2954, 'x')
                    : (variant == "exact-limit" || variant == "max-low" || variant == "high-overflow")
                        ? QString(2953, 'x')
                        : QString("https://easy-ui.cn/"));
            int quiet = variant == "quiet-low" ? 0 : variant == "quiet-max" ? 32 : variant == "quiet-high" ? 80 : 4;
            reference->setProperty("quietZone", quiet);
            widget.setQuietZone(quiet);
            int correction = (variant == "ecc-low" || variant == "max-low") ? 0
                             : variant == "ecc-quarter"                     ? 2
                             : (variant == "ecc-high" || variant == "high-overflow" || variant == "empty-correction")
                                 ? 3
                             : variant == "ecc-clamp-low"  ? -9
                             : variant == "ecc-clamp-high" ? 20
                                                           : 1;
            reference->setProperty("errorCorrection", correction);
            widget.setErrorCorrection(correction);
            if (variant == "foreground" || variant == "transparent")
            {
                QColor color(60, 120, 180, variant == "transparent" ? 90 : 255);
                reference->setProperty("color", color);
                widget.setColor(color);
            }
            if (variant == "background" || variant == "transparent")
            {
                QColor color(200, 160, 100, variant == "transparent" ? 60 : 255);
                reference->setProperty("backgroundColor", color);
                widget.setBackgroundColor(color);
            }
            if (variant == "disabled")
            {
                reference->setEnabled(false);
                widget.setEnabled(false);
            }
            owner.show();
            widget.show();
            QTest::qWait(40);
            if (view.size() != QSize(400, 400))
            {
                view.resize(400, 400);
                QTest::qWait(20);
            }
            if (variant == "clear")
                setText(QString());
            if (variant == "replace")
                setText("Replacement text");
            if (variant == "valid-after-invalid")
            {
                setText(QString(2954, 'x'));
                setText("Restored");
            }
            if (variant == "same-value")
            {
                setText(widget.text());
                reference->setProperty("quietZone", widget.quietZone());
                widget.setQuietZone(widget.quietZone());
                reference->setProperty("color", widget.color());
                widget.setColor(widget.color());
            }
            if (variant == "resize")
            {
                reference->setSize(QSizeF(183, 61));
                widget.resize(183, 61);
            }
            if (variant == "theme-change")
            {
                QQmlExpression expression(
                    qmlContext(reference), reference, QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                expression.evaluate();
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            if (variant == "reentrant")
            {
                QObject::connect(&widget,
                                 &EUI::EQRCode::changed,
                                 &widget,
                                 [&]
                                 {
                                     if (widget.text() == "Trigger")
                                         widget.setText("Final");
                                 });
                QQmlExpression expression(
                    qmlContext(reference), reference, "changed.connect(function(){if(text==='Trigger')text='Final'})");
                expression.evaluate();
                setText("Trigger");
            }
            QTest::qWait(40);
            const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
            auto capture =
                view.contentItem()->grabToImage(QSize(qRound(400 * captureScale), qRound(400 * captureScale)));
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timeout");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (original.size() != actual.size())
                qFatal("Capture sizes differ");
            int different = 0, maximum = 0;
            for (int y = 0; y < original.height(); ++y)
                for (int x = 0; x < original.width(); ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    const int delta =
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += delta > 1;
                    maximum = qMax(maximum, delta);
                }
            bool state =
                widget.valid() == reference->property("valid").toBool() &&
                widget.modules() == reference->property("modules").toInt() &&
                widget.text() == reference->property("text").toString() &&
                widget.color() == reference->property("color").value<QColor>() &&
                widget.backgroundColor() == reference->property("backgroundColor").value<QColor>() &&
                widget.quietZone() == reference->property("quietZone").toInt() &&
                widget.errorCorrection() == reference->property("errorCorrection").toInt() &&
                originalChanged.size() == actualChanged.size() && returnMatched &&
                widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
            QQmlExpression expression(qmlContext(reference),
                                      reference,
                                      "{let result=[];for(let y=-1;y<=modules;++y)for(let "
                                      "x=-1;x<=modules;++x)result.push(moduleAt(x,y)?1:0);JSON.stringify(result)}");
            auto originalMatrix = QJsonDocument::fromJson(expression.evaluate().toString().toUtf8()).array();
            if (expression.hasError())
                qFatal("%s", qPrintable(expression.error().toString()));
            int n = 0;
            for (int y = -1; y <= widget.modules(); ++y)
                for (int x = -1; x <= widget.modules(); ++x)
                    state = state && (originalMatrix[n++].toInt() != 0) == widget.moduleAt(x, y);
            const bool matched = state && !different;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", different},
                                       {"maxDelta", maximum},
                                       {"referenceSignals", originalChanged.size()},
                                       {"widgetsSignals", actualChanged.size()},
                                       {"modules", widget.modules()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (filter == "guards")
    {
        const auto check = [&](QString name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo() << name << matched;
        };
        {
            auto *widget = new EUI::EQRCode;
            QPointer<EUI::EQRCode> safe(widget);
            QObject::connect(widget, &EUI::EQRCode::changed, &app, [&] { delete safe.data(); });
            const bool result = widget->setText("delete");
            check("set-text-deletes-owner", !safe && !result);
        }
        {
            auto *widget = new EUI::EQRCode;
            QPointer<EUI::EQRCode> safe(widget);
            QObject::connect(widget, &EUI::EQRCode::changed, &app, [&] { delete safe.data(); });
            widget->setErrorCorrection(3);
            check("correction-deletes-owner", !safe);
        }
        {
            EUI::EQRCode widget;
            int changed = 0;
            QObject::connect(&widget,
                             &EUI::EQRCode::changed,
                             &widget,
                             [&]
                             {
                                 ++changed;
                                 if (widget.text() == "first")
                                     widget.setText("second");
                             });
            const bool result = widget.setText("first");
            check("text-reentrant", result && widget.text() == "second" && changed == 2);
        }
        {
            EUI::EQRCode widget;
            widget.setText("Image output");
            const auto image = widget.image(128);
            check("image-size-and-modules",
                  image.size() == QSize(128, 128) && widget.valid() &&
                      image.pixelColor(0, 0) == widget.backgroundColor());
        }
        {
            EUI::EQRCode widget;
            widget.setText("Image bounds");
            check("image-size-clamp",
                  widget.image(0).size() == QSize(32, 32) && widget.image(5000).size() == QSize(4096, 4096));
        }
    }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
