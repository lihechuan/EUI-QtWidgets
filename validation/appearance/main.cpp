#include <QDir>
#include <EUI.h>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QCursor>
#include <QPainter>
#include <QFileInfo>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#endif
    qputenv("QV4_FORCE_INTERPRETER", "1");
#ifdef Q_OS_WIN
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
    QApplication app(argc, argv);
    qInfo("[appearance] QApplication ready");
    if (argc != 3 && argc != 4)
        qFatal("Usage: eui_appearance_parity original-euiplugin.dll output-directory [component]");
    QQuickView view;
    const QFileInfo originalPlugin(QString::fromLocal8Bit(argv[1]));
    if (!originalPlugin.isFile())
        qFatal("Original plugin not found: %s", qPrintable(originalPlugin.absoluteFilePath()));
    const QDir imports(originalPlugin.absolutePath());
    view.engine()->addImportPath(imports.absolutePath());
    view.engine()->addImportPath(imports.absoluteFilePath(".."));
    QQmlComponent marker(view.engine());
    marker.setData("import EUI 1.0\nimport QtQml 2.15\nQtObject {}", QUrl());
    delete marker.create();
    if (marker.isError())
        qFatal("%s", qPrintable(marker.errorString()));
    qInfo("[appearance] Reference engine ready");
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    if (!QFontMetrics(app.font()).inFont(QChar('S')))
        qFatal("The comparison requires a working text font");
    const QString directory = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(directory);
    QJsonArray results;
    int failures = 0;
    for (bool dark : {false, true})
    {
        EUI::ETheme::instance()->setDark(dark);
        for (const QString &name : {QString("EButton"),
                                    QString("ESwitch"),
                                    QString("EBreadcrumb"),
                                    QString("EBacktop"),
                                    QString("ECollapse"),
                                    QString("ETimeline"),
                                    QString("ESegmented"),
                                    QString("ESteps"),
                                    QString("EThemeSwitch"),
                                    QString("ECheckBox"),
                                    QString("ERadio"),
                                    QString("EInput"),
                                    QString("ETag"),
                                    QString("ECheckBoxButton"),
                                    QString("ERadioButton"),
                                    QString("EAvatar"),
                                    QString("ECard"),
                                    QString("EProgress"),
                                    QString("EIcon"),
                                    QString("ESlider"),
                                    QString("EText"),
                                    QString("ELink"),
                                    QString("ETextButton"),
                                    QString("ECopyableText"),
                                    QString("ESelect"),
                                    QString("EInputOtp"),
                                    QString("EInputTag"),
                                    QString("ETextArea"),
                                    QString("EChip"),
                                    QString("EBadge"),
                                    QString("EEmpty"),
                                    QString("EResult"),
                                    QString("ESkeleton"),
                                    QString("EStatistic"),
                                    QString("ECountdown"),
                                    QString("ERate"),
                                    QString("EKnob"),
                                    QString("EDivider"),
                                    QString("ESkeletonItem"),
                                    QString("ERectangle"),
                                    QString("EAdvancedRectangle"),
                                    QString("ECircleProgress"),
                                    QString("ETypography")})
        {
            if (argc == 4 && name != QString::fromLocal8Bit(argv[3]))
                continue;
            QStringList variants = {"default", "small", "large"};
            if (name == "ECollapse")
                variants = QStringList{
                    "default", "closed", "all-open", "accordion", "left", "item-disabled", "wrapped", "empty"};
            else if (name == "ETimeline")
                variants = QStringList{"default",
                                       "reverse",
                                       "end",
                                       "alternate",
                                       "alternate-reverse",
                                       "top",
                                       "hidden-time",
                                       "hollow",
                                       "large",
                                       "custom",
                                       "icon",
                                       "center",
                                       "wrapped",
                                       "empty"};
            else if (name == "EBacktop")
                variants = QStringList{"default"};
            else if (name == "EBreadcrumb")
                variants = QStringList{"default", "one", "clickable", "separator", "icon", "item-disabled", "empty"};
            else if (name == "ESegmented")
                variants = QStringList{"default",
                                       "small",
                                       "large",
                                       "selected",
                                       "vertical",
                                       "block",
                                       "vertical-block",
                                       "item-disabled",
                                       "props",
                                       "empty"};
            else if (name == "ESteps")
                variants = QStringList{"default",
                                       "descriptions",
                                       "vertical",
                                       "center",
                                       "simple",
                                       "success",
                                       "error",
                                       "clickable",
                                       "item-disabled",
                                       "space",
                                       "relative-space",
                                       "complete",
                                       "wrapped",
                                       "empty"};
            else if (name == "EButton")
                variants << "neutral"
                         << "success"
                         << "info"
                         << "warning"
                         << "danger"
                         << "plain"
                         << "text"
                         << "text-bg"
                         << "round"
                         << "circle"
                         << "dashed"
                         << "icon-left"
                         << "icon-right"
                         << "auto-space"
                         << "auto-space-ascii"
                         << "link"
                         << "custom-content";
            else if (name == "ECheckBox" || name == "ERadio")
                variants << "unchecked"
                         << "no-border";
            else if (name == "ESwitch")
                variants << "checked";
            else if (name == "ETag")
                variants << "dark"
                         << "plain"
                         << "round"
                         << "closable"
                         << "checked"
                         << "success"
                         << "danger";
            else if (name == "EInput")
                variants << "empty"
                         << "password";
            else if (name == "ECheckBoxButton" || name == "ERadioButton")
                variants << "checked"
                         << "primary";
            else if (name == "EAvatar")
                variants = QStringList{"default", "square", "text", "icon", "custom"};
            else if (name == "ECard")
                variants = QStringList{"default", "header", "footer", "body"};
            else if (name == "EProgress")
                variants = QStringList{"default", "empty", "full", "success", "text", "inside"};
            else if (name == "EIcon")
                variants = QStringList{"default", "small", "large", "person", "brand"};
            else if (name == "ESlider")
                variants << "zero"
                         << "full"
                         << "vertical";
            else if (name == "ETypography")
                variants = QStringList{"0", "1", "2", "3", "4", "5", "6"};
            else if (name == "EThemeSwitch")
                variants = QStringList{"default"};
            else if (name == "EText")
                variants = QStringList{"default",
                                       "small",
                                       "large",
                                       "primary-text",
                                       "success-text",
                                       "warning-text",
                                       "danger-text",
                                       "info-text",
                                       "heading-font",
                                       "code-font",
                                       "chinese",
                                       "wrap",
                                       "truncated",
                                       "clamp",
                                       "line-height",
                                       "reading-heading-en",
                                       "reading-heading-zh",
                                       "reading-caption",
                                       "reading-body-zh",
                                       "rich"};
            else if (name == "ECopyableText")
                variants = QStringList{"default"};
            else if (name == "ELink")
                variants << "always"
                         << "never"
                         << "hover"
                         << "icon-left"
                         << "primary"
                         << "success"
                         << "warning"
                         << "danger";
            else if (name == "ESelect")
                variants << "empty"
                         << "clearable";
            else if (name == "ETextArea")
                variants << "empty"
                         << "rows"
                         << "multiline"
                         << "word-limit"
                         << "autosize";
            else if (name == "EInputTag")
                variants << "empty"
                         << "no-close"
                         << "clearable"
                         << "collapse"
                         << "wrap";
            else if (name == "EInputOtp")
                variants << "empty"
                         << "masked"
                         << "alpha"
                         << "length-four";
            else if (name == "EChip")
                variants << "plain"
                         << "dark"
                         << "closable"
                         << "checked";
            else if (name == "EBadge")
                variants = QStringList{"default", "overflow", "dot", "string", "zero", "show-zero", "hidden", "offset"};
            else if (name == "ERate")
                variants << "empty"
                         << "half"
                         << "readonly"
                         << "score"
                         << "custom";
            else if (name == "ECircleProgress")
                variants = QStringList{"default",
                                       "empty",
                                       "full",
                                       "text",
                                       "dashboard",
                                       "counterclockwise",
                                       "butt",
                                       "square",
                                       "no-background",
                                       "thick"};
            else if (name == "ERectangle" || name == "EAdvancedRectangle")
                variants = QStringList{"default", "radius", "border"};
            else if (name == "EKnob")
                variants = QStringList{"default", "zero", "full", "suffix", "thick"};
            else if (name == "EDivider")
                variants = QStringList{"default", "text", "left", "right", "vertical", "dashed", "dotted", "double"};
            else if (name == "ESkeletonItem")
                variants = QStringList{"text", "circle", "image", "button", "caption", "h1", "h3"};
            else if (name == "EEmpty")
                variants = QStringList{"default", "small-image", "no-image", "no-description", "long", "action"};
            else if (name == "EResult")
                variants = QStringList{"default", "title", "subtitle", "danger", "warning", "info", "action", "long"};
            else if (name == "ESkeleton")
                variants = QStringList{"default", "zero-rows", "one-row", "two-groups", "loaded"};
            else if (name == "EStatistic")
                variants = QStringList{
                    "default", "title", "precision", "affixes", "negative", "invalid", "formatter", "separators"};
            else if (name == "ECountdown")
                variants = QStringList{"default", "title", "format", "formatter", "affixes"};
            for (const QString &variant : variants)
                for (const QString &state :
                     {QString("normal"), QString("hover"), QString("pressed"), QString("disabled")})
                {
                    if (!qEnvironmentVariableIsEmpty("EUI_APPEARANCE_VARIANT") &&
                        variant != qEnvironmentVariable("EUI_APPEARANCE_VARIANT"))
                        continue;
                    QString properties = "";
                    QVariantList navModel;
                    if (name == "EBacktop")
                        properties = "target: Item { property real contentY:300; property real originY:0; }";
                    if (name == "ECollapse")
                    {
                        navModel = {QVariantMap{{"name", "one"}, {"title", "Details"}, {"content", "Project details"}},
                                    QVariantMap{{"name", "two"}, {"title", "Settings"}, {"content", "Build settings"}}};
                        properties =
                            "model:" +
                            QString::fromUtf8(QJsonDocument::fromVariant(navModel).toJson(QJsonDocument::Compact)) +
                            ";Component.onCompleted: setActiveNames(['one']);";
                        if (variant == "item-disabled")
                        {
                            auto map = navModel[0].toMap();
                            map.insert("disabled", true);
                            navModel[0] = map;
                        }
                        if (variant == "wrapped")
                        {
                            auto map = navModel[0].toMap();
                            map.insert("title", "A long panel heading that is truncated");
                            map.insert("content",
                                       "Long content wraps across multiple lines when the panel width is limited.");
                            navModel[0] = map;
                        }
                        if (variant == "empty")
                            navModel.clear();
                        properties =
                            "model:" +
                            QString::fromUtf8(QJsonDocument::fromVariant(navModel).toJson(QJsonDocument::Compact)) +
                            ";";
                        if (variant != "closed")
                            properties +=
                                "Component.onCompleted: setActiveNames(" +
                                QString(variant == "all-open" || variant == "accordion" ? "['one','two']" : "['one']") +
                                ");";
                        if (variant == "accordion")
                            properties += "accordion:true;";
                        if (variant == "left")
                            properties += "expandIconPosition:'left';";
                        if (variant == "wrapped")
                            properties += "width:200;";
                    }
                    if (name == "ETimeline")
                    {
                        navModel = {QVariantMap{{"content", "Created"}, {"timestamp", "09:00"}},
                                    QVariantMap{{"content", "Configured"}, {"timestamp", "10:30"}},
                                    QVariantMap{{"content", "Completed"}, {"timestamp", "12:00"}}};
                        properties =
                            "model:" +
                            QString::fromUtf8(QJsonDocument::fromVariant(navModel).toJson(QJsonDocument::Compact)) +
                            ";";
                        if (variant == "empty")
                            navModel.clear();
                        for (int i = 0; i < navModel.size(); ++i)
                        {
                            auto map = navModel[i].toMap();
                            if (variant == "top")
                                map.insert("placement", "top");
                            if (variant == "hidden-time")
                                map.insert("hideTimestamp", true);
                            if (variant == "hollow")
                                map.insert("hollow", true);
                            if (variant == "large")
                                map.insert("size", "large");
                            if (variant == "center")
                                map.insert("center", true);
                            if (variant == "custom")
                                map.insert("color", "#a855f7");
                            if (variant == "icon")
                            {
                                map.insert("icon", int(EUI::EIcons::IconType::CHECK));
                                map.insert("size", "large");
                            }
                            if (variant == "wrapped")
                                map.insert("content", "Long timeline content wraps onto multiple lines.");
                            navModel[i] = map;
                        }
                        properties =
                            "model:" +
                            QString::fromUtf8(QJsonDocument::fromVariant(navModel).toJson(QJsonDocument::Compact)) +
                            ";";
                        if (variant == "reverse")
                            properties += "reverse:true;";
                        if (variant == "end" || variant == "alternate" || variant == "alternate-reverse")
                            properties += "mode:'" + variant + "';";
                        if (variant == "wrapped")
                            properties += "width:180;";
                        if (variant == "empty")
                            properties += "height:1;";
                    }
                    if (name == "EBreadcrumb" || name == "ESegmented" || name == "ESteps")
                    {
                        if (name == "EBreadcrumb")
                            navModel = {"Home", "Library", "Details"};
                        if (name == "ESegmented")
                            navModel = {"Daily", "Weekly", "Monthly"};
                        if (name == "ESteps")
                            navModel = {"Start", "Configure", "Finish"};
                        if (variant == "empty")
                            navModel.clear();
                        if (variant == "one")
                            navModel = {"Home"};
                        if (variant == "item-disabled")
                        {
                            QVariantList items;
                            for (int i = 0; i < navModel.size(); ++i)
                            {
                                QVariantMap item{{name == "ESegmented" ? "label"
                                                  : name == "ESteps"   ? "title"
                                                                       : "text",
                                                  navModel[i]}};
                                item.insert("value", i);
                                item.insert("disabled", name == "ESegmented" ? i == 1 : i == 0);
                                items.append(item);
                            }
                            navModel = items;
                        }
                        if (name == "ESteps" &&
                            (variant == "descriptions" || variant == "vertical" || variant == "wrapped"))
                            navModel = {QVariantMap{{"title", "Start"}, {"description", "Create a project"}},
                                        QVariantMap{{"title", "Configure"}, {"description", "Choose settings"}},
                                        QVariantMap{{"title", "Finish"}, {"description", "Ready to use"}}};
                        if (name == "ESegmented" && variant == "props")
                            navModel = {QVariantMap{{"text", "Daily"}, {"id", 1}},
                                        QVariantMap{{"text", "Weekly"}, {"id", 2}, {"off", true}},
                                        QVariantMap{{"text", "Monthly"}, {"id", 3}}};
                        properties =
                            "model:" +
                            QString::fromUtf8(QJsonDocument::fromVariant(navModel).toJson(QJsonDocument::Compact)) +
                            ";";
                        if (name == "EBreadcrumb")
                        {
                            if (variant == "clickable")
                                properties += "clickableLast:true;";
                            if (variant == "separator")
                                properties += "separator:'>';";
                            if (variant == "icon")
                                properties += "separatorIcon:EIcons.CHEVRON_RIGHT;";
                        }
                        if (name == "ESegmented")
                        {
                            if (variant == "selected")
                                properties += "currentIndex:1;";
                            if (variant == "vertical" || variant == "vertical-block")
                                properties += "direction:'vertical';";
                            if (variant == "block" || variant == "vertical-block")
                                properties += "width:300;block:true;";
                            if (variant == "props")
                                properties += "props:({label:'text',value:'id',disabled:'off'});";
                        }
                        if (name == "ESteps")
                        {
                            properties += variant == "complete" ? "Component.onCompleted: active=3;"
                                                                : "Component.onCompleted: active=1;";
                            if (variant == "wrapped")
                                properties += "width:240;";
                            if (variant == "vertical")
                                properties += "direction:EOrientation.Vertical;";
                            if (variant == "center")
                                properties += "alignCenter:true;";
                            if (variant == "simple")
                                properties += "simple:true;";
                            if (variant == "success")
                                properties += "finishStatus:'success';";
                            if (variant == "error")
                                properties += "processStatus:'error';";
                            if (variant == "clickable" || variant == "item-disabled")
                                properties += "clickable:true;";
                            if (variant == "space")
                                properties += "space:120;";
                            if (variant == "relative-space")
                                properties += "space:'25%';";
                        }
                        if (variant == "empty")
                            properties += "width:1;height:1;";
                    }
                    else if (name == "ETextButton" || name == "ELink")
                    {
                        properties = "text:'Save';width:100;";
                        if (name == "ELink" && (variant == "always" || variant == "never" || variant == "hover"))
                            properties += "underline:'" + variant + "';";
                        if (name == "ELink" && variant == "icon-left")
                            properties += "leftIcon:true;iconSource:EIcons.CHECK;";
                        if (name == "ELink" && variant == "primary")
                            properties += "styleType:EStyle.Primary;";
                    }
                    else if (name == "ESelect")
                    {
                        properties = "model:['Apple','Orange'];currentIndex:0;value:'Apple';";
                        if (variant == "empty")
                            properties.replace("currentIndex:0;value:'Apple';",
                                               "currentIndex:-1;placeholderText:'Choose';");
                        if (variant == "clearable")
                            properties += "clearable:true;";
                    }
                    else if (name == "ETextArea")
                    {
                        properties = "width:200;text:'Hello';";
                        if (variant == "empty")
                            properties = "width:200;placeholderText:'Hello';";
                        if (variant == "rows")
                            properties += "rows:3;";
                        if (variant == "multiline")
                            properties = "width:200;text:'First line\\nSecond line\\nThird line';";
                        if (variant == "word-limit")
                            properties += "showWordLimit:true;maximumLength:50;";
                        if (variant == "autosize")
                            properties += "autosize:({minRows:2,maxRows:3});";
                    }
                    else if (name == "EInputTag")
                    {
                        properties = "value:['Vue','React'];";
                        if (variant == "empty")
                            properties = "placeholderText:'Add a tag';";
                        if (variant == "no-close")
                            properties += "closable:false;";
                        if (variant == "clearable")
                            properties += "clearable:true;";
                        if (variant == "collapse")
                            properties += "collapseTags:true;";
                        if (variant == "wrap")
                            properties = "value:['Vue','React','Angular','Svelte','Solid'];";
                    }
                    else if (name == "EInputOtp")
                    {
                        properties = "value:'123';";
                        if (variant == "empty")
                            properties = "value:'';";
                        if (variant == "masked")
                            properties += "masked:true;";
                        if (variant == "alpha")
                            properties = "value:'AbC';numericOnly:false;";
                        if (variant == "length-four")
                            properties += "length:4;";
                    }
                    else if (name == "EButton")
                        properties = "text: 'Save'; styleType: EStyle.Primary; width: 100;";
                    else if (name == "ECheckBox" || name == "ERadio")
                        properties = "text: 'Option'; width: 120; checked: true;";
                    else if (name == "EInput")
                        properties = "text: 'Hello'; width: 160;";
                    else if (name == "ETag" || name == "EChip")
                        properties = "text: 'Tag'; width: 80;";
                    else if (name == "EText" || name == "ECopyableText")
                        properties = "text:'Hello';width:160;";
                    else if (name == "EBadge")
                    {
                        properties = "width:100;height:32; value:12; EButton { "
                                     "objectName:'badgeContent';width:100;text:'Save'; }";
                        if (variant == "overflow")
                            properties.replace("value:12", "value:123");
                        if (variant == "string")
                            properties.replace("value:12", "value:'new'");
                        if (variant == "zero" || variant == "show-zero")
                            properties.replace("value:12", "value:0");
                        if (variant == "show-zero")
                            properties += "showZero:true;";
                        if (variant == "dot")
                            properties += "isDot:true;";
                        if (variant == "hidden")
                            properties += "hidden:true;";
                        if (variant == "offset")
                            properties += "offset:Qt.point(-4,8);";
                    }
                    else if (name == "EEmpty")
                    {
                        properties = "description:'No data';";
                        if (variant == "small-image")
                            properties += "imageSize:40;";
                        if (variant == "no-image")
                            properties += "imageSize:0;";
                        if (variant == "no-description")
                            properties = "description:'';";
                        if (variant == "long")
                            properties = "description:'No records match the current search. Try changing the selected "
                                         "filters.';";
                        if (variant == "action")
                            properties += "EButton {text:'Save'}";
                    }
                    else if (name == "EResult")
                    {
                        if (variant != "default")
                            properties = "title:'Completed';";
                        if (variant == "subtitle")
                            properties += "subTitle:'Your changes have been saved.';";
                        if (variant == "long")
                            properties = "title:'The operation has completed successfully';subTitle:'Your changes have "
                                         "been saved and are available to all project members.';";
                        if (variant == "action")
                            properties += "EButton {text:'Save'}";
                    }
                    else if (name == "ESkeleton")
                    {
                        if (variant == "zero-rows")
                            properties = "rows:0;";
                        if (variant == "one-row")
                            properties = "rows:1;";
                        if (variant == "two-groups")
                            properties = "count:2;";
                        if (variant == "loaded")
                            properties = "loading:false;ERectangle {width:160;height:40;color:'#409eff'}";
                    }
                    else if (name == "EStatistic" || name == "ECountdown")
                    {
                        if (variant == "title")
                            properties = "title:'Active users';";
                        if (name == "EStatistic" && variant != "default" && variant != "title")
                            properties = "value:12345.678;";
                        if (variant == "precision")
                            properties += "precision:2;";
                        if (variant == "affixes")
                            properties += "prefix:'$';suffix:' / day';";
                        if (variant == "negative")
                            properties = "value:-12345.678;precision:2;";
                        if (variant == "invalid")
                            properties = "value:'unavailable';";
                        if (variant == "formatter")
                            properties += "formatter:function(value){return 'Value: ' + value};";
                        if (variant == "separators")
                            properties += "precision:2;groupSeparator:' ';decimalSeparator:',';";
                        if (variant == "format")
                            properties += "format:'DD [days] HH:mm:ss.SSS';";
                    }
                    else if (name == "EKnob")
                    {
                        properties = "value:65;";
                        if (variant == "zero")
                            properties = "value:0;";
                        if (variant == "full")
                            properties = "value:100;";
                        if (variant == "suffix")
                            properties += "suffix:'%';";
                        if (variant == "thick")
                            properties += "strokeWidth:18;";
                    }
                    else if (name == "EDivider")
                    {
                        properties = "width:200;";
                        if (variant == "text" || variant == "left" || variant == "right")
                            properties += "text:'Section';";
                        if (variant == "left")
                            properties += "contentPosition:EPlacement.Left;";
                        if (variant == "right")
                            properties += "contentPosition:EPlacement.Right;";
                        if (variant == "vertical")
                            properties = "direction:EOrientation.Vertical;";
                        if (variant == "dashed" || variant == "dotted" || variant == "double")
                            properties += "lineWidth:3;borderStyle:'" + variant + "';";
                    }
                    else if (name == "ESkeletonItem")
                        properties = "variant:'" + variant + "';";
                    else if (name == "ERate")
                    {
                        properties = "value:3;";
                        if (variant == "empty")
                            properties = "value:0;";
                        if (variant == "half")
                            properties = "value:2.5;allowHalf:true;";
                        if (variant == "readonly")
                            properties += "readOnly:true;";
                        if (variant == "score")
                            properties += "showScore:true;";
                        if (variant == "custom")
                            properties += "max:3;activeColor:'#f56c6c';";
                    }
                    else if (name == "ECircleProgress")
                    {
                        properties = "percentage:65;";
                        if (variant == "empty")
                            properties = "percentage:0;";
                        if (variant == "full")
                            properties = "percentage:100;";
                        if (variant == "text")
                            properties += "showText:true;";
                        if (variant == "dashboard")
                            properties += "dashboard:true;";
                        if (variant == "counterclockwise")
                            properties += "clockwise:false;";
                        if (variant == "butt" || variant == "square")
                            properties += "strokeLinecap:'" + variant + "';";
                        if (variant == "no-background")
                            properties += "showBackground:false;";
                        if (variant == "thick")
                            properties += "strokeWidth:18;";
                    }
                    else if (name == "ERectangle" || name == "EAdvancedRectangle")
                    {
                        properties = "width:100;height:64;color:'#409eff';";
                        if (variant == "radius")
                            properties += name == "ERectangle" ? "radius:12;" : "radius:[4,12,20,0];";
                        if (variant == "border")
                            properties += name == "ERectangle"
                                              ? "radius:8;border.width:2;border.color:'#f56c6c';"
                                              : "radius:[8,8,8,8];borderWidth:2;borderColor:'#f56c6c';";
                    }
                    else if (name == "ECheckBoxButton" || name == "ERadioButton")
                        properties = "text:'Option';width:100;";
                    else if (name == "ECard")
                    {
                        properties = "width:200;";
                        if (variant == "header" || variant == "body")
                            properties += " header:'Title';";
                        if (variant == "footer" || variant == "body")
                            properties += " footer:'Footer';";
                        if (variant == "body")
                            properties += " EText { text:'Content' }";
                    }
                    else if (name == "EProgress")
                    {
                        properties = "width:200;percentage:65;";
                        if (variant == "empty")
                            properties.replace("percentage:65", "percentage:0");
                        if (variant == "full")
                            properties.replace("percentage:65", "percentage:100");
                        if (variant == "text" || variant == "inside")
                            properties += " showText:true;";
                        if (variant == "inside")
                            properties += " textInside:true;";
                    }
                    else if (name == "EIcon")
                    {
                        properties = "iconSource:EIcons.CHECK;";
                        if (variant == "small")
                            properties += "iconSize:12;";
                        if (variant == "large")
                            properties += "iconSize:32;";
                        if (variant == "person")
                            properties.replace("EIcons.CHECK", "EIcons.PERSON");
                        if (variant == "brand")
                            properties.replace("EIcons.CHECK", "EIcons.PYTHON_DARK");
                    }
                    else if (name == "ESlider")
                    {
                        properties = "from:0;to:100;value:40;showTooltip:false;";
                        if (variant == "zero")
                            properties.replace("value:40", "value:0");
                        if (variant == "full")
                            properties.replace("value:40", "value:100");
                        if (variant == "vertical")
                            properties += "orientation:Qt.Vertical;";
                    }
                    else if (name == "ETypography")
                        properties = "text:'Heading';width:200;level:" + variant + ";";
                    if (name == "EText")
                    {
                        if (variant.endsWith("-text"))
                            properties += "type:'" + variant.left(variant.size() - 5) + "';";
                        if (variant == "heading-font")
                            properties += "font.pixelSize:26;font.weight:Font.DemiBold;";
                        if (variant == "code-font")
                            properties += "font.family:'Consolas';font.pixelSize:13;";
                        if (variant == "chinese")
                            properties = QStringLiteral("text:'让信息更易读 Text';width:200;");
                        if (variant == "wrap" || variant == "truncated" || variant == "clamp" ||
                            variant == "line-height")
                        {
                            properties = "text:'Clear hierarchy makes content easier to scan. Comfortable line spacing "
                                         "supports reading.';width:160;";
                            if (variant != "truncated")
                                properties += "wrapMode:Text.WordWrap;";
                            if (variant == "truncated")
                                properties += "truncated:true;";
                            if (variant == "clamp")
                                properties += "lineClamp:2;";
                            if (variant == "line-height")
                                properties += "lineHeight:1.6;";
                        }
                        if (variant == "rich")
                            properties = "text:'<b>Title</b> <i>Description</i><br>Qt "
                                         "Widgets';width:200;wrapMode:Text.WordWrap;textFormat:Text.RichText;";
                        if (variant.startsWith("reading-"))
                        {
                            const QString text =
                                variant == "reading-heading-en"   ? "Make information easy to read"
                                : variant == "reading-heading-zh" ? QStringLiteral("让信息更易读")
                                : variant == "reading-caption"
                                    ? QStringLiteral("更新于今天 · 约 1 分钟阅读")
                                    : QStringLiteral("清晰的层级让内容更容易浏览。标题建立重点，正文保持舒适行距，辅助"
                                                     "信息提供上下文。调整窗口宽度，观察文本自动换行。");
                            properties = "width:664;wrapMode:Text.WordWrap;text:'" + text + "';";
                            properties += variant.startsWith("reading-heading-")
                                              ? "font.pixelSize:26;font.bold:true;lineHeight:1.15;"
                                          : variant == "reading-caption" ? "font.pixelSize:12;lineHeight:1.4;"
                                                                         : "lineHeight:1.6;";
                        }
                    }
                    if (name == "EAvatar")
                    {
                        if (variant == "square")
                            properties += " shape:'square';";
                        if (variant == "text")
                            properties += " text:'AB';";
                        if (variant == "icon")
                            properties += " iconSource:EIcons.PERSON;";
                        if (variant == "custom")
                            properties += " backgroundColor:'#409eff';";
                    }
                    if (name == "ECheckBoxButton" || name == "ERadioButton")
                    {
                        if (variant == "checked" || variant == "primary")
                            properties += " checked:true;";
                        if (variant == "primary")
                            properties += " styleType:EStyle.Primary;";
                    }
                    if (variant == "small" && name != "EIcon")
                        properties += " size: EStyle.Small;";
                    if (variant == "large" && name != "EIcon" && name != "ETimeline")
                        properties += " size: EStyle.Large;";
                    if (variant == "neutral")
                        properties.replace("EStyle.Primary", "EStyle.Default");
                    for (const QString &style :
                         {QString("success"), QString("info"), QString("warning"), QString("danger")})
                        if (variant == style && name != "ESteps")
                        {
                            properties.remove("styleType: EStyle.Primary;");
                            properties += " styleType: EStyle." + style.left(1).toUpper() + style.mid(1) + ";";
                        }
                    if (name == "EButton")
                    {
                        if (variant == "auto-space")
                            properties.replace("text: 'Save'", QStringLiteral("text:'保存';autoInsertSpace:true"));
                        if (variant == "auto-space-ascii")
                            properties += " autoInsertSpace:true;";
                        if (variant == "link")
                            properties += " link:true;";
                        if (variant == "custom-content")
                            properties +=
                                "leftIcon:true;iconComponent:Component {EIcon {iconSize:16;iconSource:EIcons.CHECK}}";
                        if (variant == "plain" || variant == "round" || variant == "circle" || variant == "dashed")
                            properties += " " + variant + ":true;";
                        if (variant == "text" || variant == "text-bg")
                            properties += " textButton:true;";
                        if (variant == "text-bg")
                            properties += " bg:true;";
                        if (variant.startsWith("icon-"))
                            properties += " iconSource:EIcons.CHECK; leftIcon:" +
                                          QString(variant == "icon-left" ? "true;" : "false;");
                    }
                    if (variant == "no-border")
                        properties += " borderVisible:false;";
                    if (variant == "unchecked")
                        properties.replace("checked: true", "checked: false");
                    if (name == "ESwitch" && variant == "checked")
                        properties += " checked:true;";
                    if (name == "ETag" || name == "EChip")
                    {
                        if (variant == "plain" || variant == "dark")
                            properties += " effect:'" + variant + "';";
                        if (variant == "round" || variant == "closable")
                            properties += " " + variant + ":true;";
                        if (variant == "checked")
                            properties += " checkable:true; checked:true;";
                    }
                    if (name == "EInput")
                    {
                        if (variant == "empty")
                            properties.replace("text: 'Hello'", "placeholderText: 'Hello'");
                        if (variant == "password")
                            properties += " showPassword:true;";
                    }
                    if (state == "disabled")
                        properties += " enabled: false;";
                    if (state == "pressed" && name == "EButton")
                        properties += " down: true;";
                    const int canvasWidth = name == "EText" && variant.startsWith("reading-") ? 768 : 512;
                    const auto qml = QString("import QtQuick 2.15\nimport EUI 1.0\nRectangle { width:%5; height:512; "
                                             "color:'%1'; Component.onCompleted: ETheme.setDark(%2); "
                                             "%3 { objectName:'reference'; x:20; y:24; %4 } }")
                                         .arg(dark ? "#141414" : "#ffffff", dark ? "true" : "false", name, properties)
                                         .arg(canvasWidth);
                    const QPoint pointer = state == "hover" || state == "pressed" ? QPoint(30, 30) : QPoint(380, 280);
                    if (QGuiApplication::platformName() == "offscreen")
                        QCursor::setPos(view.mapToGlobal(pointer));
                    QQmlComponent component(view.engine());
                    component.setData(qml.toUtf8(), QUrl());
                    QObject *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(canvasWidth, 512);
                    view.show();
                    auto *reference = root->findChild<QQuickItem *>("reference");
                    reference->setProperty("hoverEnabled", true);
                    QTest::mouseMove(&view, pointer);
                    if (state == "pressed")
                    {
                        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(30, 30));
                        if (name == "EInput")
                        {
                            view.requestActivate();
                            reference->forceActiveFocus();
                            reference->setProperty("cursorPosition", 0);
                        }
                    }
                    int settleMs = 50;
                    if (name == "EThemeSwitch" || name == "ESwitch")
                        settleMs = 350;
                    else if (name == "ESlider" || name == "EBacktop")
                        settleMs = 300;
                    QTest::qWait(settleMs);
                    auto capture = view.rootObject()->grabToImage();
                    if (!capture)
                        qFatal("Cannot capture reference");
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    const int margin = name == "EBadge" ? 20 : 0;
                    const QRect captureRect(qRound(reference->x()) - margin,
                                            qRound(reference->y()) - margin,
                                            qRound(reference->width()) + 2 * margin,
                                            qRound(reference->height()) + 2 * margin);
                    if (!capture->image().rect().contains(captureRect))
                        qFatal("Capture outside the canvas for %s (%s)", qPrintable(name), qPrintable(variant));
                    const QImage original = capture->image().copy(captureRect).convertToFormat(QImage::Format_ARGB32);
                    const bool referenceHovered = reference->property("hovered").toBool();
                    const bool referencePressed = reference->property("pressed").toBool();
                    QWidget *widget             = nullptr;
                    if (name == "ECollapse")
                    {
                        auto *control = new EUI::ECollapse;
                        control->setModel(navModel);
                        if (variant != "closed")
                            control->setActiveNames(variant == "all-open" || variant == "accordion"
                                                        ? QStringList{"one", "two"}
                                                        : QStringList{"one"});
                        control->setAccordion(variant == "accordion");
                        if (variant == "left")
                            control->setExpandIconPosition("left");
                        widget = control;
                    }
                    else if (name == "ETimeline")
                    {
                        auto *control = new EUI::ETimeline;
                        control->setModel(navModel);
                        control->setReverse(variant == "reverse");
                        if (variant == "end" || variant == "alternate" || variant == "alternate-reverse")
                            control->setMode(variant);
                        widget = control;
                    }
                    else if (name == "EBacktop")
                    {
                        auto *control = new EUI::EBacktop;
                        auto *area    = new QScrollArea(control);
                        area->hide();
                        area->verticalScrollBar()->setRange(0, 1000);
                        area->verticalScrollBar()->setValue(300);
                        control->setTarget(area);
                        control->setDown(referencePressed);
                        widget = control;
                    }
                    else if (name == "EBreadcrumb")
                    {
                        auto *control = new EUI::EBreadcrumb;
                        control->setModel(navModel);
                        control->setClickableLast(variant == "clickable");
                        if (variant == "separator")
                            control->setSeparator(">");
                        if (variant == "icon")
                            control->setSeparatorIcon(int(EUI::EIcons::IconType::CHEVRON_RIGHT));
                        widget = control;
                    }
                    else if (name == "ESegmented")
                    {
                        auto *control = new EUI::ESegmented;
                        if (variant == "props")
                            control->setProps({{"label", "text"}, {"value", "id"}, {"disabled", "off"}});
                        control->setModel(navModel);
                        control->setSize(variant == "small"   ? EUI::ESize::Small
                                         : variant == "large" ? EUI::ESize::Large
                                                              : EUI::ESize::Medium);
                        control->setBlock(variant == "block" || variant == "vertical-block");
                        control->setDirection(variant == "vertical" || variant == "vertical-block" ? Qt::Vertical
                                                                                                   : Qt::Horizontal);
                        if (variant == "selected")
                            control->setCurrentIndex(1);
                        widget = control;
                    }
                    else if (name == "ESteps")
                    {
                        auto *control = new EUI::ESteps;
                        control->setModel(navModel);
                        control->setActive(variant == "complete" ? 3 : 1);
                        control->setSimple(variant == "simple");
                        control->setAlignCenter(variant == "center");
                        control->setClickable(variant == "clickable" || variant == "item-disabled");
                        if (variant == "vertical")
                            control->setDirection(Qt::Vertical);
                        if (variant == "space")
                            control->setSpace(120);
                        if (variant == "relative-space")
                            control->setSpace("25%");
                        if (variant == "success")
                            control->setFinishStatus("success");
                        if (variant == "error")
                            control->setProcessStatus("error");
                        widget = control;
                    }
                    else if (name == "ETextButton" || name == "ELink")
                    {
                        auto *button = name == "ELink" ? new EUI::ELink : new EUI::ETextButton;
                        button->setText("Save");
                        button->setDown(state == "pressed");
                        if (auto *link = qobject_cast<EUI::ELink *>(button))
                            if (variant == "always" || variant == "never" || variant == "hover")
                                link->setUnderline(variant);
                        widget = button;
                    }
                    else if (name == "ECopyableText")
                    {
                        auto *text = new EUI::ECopyableText;
                        text->setText("Hello");
                        widget = text;
                    }
                    else if (name == "ESelect")
                    {
                        auto *select = new EUI::ESelect;
                        select->addItems({"Apple", "Orange"});
                        select->setCurrentIndex(0);
                        select->setSize(variant == "small"   ? EUI::ESize::Small
                                        : variant == "large" ? EUI::ESize::Large
                                                             : EUI::ESize::Medium);
                        select->setClearable(variant == "clearable");
                        if (variant == "empty")
                        {
                            select->setCurrentIndex(-1);
                            select->setPlaceholderText("Choose");
                        }
                        widget = select;
                    }
                    else if (name == "EButton")
                    {
                        auto *button = new EUI::EButton("Save");
                        button->setStyleType(EUI::EStyle::Primary);
                        button->setDown(state == "pressed");
                        widget = button;
                    }
                    else if (name == "ESwitch")
                        widget = new EUI::ESwitch;
                    else if (name == "EThemeSwitch")
                        widget = new EUI::EThemeSwitch;
                    else if (name == "ECheckBox")
                    {
                        auto *check = new EUI::ECheckBox("Option");
                        check->setChecked(true);
                        widget = check;
                    }
                    else if (name == "ERadio")
                    {
                        auto *radio = new EUI::ERadio("Option");
                        radio->setChecked(true);
                        widget = radio;
                    }
                    else if (name == "EInput")
                    {
                        auto *input = new EUI::EInput;
                        input->setText("Hello");
                        widget = input;
                    }
                    else if (name == "ETag" || name == "EChip")
                    {
                        auto *tag = name == "EChip" ? new EUI::EChip : new EUI::ETag;
                        tag->setText("Tag");
                        widget = tag;
                    }
                    else if (name == "EText")
                    {
                        auto *label = new EUI::EText("Hello");
                        if (variant.endsWith("-text"))
                            label->setType(variant.left(variant.size() - 5));
                        if (variant == "small" || variant == "large")
                            label->setSize(variant == "small" ? EUI::ESize::Small : EUI::ESize::Large);
                        auto font = label->font();
                        if (variant == "heading-font")
                        {
                            font.setPixelSize(26);
                            font.setWeight(QFont::DemiBold);
                        }
                        if (variant == "code-font")
                        {
                            font.setFamily("Consolas");
                            font.setPixelSize(13);
                        }
                        label->setFont(font);
                        if (variant == "chinese")
                            label->setText(QStringLiteral("让信息更易读 Text"));
                        if (variant == "wrap" || variant == "truncated" || variant == "clamp" ||
                            variant == "line-height")
                        {
                            label->setText("Clear hierarchy makes content easier to scan. Comfortable line spacing "
                                           "supports reading.");
                            if (variant == "truncated")
                                label->setTruncated(true);
                            else
                                label->setWordWrap(true);
                            if (variant == "clamp")
                                label->setLineClamp(2);
                            if (variant == "line-height")
                                label->setLineHeight(1.6);
                        }
                        if (variant == "rich")
                        {
                            label->setText("<b>Title</b> <i>Description</i><br>Qt Widgets");
                            label->setWordWrap(true);
                            label->setTextFormat(Qt::RichText);
                        }
                        if (variant.startsWith("reading-"))
                        {
                            label->setText(
                                variant == "reading-heading-en"   ? "Make information easy to read"
                                : variant == "reading-heading-zh" ? QStringLiteral("让信息更易读")
                                : variant == "reading-caption"
                                    ? QStringLiteral("更新于今天 · 约 1 分钟阅读")
                                    : QStringLiteral("清晰的层级让内容更容易浏览。标题建立重点，正文保持舒适行距，辅助"
                                                     "信息提供上下文。调整窗口宽度，观察文本自动换行。"));
                            auto font = label->font();
                            if (variant.startsWith("reading-heading-"))
                            {
                                font.setPixelSize(26);
                                font.setBold(true);
                            }
                            else if (variant == "reading-caption")
                                font.setPixelSize(12);
                            label->setFont(font);
                            label->setWordWrap(true);
                            label->setLineHeight(variant.startsWith("reading-heading-") ? 1.15
                                                 : variant == "reading-caption"         ? 1.4
                                                                                        : 1.6);
                        }
                        widget = label;
                    }
                    else if (name == "EBadge")
                    {
                        auto *badge  = new EUI::EBadge;
                        auto *button = new EUI::EButton("Save", badge);
                        button->setFixedWidth(100);
                        badge->setContent(button);
                        badge->setValue(variant == "string"
                                            ? QVariant("new")
                                            : QVariant(variant == "overflow"                         ? 123
                                                       : variant == "zero" || variant == "show-zero" ? 0
                                                                                                     : 12));
                        badge->setDot(variant == "dot");
                        badge->setShowZero(variant == "show-zero");
                        badge->setBadgeHidden(variant == "hidden");
                        if (variant == "offset")
                            badge->setOffset(QPointF(-4, 8));
                        widget = badge;
                    }
                    else if (name == "ETextArea")
                    {
                        auto *area = new EUI::ETextArea;
                        area->setAttribute(Qt::WA_Hover);
                        area->setSize(variant == "small"   ? EUI::ESize::Small
                                      : variant == "large" ? EUI::ESize::Large
                                                           : EUI::ESize::Medium);
                        if (variant == "empty")
                            area->setPlaceholderText("Hello");
                        else
                            area->setPlainText(variant == "multiline" ? "First line\nSecond line\nThird line"
                                                                      : "Hello");
                        if (variant == "rows")
                            area->setRows(3);
                        if (variant == "word-limit")
                        {
                            area->setShowWordLimit(true);
                            area->setMaximumLength(50);
                        }
                        if (variant == "autosize")
                            area->setAutosize(2, 3);
                        widget = area;
                    }
                    else if (name == "EInputTag")
                    {
                        auto *tags = new EUI::EInputTag;
                        tags->setSize(variant == "small"   ? EUI::ESize::Small
                                      : variant == "large" ? EUI::ESize::Large
                                                           : EUI::ESize::Medium);
                        tags->setValues(variant == "empty"  ? QStringList{}
                                        : variant == "wrap" ? QStringList{"Vue", "React", "Angular", "Svelte", "Solid"}
                                                            : QStringList{"Vue", "React"});
                        if (variant == "empty")
                            tags->setPlaceholderText("Add a tag");
                        tags->setClosable(variant != "no-close");
                        tags->setClearable(variant == "clearable");
                        tags->setCollapseTags(variant == "collapse");
                        widget = tags;
                    }
                    else if (name == "EInputOtp")
                    {
                        auto *otp = new EUI::EInputOtp;
                        if (variant == "alpha")
                            otp->setNumericOnly(false);
                        otp->setValue(variant == "empty" ? "" : variant == "alpha" ? "AbC" : "123");
                        otp->setMasked(variant == "masked");
                        if (variant == "length-four")
                            otp->setLength(4);
                        otp->setSize(variant == "small"   ? EUI::ESize::Small
                                     : variant == "large" ? EUI::ESize::Large
                                                          : EUI::ESize::Medium);
                        widget = otp;
                    }
                    else if (name == "EEmpty")
                    {
                        auto *empty = new EUI::EEmpty;
                        empty->setDescription(
                            variant == "no-description" ? ""
                            : variant == "long"
                                ? "No records match the current search. Try changing the selected filters."
                                : "No data");
                        if (variant == "small-image")
                            empty->setImageSize(40);
                        if (variant == "no-image")
                            empty->setImageSize(0);
                        if (variant == "action")
                            empty->addAction(new EUI::EButton("Save"));
                        widget = empty;
                    }
                    else if (name == "EResult")
                    {
                        auto *result = new EUI::EResult;
                        if (variant != "default")
                            result->setTitle("Completed");
                        if (variant == "subtitle")
                            result->setSubTitle("Your changes have been saved.");
                        if (variant == "danger" || variant == "warning" || variant == "info")
                            result->setStyleType(variant == "danger"    ? EUI::EStyle::Danger
                                                 : variant == "warning" ? EUI::EStyle::Warning
                                                                        : EUI::EStyle::Info);
                        if (variant == "long")
                        {
                            result->setTitle("The operation has completed successfully");
                            result->setSubTitle(
                                "Your changes have been saved and are available to all project members.");
                        }
                        if (variant == "action")
                            result->addAction(new EUI::EButton("Save"));
                        widget = result;
                    }
                    else if (name == "ESkeleton")
                    {
                        auto *skeleton = new EUI::ESkeleton;
                        if (variant == "zero-rows")
                            skeleton->setRows(0);
                        if (variant == "one-row")
                            skeleton->setRows(1);
                        if (variant == "two-groups")
                            skeleton->setCount(2);
                        if (variant == "loaded")
                        {
                            auto *content = new EUI::ERectangle;
                            content->setFixedSize(160, 40);
                            content->setColor(QColor("#409eff"));
                            skeleton->setContent(content);
                            skeleton->setLoading(false);
                        }
                        widget = skeleton;
                    }
                    else if (name == "EStatistic" || name == "ECountdown")
                    {
                        auto *statistic = name == "ECountdown" ? new EUI::ECountdown : new EUI::EStatistic;
                        if (variant == "title")
                            statistic->setTitle("Active users");
                        if (name == "EStatistic" && variant != "default" && variant != "title")
                            statistic->setValue(12345.678);
                        if (variant == "precision")
                            statistic->setPrecision(2);
                        if (variant == "affixes")
                        {
                            statistic->setPrefix("$");
                            statistic->setSuffix(" / day");
                        }
                        if (variant == "negative")
                        {
                            statistic->setValue(-12345.678);
                            statistic->setPrecision(2);
                        }
                        if (variant == "invalid")
                            statistic->setValue("unavailable");
                        if (variant == "formatter")
                            statistic->setFormatter([](const QVariant &value) { return "Value: " + value.toString(); });
                        if (variant == "separators")
                        {
                            statistic->setPrecision(2);
                            statistic->setSeparators(" ", ",");
                        }
                        if (variant == "format")
                            statistic->setFormat("DD [days] HH:mm:ss.SSS");
                        widget = statistic;
                    }
                    else if (name == "EKnob")
                    {
                        auto *knob = new EUI::EKnob;
                        knob->setValue(qRound(reference->property("value").toReal()));
                        if (variant == "suffix")
                            knob->setSuffix("%");
                        if (variant == "thick")
                            knob->setStrokeWidth(18);
                        widget = knob;
                    }
                    else if (name == "EDivider")
                    {
                        auto *divider = new EUI::EDivider;
                        if (variant == "text" || variant == "left" || variant == "right")
                            divider->setText("Section");
                        if (variant == "left")
                            divider->setContentPosition(Qt::AlignLeft);
                        if (variant == "right")
                            divider->setContentPosition(Qt::AlignRight);
                        divider->setVertical(variant == "vertical");
                        if (variant == "dashed" || variant == "dotted" || variant == "double")
                        {
                            divider->setLineWidth(3);
                            divider->setBorderStyle(variant);
                        }
                        widget = divider;
                    }
                    else if (name == "ESkeletonItem")
                    {
                        auto *item = new EUI::ESkeletonItem;
                        item->setVariant(variant);
                        widget = item;
                    }
                    else if (name == "ERate")
                    {
                        auto *rate = new EUI::ERate;
                        rate->setSize(variant == "small"   ? EUI::ESize::Small
                                      : variant == "large" ? EUI::ESize::Large
                                                           : EUI::ESize::Medium);
                        rate->setValue(variant == "empty" ? 0 : variant == "half" ? 2.5 : 3);
                        rate->setAllowHalf(variant == "half");
                        rate->setReadOnly(variant == "readonly");
                        rate->setShowScore(variant == "score");
                        if (variant == "custom")
                        {
                            rate->setMaximum(3);
                            rate->setActiveColor(QColor("#f56c6c"));
                        }
                        widget = rate;
                    }
                    else if (name == "ECircleProgress")
                    {
                        auto *progress = new EUI::ECircleProgress;
                        progress->setPercentage(variant == "empty" ? 0 : variant == "full" ? 100 : 65);
                        progress->setShowText(variant == "text");
                        progress->setDashboard(variant == "dashboard");
                        progress->setClockwise(variant != "counterclockwise");
                        if (variant == "butt" || variant == "square")
                            progress->setStrokeLinecap(variant);
                        progress->setShowBackground(variant != "no-background");
                        if (variant == "thick")
                            progress->setStrokeWidth(18);
                        widget = progress;
                    }
                    else if (name == "ERectangle" || name == "EAdvancedRectangle")
                    {
                        auto *rectangle = name == "ERectangle" ? new EUI::ERectangle : new EUI::EAdvancedRectangle;
                        rectangle->setColor(QColor("#409eff"));
                        if (variant == "radius")
                        {
                            if (auto *advanced = qobject_cast<EUI::EAdvancedRectangle *>(rectangle))
                                advanced->setRadius({4, 12, 20, 0});
                            else
                                rectangle->setRadius(12);
                        }
                        if (variant == "border")
                        {
                            rectangle->setRadius(8);
                            rectangle->setBorderWidth(2);
                            rectangle->setBorderColor(QColor("#f56c6c"));
                        }
                        widget = rectangle;
                    }
                    else if (name == "ECheckBoxButton" || name == "ERadioButton")
                    {
                        auto *button = name == "ECheckBoxButton" ? new EUI::ECheckBoxButton : new EUI::ERadioButton;
                        button->setText("Option");
                        button->setChecked(variant == "checked" || variant == "primary");
                        widget = button;
                    }
                    else if (name == "EAvatar")
                    {
                        auto *avatar = new EUI::EAvatar;
                        if (variant == "square")
                            avatar->setShape("square");
                        if (variant == "text")
                            avatar->setText("AB");
                        if (variant == "icon")
                            avatar->setIconSource(int(EUI::EIcons::IconType::PERSON));
                        if (variant == "custom")
                            avatar->setBackgroundColor(QColor("#409eff"));
                        widget = avatar;
                    }
                    else if (name == "ECard")
                    {
                        auto *card = new EUI::ECard;
                        if (variant == "header" || variant == "body")
                            card->setHeader("Title");
                        if (variant == "footer" || variant == "body")
                            card->setFooter("Footer");
                        if (variant == "body")
                            card->addWidget(new EUI::EText("Content"));
                        widget = card;
                    }
                    else if (name == "EProgress")
                    {
                        auto *progress = new EUI::EProgress;
                        progress->setValue(variant == "empty" ? 0 : variant == "full" ? 100 : 65);
                        progress->setTextVisible(variant == "text" || variant == "inside");
                        progress->setTextInside(variant == "inside");
                        if (variant == "success")
                            progress->setStyleType(EUI::EStyle::Success);
                        widget = progress;
                    }
                    else if (name == "EIcon")
                    {
                        auto *icon = new EUI::EIcon;
                        icon->setIconSource(int(variant == "person"  ? EUI::EIcons::IconType::PERSON
                                                : variant == "brand" ? EUI::EIcons::IconType::PYTHON_DARK
                                                                     : EUI::EIcons::IconType::CHECK));
                        icon->setIconSize(variant == "small" ? 12 : variant == "large" ? 32 : 20);
                        widget = icon;
                    }
                    else if (name == "ESlider")
                    {
                        auto *slider = new EUI::ESlider;
                        slider->setSize(variant == "small"   ? EUI::ESize::Small
                                        : variant == "large" ? EUI::ESize::Large
                                                             : EUI::ESize::Medium);
                        if (variant == "vertical")
                            slider->setOrientation(Qt::Vertical);
                        slider->setValue(qRound(reference->property("value").toReal()));
                        widget = slider;
                    }
                    else if (name == "ETypography")
                    {
                        auto *text = new EUI::ETypography;
                        text->setText("Heading");
                        text->setHeading(variant.toInt());
                        widget = text;
                    }
                    const auto size          = variant == "small"   ? EUI::ESize::Small
                                               : variant == "large" ? EUI::ESize::Large
                                                                    : EUI::ESize::Medium;
                    const QStringList styles = {"neutral", "default", "success", "info", "warning", "danger"};
                    const auto style         = static_cast<EUI::EStyle>(qMax(0, styles.indexOf(variant)));
                    if (auto *button = qobject_cast<EUI::EButton *>(widget); button && name != "EBacktop")
                    {
                        button->setSize(size);
                        if (styles.contains(variant))
                            button->setStyleType(name == "EButton" || name == "ELink" && variant != "default"
                                                     ? style
                                                     : EUI::EStyle::Default);
                        if (variant == "primary")
                            button->setStyleType(EUI::EStyle::Primary);
                        button->setPlain(variant == "plain" || name == "ELink" || name == "ETextButton");
                        button->setRound(variant == "round");
                        button->setCircle(variant == "circle");
                        button->setDashed(variant == "dashed");
                        if (variant == "text" || variant == "text-bg")
                            button->setTextButton(true);
                        button->setBg(variant == "text-bg");
                        if (variant.startsWith("icon-"))
                            button->setIconSource(int(EUI::EIcons::IconType::CHECK));
                        button->setLeftIcon(variant == "icon-left" || variant == "custom-content");
                        if (name == "EButton")
                        {
                            button->setAutoInsertSpace(variant == "auto-space" || variant == "auto-space-ascii");
                            if (variant == "auto-space")
                                button->setText(QStringLiteral("保存"));
                            button->setLink(variant == "link");
                            if (variant == "custom-content")
                            {
                                auto *icon = new EUI::EIcon(button);
                                icon->setIconSize(16);
                                icon->setIconSource(int(EUI::EIcons::IconType::CHECK));
                                button->setIconContent(icon);
                            }
                        }
                    }
                    if (auto *check = qobject_cast<EUI::ECheckBox *>(widget))
                    {
                        check->setSize(size);
                        check->setBorderVisible(variant != "no-border");
                        check->setChecked(variant != "unchecked");
                    }
                    if (auto *radio = qobject_cast<EUI::ERadio *>(widget))
                    {
                        radio->setSize(size);
                        radio->setBorderVisible(variant != "no-border");
                        radio->setAutoExclusive(false);
                        radio->setChecked(variant != "unchecked");
                    }
                    if (auto *toggle = qobject_cast<EUI::ESwitch *>(widget))
                    {
                        toggle->setSize(size);
                        if (variant == "checked")
                            toggle->setChecked(true);
                    }
                    if (auto *tag = qobject_cast<EUI::ETag *>(widget))
                    {
                        tag->setSize(size);
                        if (variant == "success" || variant == "danger")
                            tag->setStyleType(style);
                        if (variant == "plain" || variant == "dark")
                            tag->setEffect(variant);
                        tag->setRound(variant == "round" || name == "EChip");
                        tag->setClosable(variant == "closable");
                        tag->setCheckable(variant == "checked");
                        tag->setChecked(variant == "checked");
                    }
                    if (auto *input = qobject_cast<EUI::EInput *>(widget))
                    {
                        input->setSize(size);
                        if (variant == "empty")
                        {
                            input->clear();
                            input->setPlaceholderText("Hello");
                        }
                        if (variant == "password")
                            input->setPassword(true);
                    }
                    widget->setAttribute(Qt::WA_DontShowOnScreen);
                    widget->setEnabled(state != "disabled");
                    QWidget host;
                    host.setAttribute(Qt::WA_DontShowOnScreen);
                    host.resize(original.size());
                    if (name == "EBadge")
                    {
                        widget->setParent(&host);
                        widget->move(margin, margin);
                        host.show();
                    }
                    widget->resize(original.size() - QSize(2 * margin, 2 * margin));
                    widget->show();
                    widget->clearFocus();
                    widget->setAttribute(Qt::WA_UnderMouse, referenceHovered);
                    if (name == "EBadge")
                    {
                        const auto *content = reference->findChild<QObject *>("badgeContent");
                        auto *button        = widget->findChild<EUI::EButton *>();
                        button->setAttribute(Qt::WA_UnderMouse, content->property("hovered").toBool());
                        button->setDown(content->property("pressed").toBool());
                    }
                    if (name == "EBreadcrumb" || name == "ESegmented" || name == "ECollapse")
                    {
                        const auto findButton =
                            [](QQuickItem *root, const QString &text, const auto &self) -> QQuickItem *
                        {
                            if (root->metaObject()->indexOfProperty("hovered") >= 0 &&
                                root->property("text").toString() == text)
                                return root;
                            for (auto *child : root->childItems())
                                if (auto *found = self(child, text, self))
                                    return found;
                            return nullptr;
                        };
                        for (auto *button : widget->findChildren<QPushButton *>())
                            if (auto *originalButton = findButton(reference, button->text(), findButton))
                            {
                                button->setAttribute(Qt::WA_UnderMouse, originalButton->property("hovered").toBool());
                                button->setDown(originalButton->property("pressed").toBool());
                            }
                    }
                    if (name == "EInput" && state == "pressed")
                    {
                        QApplication::setActiveWindow(widget);
                        widget->setFocus();
                        QTest::mousePress(widget, Qt::LeftButton, Qt::NoModifier, QPoint(10, 6));
                    }
                    if (name == "ESlider" && state == "pressed")
                    {
                        auto *slider    = qobject_cast<EUI::ESlider *>(widget);
                        const int value = slider->value();
                        QTest::mousePress(widget, Qt::LeftButton, Qt::NoModifier, QPoint(10, 6));
                        slider->setValue(value);
                        QTest::qWait(300);
                    }
                    if (name == "ESlider" && state == "hover")
                    {
                        QMouseEvent move(QEvent::MouseMove, QPointF(10, 6), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                        QApplication::sendEvent(widget, &move);
                        QTest::qWait(300);
                    }
                    if (name == "ERate")
                    {
                        auto *rate       = qobject_cast<EUI::ERate *>(widget);
                        const auto hover = reference->property("hoverValue").toReal();
                        if (hover >= 0)
                            rate->setCurrentValue(hover);
                    }
                    if (name == "ESelect" && state == "pressed")
                    {
                        QApplication::setActiveWindow(widget);
                        widget->setFocus();
                    }
                    if (name == "EInputOtp")
                    {
                        const auto findItem =
                            [](QQuickItem *root, const QString &name, const auto &self) -> QQuickItem *
                        {
                            if (root->objectName() == name)
                                return root;
                            for (auto *child : root->childItems())
                                if (auto *found = self(child, name, self))
                                    return found;
                            return nullptr;
                        };
                        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                        const auto cells = widget->findChildren<EUI::EInput *>();
                        for (int index = 0; index < cells.size(); ++index)
                        {
                            auto *originalCell = findItem(reference, QStringLiteral("otpDigit%1").arg(index), findItem);
                            if (!originalCell)
                                qFatal("Missing original OTP cell");
                            cells[index]->setAttribute(Qt::WA_UnderMouse, originalCell->property("hovered").toBool());
                            const bool focused = originalCell->hasActiveFocus();
                            const int start    = originalCell->property("selectionStart").toInt();
                            const int end      = originalCell->property("selectionEnd").toInt();
                            if (focused)
                            {
                                QApplication::setActiveWindow(widget);
                                cells[index]->setFocus();
                            }
                            cells[index]->setSelection(start, end - start);
                        }
                    }
                    QApplication::processEvents();
                    widget->setAttribute(Qt::WA_UnderMouse, referenceHovered);
                    // Match the device origin because it affects glyph antialiasing.
                    QImage rendered(capture->image().size(), QImage::Format_ARGB32_Premultiplied);
                    rendered.fill(QColor(dark ? "#141414" : "#ffffff"));
                    (name == "EBadge" ? &host : widget)
                        ->render(&rendered, captureRect.topLeft(), QRegion(), QWidget::DrawChildren);
                    const QImage actual  = rendered.copy(captureRect).convertToFormat(QImage::Format_ARGB32);
                    const QString prefix = name + (dark ? "-dark-" : "-light-") + variant + "-" + state;
                    original.save(directory + "/" + prefix + "-original.png");
                    actual.save(directory + "/" + prefix + "-widgets.png");
                    int different = 0;
                    for (int y = 0; y < original.height(); ++y)
                        for (int x = 0; x < original.width(); ++x)
                            if (original.pixelColor(x, y) != actual.pixelColor(x, y))
                                ++different;
                    const double difference  = double(different) / (original.width() * original.height());
                    const qreal naturalWidth = name == "EIcon" ? reference->width() : reference->implicitWidth();
                    const QSize naturalSize(qCeil(naturalWidth), qRound(reference->implicitHeight()));
                    const bool dimensions = widget->sizeHint() == naturalSize;
                    const bool pass       = difference == 0 && dimensions;
                    if (!pass)
                        ++failures;
                    results.append(QJsonObject{{"component", name},
                                               {"qml", qml},
                                               {"settleMs", settleMs},
                                               {"qtVersion", qVersion()},
                                               {"captureMargin", margin},
                                               {"dark", dark},
                                               {"state", state},
                                               {"variant", variant},
                                               {"differentPixels", different},
                                               {"difference", difference},
                                               {"originalHeight", reference->implicitHeight()},
                                               {"originalWidth", naturalWidth},
                                               {"widgetsWidth", widget->sizeHint().width()},
                                               {"paddingLeft", reference->property("leftPadding").toDouble()},
                                               {"paddingRight", reference->property("rightPadding").toDouble()},
                                               {"paddingTop", reference->property("topPadding").toDouble()},
                                               {"paddingBottom", reference->property("bottomPadding").toDouble()},
                                               {"widgetsHeight", widget->sizeHint().height()},
                                               {"originalFont", reference->property("font").value<QFont>().toString()},
                                               {"hovered", referenceHovered},
                                               {"pressed", referencePressed},
                                               {"pass", pass}});
                    if (state == "pressed")
                    {
                        if (QGuiApplication::platformName() == "offscreen")
                            QCursor::setPos(view.mapToGlobal(QPoint(380, 280)));
                        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(380, 280));
                    }
                    delete widget;
                }
        }
    }
    QFile report(directory + "/report.json");
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(results).toJson());
    if (results.isEmpty())
        qFatal("No matching appearance cases");
    qInfo("Appearance parity: %d/%d cases differ. Report: %s", failures, results.size(), qPrintable(report.fileName()));
    return failures ? 1 : 0;
}
