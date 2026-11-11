#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickItemGrabResult>

#include "EContainer.h"
#include "style/ETheme.h"
#include "EDescriptions.h"

class DescriptionContent : public QWidget
{
public:
    explicit DescriptionContent(QSize size, QWidget *parent = nullptr);
    void setSize(QSize size);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QSize m_size;
};
DescriptionContent::DescriptionContent(QSize size, QWidget *parent) : QWidget(parent), m_size(size)
{
}
QSize DescriptionContent::sizeHint() const
{
    return m_size;
}
void DescriptionContent::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#6080c0"));
}
void DescriptionContent::setSize(QSize size)
{
    m_size = size;
    updateGeometry();
}
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: descriptions_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "theme")
    {
        const bool matched = QApplication::font().pixelSize() == 13;
        samples.append(QJsonObject{{"case", "native-theme-default-font"},
                                   {"matched", matched},
                                   {"pixelSize", QApplication::font().pixelSize()}});
        failures += !matched;
    }
    for (bool dark : {false, true})
        for (bool enabled : {true, false})
            for (const QString &variant : {QString("default"),        QString("no-border"),
                                           QString("vertical"),       QString("small"),
                                           QString("large"),          QString("one-column"),
                                           QString("two-columns"),    QString("narrow"),
                                           QString("odd-width"),      QString("span"),
                                           QString("rowspan"),        QString("widths"),
                                           QString("weights"),        QString("align"),
                                           QString("long-value"),     QString("long-label"),
                                           QString("rich"),           QString("newline"),
                                           QString("title"),          QString("extra"),
                                           QString("title-extra"),    QString("title-slot"),
                                           QString("extra-slot"),     QString("label-slot"),
                                           QString("value-slot"),     QString("empty"),
                                           QString("large-height"),   QString("font"),
                                           QString("title-remove"),   QString("extra-remove"),
                                           QString("heading-resize"), QString("model-replace"),
                                           QString("columns-change"), QString("direction-change"),
                                           QString("border-change"),  QString("invalid-entries"),
                                           QString("label-widths"),   QString("label-slot-long"),
                                           QString("value-slot-long")})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(enabled).arg(variant);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QVariantList model{QVariantMap{{"label", "Name"}, {"value", "John"}},
                                   QVariantMap{{"label", "Location"}, {"value", "Shanghai"}},
                                   QVariantMap{{"label", "Role"}, {"value", "Editor"}},
                                   QVariantMap{{"label", "Status"}, {"value", "Active"}},
                                   QVariantMap{{"label", "Age"}, {"value", 32}}};
                const auto field = [&](int index, const QString &key, const QVariant &value)
                {
                    auto entry   = model[index].toMap();
                    entry[key]   = value;
                    model[index] = entry;
                };
                if (variant == "span")
                    field(0, "span", 2);
                if (variant == "rowspan")
                {
                    field(0, "rowspan", 2);
                    field(3, "span", 2);
                }
                if (variant == "widths")
                    field(0, "width", 180);
                if (variant == "weights")
                {
                    field(1, "minWidth", 2);
                    field(2, "minWidth", 3);
                }
                if (variant == "align")
                {
                    field(0, "align", "center");
                    field(1, "align", "right");
                    field(2, "labelAlign", "right");
                }
                if (variant == "long-value")
                    field(1, "value", QString::fromUtf8("Long value 中文内容 over several lines, with more text"));
                if (variant == "long-label")
                    field(1, "label", QString::fromUtf8("Long label 中文内容 over several lines"));
                if (variant == "rich")
                {
                    field(0, "label", "<b>Name</b>");
                    field(0, "value", "<i>John</i>");
                }
                if (variant == "newline")
                    field(1, "value", "First\nSecond");
                if (variant == "empty")
                    model.clear();
                if (variant == "invalid-entries")
                    model = {QVariant(),
                             QVariantMap{{"label", false}, {"value", false}},
                             QVariantMap{{"label", 0}, {"value", 0}}};
                if (variant == "label-widths")
                {
                    field(0, "labelWidth", 50);
                    field(1, "labelWidth", 0);
                    field(2, "labelWidth", 500);
                }
                if (variant == "label-slot-long")
                    field(0, "label", "A very long hidden label with multiple words");
                if (variant == "value-slot-long")
                    field(0, "value", "A very long hidden value with multiple words");
                const int width     = variant == "narrow" ? 241 : variant == "odd-width" ? 421 : 600;
                const int columns   = variant == "one-column" ? 1 : variant == "two-columns" ? 2 : 3;
                const int size      = variant == "small" ? 0 : variant == "large" ? 2 : 1;
                const QString title = variant == "title" || variant == "title-extra" ? "User info" : "";
                const QString extra = variant == "extra" || variant == "title-extra" ? "Edit" : "";
                QString properties =
                    QString("width:%1;columns:%2;size:%3;border:%4;direction:'%5';title:'%6';extra:'%7';")
                        .arg(width)
                        .arg(columns)
                        .arg(size)
                        .arg(variant == "no-border" ? "false" : "true",
                             variant == "vertical" ? "vertical" : "horizontal",
                             title,
                             extra);
                if (variant == "large-height")
                    properties += "height:250;";
                if (variant == "font")
                    properties += "font.pixelSize:18;";
                if (variant == "title-remove" || variant == "heading-resize")
                    properties += "titleDelegate:Component{Rectangle{objectName:'headingContent';width:70;height:30;"
                                  "color:'#6080c0'}}";
                if (variant == "extra-remove")
                    properties += "extraDelegate:Component{Rectangle{width:70;height:30;color:'#6080c0'}}";
                if (variant == "label-slot-long" || variant == "value-slot-long")
                    properties += QString("%1Delegate:Component{Rectangle{width:70;height:30;color:'#6080c0'}}")
                                      .arg(variant.section('-', 0, 0));
                if (variant.endsWith("-slot"))
                    properties += QString("%1Delegate:Component{Rectangle{implicitWidth:70;implicitHeight:30;width:70;"
                                          "height:30;color:'#6080c0'}}")
                                      .arg(variant.section('-', 0, 0));
                const auto encoded = QJsonDocument(QJsonArray::fromVariantList(model)).toJson(QJsonDocument::Compact);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:700;height:450;"
                            "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                            "EDescriptions{objectName:'reference';x:40;y:30;enabled:%2;model:%3;%4}}")
                        .arg(
                            dark ? "true" : "false", enabled ? "true" : "false", QString::fromUtf8(encoded), properties)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(700, 450);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(700, 450);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                EUI::EDescriptions widget(&owner);
                widget.setEnabled(enabled);
                widget.resize(width, 250);
                widget.setColumns(columns);
                widget.setSize(EUI::ESize(size));
                widget.setBordered(variant != "no-border");
                widget.setDirection(variant == "vertical" ? "vertical" : "horizontal");
                widget.setTitle(title);
                widget.setExtra(extra);
                if (variant == "font")
                {
                    auto font = widget.font();
                    font.setPixelSize(18);
                    widget.setFont(font);
                }
                DescriptionContent *headingContent = nullptr;
                if (variant == "title-remove" || variant == "heading-resize")
                {
                    headingContent = new DescriptionContent(QSize(70, 30));
                    widget.setTitleWidget(headingContent);
                }
                if (variant == "extra-remove")
                    widget.setExtraWidget(new DescriptionContent(QSize(70, 30)));
                if (variant == "title-slot")
                    widget.setTitleWidget(new DescriptionContent(QSize(70, 30)));
                if (variant == "extra-slot")
                    widget.setExtraWidget(new DescriptionContent(QSize(70, 30)));
                if (variant.startsWith("label-slot"))
                    widget.setLabelFactory([](const QVariantMap &, QWidget *parent)
                                           { return new DescriptionContent(QSize(70, 30), parent); });
                if (variant.startsWith("value-slot"))
                    widget.setValueFactory([](const QVariantMap &, QWidget *parent)
                                           { return new DescriptionContent(QSize(70, 30), parent); });
                widget.setModel(model);
                widget.setGeometry(40, 30, width, qRound(reference->height()));
                owner.show();
                widget.show();
                QTest::qWait(60);
                if (variant == "title-remove" || variant == "extra-remove")
                {
                    reference->setProperty(variant == "title-remove" ? "titleDelegate" : "extraDelegate",
                                           QVariant::fromValue(static_cast<QQmlComponent *>(nullptr)));
                    if (variant == "title-remove")
                        widget.setTitleWidget(nullptr);
                    else
                        widget.setExtraWidget(nullptr);
                }
                if (variant == "heading-resize")
                {
                    std::function<void(QQuickItem *)> resize = [&](QQuickItem *node)
                    {
                        if (node->objectName() == "headingContent")
                            node->setHeight(50);
                        for (auto *child : node->childItems())
                            resize(child);
                    };
                    resize(reference);
                    headingContent->setSize(QSize(70, 50));
                }
                if (variant == "model-replace")
                {
                    QQmlExpression expression(
                        qmlContext(reference), reference, "model=[{label:'Changed',value:'Updated'}]");
                    expression.evaluate();
                    widget.setModel({QVariantMap{{"label", "Changed"}, {"value", "Updated"}}});
                }
                if (variant == "columns-change")
                {
                    reference->setProperty("columns", 2);
                    widget.setColumns(2);
                }
                if (variant == "direction-change")
                {
                    reference->setProperty("direction", "vertical");
                    widget.setDirection("vertical");
                }
                if (variant == "border-change")
                {
                    reference->setProperty("border", false);
                    widget.setBordered(false);
                }
                QTest::qWait(20);
                widget.resize(width, qRound(reference->height()));
                QTest::qWait(20);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timed out");
                const auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different = 0, maximum = 0;
                for (int y = 0; y < 450; ++y)
                    for (int x = 0; x < 700; ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const bool geometry = widget.sizeHint().height() == qRound(reference->implicitHeight());
                const bool matched  = !different && geometry;
                failures += !matched;
                QJsonArray originalCells, actualCells, originalTexts, actualTexts;
                std::function<void(QQuickItem *)> collect = [&](QQuickItem *node)
                {
                    if (node->property("text").isValid())
                        originalTexts.append(
                            QJsonObject{{"text", node->property("text").toString()},
                                        {"width", node->width()},
                                        {"padding", node->property("padding").toDouble()},
                                        {"font", qvariant_cast<QFont>(node->property("font")).toString()}});
                    if (node->objectName().startsWith("descriptionCell_"))
                    {
                        const auto point = node->mapToScene(QPointF());
                        originalCells.append(QJsonObject{{"name", node->objectName()},
                                                         {"x", point.x()},
                                                         {"y", point.y()},
                                                         {"width", node->width()},
                                                         {"height", node->height()}});
                    }
                    for (auto *child : node->childItems())
                        collect(child);
                };
                collect(reference);
                for (auto *child : widget.findChildren<QWidget *>())
                    if (child->objectName().startsWith("descriptionCell_"))
                    {
                        const auto point = child->mapTo(&owner, QPoint());
                        actualCells.append(QJsonObject{{"name", child->objectName()},
                                                       {"x", point.x()},
                                                       {"y", point.y()},
                                                       {"width", child->width()},
                                                       {"height", child->height()}});
                    }
                for (auto *text : widget.findChildren<EUI::EText *>())
                    actualTexts.append(QJsonObject{{"text", text->text()},
                                                   {"width", text->width()},
                                                   {"font", text->font().toString()},
                                                   {"x", text->mapTo(&owner, QPoint()).x()},
                                                   {"parentX", text->parentWidget()->mapTo(&owner, QPoint()).x()},
                                                   {"parentWidth", text->parentWidget()->width()},
                                                   {"heightHint", text->heightForWidth(text->width())}});
                samples.append(
                    QJsonObject{{"case", name},
                                {"matched", matched},
                                {"differentPixels", different},
                                {"maxDelta", maximum},
                                {"referenceHeight", reference->implicitHeight()},
                                {"referenceFont", qvariant_cast<QFont>(reference->property("font")).toString()},
                                {"widgetsFont", widget.font().toString()},
                                {"referenceCells", originalCells},
                                {"widgetsCells", actualCells},
                                {"referenceTexts", originalTexts},
                                {"widgetsTexts", actualTexts},
                                {"widgetsHeight", widget.sizeHint().height()}});
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    if (argc == 4 && QString::fromLocal8Bit(argv[3]) == "guards")
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Descriptions guards %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EDescriptions widget(&owner);
        auto *first = new DescriptionContent(QSize(80, 20));
        widget.setTitleWidget(first);
        auto *replacement = new DescriptionContent(QSize(90, 30));
        QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setTitleWidget(replacement); });
        QPointer<QWidget> candidate(new DescriptionContent(QSize(40, 10)));
        widget.setTitleWidget(candidate);
        check("heading-reentrant-replacement", !candidate && replacement->parentWidget());
        if (!failures)
        {
            auto *nested = new DescriptionContent(QSize(20, 15), replacement);
            widget.setTitleWidget(nested);
            check("nested-heading-preserved", nested->parentWidget());
            widget.setExtraWidget(nested);
            widget.setTitleWidget(&widget);
            widget.setExtraWidget(&owner);
            check("heading-alias-self-ancestor-rejected", nested->parentWidget() != &owner && !owner.parentWidget());
            delete nested;
            app.processEvents();
            widget.setTitle("Restored");
            check("external-heading-destruction", widget.sizeHint().height() > 0);
            auto *doomed = new EUI::EDescriptions(&owner);
            QPointer<EUI::EDescriptions> guard(doomed);
            auto *old = new DescriptionContent(QSize(80, 20));
            doomed->setTitleWidget(old);
            QObject::connect(old, &QObject::destroyed, &owner, [&] { delete guard.data(); });
            doomed->setTitleWidget(new DescriptionContent(QSize(40, 10)));
            check("heading-destruction-deletes-owner", !guard);
            doomed = new EUI::EDescriptions(&owner);
            guard  = doomed;
            doomed->setLabelFactory(
                [&](const QVariantMap &, QWidget *) -> QWidget *
                {
                    delete guard.data();
                    return nullptr;
                });
            doomed->setModel({QVariantMap{{"label", "A"}, {"value", "B"}}});
            check("factory-deletes-owner", !guard);
            widget.setLabelFactory([](const QVariantMap &, QWidget *parent)
                                   { return new DescriptionContent(QSize(30, 20), parent); });
            widget.setModel({QVariantMap{{"label", "A"}, {"value", "B"}}});
            auto *oldCell = widget.findChild<QWidget *>("descriptionCell_0");
            bool replaced = false;
            QObject::connect(oldCell,
                             &QObject::destroyed,
                             &widget,
                             [&]
                             {
                                 if (!replaced)
                                 {
                                     replaced = true;
                                     widget.setModel({QVariantMap{{"label", "C"}, {"value", "D"}}});
                                 }
                             });
            widget.setModel({});
            check("cell-destruction-replaces-model",
                  widget.model().size() == 1 && widget.model().first().toMap().value("label") == "C");
            bool updated = false;
            widget.setLabelFactory(
                [&](const QVariantMap &, QWidget *parent)
                {
                    if (!updated)
                    {
                        updated = true;
                        widget.setModel({QVariantMap{{"label", "Latest"}, {"value", "Value"}}});
                    }
                    return new DescriptionContent(QSize(40, 20), parent);
                });
            check("factory-replaces-model",
                  widget.model().first().toMap().value("label") == "Latest" &&
                      widget.findChild<QWidget *>("descriptionCell_0"));
            widget.setLabelFactory([&](const QVariantMap &, QWidget *) -> QWidget * { return &owner; });
            check("factory-ancestor-rejected", !owner.parentWidget() && widget.parentWidget() == &owner);
            widget.setLabelFactory([](const QVariantMap &, QWidget *) -> QWidget * { return nullptr; });
            check("null-factory-restores-default", widget.findChildren<EUI::EText *>().size() >= 4);
            bool changed = false;
            QPointer<QWidget> discarded;
            widget.setLabelFactory([&](const QVariantMap &, QWidget *parent)->QWidget *
            {
                if (!changed)
                {
                    changed = true;
                    widget.setModel({QVariantMap{{"label","Final"},{"value","Value"}}});
                    discarded = new DescriptionContent(QSize(40,20));
                    return discarded;
                }
                return new DescriptionContent(QSize(40,20), parent);
            });
            check("cancelled-factory-result-destroyed", !discarded);
        }
    }
    if (samples.isEmpty())
        qFatal("No cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Descriptions: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
