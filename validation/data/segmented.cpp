#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EContainer.h"
#include "ESegmented.h"
#include "style/ETheme.h"

class SegmentContent : public QWidget
{
public:
    explicit SegmentContent(QSize size, QWidget *parent = nullptr, QColor fill = QColor("#90b0d0"));

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QSize m_size;
    QColor m_fill;
};
SegmentContent::SegmentContent(QSize size, QWidget *parent, QColor fill) : QWidget(parent), m_size(size), m_fill(fill)
{
    // Match Qt Quick's occlusion of the pixels covered by a solid Rectangle.
    setAttribute(Qt::WA_OpaquePaintEvent, fill.alpha() == 255);
}
QSize SegmentContent::sizeHint() const
{
    return m_size;
}
void SegmentContent::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), m_fill);
}
static QImage captureReference(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt 5 grabToImage renders the software scene at DPR 1 even on a scaled display.
    QQuickRenderControl rendering;
    QQuickWindow window(&rendering);
    auto *item = view.rootObject();
    window.resize(item->size().toSize());
    item->setParentItem(window.contentItem());
    rendering.initialize(nullptr);
    const auto image = rendering.grab();
    item->setParentItem(view.contentItem());
    rendering.invalidate();
    return image;
#else
    auto capture = view.contentItem()->grabToImage();
    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
    if (capture->image().isNull() && !ready.wait(1000))
        qFatal("Capture timed out");
    return capture->image();
#endif
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: segmented_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool enabled : {true, false})
            for (const QString &variant : {QString("default"),       QString("small"),
                                           QString("large"),         QString("block"),
                                           QString("block-odd"),     QString("block-narrow"),
                                           QString("vertical"),      QString("vertical-block"),
                                           QString("one"),           QString("empty"),
                                           QString("null"),          QString("bool"),
                                           QString("numeric"),       QString("props"),
                                           QString("label-null"),    QString("missing-value"),
                                           QString("rich"),          QString("newline"),
                                           QString("long"),          QString("last"),
                                           QString("outside"),       QString("disabled-first"),
                                           QString("all-disabled"),  QString("option-slot"),
                                           QString("slot-tall"),     QString("slot-selected"),
                                           QString("select"),        QString("select-repeat"),
                                           QString("key"),           QString("wrap"),
                                           QString("select-strict"), QString("model-replace"),
                                           QString("slot-small"),    QString("slot-large"),
                                           QString("slot-clear"),    QString("large-height"),
                                           QString("click"),         QString("select-disabled"),
                                           QString("set-value"),     QString("value-strict"),
                                           QString("slot-alpha"),    QString("block-four")})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(enabled).arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QVariantList model{"Daily", "Weekly", "Monthly"};
                QVariantMap props;
                if (variant == "block-four")
                    model = {"Day", "Week", "Month", "Year"};
                if (variant == "one")
                    model = {"Daily"};
                if (variant == "empty")
                    model.clear();
                if (variant == "null")
                    model = {QVariant(), "Weekly", "Monthly"};
                if (variant == "bool" || variant == "select-strict")
                    model = {false, true, 0};
                if (variant == "numeric" || variant == "value-strict")
                    model = {0, 1, 2};
                if (variant == "props")
                {
                    model = {QVariantMap{{"text", "Daily"}, {"id", 1}},
                             QVariantMap{{"text", "Weekly"}, {"id", 2}, {"off", true}},
                             QVariantMap{{"text", "Monthly"}, {"id", 3}}};
                    props = {{"label", "text"}, {"value", "id"}, {"disabled", "off"}};
                }
                if (variant == "label-null")
                    model = {QVariantMap{{"label", QVariant()}, {"value", 1}}, "Weekly"};
                if (variant == "missing-value")
                    model = {QVariantMap{}, "Weekly"};
                if (variant == "rich")
                    model = {"<b>Daily</b>", "Weekly", "Monthly"};
                if (variant == "newline")
                    model = {"First\nSecond", "Weekly", "Monthly"};
                if (variant == "long")
                    model = {QString::fromUtf8("Long option 中文内容"), "Weekly", "Monthly"};
                if (variant == "disabled-first" || variant == "all-disabled" || variant == "select-disabled")
                    model = {QVariantMap{{"label", "Daily"}, {"value", 0}, {"disabled", true}},
                             QVariantMap{{"label", "Weekly"}, {"value", 1}, {"disabled", variant == "all-disabled"}},
                             QVariantMap{{"label", "Monthly"}, {"value", 2}, {"disabled", variant == "all-disabled"}}};
                const bool vertical  = variant.startsWith("vertical");
                const bool block     = variant.startsWith("block") || variant == "vertical-block";
                const bool slot      = variant == "option-slot" || variant.startsWith("slot-");
                const int width      = variant == "block-odd"    ? 121
                                       : variant == "block-four"  ? 360
                                       : variant == "block-narrow" ? 61
                                                                    : 300;
                const int size       = variant == "small" || variant == "slot-small"   ? 0
                                       : variant == "large" || variant == "slot-large" ? 2
                                                                                       : 1;
                const int slotHeight = variant == "slot-tall" ? 60 : 16;
                const bool alphaSlot = variant == "slot-alpha";
                const int index      = variant == "last" || variant == "wrap" ? 2 : variant == "outside" ? 6 : 0;
                QString properties   = QString("size:%1;block:%2;direction:'%3';currentIndex:%4;")
                                         .arg(size)
                                         .arg(block ? "true" : "false", vertical ? "vertical" : "horizontal")
                                         .arg(index);
                if (block)
                    properties += QString("width:%1;").arg(width);
                if (variant == "large-height")
                    properties += "height:80;";
                if (slot)
                    properties += QString("optionDelegate:Component{Rectangle{implicitWidth:40;implicitHeight:%1;color:"
                                          "parent.selected?'%2':'%3'}}")
                                      .arg(slotHeight)
                                      .arg(alphaSlot ? "#806080c0" : "#6080c0", alphaSlot ? "#8090b0d0" : "#90b0d0");
                const auto encoded = QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact);
                const auto encodedProps =
                    QJsonDocument(QJsonObject::fromVariantMap(props)).toJson(QJsonDocument::Compact);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import QtQuick 2.15;import EUI "
                                          "1.0;Rectangle{width:620;height:240;color:ETheme.dark?'#141414':'#ffffff';"
                                          "Component.onCompleted:ETheme.setDark(%1);ESegmented{objectName:'reference';"
                                          "x:40;y:40;enabled:%2;model:%3;props:(%4);%5}}")
                                      .arg(dark ? "true" : "false",
                                           enabled ? "true" : "false",
                                           QString::fromUtf8(encoded),
                                           QString::fromUtf8(encodedProps),
                                           properties)
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(620, 240);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(620, 240);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                EUI::ESegmented widget(&owner);
                widget.setEnabled(enabled);
                widget.setSize(EUI::ESize(size));
                widget.setProps(props);
                widget.setModel(model);
                widget.setDirection(vertical ? Qt::Vertical : Qt::Horizontal);
                widget.setBlock(block);
                if (variant != "disabled-first" && variant != "all-disabled" && variant != "empty" &&
                    variant != "select-disabled")
                    widget.setCurrentIndex(index);
                if (variant == "outside")
                    reference->setProperty("currentIndex", index);
                if (slot)
                    widget.setOptionFactory(
                        [slotHeight, alphaSlot](const QVariant &, bool selected, QWidget *parent)
                        {
                            QColor fill(selected ? "#6080c0" : "#90b0d0");
                            if (alphaSlot)
                                fill.setAlpha(128);
                            return new SegmentContent(QSize(40, slotHeight), parent, fill);
                        });
                // The Quick background covers the last partial column of a naturally sized control.
                widget.setGeometry(40, 40, qCeil(reference->width()), qRound(reference->height()));
                owner.show();
                widget.show();
                QTest::qWait(30);
                QSignalSpy originalSelected(reference, SIGNAL(selected(QVariant, int))),
                    actualSelected(&widget, &EUI::ESegmented::selected);
                const auto invoke = [&](const char *method, QVariant argument)
                {
                    QVariant result;
                    if (!QMetaObject::invokeMethod(
                            reference, method, Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, argument)))
                        qFatal("Invocation failed");
                    return result.toBool();
                };
                bool originalResult = true, actualResult = true;
                if (variant == "select" || variant == "select-repeat" || variant == "slot-selected")
                {
                    originalResult = invoke("select", 1);
                    actualResult   = widget.select(1);
                    if (variant == "select-repeat")
                    {
                        originalResult = invoke("select", 1);
                        actualResult   = widget.select(1);
                    }
                }
                if (variant == "key" || variant == "wrap")
                {
                    reference->forceActiveFocus();
                    QTest::keyClick(&view, Qt::Key_Right);
                    QTest::keyClick(&widget, Qt::Key_Right);
                }
                if (variant == "select-strict")
                {
                    originalResult = invoke("selectValue", 0);
                    actualResult   = widget.selectValue(0);
                }
                if (variant == "model-replace")
                {
                    QQmlExpression expression(qmlContext(reference), reference, "model=['New','Items']");
                    expression.evaluate();
                    widget.setModel({"New", "Items"});
                }
                if (variant == "slot-clear")
                {
                    reference->setProperty("optionDelegate",
                                           QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                    widget.setOptionFactory({});
                }
                if (variant == "select-disabled")
                {
                    originalResult = invoke("select", 0);
                    actualResult   = widget.select(0);
                }
                if (variant == "set-value" || variant == "value-strict")
                {
                    const QString value = variant == "set-value" ? "Monthly" : "1";
                    reference->setProperty("value", value);
                    widget.setValue(value);
                }
                if (variant == "click")
                {
                    std::function<QQuickItem *(QQuickItem *)> find = [&](QQuickItem *node) -> QQuickItem *
                    {
                        if (node->property("text") == "Weekly" && node->metaObject()->indexOfProperty("pressed") >= 0)
                            return node;
                        for (auto *child : node->childItems())
                            if (auto *found = find(child))
                                return found;
                        return nullptr;
                    };
                    auto *target = find(reference);
                    if (!target)
                        qFatal("No option");
                    QTest::mouseClick(&view,
                                      Qt::LeftButton,
                                      {},
                                      target->mapToScene(QPointF(target->width() / 2, target->height() / 2)).toPoint());
                    for (auto *button : widget.findChildren<EUI::EButton *>())
                        if (button->text() == "Weekly")
                            QTest::mouseClick(button, Qt::LeftButton);
                }
                QTest::qWait(30);
                if (qEnvironmentVariableIsSet("EUI_SEGMENT_ISOLATE"))
                {
                    const QString target                      = qEnvironmentVariable("EUI_SEGMENT_ISOLATE");
                    std::function<void(QQuickItem *)> isolate = [&](QQuickItem *node)
                    {
                        if (node->property("text").isValid() && node->metaObject()->indexOfProperty("pressed") >= 0 &&
                            node->property("text").toString() != target)
                            node->setProperty("text", QString());
                        for (auto *child : node->childItems())
                            isolate(child);
                    };
                    isolate(reference);
                    for (auto *button : widget.findChildren<EUI::EButton *>())
                        if (button->text() != target)
                            button->setText("");
                }
                widget.resize(qCeil(reference->width()), qRound(reference->height()));
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                const auto original = captureReference(view).convertToFormat(QImage::Format_ARGB32);
                if (original.isNull() || original.size() != actual.size())
                    qFatal("Segmented capture size mismatch: reference %dx%d, native %dx%d",
                           original.width(),
                           original.height(),
                           actual.width(),
                           actual.height());
                int different = 0, maximum = 0;
                for (int y = 0; y < original.height(); ++y)
                    for (int x = 0; x < original.width(); ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool geometry = widget.sizeHint().height() == qRound(reference->implicitHeight()) &&
                                      (block || widget.sizeHint().width() == qCeil(reference->implicitWidth()));
                const bool matched = !different && geometry &&
                                     reference->property("currentIndex").toInt() == widget.currentIndex() &&
                                     originalSelected.size() == actualSelected.size() && originalResult == actualResult;
                failures += !matched;
                QJsonArray originalLabels;
                std::function<void(QQuickItem *)> collect = [&](QQuickItem *node)
                {
                    if (node->property("text").isValid())
                    {
                        const auto point = node->mapToScene(QPointF());
                        originalLabels.append(QJsonObject{{"text", node->property("text").toString()},
                                                          {"x", point.x()},
                                                          {"width", node->width()},
                                                          {"visible", node->isVisible()}});
                    }
                    for (auto *child : node->childItems())
                        collect(child);
                };
                collect(reference);
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"dpr", view.devicePixelRatio()},
                                           {"width", original.width()},
                                           {"height", original.height()},
                                           {"differentPixels", different},
                                           {"maxDelta", maximum},
                                           {"geometry", geometry},
                                           {"referenceIndex", reference->property("currentIndex").toInt()},
                                           {"widgetsIndex", widget.currentIndex()},
                                           {"referenceSignals", originalSelected.size()},
                                           {"widgetsSignals", actualSelected.size()}});
                auto sample                 = samples.last().toObject();
                sample["referenceLabels"]   = originalLabels;
                samples[samples.size() - 1] = sample;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Segmented guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        auto *widget = new EUI::ESegmented(&owner);
        widget->setOptions({"A", "B", "C"});
        QPointer<EUI::ESegmented> guard(widget);
        QObject::connect(widget, &EUI::ESegmented::changed, &owner, [&] { delete guard.data(); });
        widget->select(1);
        check("changed-deletes-owner", !guard);
        widget = new EUI::ESegmented(&owner);
        guard  = widget;
        widget->setOptions({"A", "B", "C"});
        QObject::connect(widget, &EUI::ESegmented::selected, &owner, [&] { delete guard.data(); });
        widget->select(1);
        check("selected-deletes-owner", !guard);
        widget = new EUI::ESegmented(&owner);
        guard  = widget;
        widget->setOptions({"A", "B", "C"});
        widget->setOptionFactory(
            [&](const QVariant &, bool, QWidget *) -> QWidget *
            {
                delete guard.data();
                return nullptr;
            });
        check("factory-deletes-owner", !guard);
        widget = new EUI::ESegmented(&owner);
        widget->setOptions({"A", "B", "C"});
        bool replaced = false;
        widget->setOptionFactory(
            [&](const QVariant &, bool, QWidget *parent) -> QWidget *
            {
                if (!replaced)
                {
                    replaced = true;
                    widget->setOptions({"Latest", "Items"});
                }
                return new SegmentContent(QSize(40, 16), parent);
            });
        check("factory-replaces-model", widget->currentValue() == "Latest");
        SegmentContent *content = nullptr;
        for (auto *child : widget->findChildren<QWidget *>())
            if ((content = dynamic_cast<SegmentContent *>(child)))
                break;
        delete content;
        widget->sizeHint();
        widget->resize(200, 40);
        check("external-content-destruction", widget->currentValue() == "Latest");
        widget->setOptionFactory([&](const QVariant &, bool, QWidget *) -> QWidget * { return &owner; });
        check("factory-ancestor-rejected", !owner.parentWidget() && widget->parentWidget() == &owner);
        bool changed = false;
        QPointer<QWidget> discarded;
        widget->setOptionFactory(
            [&](const QVariant &, bool, QWidget *parent) -> QWidget *
            {
                if (!changed)
                {
                    changed = true;
                    widget->setOptions({"Final"});
                    discarded = new SegmentContent(QSize(30, 16));
                    return discarded;
                }
                return new SegmentContent(QSize(30, 16), parent);
            });
        check("cancelled-factory-result-destroyed", !discarded && widget->currentValue() == "Final");
        widget->setOptionFactory({});
        widget->setOptions({"A", "B"});
        QPointer<QWidget> option;
        for (auto *button : widget->findChildren<EUI::EButton *>())
            if (button->text() == "A" && !button->isHidden())
            {
                option = button;
                break;
            }
        delete option.data();
        widget->resize(240, 40);
        widget->sizeHint();
        widget->select(1);
        check("external-option-destruction", widget->currentValue() == "B");
        delete widget;
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Segmented: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
