#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QGraphicsEffect>

#include "EParallaxView.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("parallax_state imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;"
                      "EParallaxView{objectName:'tested';x:20;y:20;width:320;height:180;"
                      "backgroundComponent:Component{Rectangle{color:'#ef5350'}}"
                      "Item{width:320;height:564}}}",
                      QUrl());
    auto *root = component.create();
    if (!root)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, root);
    view.resize(400, 280);
    view.show();
    auto *tested    = root->findChild<QQuickItem *>("tested");
    auto *flickable = qobject_cast<QQuickItem *>(tested->property("flickable").value<QObject *>());
    auto *loader    = qobject_cast<QQuickItem *>(tested->property("background").value<QObject *>());
    if (!flickable || !loader)
        qFatal("Missing parallax reference");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(400, 280);
    EUI::EParallaxView parallax(&owner);
    parallax.setGeometry(20, 20, 320, 180);
    auto *content = new QWidget;
    content->setFixedSize(320, 564);
    parallax.setWidget(content);
    parallax.setBackgroundWidget(new QWidget);
    owner.show();
    QTest::qWait(30);
    QJsonArray samples;
    int failures      = 0;
    const auto record = [&](const QString &name, bool matched)
    {
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
        failures += !matched;
    };
    const auto geometry = [&](const QString &name)
    {
        auto *background = parallax.backgroundWidget();
        auto *layer      = background->parentWidget();
        const qreal top  = background->mapTo(parallax.viewport(), QPoint()).y() +
                          layer->graphicsEffect()->boundingRectFor(layer->rect()).top();
        record(name + "-speed", parallax.speed() == tested->property("speed").toReal());
        record(name + "-scroll", parallax.scrollTop() == flickable->property("contentY").toInt());
        record(name + "-position", qAbs(top - loader->y()) < .0001);
        record(name + "-height", background->height() == qCeil(loader->height()));
    };
    geometry("initial");
    flickable->setProperty("contentY", 41);
    parallax.setScrollTop(41);
    geometry("scroll");
    tested->setProperty("speed", .65);
    parallax.setSpeed(.65);
    geometry("speed");
    tested->setProperty("speed", .65);
    parallax.setSpeed(.65);
    geometry("repeat");
    tested->setProperty("speed", -.1);
    parallax.setSpeed(-.1);
    geometry("negative");
    tested->setProperty("speed", 1);
    parallax.setSpeed(1);
    geometry("one");
    tested->setProperty("speed", 0);
    parallax.setSpeed(0);
    geometry("zero");
    tested->setSize(QSizeF(241, 141));
    parallax.resize(241, 141);
    QTest::qWait(20);
    geometry("resize");
    record("natural", parallax.sizeHint() == QSize(qRound(tested->implicitWidth()), qRound(tested->implicitHeight())));
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write parallax state report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
