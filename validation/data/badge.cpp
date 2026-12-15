#include <QDir>
#include <QFile>
#include <QTest>
#include <QEvent>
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

#include "EBadge.h"
#include "EContainer.h"
#include "style/ETheme.h"
#include "EConfigProvider.h"

class BadgeSlot : public QWidget
{
public:
    BadgeSlot(QSize size, QColor color);
    void setSize(QSize size);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QSize m_size;
    QColor m_color;
};
BadgeSlot::BadgeSlot(QSize size, QColor color) : m_size(size), m_color(color)
{
}
void BadgeSlot::setSize(QSize size)
{
    m_size = size;
    updateGeometry();
}
QSize BadgeSlot::sizeHint() const
{
    return m_size;
}
void BadgeSlot::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), m_color);
}

class DestroyBadge : public QObject
{
public:
    explicit DestroyBadge(EUI::EBadge *owner);

protected:
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    QPointer<EUI::EBadge> m_owner;
};
DestroyBadge::DestroyBadge(EUI::EBadge *owner) : m_owner(owner)
{
}
bool DestroyBadge::eventFilter(QObject *, QEvent *event)
{
    if (m_owner && event->type() == QEvent::DynamicPropertyChange &&
        static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "value")
    {
        const auto owner = m_owner;
        m_owner          = nullptr;
        delete owner.data();
        return true;
    }
    return false;
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: badge_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool enabled : {true, false})
            for (const QString &variant : {QString("default"),
                                           QString("dot"),
                                           QString("zero"),
                                           QString("show-zero"),
                                           QString("overflow"),
                                           QString("string"),
                                           QString("empty"),
                                           QString("hidden"),
                                           QString("offset"),
                                           QString("fraction"),
                                           QString("custom"),
                                           QString("custom-tall"),
                                           QString("custom-wide"),
                                           QString("custom-zero"),
                                           QString("custom-dot"),
                                           QString("custom-color"),
                                           QString("content-resize"),
                                           QString("badge-resize"),
                                           QString("custom-fraction"),
                                           QString("custom-overflow"),
                                           QString("bool-false"),
                                           QString("bool-true"),
                                           QString("null"),
                                           QString("negative"),
                                           QString("decimal"),
                                           QString("numeric-string"),
                                           QString("string-zero"),
                                           QString("maximum-zero"),
                                           QString("maximum-negative"),
                                           QString("localized-overflow")})
            {
                const QString name =
                    QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(enabled ? "enabled" : "disabled", variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const bool custom =
                    (variant.startsWith("custom") && variant != "custom-color") || variant == "badge-resize";
                const bool dot        = variant == "dot" || variant == "custom-dot";
                const bool showZero   = variant == "show-zero";
                const QVariant value  = variant == "zero" || showZero                              ? QVariant(0)
                                        : variant == "overflow" || variant == "localized-overflow" ? QVariant(123)
                                        : variant == "empty"                                       ? QVariant("")
                                        : variant == "bool-false"                                  ? QVariant(false)
                                        : variant == "bool-true"                                   ? QVariant(true)
                                        : variant == "null"                                        ? QVariant()
                                        : variant == "negative"                                    ? QVariant(-2)
                                        : variant == "decimal"                                     ? QVariant(8.5)
                                        : variant == "numeric-string"                              ? QVariant("123")
                                        : variant == "string-zero"                                 ? QVariant("0")
                                        : variant == "string" ? QVariant(QString::fromUtf8("新"))
                                                              : QVariant(8);
                const int customWidth = variant == "custom-wide" ? 80 : 22, customHeight = variant == "custom-tall" ? 40
                                                                                           : variant == "custom-zero"
                                                                                               ? 0
                                                                                               : 12;
                const QPointF offset = variant == "offset"                                     ? QPointF(-9, 7)
                                       : variant == "fraction" || variant == "custom-fraction" ? QPointF(2.5, -3.5)
                                                                                               : QPointF();
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                const QString encodedValue =
                    QString::fromUtf8(
                        QJsonDocument(QJsonArray{QJsonValue::fromVariant(value)}).toJson(QJsonDocument::Compact))
                        .mid(1)
                        .chopped(1);
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:320;height:180;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);EBadge{objectName:'reference';x:80;y:60;enabled:%2;value:%"
                            "3;isDot:%4;showZero:%5;hidden:%6;offset:Qt.point(%7,%8);max:%11;%9%10 "
                            "Rectangle{objectName:'mainContent';width:70;height:36;color:'#d0a050'}}}")
                        .arg(dark ? "true" : "false",
                             enabled ? "true" : "false",
                             encodedValue,
                             dot ? "true" : "false",
                             showZero ? "true" : "false",
                             variant == "hidden" ? "true" : "false")
                        .arg(offset.x())
                        .arg(offset.y())
                        .arg(custom ? QString("badgeDelegate:Component{Rectangle{objectName:'customContent';width:%1;"
                                              "height:%2;color:'#6080c0'}}")
                                          .arg(customWidth)
                                          .arg(customHeight)
                                    : "",
                             variant == "custom-color" ? "color:'#805080c0';" : "")
                        .arg(variant == "maximum-zero"       ? 0
                             : variant == "maximum-negative" ? -10
                                                             : 99)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(320, 180);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(320, 180);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                QWidget *parent                = &owner;
                EUI::EConfigProvider *provider = nullptr;
                QQuickItem *referenceProvider  = nullptr;
                if (variant == "localized-overflow")
                {
                    provider = new EUI::EConfigProvider(&owner);
                    delete provider->contentLayout();
                    provider->setGeometry(owner.rect());
                    provider->setLocale(
                        QVariantMap{{"name", "en_US"}, {"texts", QVariantMap{{"BadgeOverflow", "over %1"}}}});
                    parent = provider;
                    QQmlComponent providerComponent(view.engine());
                    providerComponent.setData("import EUI "
                                              "1.0;EConfigProvider{width:320;height:180;locale:({name:'en_US',texts:{"
                                              "BadgeOverflow:'over %1'}})}",
                                              QUrl());
                    referenceProvider = qobject_cast<QQuickItem *>(providerComponent.create());
                    if (!referenceProvider)
                        qFatal("%s", qPrintable(providerComponent.errorString()));
                    referenceProvider->setParent(root);
                    referenceProvider->setParentItem(view.contentItem());
                    reference->setParentItem(referenceProvider);
                }
                if (variant == "custom-overflow")
                {
                    auto *panel = new EUI::EContainer(&owner);
                    delete panel->contentLayout();
                    panel->setGeometry(60, 60, 90, 60);
                    parent               = panel;
                    auto *referencePanel = new QQuickItem(view.contentItem());
                    referencePanel->setPosition(QPointF(60, 60));
                    referencePanel->setSize(QSizeF(90, 60));
                    reference->setParentItem(referencePanel);
                    reference->setPosition(QPointF(20, 0));
                }
                EUI::EBadge widget(parent);
                widget.setEnabled(enabled);
                widget.setValue(value);
                widget.setDot(dot);
                widget.setMaximum(variant == "maximum-zero" ? 0 : variant == "maximum-negative" ? -10 : 99);
                widget.setShowZero(showZero);
                widget.setBadgeHidden(variant == "hidden");
                widget.setOffset(offset);
                auto *content = new BadgeSlot(QSize(70, 36), QColor("#d0a050"));
                widget.setContent(content);
                BadgeSlot *badgeContent = nullptr;
                if (custom)
                {
                    badgeContent = new BadgeSlot(QSize(customWidth, customHeight), QColor("#6080c0"));
                    widget.setBadgeWidget(badgeContent);
                }
                if (variant == "custom-color")
                    widget.setColor(QColor("#805080c0"));
                widget.resize(widget.sizeHint());
                widget.move(variant == "custom-overflow" ? QPoint(20, 0) : QPoint(80, 60));
                owner.show();
                QTest::qWait(60);
                if (provider)
                {
                    const QVariantMap locale{{"name", "en_US"}, {"texts", QVariantMap{{"BadgeOverflow", "limit %1"}}}};
                    provider->setLocale(locale);
                    referenceProvider->setProperty("locale", locale);
                }
                if (variant == "content-resize")
                {
                    content->setSize(QSize(90, 45));
                    widget.adjustSize();
                    root->findChild<QQuickItem *>("mainContent")->setSize(QSizeF(90, 45));
                }
                if (variant == "badge-resize")
                {
                    badgeContent->setSize(QSize(34, 31));
                    root->findChild<QQuickItem *>("customContent")->setSize(QSizeF(34, 31));
                }
                QTest::qWait(30);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timed out");
                const QImage original = capture->image().convertToFormat(QImage::Format_ARGB32),
                             actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                QImage rendered(owner.size(), QImage::Format_ARGB32_Premultiplied);
                owner.render(&rendered);
                const bool renderMatches = rendered.convertToFormat(QImage::Format_ARGB32) == actual;
                int different = 0, maximum = 0;
                for (int y = 0; y < 180; ++y)
                    for (int x = 0; x < 320; ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool geometry =
                    widget.sizeHint() == QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
                const bool matched = !different && geometry && renderMatches &&
                                     widget.badgeVisible() == reference->property("badgeVisible").toBool() &&
                                     widget.displayValue() == reference->property("displayValue").toString();
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"geometry", geometry},
                                           {"renderMatches", renderMatches},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"referenceValue", reference->property("displayValue").toString()},
                                           {"widgetsValue", widget.displayValue()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                view.hide();
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Badge guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(320, 180);
        owner.show();
        EUI::EBadge widget(&owner);
        widget.setValue(8);
        widget.resize(70, 36);
        widget.show();
        auto *first = new BadgeSlot(QSize(70, 36), Qt::green);
        widget.setContent(first);
        auto *nested = new BadgeSlot(QSize(70, 36), Qt::blue);
        QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setContent(nested); });
        QPointer<QWidget> candidate(new BadgeSlot(QSize(70, 36), Qt::red));
        widget.setContent(candidate);
        check("content-reentrant-replacement", !candidate && nested->isVisibleTo(&widget));
        if (!failures)
        {
            auto *child = new BadgeSlot(QSize(50, 20), Qt::yellow);
            child->setParent(nested);
            widget.setContent(child);
            check("nested-content-is-preserved", child->isVisibleTo(&widget));
            widget.setBadgeWidget(child);
            check("content-alias-is-rejected", child->parentWidget() == &widget);
            widget.setContent(&widget);
            widget.setBadgeWidget(&owner);
            check("self-and-ancestor-are-rejected", widget.parentWidget() == &owner && !owner.parentWidget());
            delete child;
            app.processEvents();
            widget.setValue(9);
            widget.resize(80, 40);
            check("external-destruction-is-safe", widget.sizeHint() == QSize(0, 0));
            first = new BadgeSlot(QSize(22, 12), Qt::green);
            widget.setBadgeWidget(first);
            auto *replacement = new BadgeSlot(QSize(30, 15), Qt::blue);
            QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setBadgeWidget(replacement); });
            QPointer<QWidget> replaced(new BadgeSlot(QSize(10, 10), Qt::red));
            widget.setBadgeWidget(replaced);
            check("badge-reentrant-replacement", !replaced && replacement->isVisible());
            auto *doomed = new EUI::EBadge(&owner);
            QPointer<EUI::EBadge> guard(doomed);
            first = new BadgeSlot(QSize(20, 20), Qt::green);
            doomed->setContent(first);
            QObject::connect(first, &QObject::destroyed, &owner, [&] { delete guard.data(); });
            QPointer<QWidget> doomedContent(new BadgeSlot(QSize(30, 30), Qt::blue));
            doomed->setContent(doomedContent);
            check("owner-destroyed-during-replacement", !guard && !doomedContent);
            {
                doomed = new EUI::EBadge(&owner);
                guard  = doomed;
                doomed->setValue(8);
                doomed->resize(80, 40);
                doomed->show();
                auto *slot = new BadgeSlot(QSize(34, 31), Qt::blue);
                DestroyBadge filter(doomed);
                slot->installEventFilter(&filter);
                doomed->setBadgeWidget(slot);
                check("owner-destroyed-on-value-update", !guard);
                delete guard.data();
            }
            {
                doomed = new EUI::EBadge(&owner);
                guard  = doomed;
                doomed->setValue(8);
                auto *slot = new BadgeSlot(QSize(34, 31), Qt::blue);
                doomed->setBadgeWidget(slot);
                slot->setProperty("value", QVariant());
                DestroyBadge filter(doomed);
                slot->installEventFilter(&filter);
                QEvent request(QEvent::LayoutRequest);
                QApplication::sendEvent(slot->parentWidget(), &request);
                check("owner-destroyed-during-layout-update", !guard);
                delete guard.data();
            }
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Badge: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
