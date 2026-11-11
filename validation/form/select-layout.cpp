#include <QDir>
#include <QFile>
#include <QTest>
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

#include "ESelect.h"
#include "style/ETheme.h"
#include "style/EControlStyle.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("select_layout imports output [filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures        = 0;
    const QString label = "A long selected option label";
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("label"),
                                           QString("narrow"),
                                           QString("placeholder"),
                                           QString("advanced"),
                                           QString("multiple"),
                                           QString("wrap")})
            {
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                const int width     = variant == "narrow" ? 96 : variant == "wrap" ? 130 : 200;
                const bool multiple = variant == "multiple" || variant == "wrap";
                QString props =
                    QString("size:%1;model:['%2','Second option'];currentIndex:0;value:'%2';").arg(size).arg(label);
                if (variant == "placeholder")
                    props = QString("size:%1;currentIndex:-1;placeholderText:'%2';").arg(size).arg(label);
                if (variant == "advanced")
                    props += "filterable:true;";
                if (multiple)
                    props = QString("size:%1;multiple:true;model:['Alpha','Beta'];value:['Alpha','Beta'];").arg(size);
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:260;height:140;"
                                          "color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:{ETheme.setDark(%1);ELocale.language='en'}"
                                          "ESelect{objectName:'reference';x:20;y:20;width:%2;%3}}")
                                      .arg(dark ? "true" : "false")
                                      .arg(width)
                                      .arg(props)
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(260, 140);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                owner.resize(260, 140);
                EUI::ESelect select(&owner);
                select.setSize(EUI::ESize(size));
                if (multiple)
                {
                    select.setMultiple(true);
                    select.setOptions({"Alpha", "Beta"});
                    select.setValue(QVariantList{"Alpha", "Beta"});
                }
                else if (variant == "placeholder")
                {
                    select.setPlaceholderText(label);
                    select.setCurrentIndex(-1);
                }
                else
                {
                    select.setFilterable(variant == "advanced");
                    select.setOptions({label, "Second option"});
                    select.setValue(label);
                }
                select.setGeometry(20, 20, width, select.heightForWidth(width));
                owner.show();
                select.show();
                QTest::qWait(30);
                if (view.size() != QSize(260, 140))
                {
                    view.resize(260, 140);
                    QTest::qWait(30);
                }
                const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
                auto grab =
                    view.contentItem()->grabToImage(QSize(qRound(260 * captureScale), qRound(140 * captureScale)));
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Select capture failed");
                const auto original = grab->image().convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != original.size())
                    qFatal("Select capture size mismatch");
                const qreal scale       = owner.devicePixelRatioF();
                const qreal borderWidth = qRound(scale) / scale;
                const int left          = qRound((select.x() + borderWidth) * scale);
                const int right         = qRound((select.x() + select.width() - borderWidth) * scale) - 1;
                const int top           = qRound((select.y() + borderWidth) * scale);
                const int bottom        = qRound((select.y() + select.height() - borderWidth) * scale) - 1;
                const auto isGapPixel   = [&](int x, int y, const QColor &a, const QColor &b)
                {
                    const bool vertical = (x == left || x == right) && y >= qRound((select.y() + 4) * scale) &&
                                          y < qRound((select.y() + select.height() - 4) * scale);
                    const bool horizontal = (y == top || y == bottom) && x >= qRound((select.x() + 4) * scale) &&
                                            x < qRound((select.x() + select.width() - 4) * scale);
                    return QT_VERSION >= QT_VERSION_CHECK(6, 0, 0) && scale != qRound(scale) &&
                           (vertical || horizontal) && a.rgba() == EUI::EControlStyle::tokens().surface.rgba() &&
                           b.rgba() == palette.color(QPalette::Window).rgba();
                };
                int difference      = 0;
                int approvedRepairs = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = original.pixelColor(x, y);
                        if (qMax(qAbs(a.red() - b.red()),
                                 qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))) <= 1)
                            continue;
                        ++difference;
                        approvedRepairs += isGapPixel(x, y, a, b);
                    }
                const bool matched = difference == approvedRepairs && select.height() == qRound(reference->height());
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", difference},
                                           {"approvedGapPixels", approvedRepairs},
                                           {"originalMatched", !difference},
                                           {"widgetsHeight", select.height()},
                                           {"referenceHeight", reference->height()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
