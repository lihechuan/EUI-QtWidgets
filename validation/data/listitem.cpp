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
#include "EListItem.h"
#include "EContainer.h"
#include "style/ETheme.h"

class ListItemFilter : public QObject
{
public:
    std::function<void(QObject *, QEvent *)> callback;
    bool eventFilter(QObject *object, QEvent *event) override
    {
        QPointer<QObject> guard(object);
        if (callback)
            callback(object, event);
        return !guard;
    }
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QLocale::setDefault(QLocale("en_US"));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("Usage: listitem_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString &variant :
             {QString("default"),      QString("title"),        QString("description"),    QString("both"),
              QString("extra"),        QString("avatar"),       QString("no-split"),       QString("rich"),
              QString("long"),         QString("narrow"),       QString("short"),          QString("odd"),
              QString("resize"),       QString("theme-change"), QString("replace"),        QString("cleared"),
              QString("primitive"),    QString("numeric"),      QString("false-data"),     QString("null-fields"),
              QString("action"),       QString("action-both"),  QString("action-removed"), QString("action-resize"),
              QString("avatar-extra"), QString("extra-only"),   QString("avatar-only"),    QString("action-only"),
              QString("short-avatar"), QString("short-action"), QString("override-data"),  QString("action-zero"),
              QString("width-zero"),   QString("action-data"),  QString("action-index"),   QString("clipped")})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const int width  = variant == "width-zero" ? 0
                               : variant == "clipped"  ? 71
                               : variant == "narrow"   ? 151
                               : variant == "odd"      ? 241
                                                       : 360;
            const int height = (variant == "short" || variant.startsWith("short-") || variant == "clipped") ? 24
                               : variant == "odd"                                                           ? 81
                                                                                                            : 120;
            QVariant raw     = QVariantMap{{"title", "Title"}, {"description", "Description"}};
            if (variant == "default" || variant.endsWith("-only"))
                raw = QVariant();
            if (variant == "title")
                raw = QVariantMap{{"title", "Title"}};
            if (variant == "description")
                raw = QVariantMap{{"description", "Description"}};
            if (variant == "rich")
                raw = QVariantMap{{"title", "<b>Title</b>"}, {"description", QStringLiteral("中文内容\nSecond line")}};
            if (variant == "long")
                raw = QVariantMap{{"title", "A long title wrapping across the available area with many words"},
                                  {"description",
                                   "A long description with many words covering several lines of the item. A long "
                                   "description with many words covering several lines."}};
            if (variant == "primitive")
                raw = "Plain item";
            if (variant == "numeric")
                raw = 0;
            if (variant == "false-data")
                raw = false;
            if (variant == "null-fields")
                raw = QVariantMap{{"title", QVariant()}, {"description", false}};
            const auto json = QString::fromUtf8(
                QJsonDocument(QJsonArray{QJsonValue::fromVariant(raw)}).toJson(QJsonDocument::Compact));
            const bool avatar = variant == "avatar" || variant == "avatar-extra" || variant == "avatar-only" ||
                                variant == "short-avatar";
            const bool extra  = variant == "extra" || variant == "avatar-extra" || variant == "extra-only";
            const bool action = variant.startsWith("action") || variant == "short-action";
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            const QString actionSource =
                action ? (variant == "action-zero"
                              ? "actionsDelegate:Component{Rectangle{width:0;height:26;color:'#c06080'}}"
                              : "actionsDelegate:Component{Rectangle{width:54;height:26;color:'#c06080'}}")
                       : "";
            const QString content = variant == "action-both" ? "Rectangle{width:35;height:22;color:'#6080c0'}" : "";
            component.setData(
                QString("import EUI 1.0\nimport QtQuick "
                        "2.15\nRectangle{width:560;height:400;color:ETheme.dark?'#141414':'#ffffff';Component."
                        "onCompleted:ETheme.setDark(%1);EListItem{objectName:'reference';x:20;y:20;width:%2;height:%3;"
                        "itemData:(%4)[0];avatarText:'%5';extra:'%6';split:%7;%8%9}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(json,
                         avatar ? "AB" : "",
                         extra ? "Extra" : "",
                         variant == "no-split" ? "false" : "true",
                         actionSource,
                         content)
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
            EUI::EListItem widget(&owner);
            widget.setGeometry(20, 20, width, height);
            widget.setItemData(raw);
            widget.setAvatarText(avatar ? "AB" : "");
            widget.setExtra(extra ? "Extra" : "");
            widget.setSplit(variant != "no-split");
            int createdCount = 0;
            if (action)
                widget.setActionsFactory(
                    [&](const QVariant &, int, QWidget *parent)
                    {
                        ++createdCount;
                        auto *w = new QWidget(parent);
                        w->setFixedSize(variant == "action-zero" ? 0 : 54, 26);
                        w->setAutoFillBackground(true);
                        auto p = w->palette();
                        p.setColor(QPalette::Window, QColor("#c06080"));
                        w->setPalette(p);
                        return w;
                    });
            if (variant == "action-both")
            {
                auto *w = new QWidget;
                w->setFixedSize(35, 22);
                w->setAutoFillBackground(true);
                auto p = w->palette();
                p.setColor(QPalette::Window, QColor("#6080c0"));
                w->setPalette(p);
                widget.addAction(w);
            }
            if (variant == "clipped")
            {
                QQmlComponent clipping(view.engine());
                clipping.setData("import EUI 1.0\nEClip{x:20;y:20;width:90;height:40}", QUrl());
                auto *clip = qobject_cast<QQuickItem *>(clipping.create());
                if (!clip)
                    qFatal("%s", qPrintable(clipping.errorString()));
                clip->setParentItem(qobject_cast<QQuickItem *>(root));
                reference->setParentItem(clip);
                reference->setPosition(QPointF());
                auto *host = new EUI::EClip(&owner);
                delete host->contentLayout();
                host->setGeometry(20, 20, 90, 40);
                widget.setParent(host);
                widget.setGeometry(0, 0, width, height);
                host->show();
            }
            owner.show();
            widget.show();
            QTest::qWait(60);
            if (variant == "resize")
            {
                reference->setWidth(181);
                widget.resize(181, height);
            }
            if (variant == "cleared")
            {
                reference->setProperty("itemData", QVariant());
                widget.setItemData(QVariant());
            }
            auto *originalAction = action ? reference->findChild<QObject *>("unused") : nullptr;
            if (variant == "action-data" || variant == "action-index")
            {
                QQmlExpression e(qmlContext(reference), reference, "contentItem.children[4].item");
                originalAction = e.evaluate().value<QObject *>();
                if (variant == "action-data")
                {
                    reference->setProperty("itemData", QVariantMap{{"title", "Replaced"}});
                    widget.setItemData(QVariantMap{{"title", "Replaced"}});
                }
                else
                {
                    reference->setProperty("itemIndex", 5);
                    widget.setItemIndex(5);
                }
            }
            if (variant == "override-data")
            {
                QQmlExpression own(qmlContext(reference), reference, "title='Own title';description='Own description'");
                own.evaluate();
                widget.setTitle("Own title");
                widget.setDescription("Own description");
                reference->setProperty("itemData", QVariantMap{{"title", "Changed"}, {"description", "New"}});
                widget.setItemData(QVariantMap{{"title", "Changed"}, {"description", "New"}});
            }
            if (variant == "replace")
            {
                auto r = QVariantMap{{"title", "Changed"}, {"description", "Updated"}};
                reference->setProperty("itemData", r);
                widget.setItemData(r);
            }
            if (variant == "action-removed")
            {
                QQmlExpression e(qmlContext(reference), reference, "actionsDelegate=null");
                e.evaluate();
                widget.setActionsFactory({});
            }
            if (variant == "action-resize")
            {
                QQmlExpression e(qmlContext(reference),
                                 reference,
                                 "contentItem.children[4].item.width=80;contentItem.children[4].item.height=50");
                e.evaluate();
                auto all = widget.findChildren<QWidget *>();
                for (auto *w : all)
                    if (w->size() == QSize(54, 26))
                        w->setFixedSize(80, 50);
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
            QTest::qWait(60);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timed out");
            auto original = capture->image().convertToFormat(QImage::Format_ARGB32),
                 actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            int different = 0, maxDelta = 0;
            for (int y = 0; y < 400; ++y)
                for (int x = 0; x < 560; ++x)
                {
                    auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                    int d = qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                    different += d > 1;
                    maxDelta = qMax(maxDelta, d);
                }
            const bool state =
                (!(variant == "action-data" || variant == "action-index") || createdCount == 1) &&
                widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                widget.title() == reference->property("title").toString() &&
                widget.description() == reference->property("description").toString();
            const bool matched = state && !different;
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", state},
                                       {"differentPixels", different},
                                       {"maxDelta", maxDelta},
                                       {"referenceHeight", reference->implicitHeight()},
                                       {"widgetsHeight", widget.sizeHint().height()},
                                       {"referenceTitle", reference->property("title").toString()},
                                       {"widgetsTitle", widget.title()}});
            original.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](QString name, bool ok)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", ok}});
            failures += !ok;
            qInfo() << name << ok;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.show();
        {
            auto *item = new EUI::EListItem(&owner);
            QPointer<EUI::EListItem> safe(item);
            item->setActionsFactory(
                [&](const QVariant &, int, QWidget *) -> QWidget *
                {
                    delete safe.data();
                    return nullptr;
                });
            check("factory-deletes-owner", !safe);
        }
        {
            EUI::EListItem item(&owner);
            QPointer<QWidget> stale;
            item.setActionsFactory(
                [&](const QVariant &, int, QWidget *parent)
                {
                    item.setActionsFactory(
                        [](const QVariant &, int, QWidget *parent)
                        {
                            auto *w = new QWidget(parent);
                            w->setObjectName("latest");
                            return w;
                        });
                    stale = new QWidget(parent);
                    return stale.data();
                });
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("factory-replaced", !stale && item.findChild<QWidget *>("latest"));
        }
        {
            auto *item = new EUI::EListItem(&owner);
            QPointer<EUI::EListItem> safe(item);
            ListItemFilter filter;
            item->setActionsFactory(
                [](const QVariant &, int, QWidget *parent)
                {
                    auto *w = new QWidget(parent);
                    w->setObjectName("action");
                    w->setFixedSize(40, 24);
                    return w;
                });
            auto *content = item->findChild<QWidget *>("action");
            content->installEventFilter(&filter);
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::DynamicPropertyChange)
                    delete safe.data();
            };
            item->setItemData(QVariantMap{{"title", "Changed"}});
            check("context-deletes-owner", !safe);
        }
        {
            auto *item = new EUI::EListItem(&owner);
            QPointer<EUI::EListItem> safe(item);
            auto *avatar = item->findChild<EUI::EAvatar *>();
            QObject::connect(avatar, &EUI::EAvatar::contentChanged, &owner, [&] { delete safe.data(); });
            item->setAvatarText("New");
            check("avatar-deletes-owner", !safe);
        }
        {
            auto *item = new EUI::EListItem(&owner);
            QPointer<EUI::EListItem> safe(item);
            ListItemFilter filter;
            item->setActionsFactory(
                [](const QVariant &, int, QWidget *parent)
                {
                    auto *w = new QWidget(parent);
                    w->setObjectName("action");
                    w->setFixedSize(40, 24);
                    return w;
                });
            item->show();
            auto *content = item->findChild<QWidget *>("action");
            content->installEventFilter(&filter);
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::Hide && safe)
                    safe->deleteLater();
            };
            item->setActionsFactory({});
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("old-content-hide-defers-owner-deletion", !safe);
        }
        {
            auto *item = new EUI::EListItem(&owner);
            QPointer<EUI::EListItem> safe(item);
            ListItemFilter filter;
            item->show();
            auto *action = new QWidget;
            action->setFixedSize(40, 24);
            action->installEventFilter(&filter);
            filter.callback = [&](QObject *, QEvent *event)
            {
                if (event->type() == QEvent::Show && safe)
                    safe->deleteLater();
            };
            item->addAction(action);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            check("action-show-defers-owner-deletion", !safe);
        }
    }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
