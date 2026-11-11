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

#include "EClip.h"
#include "EMeterGroup.h"
#include "EContainer.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("Usage: meter_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant :
             {QString("default"),    QString("empty"),       QString("vertical"),     QString("circular"),
              QString("top"),        QString("ring-top"),    QString("narrow"),       QString("odd"),
              QString("wrap"),       QString("overflow"),    QString("zero-max"),     QString("rich"),
              QString("decimal"),    QString("small-ring"),  QString("resize"),       QString("theme-change"),
              QString("replace"),    QString("many"),        QString("invalid"),      QString("numeric-string"),
              QString("null-value"), QString("zero-bar"),    QString("negative-bar"), QString("negative-max"),
              QString("wide-bar"),   QString("ring-narrow"), QString("ring-odd"),     QString("clipped")})
        {
            QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            int width  = variant == "narrow" ? 150 : variant == "odd" ? 241 : 360;
            int height = 220;
            QVariantList values{QVariantMap{{"label", "Apps"}, {"value", 30}},
                                QVariantMap{{"label", "Images"}, {"value", 20}},
                                QVariantMap{{"label", "Documents"}, {"value", 15}}};
            if (variant == "empty")
                values.clear();
            if (variant == "invalid")
                values = {QVariant(),
                          QVariantMap{{"label", "Bad"}, {"value", -1}},
                          QVariantMap{{"label", "Bad"}, {"value", "oops"}},
                          QVariantMap{{"label", "Valid"}, {"value", 25}}};
            if (variant == "numeric-string")
                values = {QVariantMap{{"label", "String"}, {"value", "12.50"}},
                          QVariantMap{{"label", "Empty"}, {"value", ""}}};
            if (variant == "null-value")
                values = {QVariantMap{{"label", "Null"}, {"value", QVariant()}},
                          QVariantMap{{"label", "Bool"}, {"value", true}},
                          QVariantMap{{"label", "Last"}, {"value", 25}}};
            if (variant == "rich")
                values = {QVariantMap{{"label", "<b>Apps</b>"}, {"value", 30}},
                          QVariantMap{{"label", QStringLiteral("中文\n多行")}, {"value", 12}}};
            if (variant == "decimal")
                values = {QVariantMap{{"label", "Ratio"}, {"value", 12.123456}},
                          {QVariantMap{{"label", "Value"}, {"value", 2.22}, {"color", "#c06080"}}}};
            if (variant == "overflow")
                values = {QVariantMap{{"label", "Apps"}, {"value", 80}},
                          QVariantMap{{"label", "Files"}, {"value", 60}}};
            if (variant == "many")
                for (int i = 0; i < 5; ++i)
                    values.append(QVariantMap{{"label", QString("Item %1").arg(i)}, {"value", i + 1}});
            if (variant == "wrap")
                width = 200;
            const bool circular = variant == "circular" || variant == "ring-top" || variant == "small-ring" ||
                                  variant == "decimal" || variant == "ring-narrow" || variant == "ring-odd" ||
                                  variant == "clipped";
            const bool vertical = variant == "vertical";
            const bool top      = variant == "top" || variant == "ring-top";
            if (variant == "clipped")
            {
                width  = 71;
                height = 80;
            }
            if (variant == "ring-narrow")
                width = 71;
            if (variant == "ring-odd")
                width = 241;
            int barSize  = variant == "zero-bar" ? 0 : variant == "negative-bar" ? -4 : variant == "wide-bar" ? 40 : 12;
            int diameter = variant == "small-ring" ? 70 : 160;
            qreal maximum = variant == "zero-max" ? 0 : variant == "negative-max" ? -10 : 100;
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            QString data =
                QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(values)).toJson(QJsonDocument::Compact));
            component.setData(
                QString("import QtQuick 2.15\nimport EUI "
                        "1.0\nRectangle{width:560;height:400;color:ETheme.dark?'#141414':'#ffffff';Component."
                        "onCompleted:ETheme.setDark(%1);EMeterGroup{objectName:'reference';x:20;y:20;width:%2;height:%"
                        "3;values:%4;circular:%5;vertical:%6;labelsOnTop:%7;diameter:%8;maximum:%9;barSize:%10}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(data, circular ? "true" : "false", vertical ? "true" : "false", top ? "true" : "false")
                    .arg(diameter)
                    .arg(maximum)
                    .arg(barSize)
                    .toUtf8(),
                QUrl());
            QObject *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(560, 400);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(560, 400);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            EUI::EMeterGroup widget(&owner);
            widget.setGeometry(20, 20, width, height);
            widget.setValues(values);
            widget.setCircular(circular);
            widget.setVertical(vertical);
            widget.setLabelsOnTop(top);
            widget.setDiameter(diameter);
            widget.setMaximum(maximum);
            widget.setBarSize(barSize);
            if (variant == "clipped")
            {
                QQmlComponent clipping(view.engine());
                clipping.setData("import EUI 1.0\nEClip{x:20;y:20;width:90;height:80}", QUrl());
                auto *clip = qobject_cast<QQuickItem *>(clipping.create());
                if (!clip)
                    qFatal("%s", qPrintable(clipping.errorString()));
                clip->setParentItem(qobject_cast<QQuickItem *>(root));
                reference->setParentItem(clip);
                reference->setPosition(QPointF());
                auto *host = new EUI::EClip(&owner);
                delete host->contentLayout();
                host->setGeometry(20, 20, 90, 80);
                widget.setParent(host);
                widget.setGeometry(0, 0, width, height);
                host->show();
            }
            owner.show();
            widget.show();

            QTest::qWait(70);
            if (view.size() != QSize(560, 400))
            {
                view.resize(560, 400);
                QTest::qWait(30);
            }
            if (variant == "resize")
            {
                reference->setWidth(181);
                widget.resize(181, height);
            }
            if (variant == "replace")
            {
                reference->setProperty("values", QVariantList{QVariantMap{{"label", "Changed"}, {"value", 72}}});
                widget.setValues({QVariantMap{{"label", "Changed"}, {"value", 72}}});
            }
            if (variant == "theme-change")
            {
                QQmlExpression e(
                    qmlContext(reference), reference, QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                e.evaluate();
                EUI::ETheme::instance()->setDark(!dark);
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
            }
            QTest::qWait(70);

            const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
            auto capture =
                view.contentItem()->grabToImage(QSize(qRound(560 * captureScale), qRound(400 * captureScale)));
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (original.size() != actual.size())
                qFatal("Capture sizes differ: %dx%d vs %dx%d",
                       original.width(),
                       original.height(),
                       actual.width(),
                       actual.height());
            int different = 0, maxDelta = 0;
            for (int y = 0; y < original.height(); ++y)
                for (int x = 0; x < original.width(); ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int d = qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += d > (circular ? 2 : 1);
                    maxDelta = qMax(maxDelta, d);
                }
            bool state =
                widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                qAbs(widget.total() - reference->property("total").toDouble()) < 0.0001;
            for (int i = -1; i < values.size() + 1; ++i)
            {
                QQmlExpression e(qmlContext(reference), reference, QString("fractionAt(%1)").arg(i));
                state = state && qAbs(e.evaluate().toDouble() - widget.fractionAt(i)) < 0.0001;
            }
            bool matched = state && !different;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", different},
                                       {"maxDelta", maxDelta},
                                       {"referenceHeight", reference->implicitHeight()},
                                       {"widgetsHeight", widget.sizeHint().height()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
