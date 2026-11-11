#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EInputGroup.h"
#include "style/ETheme.h"

#ifdef EUI_INPUT_GROUP_LAYOUT_PROPOSAL
#include "../../../build/input-group-layout-proposal.h"
using InputGroupUnderTest = InputGroupProposal;
#else
using InputGroupUnderTest = EUI::EInputGroup;
#endif
#ifdef EUI_INPUT_GROUP_GRAPHICS_PROPOSAL
#include "../../../build/input-group-graphics-proposal.h"
#endif

class Block : public QWidget
{
public:
    explicit Block(const QSize &hint) : m_hint(hint) {}

    QSize sizeHint() const override { return m_hint; }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
    void setHint(const QSize &hint)
    {
        m_hint = hint;
        updateGeometry();
    }

private:
    QSize m_hint;
};

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto value = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return value;
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen")
        qFatal("input_group_behavior imports output [filter]; offscreen required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    QStringList variants{"default",
                         "natural",
                         "wide",
                         "narrow",
                         "zero-width",
                         "zero-height",
                         "tall",
                         "single",
                         "empty",
                         "hidden",
                         "fill-first",
                         "fill-all",
                         "fill-height",
                         "minimum",
                         "maximum",
                         "minimum-overflow",
                         "maximum-underflow",
                         "preferred",
                         "explicit-fallback",
                         "rtl",
                         "align-top",
                         "align-bottom",
                         "align-center",
                         "align-right-wide",
                         "align-hcenter-wide",
                         "rtl-wide",
                         "spacing-overlap",
                         "spacing-zero",
                         "spacing-negative",
                         "spacing-fractional",
                         "spacing-negative-fractional",
                         "dynamic-spacing",
                         "dynamic-hint",
                         "dynamic-hide",
                         "dynamic-show",
                         "dynamic-delete",
                         "dynamic-insert",
                         "dynamic-resize",
                         "dynamic-constraints",
                         "dynamic-fill",
                         "dynamic-rtl"};
    for (int width : {0, 1, 33, 70, 100, 155, 167, 223, 400})
        for (const QString &fill : {QString("fixed"), QString("fill")})
            for (const QString &gap : {QString("normal"), QString("half"), QString("negative")})
                variants.append(QString("%1-grid-%2-%3").arg(fill, gap).arg(width));
    for (const auto &variant : variants)
    {
        if (argc > 3 && !variant.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        const bool gridVariant = variant.contains("-grid-");
        const bool fillWidth   = variant.startsWith("fill-grid-");
        const qreal spacing    = gridVariant                                ? variant.contains("-half-")       ? 2.5
                                                                              : variant.contains("-negative-") ? -2.5
                                                                                                               : 8
                                 : variant == "spacing-overlap"             ? -100
                                 : variant == "spacing-zero"                ? 0
                                 : variant == "spacing-negative"            ? -5
                                 : variant == "spacing-fractional"          ? 2.5
                                 : variant == "spacing-negative-fractional" ? -2.5
                                                                            : 8;
        const int width        = gridVariant               ? variant.section('-', -1).toInt()
                                 : variant == "zero-width" ? 0
                                 : variant == "narrow" || variant == "minimum-overflow"                             ? 70
                                 : variant.endsWith("-wide") || variant == "wide" || variant == "maximum-underflow" ? 400
                                                                                                                    : -1;
        const int height = variant == "zero-height" ? 0 : variant == "tall" || variant == "fill-height" ? 100 : -1;
        QString children;
        const int count = variant == "empty" ? 0 : variant == "single" ? 1 : 3;
        const QList<QSize> hints{QSize(40, 20), QSize(60, 32), QSize(50, 44)};
        for (int index = 0; index < count; ++index)
        {
            QString properties;
            if (variant == "hidden" && index == 1 || variant == "dynamic-show" && index == 1)
                properties += "visible:false;";
            if (fillWidth || variant == "fill-all" || variant == "maximum" || variant == "maximum-underflow" ||
                variant == "fill-first" && index == 0)
                properties += "Layout.fillWidth:true;";
            if (variant == "fill-height")
                properties += "Layout.fillHeight:true;";
            if (variant == "minimum" || variant == "minimum-overflow")
                properties += QString("Layout.minimumWidth:%1;").arg(30 + index * 10);
            if (variant == "maximum" || variant == "maximum-underflow")
                properties += QString("Layout.maximumWidth:%1;").arg(60 + index * 10);
            if (variant == "preferred" && index == 1)
                properties += "Layout.preferredWidth:85;Layout.preferredHeight:36;";
            if (variant == "explicit-fallback" && index == 1)
                properties += "implicitWidth:0;implicitHeight:0;width:85;height:36;";
            else
                properties +=
                    QString("implicitWidth:%1;implicitHeight:%2;").arg(hints[index].width()).arg(hints[index].height());
            if (variant == "align-top")
                properties += "Layout.alignment:Qt.AlignTop;";
            if (variant == "align-bottom")
                properties += "Layout.alignment:Qt.AlignBottom;";
            if (variant == "align-center")
                properties += "Layout.alignment:Qt.AlignVCenter;";
            if (variant == "align-right-wide")
                properties += "Layout.alignment:Qt.AlignRight|Qt.AlignVCenter;";
            if (variant == "align-hcenter-wide")
                properties += "Layout.alignment:Qt.AlignHCenter|Qt.AlignVCenter;";
            children += QString("Rectangle{objectName:'block%1';color:'red';%2}").arg(index).arg(properties);
        }
        const QString initialWidth  = width >= 0 ? QString::number(width) : "implicitWidth";
        const QString initialHeight = height >= 0 ? QString::number(height) : "implicitHeight";
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            QString("import EUI 1.0\nimport QtQuick 2.15\nimport QtQuick.Layouts 1.15\n"
                    "Item{width:500;height:300;EInputGroup{objectName:'group';spacing:%1;width:%2;height:%3;%4}}")
                .arg(QString::number(spacing, 'g', 16), initialWidth, initialHeight, children)
                .toUtf8(),
            QUrl());
        auto *scene = component.create();
        if (!scene)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, scene);
        view.resize(500, 300);
        view.show();
        auto *group        = scene->findChild<QQuickItem *>("group");
        auto *sourceLayout = group->childItems().first();
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(500, 300);
        InputGroupUnderTest native(&owner);
        native.contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
        native.setSpacing(spacing);
        QList<Block *> blocks;
        for (int index = 0; index < count; ++index)
        {
            auto *block = new Block(hints[index]);
            block->setObjectName(QString("block%1").arg(index));
            const bool fill = fillWidth || variant == "fill-all" || variant == "maximum" ||
                              variant == "maximum-underflow" || variant == "fill-first" && index == 0;
            block->setSizePolicy(fill ? QSizePolicy::Expanding : QSizePolicy::Fixed,
                                 variant == "fill-height" ? QSizePolicy::Expanding : QSizePolicy::Fixed);
            if (variant == "minimum" || variant == "minimum-overflow")
                block->setMinimumWidth(30 + index * 10);
            if (variant == "maximum" || variant == "maximum-underflow")
                block->setMaximumWidth(60 + index * 10);
            if (variant == "preferred" && index == 1 || variant == "explicit-fallback" && index == 1)
                block->setHint(QSize(85, 36));
            const auto alignment = variant == "align-top"            ? Qt::AlignTop
                                   : variant == "align-bottom"       ? Qt::AlignBottom
                                   : variant == "align-center"       ? Qt::AlignVCenter
                                   : variant == "align-right-wide"   ? Qt::AlignRight | Qt::AlignVCenter
                                   : variant == "align-hcenter-wide" ? Qt::AlignHCenter | Qt::AlignVCenter
                                                                     : Qt::Alignment();
            native.addWidget(block, fill ? 1 : 0);
            if (alignment)
                native.contentLayout()->setAlignment(block, alignment);
            if (variant == "hidden" && index == 1 || variant == "dynamic-show" && index == 1)
                block->hide();
            blocks.append(block);
        }
        native.resize(width >= 0 ? width : native.sizeHint().width(),
                      height >= 0 ? height : native.sizeHint().height());
        if (variant == "rtl" || variant == "rtl-wide")
        {
            sourceLayout->setProperty("layoutDirection", Qt::RightToLeft);
            native.setLayoutDirection(Qt::RightToLeft);
        }
        owner.show();
        native.show();
        QTest::qWait(30);
        if (variant == "dynamic-spacing")
        {
            group->setProperty("spacing", 3.5);
            native.setSpacing(3.5);
        }
        if (variant == "dynamic-hint")
        {
            evaluate(group->findChild<QQuickItem *>("block1"), "implicitWidth=90;implicitHeight=28");
            blocks[1]->setHint(QSize(90, 28));
        }
        if (variant == "dynamic-hide" || variant == "dynamic-show")
        {
            auto *item = group->findChild<QQuickItem *>("block1");
            item->setVisible(variant == "dynamic-show");
            blocks[1]->setVisible(variant == "dynamic-show");
        }
        if (variant == "dynamic-delete")
        {
            delete group->findChild<QQuickItem *>("block1");
            delete blocks.takeAt(1);
        }
        if (variant == "dynamic-insert")
        {
            evaluate(sourceLayout,
                     "Qt.createQmlObject('import QtQuick "
                     "2.15;Rectangle{objectName:\"block3\";implicitWidth:30;implicitHeight:26}',this)");
            auto *block = new Block(QSize(30, 26));
            block->setObjectName("block3");
            block->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            native.addWidget(block);
            block->show();
            blocks.append(block);
        }
        if (variant == "dynamic-resize")
        {
            group->setWidth(333);
            group->setHeight(97);
            native.resize(333, 97);
        }
        if (variant == "dynamic-constraints")
        {
            evaluate(group->findChild<QQuickItem *>("block1"), "Layout.minimumWidth=80;Layout.maximumWidth=95");
            blocks[1]->setMinimumWidth(80);
            blocks[1]->setMaximumWidth(95);
        }
        if (variant == "dynamic-fill")
        {
            evaluate(group->findChild<QQuickItem *>("block1"), "Layout.fillWidth=true");
            blocks[1]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            native.contentLayout()->setStretch(1, 1);
            group->setWidth(300);
            native.resize(300, native.height());
        }
        if (variant == "dynamic-rtl")
        {
            sourceLayout->setProperty("layoutDirection", Qt::RightToLeft);
            native.setLayoutDirection(Qt::RightToLeft);
        }
        if (width < 0 && variant != "dynamic-resize" && variant != "dynamic-fill")
            native.resize(native.sizeHint().width(), native.height());
        if (height < 0 && variant != "dynamic-resize")
            native.resize(native.width(), native.sizeHint().height());
        native.contentLayout()->invalidate();
        native.contentLayout()->activate();
        view.requestUpdate();
        QTest::qWait(40);
        sourceLayout->polish();
        QCoreApplication::processEvents();
        auto nativeHint = native.sizeHint();
#ifdef EUI_INPUT_GROUP_GRAPHICS_PROPOSAL
        native.contentLayout()->setEnabled(false);
        nativeHint = graphicsGroupProposal(native, group->property("spacing").toReal());
        native.resize(width < 0 && variant != "dynamic-resize" && variant != "dynamic-fill" ? nativeHint.width()
                                                                                            : native.width(),
                      height < 0 && variant != "dynamic-resize" ? nativeHint.height() : native.height());
        nativeHint = graphicsGroupProposal(native, group->property("spacing").toReal());
#endif
        QJsonArray geometry;
        bool passed = qAbs(group->implicitWidth() - nativeHint.width()) < .000001 &&
                      qAbs(group->implicitHeight() - nativeHint.height()) < .000001;
        for (auto *block : blocks)
        {
            auto *item = group->findChild<QQuickItem *>(block->objectName());
            if (!item)
                qFatal("Missing source child");
            const bool visible = item->isVisible() && !block->isHidden();
            const bool equal =
                item->isVisible() == !block->isHidden() &&
                (!visible ||
                 (qAbs(item->x() - block->x()) < .000001 && qAbs(item->y() - block->y()) < .000001 &&
                  qAbs(item->width() - block->width()) < .000001 && qAbs(item->height() - block->height()) < .000001));
            passed &= equal;
            geometry.append(QJsonObject{{"child", block->objectName()},
                                        {"matched", equal},
                                        {"visible", visible},
                                        {"referenceX", item->x()},
                                        {"referenceY", item->y()},
                                        {"referenceWidth", item->width()},
                                        {"referenceHeight", item->height()},
                                        {"widgetsX", block->x()},
                                        {"widgetsY", block->y()},
                                        {"widgetsWidth", block->width()},
                                        {"widgetsHeight", block->height()}});
        }
        const bool spacingProperty = native.metaObject()->indexOfProperty("spacing") >= 0;
        qreal nativeSpacing = spacingProperty ? native.property("spacing").toReal() : native.contentLayout()->spacing();
#ifdef EUI_INPUT_GROUP_GRAPHICS_PROPOSAL
        nativeSpacing = group->property("spacing").toReal();
#endif
        passed &= qAbs(group->property("spacing").toReal() - nativeSpacing) < .000001;
        failures += !passed;
        samples.append(QJsonObject{{"case", variant},
                                   {"passed", passed},
                                   {"statePassed", passed},
                                   {"referenceImplicitWidth", group->implicitWidth()},
                                   {"referenceImplicitHeight", group->implicitHeight()},
                                   {"widgetsHintWidth", nativeHint.width()},
                                   {"widgetsHintHeight", nativeHint.height()},
                                   {"referenceWidth", group->width()},
                                   {"referenceHeight", group->height()},
                                   {"widgetsWidth", native.width()},
                                   {"widgetsHeight", native.height()},
                                   {"referenceSpacing", group->property("spacing").toReal()},
                                   {"widgetsSpacing", nativeSpacing},
                                   {"spacingProperty", spacingProperty},
                                   {"children", geometry}});
    }
    const bool spacingMeta = InputGroupUnderTest::staticMetaObject.indexOfProperty("spacing") >= 0;
    failures += !spacingMeta;
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"samples", samples},
                                           {"spacingMeta", spacingMeta},
                                           {"total", samples.size() + 1},
                                           {"failures", failures}})
                     .toJson());
    return failures ? 1 : 0;
}
