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
#include <QFontMetrics>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EInput.h"
#include "EFormItem.h"
#include "style/ETheme.h"

QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Software renderer is unavailable");
    QImage image(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(view.devicePixelRatio());
    image.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&image);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return image;
#else
    return view.grabWindow();
#endif
}
int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("form_appearance imports output [variant]");
    EUI::ETheme::instance()->apply();
    if (!QFontMetrics(app.font()).inFont(QChar('F')))
        qFatal("Form font is unavailable");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString variant :
             {"default",     "required",         "asterisk-right", "asterisk-hidden", "left",
              "right",       "label-width",      "help",           "error",           "success",
              "warning",     "message-hidden",   "inline-message", "long-message",    "small",
              "large",       "empty-label",      "suffix",         "no-field",        "natural-field",
              "size-change", "size-change-fixed"})
        {
            if (argc > 3 && variant != QString::fromLocal8Bit(argv[3]))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const QString position =
                variant == "left" || variant == "right" || (variant == "label-width" || variant == "size-change-fixed")
                    ? (variant == "right" ? "right" : "left")
                    : "top";
            const bool required =
                variant.startsWith("asterisk") || variant == "required" || variant.startsWith("size-change");
            const bool hasField = variant != "no-field";
            const int size      = variant == "small" ? 0 : variant == "large" ? 2 : 1;
            const QString label = variant == "empty-label" ? QString() : QString("Field");
            const QString message =
                variant == "long-message"
                    ? QString("This is a long validation message with wrapping at the configured form item width.")
                : variant == "help" || variant == "inline-message" || variant == "message-hidden" ? QString("Help text")
                                                                                                  : QString();
            const QString state = variant == "error"     ? "error:'Invalid';"
                                  : variant == "success" ? "validationState:1;validationMessage:'Success';"
                                  : variant == "warning" ? "validationState:2;validationMessage:'Warning';"
                                                         : "";
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick "
                        "2.15\nRectangle{width:400;height:224;color:ETheme.dark?'#141414':'white';"
                        "Component.onCompleted:ETheme.setDark(%1);EFormItem{objectName:'formItem';x:20;y:20;width:280;"
                        "label:'%2';labelPosition:'%3';size:%4;required:%5;helpText:'%6';%7%8%9%10%11%12}}")
                    .arg(dark ? "true" : "false", label, position)
                    .arg(size)
                    .arg(required ? "true" : "false")
                    .arg(message,
                         state,
                         variant == "label-width" || variant == "size-change-fixed" ? "labelWidth:90;" : "",
                         variant == "asterisk-right"    ? "requiredAsteriskPosition:'right';"
                         : variant == "asterisk-hidden" ? "hideRequiredAsterisk:true;"
                                                        : "",
                         variant == "message-hidden"   ? "showMessage:false;"
                         : variant == "inline-message" ? "inlineMessage:true;"
                                                       : "",
                         variant == "suffix" ? "labelSuffix:':';" : "",
                         hasField
                             ? (variant == "natural-field" ? "EInput{objectName:'input';text:'EUI'}"
                                                           : "EInput{objectName:'input';width:parent.width;text:'EUI'}")
                             : "")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference      = root->findChild<QQuickItem *>("formItem");
            auto *referenceField = root->findChild<QQuickItem *>("input");
            view.setContent(QUrl(), &component, root);
            view.resize(400, 224);
            view.show();
            view.resize(400, 224);
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(400, 224);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            EUI::EFormItem item(&owner);
            QScopedPointer<EUI::EInput> field;
            if (hasField)
            {
                field.reset(new EUI::EInput(&item));
                field->setText("EUI");
                item.setField("value", label, field.data());
                if (variant == "natural-field")
                    field->setFixedWidth(field->sizeHint().width());
            }
            else
            {
                auto *temporary = new EUI::EInput(&item);
                item.setField("value", label, temporary);
                delete temporary;
            }
            item.setSize(EUI::ESize(size));
            item.setLabelPosition(position);
            item.setRequired(required);
            item.setHelpText(message);
            item.setRequiredAsteriskPosition(variant == "asterisk-right" ? "right" : "left");
            item.setHideRequiredAsterisk(variant == "asterisk-hidden");
            item.setShowMessage(variant != "message-hidden");
            item.setInlineMessage(variant == "inline-message");
            if (variant == "label-width" || variant == "size-change-fixed")
                item.setLabelWidth(90);
            if (variant == "suffix")
                item.setLabelSuffix(":");
            if (variant == "error")
                item.setError("Invalid");
            if (variant == "success" || variant == "warning")
            {
                item.setValidationRules(
                    {{{},
                      {},
                      [variant](const QVariant &, std::function<void(const QVariant &)> done)
                      {
                          done(QVariantMap{{"valid", true},
                                           {"state", variant == "success" ? 1 : 2},
                                           {"message", variant == "success" ? "Success" : "Warning"}});
                      }}});
                item.validate();
            }
            item.setGeometry(
                20, 20, 280, (item.hasHeightForWidth() ? item.heightForWidth(280) : item.sizeHint().height()));
            owner.show();
            QTest::qWait(40);
            if (variant.startsWith("size-change"))
            {
                reference->setProperty("size", 0);
                item.setSize(EUI::ESize::Small);
                QTest::qWait(20);
            }
            item.setGeometry(
                20, 20, 280, (item.hasHeightForWidth() ? item.heightForWidth(280) : item.sizeHint().height()));
            item.layout()->activate();
            const auto expected = capture(view);
            const auto actual   = owner.grab().toImage();
            if (expected.size() != actual.size() || expected.isNull())
                qFatal("Form capture size mismatch");
            int difference = 0, largest = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                    const int delta = qMax(
                        qAbs(a.alpha() - b.alpha()),
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                    difference += delta > 1;
                    largest = qMax(largest, delta);
                }
            const bool geometry = qRound(reference->height()) == item.height() &&
                                  (!field || QRect(qRound(referenceField->mapToItem(reference, QPointF()).x()),
                                                   qRound(referenceField->mapToItem(reference, QPointF()).y()),
                                                   qRound(referenceField->width()),
                                                   qRound(referenceField->height())) == field->geometry());
            const bool matched = difference == 0 && geometry;
            failures += !matched;
            const auto name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            samples.append(QJsonObject{
                {"case", name},
                {"matched", matched},
                {"difference", difference},
                {"largestDelta", largest},
                {"geometry", geometry},
                {"referenceHeight", reference->height()},
                {"widgetsHeight", item.height()},
                {"referenceCursor", referenceField ? referenceField->property("cursorPosition").toInt() : -1},
                {"widgetsCursor", field ? field->cursorPosition() : -1},
                {"referenceInputWidth", referenceField ? referenceField->width() : 0},
                {"widgetsInputWidth", field ? field->width() : 0},
                {"referenceFont",
                 referenceField ? referenceField->property("font").value<QFont>().toString() : QString()},
                {"widgetsFont", field ? field->font().toString() : QString()},
                {"referenceCursorX", referenceField ? referenceField->property("cursorRectangle").toRectF().x() : 0},
                {"widgetsCursorX", field ? field->inputMethodQuery(Qt::ImCursorRectangle).toRectF().x() : 0}});
            expected.save(output.filePath(name + "-reference.png"));
            actual.save(output.filePath(name + "-widgets.png"));
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write form appearance report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
