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

#include "ESelect.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("select_popup imports output [filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (const QString &variant : {QString("options"),
                                           QString("selected"),
                                           QString("multiple"),
                                           QString("grouped"),
                                           QString("empty"),
                                           QString("loading"),
                                           QString("nomatch"),
                                           QString("filter")})
            {
                const auto name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                const bool multiple = variant == "multiple";
                QVariantList options{QVariantMap{{"label", "Alpha"}, {"value", "a"}},
                                     QVariantMap{{"label", "Beta"}, {"value", "b"}},
                                     QVariantMap{{"label", "Disabled"}, {"value", "c"}, {"disabled", true}}};
                if (variant == "grouped")
                    options = {QVariantMap{{"label", "Group"}, {"options", options}}};
                if (variant == "empty")
                    options.clear();
                const QString query  = variant == "nomatch" ? "unknown" : variant == "filter" ? "Beta" : "";
                const QVariant value = multiple                ? QVariant(QVariantList{"a", "b"})
                                       : variant == "selected" ? QVariant("b")
                                                               : QVariant();
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                const auto model = QString::fromUtf8(
                    QJsonDocument(QJsonArray::fromVariantList(options)).toJson(QJsonDocument::Compact));
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:500;height:500;"
                            "property alias "
                            "selectControl:s;Component.onCompleted:{ETheme.setDark(%1);ELocale.language='en'}"
                            "ESelect{id:s;x:20;y:22;size:%2;filterable:true;multiple:%3;model:%4;"
                            "textRole:'label';valueRole:'value';value:%5;query:'%6';loading:%7}}")
                        .arg(dark ? "true" : "false")
                        .arg(size)
                        .arg(multiple ? "true" : "false",
                             model,
                             multiple                ? "['a','b']"
                             : variant == "selected" ? "'b'"
                                                     : "null",
                             query,
                             variant == "loading" ? "true" : "false")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(500, 500);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                EUI::ESelect select(&owner);
                select.setSize(EUI::ESize(size));
                select.setFilterable(true);
                select.setMultiple(multiple);
                select.setOptions(options);
                select.setValue(value);
                select.setQuery(query);
                select.setLoading(variant == "loading");
                select.resize(200, select.sizeHint().height());
                owner.show();
                select.show();
                select.open();
                QQmlExpression open(view.engine()->rootContext(), root, "selectControl.popup.open()");
                open.evaluate();
                QTest::qWait(60);
                if (view.size() != QSize(500, 500))
                {
                    view.resize(500, 500);
                    QTest::qWait(30);
                }
                if (auto *search = select.findChild<QLineEdit *>("selectSearchInput"))
                    search->clearFocus();
                if (auto *search = root->findChild<QQuickItem *>("selectSearchInput"))
                    search->setFocus(false);
                QTest::qWait(20);
                QQmlExpression itemExpression(
                    view.engine()->rootContext(), root, "selectControl.popup.contentItem.parent");
                const auto itemVariant = itemExpression.evaluate();
                auto *item             = qobject_cast<QQuickItem *>(itemVariant.value<QObject *>());
                auto *popup            = select.findChild<QFrame *>("selectPopup");
                if (!item || !popup)
                    qFatal("Cannot locate select popup");
                const qreal scale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
                auto grab         = view.contentItem()->grabToImage(QSize(qRound(500 * scale), qRound(500 * scale)));
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Popup capture failed");
                const auto scene          = grab->image().convertToFormat(QImage::Format_ARGB32);
                const auto position       = item->mapToItem(view.contentItem(), QPointF());
                const qreal physicalScale = scene.width() / 500.;
                const auto original       = scene.copy(qRound(position.x() * physicalScale),
                                                 qRound(position.y() * physicalScale),
                                                 qRound(item->width() * physicalScale),
                                                 qRound(item->height() * physicalScale));
                const auto actual         = popup->grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int difference            = 0;
                for (int y = 0; y < qMax(actual.height(), original.height()); ++y)
                    for (int x = 0; x < qMax(actual.width(), original.width()); ++x)
                    {
                        if (x >= actual.width() || x >= original.width() || y >= actual.height() ||
                            y >= original.height())
                        {
                            ++difference;
                            continue;
                        }
                        const auto a = actual.pixelColor(x, y), b = original.pixelColor(x, y);
                        difference += qMax(qAbs(a.alpha() - b.alpha()),
                                           qMax(qAbs(a.red() - b.red()),
                                                qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())))) > 1;
                    }
                const bool matched = !difference;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"differentPixels", difference},
                                           {"widgetsWidth", popup->width()},
                                           {"widgetsHeight", popup->height()},
                                           {"referenceWidth", item->width()},
                                           {"referenceHeight", item->height()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                select.close();
            }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
