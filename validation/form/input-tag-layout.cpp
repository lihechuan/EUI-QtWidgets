#include <QDir>
#include <QFile>
#include <QTest>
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

#include "ETag.h"
#include "EInputTag.h"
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
        qFatal("input_tag_layout imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
            for (int width : {150, 320})
                for (const QString &variant : {QString("empty"),
                                               QString("slots"),
                                               QString("custom"),
                                               QString("collapse-one"),
                                               QString("collapse-two"),
                                               QString("wrap")})
                {
                    const auto name =
                        QString("%1-%2-%3-%4").arg(dark ? "dark" : "light").arg(size).arg(width).arg(variant);
                    QString props = QString("size:%1;value:['One','Two','Three'];").arg(size);
                    if (variant == "empty")
                        props = QString("size:%1;value:[];placeholderText:'Add a tag';").arg(size);
                    if (variant.startsWith("collapse"))
                        props +=
                            QString("collapseTags:true;maxCollapseTags:%1;").arg(variant == "collapse-one" ? 1 : 2);
                    if (variant == "slots")
                        props += "prefixComponent:Component{ETag{text:'Before'}} suffixComponent:Component{ETag{text:'"
                                 "After'}} ";
                    if (variant == "custom")
                        props += "tagDelegate:Component{ETag{text:parent.tag;size:2;effect:'dark'}} ";
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:380;height:220;"
                                              "color:ETheme.dark?'#141414':'#ffffff';"
                                              "Component.onCompleted:{ETheme.setDark(%1);ELocale.language='en'}"
                                              "EInputTag{objectName:'reference';x:20;y:20;width:%2;%3}}")
                                          .arg(dark ? "true" : "false")
                                          .arg(width)
                                          .arg(props)
                                          .toUtf8(),
                                      QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(380, 220);
                    view.show();
                    auto *reference = root->findChild<QQuickItem *>("reference");
                    QWidget owner;
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.setAutoFillBackground(true);
                    auto palette = owner.palette();
                    palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                    owner.setPalette(palette);
                    owner.resize(380, 220);
                    EUI::EInputTag tags(&owner);
                    tags.setSize(EUI::ESize(size));
                    tags.setValues(variant == "empty" ? QStringList{} : QStringList{"One", "Two", "Three"});
                    if (variant == "empty")
                        tags.setPlaceholderText("Add a tag");
                    if (variant.startsWith("collapse"))
                        tags.setCollapseTags(true, variant == "collapse-one" ? 1 : 2);
                    if (variant == "slots")
                    {
                        auto *prefix = new EUI::ETag;
                        prefix->setText("Before");
                        auto *suffix = new EUI::ETag;
                        suffix->setText("After");
                        tags.setPrefixWidget(prefix);
                        tags.setSuffixWidget(suffix);
                    }
                    if (variant == "custom")
                        tags.setTagDelegate(
                            [](const QString &value, int, QWidget *parent) -> QWidget *
                            {
                                auto *tag = new EUI::ETag(parent);
                                tag->setText(value);
                                tag->setSize(EUI::ESize::Large);
                                tag->setEffect("dark");
                                return tag;
                            });
                    tags.setGeometry(20, 20, width, tags.heightForWidth(width));
                    owner.show();
                    tags.show();
                    QTest::qWait(30);
                    if (view.size() != QSize(380, 220))
                    {
                        view.resize(380, 220);
                        QTest::qWait(30);
                    }
                    const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
                    auto grab =
                        view.contentItem()->grabToImage(QSize(qRound(380 * captureScale), qRound(220 * captureScale)));
                    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                    if (grab->image().isNull() && !ready.wait(1000))
                        qFatal("Tag capture failed");
                    const auto original = grab->image().convertToFormat(QImage::Format_ARGB32);
                    const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    if (actual.size() != original.size())
                        qFatal("Tag capture size mismatch");
                    const qreal scale        = owner.devicePixelRatioF();
                    const qreal border       = qRound(scale) / scale;
                    const int top            = qRound((tags.y() + border) * scale);
                    const int bottom         = qRound((tags.y() + tags.height() - border) * scale) - 1;
                    const auto isApprovedGap = [&](int x, int y, const QColor &a, const QColor &b)
                    {
                        return QT_VERSION >= QT_VERSION_CHECK(6, 0, 0) && scale != qRound(scale) &&
                               (y == top || y == bottom) && x >= qRound((tags.x() + 4) * scale) &&
                               x < qRound((tags.x() + tags.width() - 4) * scale) &&
                               a.rgba() == EUI::EControlStyle::tokens().surface.rgba() &&
                               b.rgba() == palette.color(QPalette::Window).rgba();
                    };
                    int difference        = 0;
                    int approvedGapPixels = 0;
                    for (int y = 0; y < actual.height(); ++y)
                        for (int x = 0; x < actual.width(); ++x)
                        {
                            const auto a = actual.pixelColor(x, y);
                            const auto b = original.pixelColor(x, y);
                            if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                     qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                            {
                                ++difference;
                                approvedGapPixels += isApprovedGap(x, y, a, b);
                            }
                        }
                    const bool heightMatched = tags.height() == qRound(reference->height());
                    const bool matched       = difference == approvedGapPixels && heightMatched;
                    failures += !matched;
                    actual.save(output.filePath(name + "-widgets.png"));
                    original.save(output.filePath(name + "-reference.png"));
                    samples.append(QJsonObject{{"case", name},
                                               {"matched", matched},
                                               {"difference", difference},
                                               {"approvedGapPixels", approvedGapPixels},
                                               {"originalMatched", !difference && heightMatched},
                                               {"widgetsHeight", tags.height()},
                                               {"referenceHeight", reference->height()}});
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write tag layout report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
