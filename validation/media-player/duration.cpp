#include <QFile>
#include <QTest>
#include <QFontInfo>
#include <QLabel>
#include <QJsonArray>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QApplication>
#include <QMediaPlayer>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>

#include "EMediaPlayer.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
#ifdef Q_OS_WIN
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
    QApplication app(argc, argv);
    if (argc != 4)
        qFatal("Usage: media_player_duration imports wav report");
    EUI::ETheme::instance()->apply();
    if (!QFontMetrics(app.font()).inFont(QChar('P')))
        qFatal("Media duration probe requires working text glyphs");
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(&engine);
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{EMediaPlayer{id:player;objectName:'outer'}"
                      "Text{objectName:'durationText';text:player.duration}}", QUrl());
    auto *root = component.create();
    if (!root)
        qFatal("%s", qPrintable(component.errorString()));
    auto *outer = root->findChild<QObject *>("outer");
    auto *text = root->findChild<QObject *>("durationText");
    auto *inner = outer->findChild<QMediaPlayer *>();
    if (!inner)
        qFatal("Underlying QMediaPlayer not found");
    EUI::EMediaPlayer widget;
    QLabel widgetText;
    QObject::connect(&widget, &EUI::EMediaPlayer::durationChanged, &widgetText,
                     [&](qint64 duration) { widgetText.setText(QString::number(duration)); });
    QMediaPlayer standalone;
    const QUrl source = QUrl::fromLocalFile(QString::fromLocal8Bit(argv[2]));
    outer->setProperty("source", source);
    widget.setSource(source);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    standalone.setSource(source);
#else
    standalone.setMedia(source);
#endif
    for (int n = 0; n < 250 && (outer->property("duration").toLongLong() == 0 || widget.duration() == 0 || standalone.duration() == 0); ++n)
        QTest::qWait(20);
    const auto durationNotify = outer->metaObject()->property(outer->metaObject()->indexOfProperty("duration")).notifySignal();
    QSignalSpy outerChanged(outer, durationNotify);
    QSignalSpy innerChanged(inner, &QMediaPlayer::durationChanged);
    QSignalSpy widgetChanged(&widget, &EUI::EMediaPlayer::durationChanged);
    QSignalSpy standaloneChanged(&standalone, &QMediaPlayer::durationChanged);
    QJsonArray samples;
    const auto snapshot = [&](const QString &phase)
    {
        samples.append(QJsonObject{{"phase", phase}, {"outerDuration", outer->property("duration").toDouble()},
                                  {"innerPropertyDuration", inner->property("duration").toDouble()},
                                  {"innerGetterDuration", double(inner->duration())},
                                  {"durationText", text->property("text").toString()},
                                  {"widgetsDurationText", widgetText.text()},
                                  {"widgetsDuration", double(widget.duration())},
                                  {"standaloneDuration", double(standalone.duration())},
                                  {"outerDurationChanged", outerChanged.count()},
                                  {"innerDurationChanged", innerChanged.count()},
                                  {"widgetsDurationChanged", widgetChanged.count()},
                                  {"standaloneDurationChanged", standaloneChanged.count()}});
    };
    snapshot("loaded");
    outer->setProperty("source", QUrl());
    widget.setSource(QUrl());
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    standalone.setSource(QUrl());
#else
    standalone.setMedia(QUrl());
#endif
    snapshot("cleared-immediate");
    QTest::qWait(200);
    snapshot("cleared-200ms");
    QFile output(QString::fromLocal8Bit(argv[3]));
    output.open(QIODevice::WriteOnly);
    output.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"fontFamily", QFontInfo(app.font()).family()},
                                           {"fontGlyphVerified", true}, {"samples", samples}}).toJson());
    delete root;
}
