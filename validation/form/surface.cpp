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
        qFatal("surface_parity imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int height : {90, 140, 152, 170, 171, 185, 186, 218})
            for (int top : {0, 60})
                for (int alpha : {255, 128})
                {
                    EUI::ETheme::instance()->setDark(dark);
                    const auto tokens = EUI::EControlStyle::tokens();
                    auto fill         = tokens.surface;
                    fill.setAlpha(alpha);
                    const auto name =
                        QString("%1-h%2-y%3-a%4").arg(dark ? "dark" : "light").arg(height).arg(top).arg(alpha);
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:240;height:300;"
                                              "ERectangle{x:20;y:%1;width:200;height:%2;radius:4;"
                                              "border.width:1;border.color:'%3';color:'%4'}}")
                                          .arg(top)
                                          .arg(height)
                                          .arg(tokens.border.name(), fill.name(QColor::HexArgb))
                                          .toUtf8(),
                                      QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(240, 300);
                    view.show();
                    QTest::qWait(20);
                    if (view.size() != QSize(240, 300))
                    {
                        view.resize(240, 300);
                        QTest::qWait(20);
                    }
                    const qreal scale = view.devicePixelRatio();
                    const QSize pixels(qRound(240 * scale), qRound(300 * scale));
                    const QSize target = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? pixels : QSize(240, 300);
                    auto grab          = view.contentItem()->grabToImage(target);
                    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                    if (grab->image().isNull() && !ready.wait(1000))
                        qFatal("Surface capture failed");
                    const auto reference = grab->image().convertToFormat(QImage::Format_ARGB32);
                    QImage actual(pixels, QImage::Format_ARGB32_Premultiplied);
                    actual.setDevicePixelRatio(scale);
                    actual.fill(Qt::transparent);
                    {
                        QPainter painter(&actual);
                        EUI::EControlStyle::drawSurface(painter, QRectF(20, top, 200, height), 4, fill, tokens.border);
                    }
                    if (actual.size() != reference.size())
                        qFatal("Surface capture size mismatch");
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                    const qreal borderWidth = qRound(scale) / scale;
#else
                    const qreal borderWidth = 1;
#endif
                    const auto pixelRect = [&](qreal left, qreal y, qreal right, qreal bottom)
                    {
                        return QRect(QPoint(qRound(left * scale), qRound(y * scale)),
                                     QPoint(qRound(right * scale) - 1, qRound(bottom * scale) - 1));
                    };
                    const QRegion interior =
                        QRegion(pixelRect(24, top + borderWidth, 216, top + height - borderWidth))
                            .united(QRegion(pixelRect(20 + borderWidth, top + 4, 220 - borderWidth, top + height - 4)));
                    const auto delta = [](const QColor &a, const QColor &b)
                    {
                        return qMax(qAbs(a.alpha() - b.alpha()),
                                    qMax(qAbs(a.red() - b.red()),
                                         qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                    };
                    int difference     = 0;
                    int coverageErrors = 0;
                    bool approvedOnly  = true;
                    for (int y = 0; y < actual.height(); ++y)
                        for (int x = 0; x < actual.width(); ++x)
                        {
                            const auto a = actual.pixelColor(x, y), b = reference.pixelColor(x, y);
                            const bool inside = interior.contains(QPoint(x, y));
                            coverageErrors += inside && delta(a, fill) > 1;
                            if (delta(a, b) <= 1)
                                continue;
                            ++difference;
                            approvedOnly = approvedOnly && inside && b.alpha() == 0 && delta(a, fill) <= 1;
                        }
                    const bool approvedDifference = difference > 0 && approvedOnly;
                    const bool matched            = !coverageErrors && (!difference || approvedDifference);
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name},
                                               {"matched", matched},
                                               {"originalMatched", !difference},
                                               {"approvedGapRepair", approvedDifference},
                                               {"differentPixels", difference},
                                               {"coverageErrors", coverageErrors}});
                    reference.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
