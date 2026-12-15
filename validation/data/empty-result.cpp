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
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "ETree.h"
#include "EEmpty.h"
#include "EIcons.h"
#include "ETable.h"
#include "EResult.h"
#include "style/ETheme.h"

class StatusContent : public QWidget
{
public:
    StatusContent(int width, int height, QColor color) : m_color(color)
    {
        setObjectName(color.name());
        setFixedHeight(height);
        setMinimumWidth(width);
        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    }

    QSize sizeHint() const override { return QSize(minimumWidth(), height()); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), m_color);
    }

private:
    QColor m_color;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: empty_result_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const auto check = [&](const QString &name, bool matched)
    {
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
        failures += !matched;
    };
    for (bool empty : {true, false})
    {
        QWidget host;
        host.setAttribute(Qt::WA_DontShowOnScreen);
        auto *control       = empty ? static_cast<QWidget *>(new EUI::EEmpty(&host)) : new EUI::EResult(&host);
        const auto name     = empty ? QStringLiteral("empty") : QStringLiteral("result");
        const QSize initial = control->sizeHint();
        control->resize(initial);
        host.show();
        QApplication::processEvents();
        check(name + "-initial-size", control->sizeHint() == initial);
        host.hide();
        auto *action = new StatusContent(30, 20, Qt::blue);
        if (empty)
            static_cast<EUI::EEmpty *>(control)->addAction(action);
        else
            static_cast<EUI::EResult *>(control)->addAction(action);
        check(name + "-initial-action-spacing", control->sizeHint().height() == initial.height() + 16 + 20);
    }
    const auto emptyVisible = [](QAbstractItemView &view)
    {
        QApplication::processEvents();
        view.grab();
        auto *empty = view.viewport()->findChild<EUI::EEmpty *>();
        return empty && empty->isVisibleTo(&view);
    };
    QVariantList rows;
    for (int i = 0; i < 12; ++i)
        rows.append(QVariantMap{{"id", i + 1}, {"label", QString::number(i + 1)}});
    EUI::ETree tree;
    tree.setAttribute(Qt::WA_DontShowOnScreen);
    tree.show();
    check("tree-empty", tree.sizeHint() == QSize(260, 120) && emptyVisible(tree));
    tree.setNodes(rows);
    check("tree-populated", tree.sizeHint() == QSize(260, 340) && !emptyVisible(tree));
    tree.filter("missing");
    check("tree-no-match", tree.sizeHint() == QSize(260, 120) && emptyVisible(tree));
    tree.filter("");
    check("tree-reset-filter", !emptyVisible(tree));
    tree.hide();
    EUI::ETable table;
    table.setAttribute(Qt::WA_DontShowOnScreen);
    table.show();
    check("table-empty", table.sizeHint() == QSize(560, 166) && emptyVisible(table));
    table.setLoading(true);
    check("table-loading", !emptyVisible(table));
    table.setLoading(false);
    table.setShowHeader(false);
    check("table-no-header", table.sizeHint() == QSize(560, 122) && emptyVisible(table));
    table.setShowHeader(true);
    table.setColumns({"label"});
    table.setRows(rows);
    check("table-populated", table.sizeHint() == QSize(560, 310) && !emptyVisible(table));
    table.setPagination(true);
    check("table-paged", table.sizeHint() == QSize(560, 354));
    table.hide();
    if (qEnvironmentVariableIntValue("EUI_STATUS_LIFECYCLE"))
        for (bool empty : {true, false})
        {
            QWidget *control =
                empty ? static_cast<QWidget *>(new EUI::EEmpty) : static_cast<QWidget *>(new EUI::EResult);
            auto install = [=](QWidget *content)
            {
                if (empty)
                    static_cast<EUI::EEmpty *>(control)->setImageWidget(content);
                else
                    static_cast<EUI::EResult *>(control)->setIconWidget(content);
            };
            auto *first = new StatusContent(40, 40, QColor("#60b080"));
            install(first);
            auto *third = new StatusContent(40, 40, QColor("#6080b0"));
            QObject::connect(first, &QObject::destroyed, control, [=] { install(third); });
            QPointer<QWidget> second = new StatusContent(40, 40, QColor("#b08060"));
            install(second);
            const bool matched = !second && third->parentWidget() == control;
            samples.append(
                QJsonObject{{"case", QString(empty ? "EEmpty-reentrant-replacement" : "EResult-reentrant-replacement")},
                            {"matched", matched}});
            failures += !matched;
            delete control;
        }
    for (const QString &type : {QString("EEmpty"), QString("EResult")})
        for (bool dark : {false, true})
            for (int width : {360, 240, 121})
                for (int mode : {0, 1, 2, 3, 4, 5, 6, 7})
                {
                    const bool empty = type == "EEmpty";
                    if (mode == 7 && !empty)
                        continue;
                    const bool custom     = mode == 2 || mode == 3;
                    const int imageHeight = mode == 3 ? 0 : 37;
                    const int textHeight  = mode == 3 ? 0 : 26;
                    const QString name = QString("%1-%2-%3-%4").arg(type, dark ? "dark" : "light").arg(width).arg(mode);
                    const QString title = mode == 1
                                              ? QStringLiteral("A long title with Chinese 中文内容 and words that wrap")
                                              : "Completed";
                    const QString description =
                        mode == 1 ? QStringLiteral(
                                        "A long description with 中文内容 and enough words to wrap onto several lines")
                                  : "Operation finished";
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    QString properties = empty ? QString("description:'%1';").arg(description)
                                               : QString("title:'%1';subTitle:'%2';").arg(title, description);
                    if (mode == 4)
                        properties += "height:420;";
                    if (custom)
                    {
                        properties += empty ? "imageSize:55;" : "";
                        properties += QString("%1:Component{Rectangle{width:55;height:%2;color:'#60b080'}}\n")
                                          .arg(empty ? "imageDelegate" : "iconDelegate")
                                          .arg(imageHeight);
                        if (!empty)
                            properties += QString("titleDelegate:Component{Rectangle{height:%1;color:'#6080b0'}}\n")
                                              .arg(textHeight);
                        properties += QString("%1:Component{Rectangle{height:%2;color:'#b08060'}}\n")
                                          .arg(empty ? "descriptionDelegate" : "subTitleDelegate")
                                          .arg(textHeight);
                    }
                    if (mode == 7)
                        properties += "imageSize:61;image:'not-a-file';imageDelegate:Component{EIcon{iconSource:EIcons."
                                      "PERSON;iconSize:24;color:'#60b080'}}\n";
                    if (mode == 6)
                    {
                        if (!empty)
                            properties += "titleDelegate:Component{EText{text:'Custom title';color:'#6080b0'}}\n";
                        properties += QString("%1:Component{EText{text:'Custom description';color:'#b08060'}}\n")
                                          .arg(empty ? "descriptionDelegate" : "subTitleDelegate");
                    }
                    if (mode == 5)
                        properties += "Rectangle{width:30;height:20;color:'#60b080'}Rectangle{width:42;height:28;color:"
                                      "'#6080b0'}";
                    component.setData(
                        QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:500;height:760;"
                                "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                                "%2{objectName:'reference';x:40;y:30;width:%3;%4}}")
                            .arg(dark ? "true" : "false", type)
                            .arg(width)
                            .arg(properties)
                            .toUtf8(),
                        QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(500, 760);
                    view.show();
                    auto *reference = root->findChild<QQuickItem *>("reference");
                    QWidget owner;
                    owner.setAttribute(Qt::WA_DontShowOnScreen);
                    owner.resize(500, 760);
                    owner.setAutoFillBackground(true);
                    auto palette = owner.palette();
                    palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                    owner.setPalette(palette);
                    QWidget *widget;
                    if (empty)
                    {
                        auto *control = new EUI::EEmpty(&owner);
                        control->setDescription(description);
                        if (custom)
                        {
                            control->setImageSize(55);
                            control->setImageWidget(new StatusContent(55, 55, QColor("#60b080")));
                            control->setDescriptionWidget(new StatusContent(0, textHeight, QColor("#b08060")));
                        }
                        if (mode == 7)
                        {
                            auto *icon = new EUI::EIcon;
                            icon->setIconSize(24);
                            icon->setIconSource(int(EUI::EIcons::IconType::PERSON));
                            icon->setColor(QColor("#60b080"));
                            control->setImageWidget(icon);
                            control->setImage("not-a-file");
                            control->setImageSize(61);
                        }
                        if (mode == 6)
                        {
                            auto *label = new EUI::EText("Custom description");
                            label->setColor(QColor("#b08060"));
                            control->setDescriptionWidget(label);
                        }
                        if (mode == 5)
                        {
                            control->addAction(new StatusContent(30, 20, QColor("#60b080")));
                            control->addAction(new StatusContent(42, 28, QColor("#6080b0")));
                        }
                        widget = control;
                    }
                    else
                    {
                        auto *control = new EUI::EResult(&owner);
                        control->setTitle(title);
                        control->setSubTitle(description);
                        if (custom)
                        {
                            auto *icon = new StatusContent(55, imageHeight, QColor("#60b080"));
                            icon->setFixedWidth(55);
                            control->setIconWidget(icon);
                            control->setTitleWidget(new StatusContent(0, textHeight, QColor("#6080b0")));
                            control->setSubTitleWidget(new StatusContent(0, textHeight, QColor("#b08060")));
                        }
                        if (mode == 6)
                        {
                            auto *titleLabel = new EUI::EText("Custom title");
                            titleLabel->setColor(QColor("#6080b0"));
                            control->setTitleWidget(titleLabel);
                            auto *descriptionLabel = new EUI::EText("Custom description");
                            descriptionLabel->setColor(QColor("#b08060"));
                            control->setSubTitleWidget(descriptionLabel);
                        }
                        if (mode == 5)
                        {
                            control->addAction(new StatusContent(30, 20, QColor("#60b080")));
                            control->addAction(new StatusContent(42, 28, QColor("#6080b0")));
                        }
                        widget = control;
                    }
                    if (mode == 2)
                    {
                        auto *icon = widget->findChild<QWidget *>("#60b080");
                        if (auto *control = qobject_cast<EUI::EEmpty *>(widget))
                        {
                            control->setImageWidget(control);
                            control->setDescriptionWidget(&owner);
                            control->setDescriptionWidget(icon);
                            control->setImageWidget(icon);
                        }
                        else
                        {
                            auto *resultControl = qobject_cast<EUI::EResult *>(widget);
                            resultControl->setIconWidget(resultControl);
                            resultControl->setTitleWidget(&owner);
                            resultControl->setSubTitleWidget(icon);
                            resultControl->setTitleWidget(widget->findChild<QWidget *>("#b08060"));
                            resultControl->setIconWidget(icon);
                        }
                    }
                    if (mode == 2 && qEnvironmentVariableIntValue("EUI_STATUS_LIFECYCLE"))
                    {
                        qInfo() << name << "destroying and replacing custom slots";
                        const auto children = widget->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
                        for (auto *content : children)
                            if (dynamic_cast<StatusContent *>(content))
                                delete content;
                        if (auto *control = qobject_cast<EUI::EEmpty *>(widget))
                        {
                            control->setImageSize(55);
                            control->setImage("unused");
                            control->setDescription(description);
                            control->setImageWidget(new StatusContent(55, 55, QColor("#60b080")));
                            control->setDescriptionWidget(new StatusContent(0, textHeight, QColor("#b08060")));
                        }
                        else
                        {
                            auto *resultControl = qobject_cast<EUI::EResult *>(widget);
                            resultControl->setStyleType(EUI::EStyle::Success);
                            resultControl->setTitle(title);
                            resultControl->setSubTitle(description);
                            auto *icon = new StatusContent(55, imageHeight, QColor("#60b080"));
                            icon->setFixedWidth(55);
                            resultControl->setIconWidget(icon);
                            resultControl->setTitleWidget(new StatusContent(0, textHeight, QColor("#6080b0")));
                            resultControl->setSubTitleWidget(new StatusContent(0, textHeight, QColor("#b08060")));
                        }
                    }
                    if (mode == 6)
                    {
                        reference->setProperty(empty ? "description" : "subTitle", "Changed description");
                        if (auto *control = qobject_cast<EUI::EEmpty *>(widget))
                            control->setDescription("Changed description");
                        else
                        {
                            reference->setProperty("title", "Changed title");
                            auto *resultControl = qobject_cast<EUI::EResult *>(widget);
                            resultControl->setTitle("Changed title");
                            resultControl->setSubTitle("Changed description");
                        }
                    }
                    widget->setFixedWidth(width);
                    widget->move(40, 30);
                    owner.show();
                    QTest::qWait(20);
                    widget->resize(width,
                                   mode == 4 ? 420
                                             : (widget->hasHeightForWidth() ? widget->heightForWidth(width)
                                                                            : widget->sizeHint().height()));
                    QTest::qWait(50);
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    const int height = qRound(reference->height());
                    const QImage original =
                        capture->image().copy(40, 30, width, height).convertToFormat(QImage::Format_ARGB32);
                    const QImage actual =
                        owner.grab(QRect(40, 30, width, height)).toImage().convertToFormat(QImage::Format_ARGB32);
                    int different = 0;
                    for (int y = 0; y < height; ++y)
                        for (int x = 0; x < width; ++x)
                            different += original.pixel(x, y) != actual.pixel(x, y);
                    const bool descriptionMatches = !empty || static_cast<EUI::EEmpty *>(widget)->description() ==
                                                                  reference->property("description").toString();
                    const int naturalHeight =
                        widget->hasHeightForWidth() ? widget->heightForWidth(width) : widget->sizeHint().height();
                    const bool matched = different == 0 && widget->height() == height && descriptionMatches &&
                                         naturalHeight == qRound(reference->implicitHeight()) &&
                                         widget->sizeHint().width() == qRound(reference->implicitWidth());
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name},
                                               {"differentPixels", different},
                                               {"referenceHeight", height},
                                               {"widgetsHeight", widget->height()},
                                               {"referenceImplicitHeight", reference->implicitHeight()},
                                               {"widgetsNaturalHeight", widget->sizeHint().height()},
                                               {"descriptionMatches", descriptionMatches},
                                               {"matched", matched}});
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                    view.hide();
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Empty/Result: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
