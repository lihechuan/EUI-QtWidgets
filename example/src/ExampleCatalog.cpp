#include <QScrollBar>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

const QList<ExampleEntry> &exampleCatalog()
{
    static const QList<ExampleEntry> entries = {
        {QString::fromUtf8("EIcon"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("图标"),
         QString::fromUtf8("Icon"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EIcon(parent);\nif (auto *label = qobject_cast<EText *>(widget))\n        if (label->text().isEmpty())\n "
             "           label->setText(chinese ? QStringLiteral(\"轻松构建桌面应用\")\n                               "
             "    : QString(\"Build desktop applications with ease\"));\nif (auto *icon = qobject_cast<EIcon "
             "*>(widget))\n        icon->setIconSource(int(EIcons::IconType::STAR));"),
         QString::fromUtf8("class EIcon : public EText\n{\n    Q_OBJECT\n\npublic:\n    explicit EIcon(QWidget *parent "
                           "= nullptr);\n\n    void setIconSize(int size);\n    void setIconSource(int source);\n    "
                           "QSize sizeHint() const override;\n    void setColor(const QColor &color);\n    QSize "
                           "minimumSizeHint() const override;\n    void setIconSource(const QString &source);\n};"),
         [](QWidget *parent) -> QWidget * { return new EIcon(parent); }},
        {QString::fromUtf8("EText"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("文本"),
         QString::fromUtf8("Text"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EText(parent);\nif (auto *label = qobject_cast<EText *>(widget))\n        if (label->text().isEmpty())\n "
             "           label->setText(chinese ? QStringLiteral(\"轻松构建桌面应用\")\n                               "
             "    : QString(\"Build desktop applications with ease\"));"),
         QString::fromUtf8("class EText : public QLabel\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString type READ type WRITE setType)\n"
             "    Q_PROPERTY(QColor color READ color WRITE setColor)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(int lineClamp READ lineClamp WRITE setLineClamp)\n"
             "    Q_PROPERTY(bool truncated READ truncated WRITE setTruncated)\n"
             "    Q_PROPERTY(qreal lineHeight READ lineHeight WRITE setLineHeight)\n"
             "    Q_PROPERTY(qreal gradientAngle READ gradientAngle WRITE setGradientAngle)\n"
             "    Q_PROPERTY(QVariantList gradientColors READ gradientColors WRITE setGradientColors)\n"
             "\n"
             "public:\n"
             "    explicit EText(QWidget *parent = nullptr);\n"
             "    explicit EText(const QString &text, QWidget *parent = nullptr);\n"
             "\n"
             "    QColor color() const;\n"
             "    QString type() const;\n"
             "    int lineClamp() const;\n"
             "    bool truncated() const;\n"
             "    qreal lineHeight() const;\n"
             "    void setSize(ESize size);\n"
             "    ESize controlSize() const;\n"
             "    qreal gradientAngle() const;\n"
             "    QSize sizeHint() const override;\n"
             "    void setLineClamp(int lineClamp);\n"
             "    void setTruncated(bool truncated);\n"
             "    void setType(const QString &type);\n"
             "    void setColor(const QColor &color);\n"
             "    QVariantList gradientColors() const;\n"
             "    void setGradientAngle(qreal degrees);\n"
             "    void setLineHeight(qreal lineHeight);\n"
             "    QSize minimumSizeHint() const override;\n"
             "    bool hasHeightForWidth() const override;\n"
             "    int heightForWidth(int width) const override;\n"
             "    void setGradientColors(const QVariantList &colors);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EText(parent); }},
        {QString::fromUtf8("ELink"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("链接"),
         QString::fromUtf8("Link"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new ELink(parent);\nif (auto *button = "
             "qobject_cast<QPushButton *>(widget))\n    {\n        if (button->text().isEmpty())\n            "
             "button->setText(save);\n    }\nif (auto *button = qobject_cast<EButton *>(widget))\n    {\n        if "
             "(!qobject_cast<ETextButton *>(button) && !qobject_cast<EFloatButton *>(button))\n            "
             "button->setStyleType(EStyle::Primary);\n    }\nif (auto *link = qobject_cast<ELink *>(widget))\n    {\n  "
             "      link->setText(\"EUI on GitHub\");\n        "
             "link->setUrl(QUrl(\"https://github.com/lihechuan/EUI\"));\n    }"),
         QString::fromUtf8("class ELink : public ETextButton\n{\n    Q_OBJECT\n\npublic:\n    explicit ELink(QWidget "
                           "*parent = nullptr);\n\n    void setUrl(const QUrl &url);\n    void setUnderline(const "
                           "QVariant &underline);\n\nsignals:\n    void activated(const QUrl &url);\n};"),
         [](QWidget *parent) -> QWidget * { return new ELink(parent); }},
        {QString::fromUtf8("ERow"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("栅格布局"),
         QString::fromUtf8("Grid"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "ERow(parent);\nif (auto *row = qobject_cast<ERow *>(widget))\n        for (const auto &label : "
             "options)\n            row->addWidget(new EButton(label, row), 8);"),
         QString::fromUtf8(
             "class ERow : public QWidget\n{\n    Q_OBJECT\npublic:\n    explicit ERow(QWidget *parent = nullptr);\n\n "
             "   QString justify() const;\n    int viewportWidth() const;\n    int verticalGutter() const;\n    "
             "Qt::Alignment align() const;\n    int horizontalGutter() const;\n    void setSpacing(int spacing);\n    "
             "void setAlign(Qt::Alignment align);\n    void setJustify(const QString &justify);\n    void "
             "setViewportWidth(int viewportWidth);\n    void addWidget(QWidget *widget, int span = 8);\n    void "
             "setGutter(int horizontal, int vertical = -1);\n};"),
         [](QWidget *parent) -> QWidget * { return new ERow(parent); }},
        {QString::fromUtf8("ESpace"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("间距"),
         QString::fromUtf8("Space"),
         QString::fromUtf8("#include <ESpace.h>\n\nauto *control = new EUI::ESpace(parent);"),
         QString::fromUtf8(
             "class ESpace : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit ESpace(QWidget *parent = "
             "nullptr);\n\n    bool fill() const;\n    bool wrap() const;\n    void setSize(int size);\n    QString "
             "spacer() const;\n    qreal fillRatio() const;\n    void setFill(bool fill);\n    void setWrap(bool "
             "wrap);\n    int verticalGap() const;\n    void setFillRatio(qreal ratio);\n    Qt::Alignment alignment() "
             "const;\n    void setSize(const QSize &size);\n    QSize sizeHint() const override;\n    void "
             "setSpacer(const QString &spacer);\n    void setAlignment(Qt::Alignment alignment);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESpace(parent); }},
        {QString::fromUtf8("EButton"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("按钮"),
         QString::fromUtf8("Button"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new EButton(parent);\nif (auto *button = "
             "qobject_cast<QPushButton *>(widget))\n    {\n        if (button->text().isEmpty())\n            "
             "button->setText(save);\n    }\nif (auto *button = qobject_cast<EButton *>(widget))\n    {\n        if "
             "(!qobject_cast<ETextButton *>(button) && !qobject_cast<EFloatButton *>(button))\n            "
             "button->setStyleType(EStyle::Primary);\n    }"),
         QString::fromUtf8(
             "class EButton : public QPushButton\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(bool bg READ bg WRITE setBg NOTIFY bgChanged)\n"
             "    Q_PROPERTY(bool link READ link WRITE setLink NOTIFY linkChanged)\n"
             "    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)\n"
             "    Q_PROPERTY(bool plain READ plain WRITE setPlain NOTIFY plainChanged)\n"
             "    Q_PROPERTY(bool round READ round WRITE setRound NOTIFY roundChanged)\n"
             "    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)\n"
             "    Q_PROPERTY(bool circle READ circle WRITE setCircle NOTIFY circleChanged)\n"
             "    Q_PROPERTY(bool dashed READ dashed WRITE setDashed NOTIFY dashedChanged)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize NOTIFY sizeChanged)\n"
             "    Q_PROPERTY(QString displayText READ displayText NOTIFY displayTextChanged)\n"
             "    Q_PROPERTY(bool loading READ loading WRITE setLoading NOTIFY loadingChanged)\n"
             "    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)\n"
             "    Q_PROPERTY(int duration READ duration WRITE setDuration NOTIFY durationChanged)\n"
             "    Q_PROPERTY(bool leftIcon READ leftIcon WRITE setLeftIcon NOTIFY leftIconChanged)\n"
             "    Q_PROPERTY(qreal progress READ progress WRITE setProgress NOTIFY progressChanged)\n"
             "    Q_PROPERTY(int minHeight READ minHeight WRITE setMinHeight NOTIFY minHeightChanged)\n"
             "    Q_PROPERTY(bool autofocus READ autofocus WRITE setAutofocus NOTIFY autofocusChanged)\n"
             "    Q_PROPERTY(int iconSize READ iconPixelSize WRITE setIconSize NOTIFY iconSizeChanged)\n"
             "    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)\n"
             "    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType NOTIFY styleTypeChanged)\n"
             "    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource NOTIFY iconSourceChanged)\n"
             "    Q_PROPERTY(bool textButton READ textButton WRITE setTextButton NOTIFY textButtonChanged)\n"
             "    Q_PROPERTY(QString nativeType READ nativeType WRITE setNativeType NOTIFY nativeTypeChanged)\n"
             "    Q_PROPERTY(int strokeWidth READ strokeWidth WRITE setStrokeWidth NOTIFY strokeWidthChanged)\n"
             "    Q_PROPERTY(QWidget *iconComponent READ iconContent WRITE setIconContent NOTIFY iconContentChanged)\n"
             "    Q_PROPERTY(int paddingSpacing READ paddingSpacing WRITE setPaddingSpacing NOTIFY paddingSpacingChanged)\n"
             "    Q_PROPERTY(QString accessibleName READ accessibleName WRITE setAccessibleName NOTIFY accessibleNameChanged)\n"
             "    Q_PROPERTY(bool autoInsertSpace READ autoInsertSpace WRITE setAutoInsertSpace NOTIFY autoInsertSpaceChanged)\n"
             "    Q_PROPERTY(QWidget *loadingComponent READ loadingContent WRITE setLoadingContent NOTIFY loadingContentChanged)\n"
             "    Q_PROPERTY(int loadingIconSource READ loadingIconSource WRITE setLoadingIconSource NOTIFY loadingIconSourceChanged)\n"
             "\n"
             "public:\n"
             "    explicit EButton(QWidget *parent = nullptr);\n"
             "    explicit EButton(const QString &text, QWidget *parent = nullptr);\n"
             "\n"
             "    bool bg() const;\n"
             "    bool link() const;\n"
             "    bool plain() const;\n"
             "    bool round() const;\n"
             "    void activateForm();\n"
             "    bool circle() const;\n"
             "    bool dashed() const;\n"
             "    QColor color() const;\n"
             "    int duration() const;\n"
             "    bool loading() const;\n"
             "    bool leftIcon() const;\n"
             "    int minHeight() const;\n"
             "    bool autofocus() const;\n"
             "    int iconSource() const;\n"
             "    qreal progress() const;\n"
             "    void setBg(bool value);\n"
             "    int strokeWidth() const;\n"
             "    bool textButton() const;\n"
             "    bool isCheckable() const;\n"
             "    void setLink(bool value);\n"
             "    void setSize(ESize size);\n"
             "    EStyle styleType() const;\n"
             "    ESize controlSize() const;\n"
             "    int iconPixelSize() const;\n"
             "    void setPlain(bool value);\n"
             "    void setRound(bool value);\n"
             "    Q_INVOKABLE void toggle();\n"
             "    QString nativeType() const;\n"
             "    int paddingSpacing() const;\n"
             "    void setCircle(bool value);\n"
             "    void setDashed(bool value);\n"
             "    void setIconSize(int size);\n"
             "    QString displayText() const;\n"
             "    bool autoInsertSpace() const;\n"
             "    QWidget *iconContent() const;\n"
             "    void setLeftIcon(bool value);\n"
             "    int loadingIconSource() const;\n"
             "    void setChecked(bool checked);\n"
             "    void setLoading(bool loading);\n"
             "    void setMinHeight(int height);\n"
             "    QString accessibleName() const;\n"
             "    void setDuration(int duration);\n"
             "    void setIconSource(int source);\n"
             "    void setStrokeWidth(int width);\n"
             "    void setTextButton(bool value);\n"
             "    QWidget *loadingContent() const;\n"
             "    void setStyleType(EStyle style);\n"
             "    QSize sizeHint() const override;\n"
             "    void setProgress(qreal progress);\n"
             "    void setAutofocus(bool autofocus);\n"
             "    void setCheckable(bool checkable);\n"
             "    void setText(const QString &text);\n"
             "    void setColor(const QColor &color);\n"
             "    void setPaddingSpacing(int spacing);\n"
             "    void setAutoInsertSpace(bool enabled);\n"
             "    void setIconContent(QWidget *content);\n"
             "    void setLoadingIconSource(int source);\n"
             "    QSize minimumSizeHint() const override;\n"
             "    void setNativeType(const QString &type);\n"
             "    void setLoadingContent(QWidget *content);\n"
             "    void setAccessibleName(const QString &name);\n"
             "\n"
             "signals:\n"
             "    void canceled();\n"
             "    void bgChanged();\n"
             "    void linkChanged();\n"
             "    void sizeChanged();\n"
             "    void textChanged();\n"
             "    void colorChanged();\n"
             "    void plainChanged();\n"
             "    void roundChanged();\n"
             "    void circleChanged();\n"
             "    void dashedChanged();\n"
             "    void checkedChanged();\n"
             "    void loadingChanged();\n"
             "    void durationChanged();\n"
             "    void iconSizeChanged();\n"
             "    void leftIconChanged();\n"
             "    void progressChanged();\n"
             "    void autofocusChanged();\n"
             "    void checkableChanged();\n"
             "    void minHeightChanged();\n"
             "    void styleTypeChanged();\n"
             "    void iconSourceChanged();\n"
             "    void nativeTypeChanged();\n"
             "    void textButtonChanged();\n"
             "    void displayTextChanged();\n"
             "    void iconContentChanged();\n"
             "    void strokeWidthChanged();\n"
             "    void accessibleNameChanged();\n"
             "    void loadingContentChanged();\n"
             "    void paddingSpacingChanged();\n"
             "    void autoInsertSpaceChanged();\n"
             "    void loadingIconSourceChanged();\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EButton(parent); }},
        {QString::fromUtf8("EFlex"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("弹性布局"),
         QString::fromUtf8("Flex"),
         QString::fromUtf8("#include <EFlex.h>\n\nauto *control = new EUI::EFlex(parent);"),
         QString::fromUtf8(
             "class EFlex : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit EFlex(QWidget *parent = "
             "nullptr);\n\n    QSize gap() const;\n    bool wrap() const;\n    bool reverse() const;\n    void "
             "setGap(int gap);\n    QString align() const;\n    QString justify() const;\n    void setWrap(bool "
             "wrap);\n    QString alignContent() const;\n    void setGap(const QSize &gap);\n    void setReverse(bool "
             "reverse);\n    QSize sizeHint() const override;\n    void setAlign(const QString &align);\n    void "
             "setJustify(const QString &justify);\n    "
             "void setAlignContent(const QString &align);\n};"),
         [](QWidget *parent) -> QWidget * { return new EFlex(parent); }},
        {QString::fromUtf8("EAppBar"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("窗口操作栏"),
         QString::fromUtf8("App bar"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EAppBar(parent);\nif (auto *bar = qobject_cast<EAppBar *>(widget))\n        "
                           "bar->setTitle(\"EUI application\");"),
         QString::fromUtf8("class EAppBar : public QWidget\n{\n    Q_OBJECT\npublic:\n    explicit EAppBar(QWidget "
                           "*parent = nullptr);\n\n    void setTitle(const QString &title);\n};"),
         [](QWidget *parent) -> QWidget * { return new EAppBar(parent); }},
        {QString::fromUtf8("ESplitter"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("分隔面板"),
         QString::fromUtf8("Splitter"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ESplitter(parent);\nif (auto *splitter = qobject_cast<ESplitter *>(widget))\n    {\n   "
                           "     splitter->addWidget(new EText(\"Navigation\", splitter));\n        "
                           "splitter->addWidget(new EText(\"Workspace\", splitter));\n    }"),
         QString::fromUtf8(
             "class ESplitter : public QSplitter\n{\n    Q_OBJECT\npublic:\n    explicit ESplitter(QWidget *parent = "
             "nullptr);\n\n    QList<int> sizes() const;\n    void setSizes(const QList<int> &sizes);\n    bool "
             "resizePanels(int index, qreal delta);\n    void setOrientation(Qt::Orientation orientation);\n    bool\n "
             "   collapsePanel(int index, const QVariant &collapsed = QVariant(), const QString &side = "
             "QStringLiteral(\"start\"));\n\nsignals:\n    void resized(int index, const QList<int> &sizes);\n    void "
             "resizeEnd(int index, const QList<int> &sizes);\n    void resizeStart(int index, const QList<int> "
             "&sizes);\n    void collapsed(int index, const QString &side, const QList<int> &sizes);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESplitter(parent); }},
        {QString::fromUtf8("EScrollbar"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("滚动条"),
         QString::fromUtf8("Scrollbar"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EScrollbar(parent);\nif (auto *scroll = qobject_cast<EScrollbar *>(widget))\n    {\n        auto "
             "*content = new EContainer;\n        for (int i = 0; i < 20; ++i)\n            content->addWidget(new "
             "EText(QString(\"Row %1\").arg(i + 1), content));\n        scroll->setWidget(content);\n        "
             "scroll->setMaximumHeight(220);\n        if (auto *parallax = qobject_cast<EParallaxView *>(scroll))\n    "
             "        if (auto *layer = content->findChild<EText *>())\n                parallax->addLayer(layer, "
             ".5);\n        if (auto *infinite = qobject_cast<EInfiniteScroll *>(scroll))\n        {\n            "
             "QObject::connect(infinite,\n                             &EInfiniteScroll::loadMore,\n                   "
             "          content,\n                             [infinite, content]\n                             {\n   "
             "                              for (int i = 0; i < 10; ++i)\n                                     "
             "content->addWidget(new EText(\"Loaded row\", content));\n                                 "
             "infinite->setLoading(false);\n                             });\n        }\n    }"),
         QString::fromUtf8(
             "class EScrollbar : public QScrollArea\n{\n    Q_OBJECT\n    Q_PROPERTY(qreal distance READ distance "
             "WRITE setDistance)\npublic:\n    explicit EScrollbar(QWidget *parent = nullptr);\n\n    int scrollTop() "
             "const;\n    qreal distance() const;\n    int scrollLeft() const;\n    void setMaskSize(int size);\n    "
             "void setAlways(bool always);\n    void setEdgeMask(bool enabled);\n    void setScrollTop(int "
             "position);\n    void setDistance(qreal distance);\n    void setScrollLeft(int position);\n\nsignals:\n   "
             " void endReached(const QString &direction);\n    void scrolled(qreal scrollTop, qreal scrollLeft);\n};"),
         [](QWidget *parent) -> QWidget * { return new EScrollbar(parent); }},
        {QString::fromUtf8("EContainer"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("布局容器"),
         QString::fromUtf8("Container"),
         QString::fromUtf8("#include <EContainer.h>\n\nauto *control = new EUI::EContainer(parent);"),
         QString::fromUtf8(
             "class EContainer : public QFrame\n{\n    Q_OBJECT\npublic:\n    explicit EContainer(QWidget *parent = "
             "nullptr);\n\n    void setSpacing(int spacing);\n    QBoxLayout *contentLayout() const;\n    void "
             "addWidget(QWidget *widget, int stretch = 0);\n    void setOrientation(Qt::Orientation orientation);\n};"),
         [](QWidget *parent) -> QWidget * { return new EContainer(parent); }},
        {QString::fromUtf8("ETypography"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("排版"),
         QString::fromUtf8("Typography"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETypography(parent);\nif (auto *label = qobject_cast<EText *>(widget))\n        if "
             "(label->text().isEmpty())\n            label->setText(chinese ? QStringLiteral(\"轻松构建桌面应用\")\n   "
             "                                : QString(\"Build desktop applications with ease\"));"),
         QString::fromUtf8("class ETypography : public EText\n{\n    Q_OBJECT\n    Q_PROPERTY(int level READ level "
                           "WRITE setLevel)\n\npublic:\n    explicit ETypography(QWidget *parent = nullptr);\n\n    "
                           "int level() const;\n    void setLevel(int level);\n    void setHeading(int level);\n\n};"),
         [](QWidget *parent) -> QWidget * { return new ETypography(parent); }},
        {QString::fromUtf8("EFloatButton"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("悬浮按钮"),
         QString::fromUtf8("Float button"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new EFloatButton(parent);\nif (auto "
             "*button = qobject_cast<QPushButton *>(widget))\n    {\n        if (button->text().isEmpty())\n           "
             " button->setText(save);\n    }\nif (auto *button = qobject_cast<EButton *>(widget))\n    {\n        if "
             "(!qobject_cast<ETextButton *>(button) && !qobject_cast<EFloatButton *>(button))\n            "
             "button->setStyleType(EStyle::Primary);\n    }"),
         QString::fromUtf8("class EFloatButton : public EButton\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(QString content READ text WRITE setText NOTIFY textChanged)\n"
             "    Q_PROPERTY(QString shape READ shape WRITE setShape NOTIFY shapeChanged)\n"
             "    Q_PROPERTY(QVariant badge READ badge WRITE setBadge NOTIFY badgeChanged)\n"
             "    Q_PROPERTY(QString tooltip READ tooltip WRITE setTooltip NOTIFY tooltipChanged)\n"
             "\n"
             "public:\n"
             "    ~EFloatButton() override;\n"
             "    explicit EFloatButton(QWidget *parent = nullptr);\n"
             "\n"
             "    QString shape() const;\n"
             "    QVariant badge() const;\n"
             "    QString tooltip() const;\n"
             "    QSize sizeHint() const override;\n"
             "    void setShape(const QString &shape);\n"
             "    void setBadge(const QVariant &badge);\n"
             "    void setTooltip(const QString &tooltip);\n"
             "\n"
             "signals:\n"
             "    void badgeChanged();\n"
             "    void shapeChanged();\n"
             "    void tooltipChanged();\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFloatButton(parent); }},
        {QString::fromUtf8("ESplitterPanel"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("分隔面板项"),
         QString::fromUtf8("Splitter panel"),
         QString::fromUtf8("#include <ESplitterPanel.h>\n\nauto *control = new EUI::ESplitterPanel(parent);"),
         QString::fromUtf8(
             "class ESplitterPanel : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit ESplitterPanel(QWidget "
             "*parent = nullptr);\n\n    bool collapsed() const;\n    bool resizable() const;\n    bool collapsible() "
             "const;\n    QVariant panelSize() const;\n    QVariant maximumExtent() const;\n    QVariant "
             "minimumExtent() const;\n    QSize sizeHint() const override;\n    void setCollapsed(bool collapsed);\n   "
             " void setResizable(bool resizable);\n    void setCollapsible(bool collapsible);\n    void "
             "setPanelSize(const QVariant &size);\n    void setMaximumExtent(const QVariant &size);\n    void "
             "setMinimumExtent(const QVariant &size);\n\nsignals:\n    void sizeUpdated(qreal size);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESplitterPanel(parent); }},
        {QString::fromUtf8("EToolBar"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("工具栏"),
         QString::fromUtf8("Toolbar"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new EToolBar(parent);\nif (auto *bar = "
             "qobject_cast<EToolBar *>(widget))\n    {\n        bar->addAction(\"New\");\n        "
             "bar->addAction(save);\n        bar->addSeparator();\n        bar->addAction(\"Settings\");\n    }"),
         QString::fromUtf8(
             "class EToolBar : public QToolBar\n{\n    Q_OBJECT\npublic:\n    ~EToolBar() override;\n    explicit "
             "EToolBar(QWidget *parent = nullptr);\n\n    bool showText() const;\n    QVariantList model() const;\n    "
             "ESize controlSize() const;\n    int visibleCount() const;\n    void setSize(ESize size);\n    bool "
             "trigger(int index);\n    Qt::Alignment alignment() const;\n    QSize sizeHint() const override;\n    "
             "void setShowText(bool show);\n    void setModel(const QVariantList &model);\n    bool moveFocus(int "
             "index, int direction);\n    void setAlignment(Qt::Alignment alignment);\n    void "
             "setCommandHandler(std::function<void(const QVariant &)> handler);\n\nsignals:\n    void failed(const "
             "QString &message);\n    void command(const QVariant &value, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new EToolBar(parent); }},
        {QString::fromUtf8("EStaggeredLayout"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("瀑布布局"),
         QString::fromUtf8("Staggered layout"),
         QString::fromUtf8("#include <EStaggeredLayout.h>\n\nauto *control = new "
                           "EUI::EStaggeredLayout(parent);\ncontrol->addWidget(new EUI::EButton(\"Save\"));"),
         QString::fromUtf8(
             "class EStaggeredLayout : public QLayout\n{\npublic:\n    ~EStaggeredLayout() override;\n    explicit "
             "EStaggeredLayout(QWidget *parent = nullptr);\n\n    int count() const override;\n    void setColumns(int "
             "columns);\n    void setSpacing(int spacing);\n    void setColumnWidth(int width);\n    QSize sizeHint() "
             "const override;\n    QSize minimumSize() const override;\n    bool hasHeightForWidth() const override;\n "
             "   QLayoutItem *takeAt(int index) override;\n    void addItem(QLayoutItem *item) override;\n    int "
             "heightForWidth(int width) const override;\n    void setGeometry(const QRect &rect) override;\n    "
             "QLayoutItem *itemAt(int index) const override;\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *panel  = new QWidget(parent);
             auto *layout = new EStaggeredLayout(panel);
             for (int i = 0; i < 6; ++i)
             {
                 auto *card = new ECard(panel);
                 card->setTitle(QString("Card %1").arg(i + 1));
                 card->setMinimumHeight(60 + (i % 3) * 30);
                 layout->addWidget(card);
             }
             return panel;
         }},
        {QString::fromUtf8("EFieldset"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("字段分组"),
         QString::fromUtf8("Fieldset"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EFieldset(parent);\nif (auto *fieldset = qobject_cast<EFieldset *>(widget))\n    {\n   "
                           "     fieldset->setTitle(\"Project settings\");\n        fieldset->setContent(new "
                           "EInput(fieldset));\n        fieldset->setToggleable(true);\n    }"),
         QString::fromUtf8("class EFieldset : public QGroupBox\n{\n    Q_OBJECT\npublic:\n    explicit "
                           "EFieldset(QWidget *parent = nullptr);\n\n    bool toggle();\n    bool collapsed() const;\n "
                           "   QSize sizeHint() const override;\n    void setContent(QWidget *widget);\n    void "
                           "setCollapsed(bool collapsed);\n    void setTitle(const QString &title);\n    void "
                           "setToggleable(bool toggleable);\n    QSize minimumSizeHint() const override;\n};"),
         [](QWidget *parent) -> QWidget * { return new EFieldset(parent); }},
        {QString::fromUtf8("EFocusTrap"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("焦点约束"),
         QString::fromUtf8("Focus trap"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EFocusTrap(parent);\nif (auto *trap = qobject_cast<EFocusTrap *>(widget))\n    {\n     "
                           "   trap->addWidget(new EInput(trap));\n        trap->addWidget(new EInput(trap));\n        "
                           "trap->addWidget(new EButton(\"Tab cycles in this panel\", trap));\n    }"),
         QString::fromUtf8(
             "class EFocusTrap : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit EFocusTrap(QWidget *parent "
             "= nullptr);\n\n    bool active() const;\n    void setActive(bool active);\n    QSize sizeHint() const "
             "override;\n    bool focusNext(bool reverse = false);\n};"),
         [](QWidget *parent) -> QWidget * { return new EFocusTrap(parent); }},
        {QString::fromUtf8("EButtonGroup"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("按钮组"),
         QString::fromUtf8("Button group"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EButtonGroup(parent);)cpp"),
         QString::fromUtf8("class EButtonGroup : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool exclusive READ exclusive WRITE setExclusive)\n"
             "    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation)\n"
             "\n"
             "public:\n"
             "    explicit EButtonGroup(QWidget *parent = nullptr);\n"
             "\n"
             "    bool exclusive() const;\n"
             "    void setSize(ESize size);\n"
             "    QButtonGroup *group() const;\n"
             "    void setExclusive(bool value);\n"
             "    EButton *checkedButton() const;\n"
             "    Qt::Orientation orientation() const;\n"
             "    void setOrientation(Qt::Orientation value);\n"
             "    void addButton(EButton *button, int id = -1);\n"
             "\n"
             "signals:\n"
             "    void clicked(int id);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EButtonGroup(parent); }},
        {QString::fromUtf8("EHighlight"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("关键词高亮"),
         QString::fromUtf8("Highlight"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EHighlight(parent);)cpp"),
         QString::fromUtf8("class EHighlight : public QLabel\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString text READ text WRITE setText)\n"
             "    Q_PROPERTY(QStringList keywords READ keywords WRITE setKeywords)\n"
             "    Q_PROPERTY(bool caseSensitive READ caseSensitive WRITE setCaseSensitive)\n"
             "\n"
             "public:\n"
             "    explicit EHighlight(QWidget *parent = nullptr);\n"
             "\n"
             "    QString text() const;\n"
             "    int matchCount() const;\n"
             "    bool caseSensitive() const;\n"
             "    QStringList keywords() const;\n"
             "    QString renderedText() const;\n"
             "    void setText(const QString &text);\n"
             "    void setCaseSensitive(bool sensitive);\n"
             "    void setKeywords(const QStringList &keywords);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EHighlight(parent); }},
        {QString::fromUtf8("EOverflowList"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("溢出列表"),
         QString::fromUtf8("Overflow list"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EOverflowList(parent);)cpp"),
         QString::fromUtf8("class EOverflowList : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int maxVisible READ maxVisible WRITE setMaxVisible)\n"
             "    Q_PROPERTY(int visibleCount READ visibleCount NOTIFY overflowChanged)\n"
             "    Q_PROPERTY(bool collapseStart READ collapseStart WRITE setCollapseStart)\n"
             "    Q_PROPERTY(QVariantList items READ items WRITE setItems NOTIFY itemsChanged)\n"
             "\n"
             "public:\n"
             "    explicit EOverflowList(QWidget *parent = nullptr);\n"
             "\n"
             "    int maxVisible() const;\n"
             "    int visibleCount() const;\n"
             "    bool collapseStart() const;\n"
             "    QVariantList items() const;\n"
             "    void setMaxVisible(int count);\n"
             "    QSize sizeHint() const override;\n"
             "    QVariantList hiddenItems() const;\n"
             "    void setCollapseStart(bool start);\n"
             "    QToolButton *overflowButton() const;\n"
             "    void setItems(const QVariantList &items);\n"
             "    void setItemFactory(std::function<QWidget *(const QVariant &, int)> factory);\n"
             "\n"
             "signals:\n"
             "    void itemsChanged();\n"
             "    void overflowChanged();\n"
             "    void overflowClicked(const QVariantList &items);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EOverflowList(parent); }},
        {QString::fromUtf8("EResizeBox"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("尺寸调节"),
         QString::fromUtf8("Resize box"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EResizeBox(parent);)cpp"),
         QString::fromUtf8("class EResizeBox : public QFrame\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "public:\n"
             "    explicit EResizeBox(QWidget *parent = nullptr);\n"
             "\n"
             "    void setHandleSize(int size);\n"
             "    void setEdges(Qt::Edges edges);\n"
             "    bool resizeTo(int width, int height);\n"
             "\n"
             "signals:\n"
             "    void resizeFinished(const QSize &size);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EResizeBox(parent); }},
        {QString::fromUtf8("EDragMove"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("可拖动容器"),
         QString::fromUtf8("Draggable container"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EDragMove(parent);)cpp"),
         QString::fromUtf8("class EDragMove : public QFrame\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool bounded READ bounded WRITE setBounded)\n"
             "    Q_PROPERTY(QWidget *handle READ handle WRITE setHandle)\n"
             "\n"
             "public:\n"
             "    explicit EDragMove(QWidget *parent = nullptr);\n"
             "\n"
             "    bool bounded() const;\n"
             "    QWidget *handle() const;\n"
             "    void setBounded(bool enabled);\n"
             "    bool moveTo(int left, int top);\n"
             "    void setHandle(QWidget *target);\n"
             "    void setAxes(Qt::Orientations axes);\n"
             "\n"
             "signals:\n"
             "    void moved(const QPoint &position);\n"
             "    void dragFinished(const QPoint &position);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EDragMove(parent); }},
        {QString::fromUtf8("EKbd"),
         QString::fromUtf8("basic"),
         QString::fromUtf8("快捷键展示"),
         QString::fromUtf8("Keyboard shortcut"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EKbd(parent);)cpp"),
         QString::fromUtf8("class EKbd : public QLabel\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QKeySequence sequence READ sequence WRITE setSequence)\n"
             "\n"
             "public:\n"
             "    explicit EKbd(QWidget *parent = nullptr);\n"
             "\n"
             "    QKeySequence sequence() const;\n"
             "    void setSequence(const QKeySequence &sequence);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EKbd(parent); }},
        {QString::fromUtf8("EApp"),
         QString::fromUtf8("config"),
         QString::fromUtf8("应用上下文"),
         QString::fromUtf8("Application context"),
         QString::fromUtf8("#include <EApp.h>\n\nauto *control = new EUI::EApp(parent);"),
         QString::fromUtf8(
             "class EApp : public EConfigProvider\n{\n    Q_OBJECT\npublic:\n    explicit EApp(QWidget *parent = "
             "nullptr);\n\n    EApp *useApp();\n    EMessage *message() const;\n    EMessageBox *modal() const;\n    "
             "EDialogService *dialog() const;\n    QVariantMap dialogConfig() const;\n    QVariantMap messageConfig() "
             "const;\n    ENotification *notification() const;\n    EDialogService *dialogService() const;\n    "
             "QWidget *showMessage(const QString &text);\n    void setDialogConfig(const QVariantMap &config);\n    "
             "void setMessageConfig(const QVariantMap &config);\n    EMessageBox *alert(const QString &title, const "
             "QString &text);\n    ENotification *notify(const QString &title, const QString &text, int duration = "
             "4500);\n};"),
         [](QWidget *parent) -> QWidget * { return new EApp(parent); }},
        {QString::fromUtf8("EConfigProvider"),
         QString::fromUtf8("config"),
         QString::fromUtf8("全局配置"),
         QString::fromUtf8("Config provider"),
         QString::fromUtf8("#include <EConfigProvider.h>\n\nauto *control = new EUI::EConfigProvider(parent);"),
         QString::fromUtf8(
             "class EConfigProvider : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit "
             "EConfigProvider(QWidget *parent = nullptr);\n\n    int zIndex() const;\n    QVariant locale() const;\n   "
             " QString language() const;\n    void setZIndex(int index);\n    void setControlSize(int size);\n    "
             "QVariant valueOnClear() const;\n    void setControlSize(ESize size);\n    void setDisabled(bool "
             "disabled);\n    QVariant effectiveLocale() const;\n    QVariantList emptyValues() const;\n    "
             "QVariantMap localizedTexts() const;\n    void setLocale(const QVariant &locale);\n    void "
             "setValueOnClear(const QVariant &value);\n    void setValueOnClear(EValueOnClear factory);\n    void "
             "setEmptyValues(const QVariantList &values);\n    QVariantMap defaults(const QString &group) const;\n    "
             "void setCardDefaults(const QVariantMap &defaults);\n    void setLinkDefaults(const QVariantMap "
             "&defaults);\n    void setTableDefaults(const QVariantMap &defaults);\n    void setButtonDefaults(const "
             "QVariantMap &defaults);\n    void setDialogDefaults(const QVariantMap &defaults);\n    void "
             "setMessageDefaults(const QVariantMap &defaults);\n    static void stackOverlay(QWidget *widget, int "
             "zIndex);\n    static QString textFor(const QObject *control, const QString &key);\n    static bool "
             "resolveValueOnClear(const QVariant &value, QVariant &resolved);\n    static QVariant valueFor(const "
             "QObject *control, const QString &key, const QVariant &fallback = {});\n    static QVariant\n    "
             "optionFor(const QObject *control, const QString &group, const QString &key, const QVariant &fallback = "
             "{});\n};"),
         [](QWidget *parent) -> QWidget * { return new EConfigProvider(parent); }},
        {QString::fromUtf8("ESettingCard"),
         QString::fromUtf8("config"),
         QString::fromUtf8("设置卡片"),
         QString::fromUtf8("Settings card"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ESettingCard(parent);)cpp"),
         QString::fromUtf8("class ESettingCard : public QFrame\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    explicit ESettingCard(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariant value() const;\n"
             "    QWidget *editor() const;\n"
             "    void setTitle(const QString &title);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setDescription(const QString &text);\n"
             "    void setEditorType(const QString &type, const QVariantList &options = QVariantList());\n"
             "\n"
             "signals:\n"
             "    void valueChanged(const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ESettingCard(parent); }},
        {QString::fromUtf8("EForm"),
         QString::fromUtf8("form"),
         QString::fromUtf8("表单"),
         QString::fromUtf8("Form"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new EForm(parent);\nif (auto *form = "
             "qobject_cast<EForm *>(widget))\n    {\n        auto *field = new EFormItem(form);\n        "
             "field->setField(\"name\", chinese ? QStringLiteral(\"姓名\") : QString(\"Name\"), new EInput(field));\n  "
             "      field->setRequired(true);\n        form->addField(field);\n        auto *submit = new "
             "EButton(save, form);\n        form->addWidget(submit);\n        QObject::connect(submit, "
             "&QPushButton::clicked, form, &EForm::submit);\n    }"),
         QString::fromUtf8(
             "class EForm : public EContainer\n{\n    Q_OBJECT\n\npublic:\n    explicit EForm(QWidget *parent = "
             "nullptr);\n    ~EForm() override;\n\n    bool submit();\n    bool validate();\n    bool valid() const;\n "
             "   bool validating() const;\n    void setSize(ESize size);\n    QVariantMap model() const;\n    void "
             "setInline(bool enabled);\n    void setLabelWidth(int width);\n    void addField(EFormItem *field);\n    "
             "void setShowMessage(bool enabled);\n    EFormItem *firstInvalidItem() const;\n    void "
             "setInlineMessage(bool enabled);\n    void setFocusFirstError(bool enabled);\n    bool "
             "scrollToField(const QString &key);\n    void setValidateOnChange(bool enabled);\n    void setModel(const "
             "QVariantMap &model);\n    void setRules(const QVariantMap &rules);\n    void "
             "setHideRequiredAsterisk(bool hidden);\n    void setLabelSuffix(const QString &suffix);\n    void "
             "setValidateOnRuleChange(bool enabled);\n    EFormItem *getField(const QString &key) const;\n    QVariant "
             "modelValue(const QString &key) const;\n    void resetFields(const QStringList &keys = {});\n    void "
             "setLabelPosition(const QString &position);\n    void clearValidate(const QStringList &keys = {});\n    "
             "void setInitialValues(const QVariantMap &values);\n    void captureInitialValues(const QStringList &keys "
             "= {});\n    void setRequiredAsteriskPosition(const QString &position);\n    void setModelValue(const "
             "QString &key, const QVariant &value);\n    bool validateAsync(std::function<void(bool, const QVariantMap "
             "&)> callback);\n    bool validateField(const QStringList &keys,\n                       "
             "std::function<void(bool, const QVariantMap &)> callback = {},\n                       const QString "
             "&trigger                                  = QStringLiteral(\"submit\"));\n\nsignals:\n    void "
             "validatingChanged(bool validating);\n    void modelChanged(const QVariantMap &model);\n    void "
             "submitted(bool valid, const QVariantMap &model);\n    void validationFinished(bool valid, EFormItem "
             "*firstInvalidItem);\n    void fieldValidated(const QString &key, bool valid, const QString "
             "&message);\n};"),
         [](QWidget *parent) -> QWidget * { return new EForm(parent); }},
        {QString::fromUtf8("EInput"),
         QString::fromUtf8("form"),
         QString::fromUtf8("输入框"),
         QString::fromUtf8("Input"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EInput(parent);\nif (auto *input = qobject_cast<EInput *>(widget))\n        "
             "input->setPlaceholderText(chinese ? QStringLiteral(\"请输入内容\") : QString(\"Enter text\"));"),
         QString::fromUtf8(
             "class EInput : public QLineEdit\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(Qt::Alignment alignment READ alignment WRITE setAlignment)\n"
             "\n"
             "public:\n"
             "    explicit EInput(QWidget *parent = nullptr);\n"
             "\n"
             "    int wordCount() const;\n"
             "    bool clearable() const;\n"
             "    void setSize(ESize size);\n"
             "    qreal passwordStrength() const;\n"
             "    void setPrefixIcon(int source);\n"
             "    void setSuffixIcon(int source);\n"
             "    Qt::Alignment alignment() const;\n"
             "    void setPassword(bool password);\n"
             "    QSize sizeHint() const override;\n"
             "    void setClearable(bool clearable);\n"
             "    void setShowWordLimit(bool visible);\n"
             "    void setSurfaceVisible(bool visible);\n"
             "    void setAppendWidget(QWidget *widget);\n"
             "    void setPasswordVisible(bool visible);\n"
             "    void setPrefixWidget(QWidget *widget);\n"
             "    void setSuffixWidget(QWidget *widget);\n"
             "    void setPrependWidget(QWidget *widget);\n"
             "    QString formatInput(const QString &value);\n"
             "    QVariantList passwordRequirements() const;\n"
             "    void setAlignment(Qt::Alignment alignment);\n"
             "    void setShowPasswordStrength(bool visible);\n"
             "    void setPasswordRules(const QVariantList &rules);\n"
               "    int cursorPositionAt(const QPoint &position) const;\n"
             "    void setParser(std::function<QString(const QString &)> parser);\n"
             "    QVariant inputMethodQuery(Qt::InputMethodQuery query) const override;\n"
             "    void setFormatter(std::function<QString(const QString &)> formatter);\n"
             "    void setValidationState(int state, const QString &message = QString());\n"
             "\n"
             "signals:\n"
             "    void cleared();\n"
             "    void formatFailed(const QString &message);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EInput(parent); }},
        {QString::fromUtf8("ERadio"),
         QString::fromUtf8("form"),
         QString::fromUtf8("单选框"),
         QString::fromUtf8("Radio"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "ERadio(parent);\nif (auto *radio = qobject_cast<QRadioButton *>(widget))\n        "
             "radio->setText(options.first());"),
         QString::fromUtf8(
             "class ERadio : public QRadioButton\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(QColor color READ color WRITE setColor)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)\n"
             "    Q_PROPERTY(int optSize READ indicatorSize WRITE setIndicatorSize)\n"
             "    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)\n"
             "    Q_PROPERTY(bool borderVisible READ borderVisible WRITE setBorderVisible)\n"
             "    Q_PROPERTY(QVariant label READ label WRITE setLabel NOTIFY labelChanged)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(QVariant effectiveValue READ value NOTIFY effectiveValueChanged)\n"
             "    Q_PROPERTY(QVariant value READ keyValue WRITE setValue NOTIFY valueChanged)\n"
             "    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)\n"
             "    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)\n"
             "    Q_PROPERTY(QVariant modelValue READ modelValue WRITE setModelValue NOTIFY modelValueChanged USER true)\n"
             "\n"
             "public:\n"
             "    explicit ERadio(QWidget *parent = nullptr);\n"
             "    explicit ERadio(const QString &text, QWidget *parent = nullptr);\n"
             "\n"
             "    void toggle();\n"
             "    QColor color() const;\n"
             "    QVariant label() const;\n"
             "    QVariant value() const;\n"
             "    bool isCheckable() const;\n"
             "    void setSize(ESize size);\n"
             "    EStyle styleType() const;\n"
             "    ESize controlSize() const;\n"
             "    int indicatorSize() const;\n"
             "    QVariant keyValue() const;\n"
             "    bool borderVisible() const;\n"
             "    bool validateEvent() const;\n"
             "    QVariant modelValue() const;\n"
             "    void setChecked(bool checked);\n"
             "    void setIndicatorSize(int size);\n"
             "    void setStyleType(EStyle style);\n"
             "    QSize sizeHint() const override;\n"
             "    void setCheckable(bool checkable);\n"
             "    void setText(const QString &text);\n"
             "    void setColor(const QColor &color);\n"
             "    void setBorderVisible(bool visible);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setLabel(const QVariant &label);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setModelValue(const QVariant &value);\n"
             "\n"
             "signals:\n"
             "    void canceled();\n"
             "    void textChanged();\n"
             "    void checkedChanged();\n"
             "    void checkableChanged();\n"
             "    void effectiveValueChanged();\n"
             "    void changed(const QVariant &value);\n"
             "    void labelChanged(const QVariant &value);\n"
             "    void valueChanged(const QVariant &value);\n"
             "    void modelValueChanged(const QVariant &value);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERadio(parent); }},
        {QString::fromUtf8("ESlider"),
         QString::fromUtf8("form"),
         QString::fromUtf8("滑块"),
         QString::fromUtf8("Slider"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ESlider(parent);\nif (auto *slider = qobject_cast<ESlider *>(widget))\n        slider->setValue(40);"),
         QString::fromUtf8(
             "class ESlider : public QSlider\n{\n    Q_OBJECT\n    Q_PROPERTY(double numberValue READ numberValue "
             "WRITE setNumberValue NOTIFY numberValueChanged USER true)\n\npublic:\n    explicit ESlider(QWidget "
             "*parent = nullptr);\n\n    void setSize(ESize size);\n    void setValue(int value);\n    QVariantMap "
             "marks() const;\n    double numberStep() const;\n    double numberValue() const;\n    void "
             "setTrackSize(int size);\n    double numberMaximum() const;\n    double numberMinimum() const;\n    void "
             "setHandleSize(int size);\n    void setNumberStep(double step);\n    void setShowInput(bool visible);\n   "
             " void setShowStops(bool visible);\n    void setStyleType(EStyle style);\n    QSize sizeHint() const "
             "override;\n    QList<double> markValues() const;\n    void setNumberValue(double value);\n    void "
             "setShowTooltip(bool visible);\n    void setColor(const QColor &color);\n    void setStep(const QVariant "
             "&step);\n    void setInputPrecision(int precision);\n    QSize minimumSizeHint() const override;\n    "
             "void setMarks(const QVariantMap &marks);\n    void setShowInputControls(bool visible);\n    QString "
             "tooltipText(double value) const;\n    void setNumberRange(double from, double to);\n    void "
             "setFormatTooltip(std::function<QString(double)> formatter);\n\nsignals:\n    void settingsChanged();\n   "
             " void moved(double value);\n    void numberValueChanged(double value);\n    void formattingFailed(const "
             "QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESlider(parent); }},
        {QString::fromUtf8("ESwitch"),
         QString::fromUtf8("form"),
         QString::fromUtf8("开关"),
         QString::fromUtf8("Switch"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ESwitch(parent);\nif (auto *checkbox = qobject_cast<QCheckBox *>(widget))\n        if "
                           "(!qobject_cast<ESwitch *>(checkbox))\n            checkbox->setText(chinese ? "
                           "QStringLiteral(\"接收通知\") : QString(\"Receive notifications\"));"),
         QString::fromUtf8(
             "class ESwitch : public QCheckBox\n{\n    Q_OBJECT\n\npublic:\n    explicit ESwitch(QWidget *parent = "
             "nullptr);\n\n    int duration() const;\n    bool loading() const;\n    QVariant value() const;\n    void "
             "setSize(ESize size);\n    void setLoading(bool loading);\n    void setActiveIcon(int source);\n    void "
             "setDuration(int duration);\n    QSize sizeHint() const override;\n    void setInactiveIcon(int "
             "source);\n    void setValue(const QVariant &value);\n    void setActiveText(const QString &text);\n    "
             "void setActiveColor(const QColor &color);\n    void setInactiveText(const QString &text);\n    void "
             "setActiveValue(const QVariant &value);\n    void setInactiveColor(const QColor &color);\n    void "
             "setInactiveValue(const QVariant &value);\n    void setBeforeChange(std::function<bool()> guard);\n    "
             "void setAsyncBeforeChange(std::function<void(std::function<void(bool)>)> guard);\n\nsignals:\n    void "
             "valueChanged(const QVariant &value);\n    void changeRejected(const QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESwitch(parent); }},
        {QString::fromUtf8("ERate"),
         QString::fromUtf8("form"),
         QString::fromUtf8("评分"),
         QString::fromUtf8("Rate"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ERate(parent);\nif (auto *rate = qobject_cast<ERate *>(widget))\n        rate->setValue(3);"),
         QString::fromUtf8(
             "class ERate : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(int currentIcon READ currentIcon)\n"
             "    Q_PROPERTY(qreal currentScore READ currentScore)\n"
             "    Q_PROPERTY(QColor currentColor READ currentColor)\n"
             "    Q_PROPERTY(int max READ maximum WRITE setMaximum)\n"
             "    Q_PROPERTY(int maximum READ maximum WRITE setMaximum)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(qreal spacing READ spacing WRITE setSpacing)\n"
             "    Q_PROPERTY(QStringList texts READ texts WRITE setTexts)\n"
             "    Q_PROPERTY(int halfIcon READ halfIcon WRITE setHalfIcon)\n"
             "    Q_PROPERTY(int voidIcon READ voidIcon WRITE setVoidIcon)\n"
             "    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)\n"
             "    Q_PROPERTY(bool showText READ showText WRITE setShowText)\n"
             "    Q_PROPERTY(bool allowHalf READ allowHalf WRITE setAllowHalf)\n"
             "    Q_PROPERTY(bool clearable READ clearable WRITE setClearable)\n"
             "    Q_PROPERTY(bool showScore READ showScore WRITE setShowScore)\n"
             "    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)\n"
             "    Q_PROPERTY(QColor voidColor READ voidColor WRITE setVoidColor)\n"
             "    Q_PROPERTY(qreal hoverValue READ hoverValue WRITE setHoverValue)\n"
             "    Q_PROPERTY(QVariant icons READ iconSettings WRITE setIconSettings)\n"
             "    Q_PROPERTY(QColor activeColor READ activeColor WRITE setActiveColor)\n"
             "    Q_PROPERTY(QVariant colors READ colorSettings WRITE setColorSettings)\n"
             "    Q_PROPERTY(qreal lowThreshold READ lowThreshold WRITE setLowThreshold)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(qreal highThreshold READ highThreshold WRITE setHighThreshold)\n"
             "    Q_PROPERTY(QString scoreTemplate READ scoreTemplate WRITE setScoreTemplate)\n"
             "    Q_PROPERTY(qreal value READ value WRITE setValue NOTIFY valueChanged USER true)\n"
             "    Q_PROPERTY(int disabledVoidIcon READ disabledVoidIcon WRITE setDisabledVoidIcon)\n"
             "    Q_PROPERTY(QColor disabledVoidColor READ disabledVoidColor WRITE setDisabledVoidColor)\n"
             "\n"
             "public:\n"
             "    ~ERate() override;\n"
             "    explicit ERate(QWidget *parent = nullptr);\n"
             "\n"
             "    int maximum() const;\n"
             "    qreal value() const;\n"
             "    int halfIcon() const;\n"
             "    int voidIcon() const;\n"
             "    bool readOnly() const;\n"
             "    bool showText() const;\n"
             "    qreal spacing() const;\n"
             "    bool allowHalf() const;\n"
             "    bool clearable() const;\n"
             "    bool showScore() const;\n"
             "    int currentIcon() const;\n"
             "    qreal hoverValue() const;\n"
             "    void resetCurrentValue();\n"
             "    void setSize(ESize size);\n"
             "    QColor textColor() const;\n"
             "    QColor voidColor() const;\n"
             "    ESize controlSize() const;\n"
             "    QStringList texts() const;\n"
             "    QColor activeColor() const;\n"
             "    qreal currentScore() const;\n"
             "    qreal lowThreshold() const;\n"
             "    void setValue(qreal value);\n"
             "    bool validateEvent() const;\n"
             "    QColor currentColor() const;\n"
             "    qreal highThreshold() const;\n"
             "    bool setRating(qreal value);\n"
             "    int disabledVoidIcon() const;\n"
             "    void setHalfIcon(int source);\n"
             "    void setMaximum(int maximum);\n"
             "    void setSpacing(int spacing);\n"
             "    void setVoidIcon(int source);\n"
             "    QVariant iconSettings() const;\n"
             "    QString scoreTemplate() const;\n"
             "    QVariant colorSettings() const;\n"
             "    void setShowText(bool visible);\n"
             "    void setSpacing(qreal spacing);\n"
             "    void setHoverValue(qreal value);\n"
             "    void setReadOnly(bool readOnly);\n"
             "    void setShowScore(bool visible);\n"
             "    QSize sizeHint() const override;\n"
             "    QColor disabledVoidColor() const;\n"
             "    void setAllowHalf(bool allowHalf);\n"
             "    void setClearable(bool clearable);\n"
             "    bool setCurrentValue(qreal value);\n"
             "    void setLowThreshold(qreal value);\n"
             "    void setHighThreshold(qreal value);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setDisabledVoidIcon(int source);\n"
             "    void setIcons(const QList<int> &icons);\n"
             "    void setTextColor(const QColor &color);\n"
             "    void setVoidColor(const QColor &color);\n"
             "    void setTexts(const QStringList &texts);\n"
             "    void setActiveColor(const QColor &color);\n"
             "    void setThresholds(qreal low, qreal high);\n"
             "    void setScoreTemplate(const QString &text);\n"
             "    void setColors(const QList<QColor> &colors);\n"
             "    void setDisabledVoidColor(const QColor &color);\n"
             "    void setIconSettings(const QVariant &settings);\n"
             "    void setColorSettings(const QVariant &settings);\n"
             "\n"
             "signals:\n"
             "    void rated(qreal value);\n"
             "    void valueChanged(qreal value);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERate(parent); }},
        {QString::fromUtf8("ECheckBox"),
         QString::fromUtf8("form"),
         QString::fromUtf8("多选框"),
         QString::fromUtf8("Checkbox"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ECheckBox(parent);\nif (auto *checkbox = qobject_cast<QCheckBox *>(widget))\n        "
                           "if (!qobject_cast<ESwitch *>(checkbox))\n            checkbox->setText(chinese ? "
                           "QStringLiteral(\"接收通知\") : QString(\"Receive notifications\"));"),
         QString::fromUtf8(
             "class ECheckBox : public QCheckBox\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(QColor color READ color WRITE setColor)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)\n"
             "    Q_PROPERTY(QVariant trueValue READ trueValue WRITE setTrueValue)\n"
             "    Q_PROPERTY(int optSize READ indicatorSize WRITE setIndicatorSize)\n"
             "    Q_PROPERTY(QVariant falseValue READ falseValue WRITE setFalseValue)\n"
             "    Q_PROPERTY(int optRadius READ indicatorRadius WRITE setIndicatorRadius)\n"
             "    Q_PROPERTY(bool borderVisible READ borderVisible WRITE setBorderVisible)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)\n"
             "    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged USER true)\n"
             "    Q_PROPERTY(Qt::CheckState checkState READ checkState WRITE setCheckState NOTIFY checkStateNotify)\n"
             "\n"
             "public:\n"
             "    explicit ECheckBox(QWidget *parent = nullptr);\n"
             "    explicit ECheckBox(const QString &text, QWidget *parent = nullptr);\n"
             "\n"
             "    void toggle();\n"
             "    QColor color() const;\n"
             "    QVariant value() const;\n"
             "    void setSize(ESize size);\n"
             "    EStyle styleType() const;\n"
             "    ESize controlSize() const;\n"
             "    int indicatorSize() const;\n"
             "    bool borderVisible() const;\n"
             "    QVariant trueValue() const;\n"
             "    bool validateEvent() const;\n"
             "    QVariant falseValue() const;\n"
             "    int indicatorRadius() const;\n"
             "    void setChecked(bool checked);\n"
             "    void setIndicatorSize(int size);\n"
             "    void setStyleType(EStyle style);\n"
             "    QSize sizeHint() const override;\n"
             "    Qt::CheckState checkState() const;\n"
             "    void setColor(const QColor &color);\n"
             "    void setBorderVisible(bool visible);\n"
             "    void setIndicatorRadius(int radius);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setCheckState(Qt::CheckState state);\n"
             "    void setTrueValue(const QVariant &value);\n"
             "    void setFalseValue(const QVariant &value);\n"
             "    void setNextCheckState(std::function<Qt::CheckState()> nextState);\n"
             "\n"
             "signals:\n"
             "    void canceled();\n"
             "    void checkedChanged();\n"
             "    void checkStateNotify();\n"
             "    void valueChanged(const QVariant &value);\n"
             "    void nextCheckStateFailed(const QString &message);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ECheckBox(parent); }},
        {QString::fromUtf8("ESelect"),
         QString::fromUtf8("form"),
         QString::fromUtf8("选择器"),
         QString::fromUtf8("Select"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "ESelect(parent);\nif (auto *select = qobject_cast<ESelect *>(widget))\n        if "
             "(!qobject_cast<ETimeSelect *>(select))\n        {\n            select->addItems(options);\n            "
             "select->setFilterable(true);\n        }"),
         QString::fromUtf8(
             "class ESelect : public QComboBox\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariant value READ value WRITE "
             "setValue NOTIFY valueChanged)\n\npublic:\n    explicit ESelect(QWidget *parent = nullptr);\n\n    void "
             "open();\n    void close();\n    void clearValue();\n    bool empty() const;\n    bool loading() const;\n "
             "   bool requestRemote();\n    bool multiple() const;\n    QString query() const;\n    QVariant value() "
             "const;\n    bool chooseHighlighted();\n    void setSize(ESize size);\n    int multipleLimit() const;\n   "
             " QVariantList options() const;\n    void setPrefixIcon(int icon);\n    void setRemote(bool enabled);\n   "
             " void setLoading(bool loading);\n    QVariant valueOnClear() const;\n    void setMultiple(bool "
             "enabled);\n    QSize sizeHint() const override;\n    QVariantList emptyValues() const;\n    void "
             "setAllowCreate(bool enabled);\n    void setClearable(bool clearable);\n    void setCollapseTags(bool "
             "enabled);\n    void setDebounce(int milliseconds);\n    void setMultipleLimit(int maximum);\n    bool "
             "highlightOption(int direction);\n    QVariantList selectedValues() const;\n    void setFilterable(bool "
             "filterable);\n    void setQuery(const QString &query);\n    QVariantList visibleOptions() const;\n    "
             "void setMaxCollapseTags(int maximum);\n    void setPopupFooter(QWidget *widget);\n    void "
             "setPopupHeader(QWidget *widget);\n    void setReserveKeyword(bool enabled);\n    void setValue(const "
             "QVariant &value);\n    void setValueKey(const QString &key);\n    void setTextRole(const QString "
             "&role);\n    void setValueRole(const QString &role);\n    bool hasHeightForWidth() const override;\n    "
             "bool removeValue(const QVariant &value);\n    void setIndentRole(const QString &role);\n    void "
             "setNoDataText(const QString &text);\n    void setLoadingText(const QString &text);\n    void "
             "setNoMatchText(const QString &text);\n    void setValueOnClear(const QVariant &value);\n    int "
             "heightForWidth(int width) const override;\n    bool isSelected(const QVariant &value) const;\n    void "
             "setOptions(const QVariantList &options);\n    void setPlaceholderText(const QString &text);\n    QString "
             "labelFor(const QVariant &value) const;\n    virtual bool selectValue(const QVariant &value);\n    void "
             "setEmptyValues(const QVariantList &values);\n    void setOptionDelegate(QAbstractItemDelegate "
             "*delegate);\n    void setValueOnClear(std::function<QVariant()> factory);\n    void "
             "setValidationState(int state, const QString &message = QString());\n    void "
             "setFilterMethod(std::function<bool(const QString &, const QVariant &)> filter);\n    void "
             "setTagDelegate(std::function<QWidget *(const QVariant &, const QString &, QWidget *)> factory);\n    "
             "void setRemoteMethod(\n        std::function<void(const QString &, std::function<void(const QVariantList "
             "&, const QString &)>)> method);\n\nsignals:\n    void cleared();\n    void loadingChanged(bool "
             "loading);\n    void changed(const QVariant &value);\n    void popupVisibleChanged(bool visible);\n    "
             "void removedTag(const QVariant &value);\n    void queryChanged(const QString &query);\n    void "
             "valueChanged(const QVariant &value);\n    void searchFailed(const QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESelect(parent); }},
        {QString::fromUtf8("EUpload"),
         QString::fromUtf8("form"),
         QString::fromUtf8("上传"),
         QString::fromUtf8("Upload"),
         QString::fromUtf8("#include <EUpload.h>\n\nauto *control = new EUI::EUpload(parent);"),
         QString::fromUtf8(
             "class EUpload : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool uploading READ busy NOTIFY "
             "busyChanged)\n    Q_PROPERTY(QVariantList fileList READ fileList WRITE setFileList NOTIFY "
             "fileListChanged)\n\npublic:\n    ~EUpload() override;\n    explicit EUpload(QWidget *parent = "
             "nullptr);\n\n    void open();\n    void abort();\n    bool submit();\n    bool busy() const;\n    void "
             "clearFiles();\n    bool upload(int index);\n    bool preview(int index);\n    void setLimit(int "
             "limit);\n    bool abortFile(int index);\n    QStringList files() const;\n    QString lastError() "
             "const;\n    bool removeFile(int index);\n    void setDrag(bool enabled);\n    QVariantList fileList() "
             "const;\n    void setMultiple(bool enabled);\n    void setAction(const QUrl &url);\n    void "
             "setDirectory(bool enabled);\n    void setAutoUpload(bool enabled);\n    void setMaxFileSize(qint64 "
             "bytes);\n    void setPictureCardSize(int size);\n    void setShowFileList(bool visible);\n    void "
             "setTipWidget(QWidget *widget);\n    void setAccept(const QString &accept);\n    void setData(const "
             "QVariantMap &data);\n    void setListType(const QString &type);\n    void setMethod(const QString "
             "&method);\n    void setWithCredentials(bool enabled);\n    void setContentWidget(QWidget *widget);\n    "
             "void setFieldName(const QString &name);\n    void setTriggerWidget(QWidget *widget);\n    bool "
             "addFiles(const QStringList &paths);\n    void setFileList(const QVariantList &files);\n    bool "
             "clearFiles(const QStringList &statuses);\n    bool addDirectories(const QStringList &paths);\n    void "
             "setNameFilters(const QStringList &filters);\n    bool addFileEntries(const QVariantList &entries);\n    "
             "void setHeaders(const QMap<QByteArray, QByteArray> &headers);\n    void "
             "setBeforeUpload(std::function<bool(const QVariantMap &)> before);\n    void "
             "setHttpRequest(std::function<std::function<void()>(const EUploadRequest &)> request);\n    void "
             "setBeforeRemove(std::function<bool(const QVariantMap &, const QVariantList &)> before);\n    void "
             "setFileDelegate(std::function<QWidget *(const QVariantMap &, int, QWidget *)> factory);\n    void "
             "setDataProvider(\n        std::function<void(const QVariantMap &, std::function<void(const QVariantMap "
             "&, const QString &)>)> provider);\n    void setBeforeUploadAsync(\n        std::function<void(const "
             "QVariantMap &, std::function<void(bool, const QVariantMap &, const QString &)>)>\n            before);\n "
             "   void setBeforeRemoveAsync(\n        std::function<void(const QVariantMap &, const QVariantList &, "
             "std::function<void(bool, const QString &)>)>\n            before);\n\nsignals:\n    void changed();\n    "
             "void busyChanged(bool busy);\n    void rejected(const QString &message);\n    void removed(const "
             "QVariantMap &file);\n    void previewed(const QVariantMap &file);\n    void selected(const QVariantList "
             "&files);\n    void fileListChanged(const QVariantList &files);\n    void failed(const QString &file, "
             "const QString &error);\n    void progress(const QString &file, qint64 sent, qint64 total);\n    void "
             "uploadProgress(const QVariantMap &file, qreal percentage);\n    void succeeded(const QString &file, "
             "const QByteArray &response);\n    void exceeded(const QStringList &paths, const QVariantList &files);\n  "
             "  void fileChanged(const QVariantMap &file, const QVariantList &files);\n};"),
         [](QWidget *parent) -> QWidget * { return new EUpload(parent); }},
        {QString::fromUtf8("EMention"),
         QString::fromUtf8("form"),
         QString::fromUtf8("提及"),
         QString::fromUtf8("Mention"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EMention(parent);\nif (auto *input = qobject_cast<ETextArea *>(widget))\n        "
             "input->setPlaceholderText(chinese ? QStringLiteral(\"输入多行内容…\") : QString(\"Enter multiple "
             "lines…\"));\nif (auto *mention = qobject_cast<EMention *>(widget))\n    {\n        "
             "mention->setSuggestions({\"Alice\", \"Bob\", \"Carol\"});\n        mention->setPlaceholderText(chinese ? "
             "QStringLiteral(\"输入 @ 提及成员\") : QString(\"Type @ to mention someone\"));\n    }"),
         QString::fromUtf8(
             "class EMention : public ETextArea\n{\n    Q_OBJECT\n    Q_PROPERTY(QString text READ text WRITE "
             "setText)\n\npublic:\n    explicit EMention(QWidget *parent = nullptr);\n\n    void open();\n    void "
             "close();\n    bool removeWhole();\n    bool loading() const;\n    QString text() const;\n    bool "
             "choose(int index);\n    QVariantMap token() const;\n    void setOffset(int offset);\n    int "
             "mentionPosition() const;\n    void setWhole(bool enabled);\n    QString activePrefix() const;\n    bool "
             "dropdownVisible() const;\n    QVariantList matches() const;\n    void setLoading(bool loading);\n    "
             "void setPopupWidth(int width);\n    void setShowArrow(bool visible);\n    void setText(const QString "
             "&text);\n    void setType(const QString &type);\n    void setPopupMaxHeight(int height);\n    void "
             "setFilterEnabled(bool enabled);\n    void setFitInputWidth(bool enabled);\n    void setSplit(const "
             "QString &split);\n    void setFooterWidget(QWidget *widget);\n    void setHeaderWidget(QWidget "
             "*widget);\n    void setPrefix(const QString &prefix);\n    void setLoadingWidget(QWidget *widget);\n    "
             "void setProps(const QVariantMap &props);\n    void setPlacement(const QString &placement);\n    void "
             "setOptions(const QVariantList &options);\n    void setPrefixes(const QStringList &prefixes);\n    void "
             "setSuggestions(const QStringList &suggestions);\n    void setOptionDelegate(QAbstractItemDelegate "
             "*delegate);\n    void setCheckIsWhole(std::function<bool(const QString &, const QString &)> check);\n    "
             "void setFilterOption(std::function<bool(const QString &, const QVariant &)> filter);\n\nsignals:\n    "
             "void mentioned(const QString &value);\n    void popupVisibleChanged(bool visible);\n    void "
             "selected(const QVariant &value, const QString &prefix);\n    void searched(const QString &pattern, const "
             "QString &prefix);\n    void wholeRemoved(const QString &pattern, const QString &prefix);\n};"),
         [](QWidget *parent) -> QWidget * { return new EMention(parent); }},
        {QString::fromUtf8("ECaptcha"),
         QString::fromUtf8("form"),
         QString::fromUtf8("图片验证码"),
         QString::fromUtf8("Captcha"),
         QString::fromUtf8("#include <ECaptcha.h>\n\nauto *control = new EUI::ECaptcha(parent);"),
         QString::fromUtf8(
             "class ECaptcha : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QColor color READ color WRITE setColor "
             "NOTIFY changed)\n    Q_PROPERTY(int length READ length WRITE setLength NOTIFY changed)\n    "
             "Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor NOTIFY "
             "changed)\n\npublic:\n    explicit ECaptcha(QWidget *parent = nullptr);\n\n    void refresh();\n    int "
             "length() const;\n    QString code() const;\n    QColor color() const;\n    void setLength(int length);\n "
             "   QColor backgroundColor() const;\n    QSize sizeHint() const override;\n    void setColor(const QColor "
             "&color);\n    bool verify(const QString &value) const;\n    void setBackgroundColor(const QColor "
             "&color);\n    bool validate(const QString &value, bool caseSensitive = false) const;\n\nsignals:\n    "
             "void changed();\n    void refreshed();\n};"),
         [](QWidget *parent) -> QWidget * { return new ECaptcha(parent); }},
        {QString::fromUtf8("ETransfer"),
         QString::fromUtf8("form"),
         QString::fromUtf8("穿梭框"),
         QString::fromUtf8("Transfer"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::ETransfer(parent);\n"),
         QString::fromUtf8(
             "class ETransfer : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariantList value READ value WRITE "
             "setValue NOTIFY valueChanged)\n\npublic:\n    explicit ETransfer(QWidget *parent = nullptr);\n\n    "
             "QVariantList data() const;\n    QVariantList value() const;\n    void setDraggable(bool enabled);\n    "
             "QStringList selectedKeys() const;\n    void setFilterable(bool enabled);\n    void setReorderable(bool "
             "enabled);\n    void setData(const QVariantList &data);\n    void setItems(const QStringList &items);\n   "
             " void setProps(const QVariantMap &props);\n    bool moveSelection(bool right, int delta);\n    "
             "QVariantList panelData(bool right) const;\n    bool reorder(bool right, int from, int to);\n    void "
             "setValue(const QVariantList &value);\n    void setTargetOrder(const QString &order);\n    QVariantList "
             "checkedKeys(bool right) const;\n    void setSelectedKeys(const QStringList &keys);\n    bool move(const "
             "QVariantList &keys, bool toRight);\n    void setFooterWidget(bool right, QWidget *widget);\n    void "
             "setFilterText(bool right, const QString &text);\n    void setOptionDelegate(QAbstractItemDelegate "
             "*delegate);\n    void setTitles(const QString &left, const QString &right);\n    void checkKey(const "
             "QVariant &key, bool checked, bool right);\n    void setFilterMethod(std::function<bool(const QString &, "
             "const QVariantMap &)> filter);\n\nsignals:\n    void reordered(bool right);\n    void changed(const "
             "QStringList &keys);\n    void valueChanged(const QVariantList &value);\n    void moved(const "
             "QVariantList &value, const QString &direction, const QVariantList &keys);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETransfer(parent); }},
        {QString::fromUtf8("ECascader"),
         QString::fromUtf8("form"),
         QString::fromUtf8("级联选择"),
         QString::fromUtf8("Cascader"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new "
                           "EUI::ECascader(parent);\ncontrol->setOptions({QVariantMap{{\"value\", \"qt\"}, {\"label\", "
                           "\"Qt Widgets\"}}});\n"),
         QString::fromUtf8(
             "class ECascader : public ETreeSelect\n{\n    Q_OBJECT\n\npublic:\n    explicit ECascader(QWidget *parent "
             "= nullptr);\n\n    void clearSelection();\n    bool emitPath() const;\n    QVariantList nodePaths() "
             "const;\n    void setEmitPath(bool enabled);\n    QVariantList expandedPath() const;\n    QVariantList "
             "filteredPaths() const;\n    void setCheckStrictly(bool enabled);\n    void setValueRole(const QString "
             "&role);\n    bool commitPath(const QVariantList &path);\n    void setSeparator(const QString "
             "&separator);\n    void setOptions(const QVariantList &options);\n    void setExpandTrigger(const QString "
             "&trigger);\n    bool isChecked(const QVariantList &path) const;\n    int checkedState(const QVariantList "
             "&path) const;\n    bool selectValue(const QVariant &value) override;\n    bool checkPath(const "
             "QVariantList &path, bool checked);\n    void setNodeDelegate(QAbstractItemDelegate *delegate);\n    bool "
             "selectLevel(int level, int index, bool expandOnly = false);\n    void "
             "setFilterMethod(std::function<bool(const QVariantMap &, const QString &)> filter);\n    void "
             "setLazyLoad(\n        std::function<void(const QVariantMap &, std::function<void(const QVariantList &, "
             "const QString &)>)> load);\n\nsignals:\n    void selected(const QVariant &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECascader(parent); }},
        {QString::fromUtf8("EInputTag"),
         QString::fromUtf8("form"),
         QString::fromUtf8("标签输入"),
         QString::fromUtf8("Input tag"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nauto *control = new EUI::EInputTag(parent);\ncontrol->setValues({\"Vue\", "
             "\"React\"});\ncontrol->setClearable(true);"),
         QString::fromUtf8(
             "class EInputTag : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(int maximum READ maximum WRITE "
             "setMaximum)\n    Q_PROPERTY(bool closable READ closable WRITE setClosable)\n    Q_PROPERTY(bool "
             "clearable READ clearable WRITE setClearable)\n    Q_PROPERTY(bool draggable READ draggable WRITE "
             "setDraggable)\n    Q_PROPERTY(QString delimiter READ delimiter WRITE setDelimiter)\n    Q_PROPERTY(int "
             "validationState READ validationState WRITE setValidationState)\n    Q_PROPERTY(QString validationMessage "
             "READ validationMessage WRITE setValidationMessage)\n    Q_PROPERTY(QStringList values READ values WRITE "
             "setValues NOTIFY valuesChanged USER true)\n\npublic:\n    explicit EInputTag(QWidget *parent = "
             "nullptr);\n\n    bool clear();\n    int maximum() const;\n    bool closable() const;\n    bool "
             "clearable() const;\n    bool draggable() const;\n    EInput *editor() const;\n    void setSize(ESize "
             "size);\n    QString delimiter() const;\n    bool removeTag(int index);\n    QStringList values() "
             "const;\n    int validationState() const;\n    void setMaximum(int maximum);\n    void setTrigger(Qt::Key "
             "key);\n    bool moveTag(int from, int to);\n    void setClosable(bool closable);\n    QSize sizeHint() "
             "const override;\n    bool addTag(const QString &text);\n    void setClearable(bool clearable);\n    void "
             "setDraggable(bool draggable);\n    QString validationMessage() const;\n    void setValidationState(int "
             "state);\n    void setPrefixWidget(QWidget *widget);\n    void setSuffixWidget(QWidget *widget);\n    "
             "bool hasHeightForWidth() const override;\n    void setValues(const QStringList &values);\n    void "
             "setDelimiter(const QString &delimiter);\n    int heightForWidth(int width) const override;\n    void "
             "setPlaceholderText(const QString &text);\n    void setValidationMessage(const QString &message);\n    "
             "void setCollapseTags(bool collapse, int maximum = 1);\n    void setTagDelegate(std::function<QWidget "
             "*(const QString &, int, QWidget *)> factory);\n\nsignals:\n    void cleared();\n    void added(const "
             "QString &tag);\n    void removed(const QString &tag);\n    void reordered(int from, int to);\n    void "
             "valuesChanged(const QStringList &values);\n};"),
         [](QWidget *parent) -> QWidget * { return new EInputTag(parent); }},
        {QString::fromUtf8("EKnob"),
         QString::fromUtf8("form"),
         QString::fromUtf8("旋钮"),
         QString::fromUtf8("Knob"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EKnob(parent);\nif (auto *knob = qobject_cast<EKnob *>(widget))\n        knob->setValue(65);"),
         QString::fromUtf8(
             "class EKnob : public QDial\n{\n    Q_OBJECT\n    Q_PROPERTY(bool readOnly READ isReadOnly WRITE "
             "setReadOnly)\n    Q_PROPERTY(double numberValue READ numberValue WRITE setNumberValue NOTIFY "
             "numberValueChanged USER true)\n\npublic:\n    explicit EKnob(QWidget *parent = nullptr);\n\n    bool "
             "isReadOnly() const;\n    double numberStep() const;\n    double numberValue() const;\n    double "
             "numberMaximum() const;\n    double numberMinimum() const;\n    void setStrokeWidth(int width);\n    void "
             "setNumberStep(double step);\n    void setReadOnly(bool readOnly);\n    QSize sizeHint() const "
             "override;\n    void setNumberValue(double value);\n    void setColor(const QColor &color);\n    void "
             "setSuffix(const QString &suffix);\n    void setNumberRange(double from, double to);\n\nsignals:\n    "
             "void moved(int value);\n    void numberMoved(double value);\n    void numberValueChanged(double "
             "value);\n};"),
         [](QWidget *parent) -> QWidget * { return new EKnob(parent); }},
        {QString::fromUtf8("EDatePicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("日期选择"),
         QString::fromUtf8("Date picker"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::EDatePicker(parent);\n"),
         QString::fromUtf8(
             "class EDatePicker : public EInput\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariant value READ value WRITE "
             "setValue NOTIFY valueChanged)\n\npublic:\n    explicit EDatePicker(QWidget *parent = nullptr);\n\n    "
             "void open();\n    void close();\n    bool confirm();\n    void clearValue();\n    QDate date() const;\n  "
             "  bool isRange() const;\n    QString type() const;\n    bool multiple() const;\n    QVariant value() "
             "const;\n    QDateTime dateTime() const;\n    void setIsRange(bool range);\n    void setShowNow(bool "
             "visible);\n    QVariant valueOnClear() const;\n    EDatePickerPanel *panel() const;\n    void "
             "setDate(const QDate &date);\n    QSize sizeHint() const override;\n    QVariantList emptyValues() "
             "const;\n    void setShowFooter(bool visible);\n    void setSinglePanel(bool single);\n    void "
             "setShowConfirm(bool visible);\n    void setType(const QString &type);\n    EDatePickerPanel *endPanel() "
             "const;\n    void setArrowControl(bool enabled);\n    void setUnlinkPanels(bool unlinked);\n    void "
             "setShowWeekNumber(bool visible);\n    void setValue(const QVariant &value);\n    bool commitInput(const "
             "QString &text);\n    void setFormat(const QString &format);\n    bool commitDate(const QVariant "
             "&value);\n    void setMaximumDate(const QDate &date);\n    void setMaximumTime(const QTime &time);\n    "
             "void setMinimumDate(const QDate &date);\n    void setMinimumTime(const QTime &time);\n    void "
             "setAutomaticDropdown(bool enabled);\n    void setDateTime(const QDateTime &date);\n    void "
             "setDateFormat(const QString &format);\n    void setDefaultTime(const QVariant &time);\n    void "
             "setTimeFormat(const QString &format);\n    bool selectDateTime(const QVariant &value);\n    void "
             "setValueFormat(const QString &format);\n    void setDefaultValue(const QVariant &value);\n    void "
             "setPlacement(const QString &placement);\n    void setValueOnClear(const QVariant &value);\n    void "
             "setDisplayFormat(const QString &format);\n    void setEmptyValues(const QVariantList &values);\n    void "
             "setRangeSeparator(const QString &separator);\n    void setShortcuts(const QVariantList &shortcuts);\n    "
             "void setValueOnClear(std::function<QVariant()> factory);\n    void setFallbackPlacements(const "
             "QStringList &placements);\n    void setDisabledDate(std::function<bool(const QDate &)> disabled);\n    "
             "void setRangePlaceholders(const QString &start, const QString &end);\n    bool selectDateTimeRange(const "
             "QVariant &start, const QVariant &end);\n    void setCellDelegate(std::function<QWidget *(const QDate &, "
             "bool, bool, QWidget *)> factory);\n    void setDisabledHours(std::function<QList<int>(const QString &, "
             "const QVariant &)> disabled);\n    bool isValidDateTime(const QVariant &value, const QString &role = "
             "QStringLiteral(\"start\")) const;\n    void setDisabledMinutes(std::function<QList<int>(int, const "
             "QString &, const QVariant &)> disabled);\n    void setDisabledSeconds(std::function<QList<int>(int, int, "
             "const QString &, const QVariant &)> disabled);\n\nsignals:\n    void picked(const QVariant &value);\n    "
             "void changed(const QVariant &value);\n    void popupVisibleChanged(bool visible);\n    void "
             "inputRejected(const QString &text);\n    void valueChanged(const QVariant &value);\n    void "
             "calendarChanged(const QVariant &value);\n    void viewChanged(const QDate &date, const QString "
             "&mode);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDatePicker(parent); }},
        {QString::fromUtf8("EInputOtp"),
         QString::fromUtf8("form"),
         QString::fromUtf8("验证码输入"),
         QString::fromUtf8("Input OTP"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new "
                           "EUI::EInputOtp(parent);\ncontrol->setLength(6);\ncontrol->setValue(\"123\");"),
         QString::fromUtf8(
             "class EInputOtp : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(int length READ length WRITE "
             "setLength)\n    Q_PROPERTY(bool masked READ masked WRITE setMasked)\n    Q_PROPERTY(bool numericOnly "
             "READ numericOnly WRITE setNumericOnly)\n    Q_PROPERTY(QString value READ value WRITE setValue NOTIFY "
             "valueChanged USER true)\n\npublic:\n    explicit EInputOtp(QWidget *parent = nullptr);\n\n    void "
             "clear();\n    int length() const;\n    bool masked() const;\n    QString text() const;\n    QString "
             "value() const;\n    bool numericOnly() const;\n    void setSize(ESize size);\n    void setLength(int "
             "length);\n    void setMasked(bool masked);\n    QSize sizeHint() const override;\n    void setText(const "
             "QString &text);\n    void setValue(const QString &value);\n    void setNumericOnly(bool numericOnly);\n  "
             "  bool inputAt(int index, const QString &text);\n\nsignals:\n    void completed(const QString &code);\n  "
             "  void valueChanged(const QString &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new EInputOtp(parent); }},
        {QString::fromUtf8("ETimePicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("时间选择"),
         QString::fromUtf8("Time picker"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::ETimePicker(parent);\n"),
         QString::fromUtf8(
             "class ETimePicker : public EInput\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariant value READ value WRITE "
             "setValue NOTIFY valueChanged)\n\npublic:\n    explicit ETimePicker(QWidget *parent = nullptr);\n\n    "
             "void open();\n    void close();\n    bool confirm();\n    void clearValue();\n    QTime time() const;\n  "
             "  bool isRange() const;\n    QVariant value() const;\n    bool draftValid() const;\n    void "
             "setIsRange(bool range);\n    QVariant valueOnClear() const;\n    void setTime(const QTime &time);\n    "
             "QSize sizeHint() const override;\n    QVariantList emptyValues() const;\n    void setSaveOnBlur(bool "
             "enabled);\n    void setRole(const QString &role);\n    void setShowSeconds(bool visible);\n    void "
             "setArrowControl(bool enabled);\n    void setValue(const QVariant &value);\n    bool commitInput(const "
             "QString &text);\n    bool selectTime(const QVariant &time);\n    void setFormat(const QString "
             "&format);\n    void setMaximumTime(const QTime &time);\n    void setMinimumTime(const QTime &time);\n    "
             "void setValueFormat(const QString &format);\n    void setComparingDate(const QVariant &date);\n    void "
             "setDefaultValue(const QVariant &value);\n    void setPlacement(const QString &placement);\n    void "
             "setValueOnClear(const QVariant &value);\n    void setDisplayFormat(const QString &format);\n    void "
             "setEmptyValues(const QVariantList &values);\n    void setRangeSeparator(const QString &separator);\n    "
             "void setValueOnClear(std::function<QVariant()> factory);\n    void setFallbackPlacements(const "
             "QStringList &placements);\n    bool selectRange(const QVariant &start, const QVariant &end);\n    void "
             "setRangePlaceholders(const QString &start, const QString &end);\n    QTime draftTime(const QString "
             "&which = QStringLiteral(\"start\")) const;\n    bool isValidTime(const QVariant &time, const QString "
             "&which = QStringLiteral(\"start\")) const;\n    void setDisabledHours(std::function<QList<int>(const "
             "QString &, const QVariant &)> disabled);\n    void setDisabledMinutes(std::function<QList<int>(int, "
             "const QString &, const QVariant &)> disabled);\n    bool setDraft(int part, int number, const QString "
             "&which = QStringLiteral(\"start\"), int direction = 0);\n    void "
             "setDisabledSeconds(std::function<QList<int>(int, int, const QString &, const QVariant &)> "
             "disabled);\n\nsignals:\n    void picked(const QVariant &value);\n    void changed(const QVariant "
             "&value);\n    void popupVisibleChanged(bool visible);\n    void inputRejected(const QString &text);\n    "
             "void valueChanged(const QVariant &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETimePicker(parent); }},
        {QString::fromUtf8("ELabel"),
         QString::fromUtf8("form"),
         QString::fromUtf8("关联标签"),
         QString::fromUtf8("Label"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ELabel(parent);\nif (auto *label = qobject_cast<ELabel *>(widget))\n        "
                           "label->setText(chinese ? QStringLiteral(\"姓名\") : QString(\"Name\"));"),
         QString::fromUtf8("class ELabel : public EText\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)\n"
             "    Q_PROPERTY(QWidget *target READ target WRITE setTarget NOTIFY targetChanged)\n"
             "\n"
             "public:\n"
             "    explicit ELabel(QWidget *parent = nullptr);\n"
             "\n"
             "    bool activate();\n"
             "    QWidget *target() const;\n"
             "    void setTarget(QWidget *target);\n"
             "    void setText(const QString &text);\n"
             "\n"
             "signals:\n"
             "    void activated();\n"
             "    void targetChanged(QWidget *target);\n"
             "    void textChanged(const QString &text);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ELabel(parent); }},
        {QString::fromUtf8("ETimeSelect"),
         QString::fromUtf8("form"),
         QString::fromUtf8("时间下拉"),
         QString::fromUtf8("Time select"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::ETimeSelect(parent);\n"),
         QString::fromUtf8(
             "class ETimeSelect : public ESelect\n{\n    Q_OBJECT\n\npublic:\n    explicit ETimeSelect(QWidget *parent "
             "= nullptr);\n\n    void setEditable(bool editable);\n    QStringList timeOptions() const;\n    bool "
             "commitInput(const QString &text);\n    void setFormat(const QString &format);\n    void "
             "setIncludeEndTime(bool included);\n    void setMaximumTime(const QTime &time);\n    void "
             "setMinimumTime(const QTime &time);\n    QString optionLabel(const QString &time) const;\n    bool "
             "setRange(const QTime &start, const QTime &end, int stepMinutes = 30);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETimeSelect(parent); }},
        {QString::fromUtf8("ETreeSelect"),
         QString::fromUtf8("form"),
         QString::fromUtf8("树形选择"),
         QString::fromUtf8("Tree select"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new "
                           "EUI::ETreeSelect(parent);\ncontrol->setNodes({QVariantMap{{\"value\", \"qt\"}, {\"label\", "
                           "\"Qt Widgets\"}}});\n"),
         QString::fromUtf8(
             "class ETreeSelect : public ESelect\n{\n    Q_OBJECT\n\npublic:\n    explicit ETreeSelect(QWidget *parent "
             "= nullptr);\n\n    bool lazy() const;\n    void setLazy(bool lazy);\n    QVariantList nodes() const;\n   "
             " void setLeavesOnly(bool enabled);\n    QVariantList treeOptions() const;\n    QVariantList "
             "expandedKeys() const;\n    bool loadNode(const QVariant &key);\n    void setShowCheckbox(bool "
             "visible);\n    void setCheckStrictly(bool enabled);\n    void setNodeKey(const QString &role);\n    void "
             "setDefaultExpandAll(bool enabled);\n    void setLabelRole(const QString &role);\n    void setNodes(const "
             "QVariantList &nodes);\n    bool toggleExpanded(const QVariant &key);\n    void setChildrenRole(const "
             "QString &role);\n    int checkedState(const QVariant &key) const;\n    void setCacheData(const "
             "QVariantList &nodes);\n    bool selectValue(const QVariant &key) override;\n    void "
             "setExpandedKeys(const QVariantList &keys);\n    bool checkNode(const QVariant &key, bool checked);\n    "
             "void setNodeDelegate(QAbstractItemDelegate *delegate);\n    void "
             "setFilterNodeMethod(std::function<bool(const QString &, const QVariantMap &)> filter);\n    void\n    "
             "setLoad(std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString "
             "&)>)> load);\n\nsignals:\n    void nodesChanged();\n    void loadFailed(const QString &message);\n    "
             "void nodeExpanded(const QVariant &key, bool expanded);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETreeSelect(parent); }},
        {QString::fromUtf8("EAutocomplete"),
         QString::fromUtf8("form"),
         QString::fromUtf8("自动补全"),
         QString::fromUtf8("Autocomplete"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "EAutocomplete(parent);\nif (auto *input = qobject_cast<EInput *>(widget))\n        "
             "input->setPlaceholderText(chinese ? QStringLiteral(\"请输入内容\") : QString(\"Enter text\"));\nif (auto "
             "*input = qobject_cast<EAutocomplete *>(widget))\n        input->setSuggestions(options);"),
         QString::fromUtf8(
             "class EAutocomplete : public EInput\n{\n    Q_OBJECT\n\npublic:\n    explicit EAutocomplete(QWidget "
             "*parent = nullptr);\n\n    void open();\n    void close();\n    bool loading() const;\n    bool "
             "choose(int index);\n    bool highlight(int index);\n    void setOffset(int offset);\n    int "
             "highlightedIndex() const;\n    void setPopupWidth(int width);\n    void setShowArrow(bool visible);\n    "
             "void setHideLoading(bool hidden);\n    QVariantList suggestions() const;\n    bool getData(const QString "
             "&query);\n    void setDebounce(int milliseconds);\n    void setPopupMaxHeight(int height);\n    void "
             "setFitInputWidth(bool enabled);\n    void setLoopNavigation(bool enabled);\n    void "
             "setTriggerOnFocus(bool trigger);\n    void setFooterWidget(QWidget *widget);\n    void "
             "setHeaderWidget(QWidget *widget);\n    void setTextRole(const QString &role);\n    void "
             "setLoadingWidget(QWidget *widget);\n    void setHighlightFirstItem(bool enabled);\n    void "
             "setModel(const QVariantList &model);\n    void setSelectWhenUnmatched(bool enabled);\n    void "
             "setPlacement(const QString &placement);\n    void setSuggestions(const QStringList &suggestions);\n    "
             "void setOptionDelegate(QAbstractItemDelegate *delegate);\n    void "
             "setFetchSuggestions(std::function<void(const QString &, std::function<void(const QVariantList &)>)> "
             "fetch);\n\nsignals:\n    void loadingChanged(bool loading);\n    void selected(const QVariant &value);\n "
             "   void searchFailed(const QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new EAutocomplete(parent); }},
        {QString::fromUtf8("EColorPicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("颜色选择"),
         QString::fromUtf8("Color picker"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *picker = new "
                           "EUI::EColorPicker(parent);\npicker->setShowAlpha(true);\npicker->setColorFormat(\"rgb\");"
                           "\npicker->setValue(\"#80409eff\");"),
         QString::fromUtf8("class EColorPicker : public EButton\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int currentStop READ currentStop WRITE setCurrentStop)\n"
             "    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)\n"
             "    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)\n"
             "    Q_PROPERTY(qreal gradientAngle READ gradientAngle NOTIFY gradientChanged)\n"
             "    Q_PROPERTY(bool gradientEnabled READ gradientEnabled WRITE setGradientEnabled)\n"
             "    Q_PROPERTY(QVariantList gradientStops READ gradientStops NOTIFY gradientChanged)\n"
             "\n"
             "public:\n"
             "    explicit EColorPicker(QWidget *parent = nullptr);\n"
             "\n"
             "    void open();\n"
             "    bool clear();\n"
             "    void close();\n"
             "    bool cancel();\n"
             "    bool confirm();\n"
             "    bool empty() const;\n"
             "    QColor color() const;\n"
             "    QVariant value() const;\n"
             "    int currentStop() const;\n"
             "    bool popupVisible() const;\n"
             "    bool removeStop(int index);\n"
             "    qreal gradientAngle() const;\n"
             "    bool gradientEnabled() const;\n"
             "    void setCurrentStop(int index);\n"
             "    void setClearable(bool enabled);\n"
             "    void setShowAlpha(bool enabled);\n"
             "    QSize sizeHint() const override;\n"
             "    QVariantList emptyValues() const;\n"
             "    EColorPickerPanel *panel() const;\n"
             "    void setShowButtons(bool enabled);\n"
             "    QVariantList gradientStops() const;\n"
             "    void setColor(const QColor &color);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setCommitOnConfirm(bool enabled);\n"
             "    void setGradientEnabled(bool enabled);\n"
             "    void setColorFormat(const QString &format);\n"
             "    void setPlacement(const QString &placement);\n"
             "    void setValueOnClear(const QVariant &value);\n"
             "    void setPredefine(const QStringList &colors);\n"
             "    void setEmptyValues(const QVariantList &values);\n"
             "    void setValueOnClear(std::function<QVariant()> factory);\n"
             "    bool setGradient(const QVariantList &stops, qreal angle);\n"
             "    bool setStop(int index, qreal position, const QColor &color);\n"
             "\n"
             "signals:\n"
             "    void cleared();\n"
             "    void canceled();\n"
             "    void gradientChanged();\n"
             "    void picked(const QString &value);\n"
             "    void changed(const QVariant &value);\n"
             "    void confirmed(const QVariant &value);\n"
             "    void colorChanged(const QColor &color);\n"
             "    void popupVisibleChanged(bool visible);\n"
             "    void valueChanged(const QVariant &value);\n"
             "    void activeChanged(const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EColorPicker(parent); }},
        {QString::fromUtf8("ERangeSlider"),
         QString::fromUtf8("form"),
         QString::fromUtf8("范围滑块"),
         QString::fromUtf8("Range slider"),
         QString::fromUtf8("#include <ERangeSlider.h>\n\nauto *control = new EUI::ERangeSlider(parent);"),
         QString::fromUtf8(
             "class ERangeSlider : public ESlider\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariantList modelValue READ "
             "modelValue WRITE setModelValue NOTIFY modelValueChanged USER true)\n\npublic:\n    explicit "
             "ERangeSlider(QWidget *parent = nullptr);\n\n    int lowerValue() const;\n    int upperValue() const;\n   "
             " double firstValue() const;\n    double secondValue() const;\n    QVariantList modelValue() const;\n    "
             "void setValues(int lower, int upper);\n    void setModelValue(const QVariantList &values);\n    void "
             "setNumberValues(double lower, double upper);\n\nsignals:\n    void valuesChanged(int lower, int "
             "upper);\n    void rangeMoved(double lower, double upper);\n    void modelValueChanged(const QVariantList "
             "&values);\n    void numberValuesChanged(double lower, double upper);\n};"),
         [](QWidget *parent) -> QWidget * { return new ERangeSlider(parent); }},
        {QString::fromUtf8("EListbox"),
         QString::fromUtf8("form"),
         QString::fromUtf8("列表框"),
         QString::fromUtf8("Listbox"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::EListbox(parent);\n"),
         QString::fromUtf8(
             "class EListbox : public QListWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariant value READ value WRITE "
             "setValue NOTIFY valueChanged)\n    Q_PROPERTY(QVariantList selectedValues READ selectedValues WRITE "
             "setSelectedValues NOTIFY selectedValuesChanged)\n\npublic:\n    explicit EListbox(QWidget *parent = "
             "nullptr);\n\n    bool multiple() const;\n    bool select(int index);\n    QVariant value() const;\n    "
             "bool navigate(int delta);\n    QString filterText() const;\n    QStringList values() const;\n    bool "
             "reorder(int from, int to);\n    QVariantList modelData() const;\n    void setMultiple(bool multiple);\n  "
             "  void setFilterable(bool enabled);\n    void setReorderable(bool enabled);\n    QVariantList "
             "selectedValues() const;\n    void setValue(const QVariant &value);\n    void setLabelKey(const QString "
             "&role);\n    void setValueKey(const QString &role);\n    void setFilterText(const QString &text);\n    "
             "void setModelData(const QVariantList &model);\n    void setSelectedValues(const QVariantList "
             "&values);\n\nsignals:\n    void changed(const QVariant &value);\n    void reorderRequested(int from, int "
             "to);\n    void valueChanged(const QVariant &value);\n    void itemActivated(const QVariant &item, int "
             "index);\n    void selectedValuesChanged(const QVariantList &values);\n};"),
         [](QWidget *parent) -> QWidget * { return new EListbox(parent); }},
        {QString::fromUtf8("EDatePickerPanel"),
         QString::fromUtf8("form"),
         QString::fromUtf8("日期面板"),
         QString::fromUtf8("Date picker panel"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::EDatePickerPanel(parent);\n"),
         QString::fromUtf8(
             "class EDatePickerPanel : public QCalendarWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariant value READ "
             "value WRITE setValue NOTIFY valueChanged)\n\npublic:\n    explicit EDatePickerPanel(QWidget *parent = "
             "nullptr);\n\n    void focusCalendar();\n    QString type() const;\n    QVariant value() const;\n    void "
             "setSize(ESize size);\n    QString viewMode() const;\n    bool navigate(int offset);\n    bool "
             "shiftMonth(int offset);\n    void setFixedView(bool fixed);\n    bool setView(const QDate &date);\n    "
             "QSize sizeHint() const override;\n    void setShowFooter(bool visible);\n    void hoverDate(const QDate "
             "&date);\n    void setShowConfirm(bool visible);\n    void setType(const QString &type);\n    bool "
             "selectPeriod(const QDate &date);\n    void setShowWeekNumber(bool visible);\n    void setValue(const "
             "QVariant &value);\n    void setViewMode(const QString &mode);\n    void setMaximumDate(const QDate "
             "&date);\n    void setMinimumDate(const QDate &date);\n    bool isInRange(const QDate &date) const;\n    "
             "bool dateAllowed(const QDate &date) const;\n    QString valueFor(const QDate &date) const;\n    virtual "
             "bool selectDate(const QDate &date);\n    bool isSelectedDate(const QDate &date) const;\n    QDate "
             "parseDate(const QVariant &value) const;\n    void setDisabledDate(std::function<bool(const QDate &)> "
             "disabled);\n    QDate periodDate(const QDate &date, const QString &mode = QString()) const;\n    void "
             "setCellDelegate(std::function<QWidget *(const QDate &, bool, bool, QWidget *)> factory);\n\nsignals:\n   "
             " void picked(const QVariant &value);\n    void valueChanged(const QVariant &value);\n    void "
             "calendarChanged(const QVariant &value);\n    void panelChanged(const QDate &date, const QString "
             "&mode);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDatePickerPanel(parent); }},
        {QString::fromUtf8("EShortcutPicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("快捷键"),
         QString::fromUtf8("Shortcut picker"),
         QString::fromUtf8("#include <EShortcutPicker.h>\n\nauto *control = new EUI::EShortcutPicker(parent);"),
         QString::fromUtf8(
             "class EShortcutPicker : public EInput\n{\n    Q_OBJECT\n    Q_PROPERTY(bool capturing READ capturing "
             "WRITE setCapturing NOTIFY capturingChanged)\n    Q_PROPERTY(QString sequence READ sequence WRITE "
             "setSequence NOTIFY sequenceChanged USER true)\n    Q_PROPERTY(QKeySequence keySequence READ keySequence "
             "WRITE setKeySequence NOTIFY keySequenceChanged)\n\npublic:\n    explicit EShortcutPicker(QWidget *parent "
             "= nullptr);\n\n    void clear();\n    void cancel();\n    void startCapture();\n    bool capturing() "
             "const;\n    QString sequence() const;\n    QSize sizeHint() const override;\n    QKeySequence "
             "keySequence() const;\n    void setCapturing(bool capturing);\n    void setSequence(const QString "
             "&sequence);\n    void setKeySequence(const QKeySequence &sequence);\n    bool captureKey(int key, "
             "Qt::KeyboardModifiers modifiers = Qt::NoModifier);\n\nsignals:\n    void capturingChanged(bool "
             "capturing);\n    void captured(const QString &sequence);\n    void sequenceChanged(const QString "
             "&sequence);\n    void keySequenceChanged(const QKeySequence &sequence);\n};"),
         [](QWidget *parent) -> QWidget * { return new EShortcutPicker(parent); }},
        {QString::fromUtf8("EDateTimePicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("日期时间"),
         QString::fromUtf8("Date time picker"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new EUI::EDateTimePicker(parent);\n"),
         QString::fromUtf8("class EDateTimePicker : public EDatePicker\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "EDateTimePicker(QWidget *parent = nullptr);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDateTimePicker(parent); }},
        {QString::fromUtf8("EIftaLabel"),
         QString::fromUtf8("form"),
         QString::fromUtf8("内嵌标签"),
         QString::fromUtf8("Ifta label"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EIftaLabel(parent);\nif (auto *label = qobject_cast<EFloatLabel *>(widget))\n    {\n   "
                           "     label->setLabel(chinese ? QStringLiteral(\"邮箱\") : QString(\"Email\"));\n        "
                           "label->setControl(new EInput(label));\n    }"),
         QString::fromUtf8("class EIftaLabel : public EFloatLabel\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "public:\n"
             "    explicit EIftaLabel(QWidget *parent = nullptr);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EIftaLabel(parent); }},
        {QString::fromUtf8("EFilePicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("文件选择"),
         QString::fromUtf8("File picker"),
         QString::fromUtf8("#include <EFilePicker.h>\n\nauto *control = new EUI::EFilePicker(parent);"),
         QString::fromUtf8("class EFilePicker : public EInput\n{\n    Q_OBJECT\n    Q_PROPERTY(QFileDialog *dialog READ dialog NOTIFY dialogChanged)\n    Q_PROPERTY(QString mode READ mode WRITE setMode NOTIFY modeChanged)\n    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged)\n    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)\n    Q_PROPERTY(QUrl folder READ folder WRITE setFolder NOTIFY folderChanged)\n    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)\n    Q_PROPERTY(bool popupVisible READ popupVisible NOTIFY popupVisibleChanged)\n    Q_PROPERTY(bool multiple READ multiple WRITE setMultiple NOTIFY multipleChanged)\n    Q_PROPERTY(QVariantList selectedUrls READ selectedValues NOTIFY selectedUrlsChanged)\n    Q_PROPERTY(QString dialogTitle READ dialogTitle WRITE setDialogTitle NOTIFY dialogTitleChanged)\n    Q_PROPERTY(QStringList nameFilters READ nameFilters WRITE setNameFilters NOTIFY nameFiltersChanged)\n\npublic:\n    explicit EFilePicker(QWidget *parent = nullptr);\n\n    bool open();\n    void clear();\n    void close();\n    void browse();\n    void resetDialog();\n    QUrl folder() const;\n    QString mode() const;\n    QString path() const;\n    bool multiple() const;\n    QVariant value() const;\n    QString lastError() const;\n    bool popupVisible() const;\n    QFileDialog *dialog() const;\n    QString dialogTitle() const;\n    QStringList nameFilters() const;\n    void setMultiple(bool multiple);\n    QSize sizeHint() const override;\n    QList<QUrl> selectedUrls() const;\n    void setDirectory(bool directory);\n    void setMode(const QString &mode);\n    void setPath(const QString &path);\n    void setFolder(const QUrl &folder);\n    QVariantList selectedValues() const;\n    void setValue(const QVariant &value);\n    void setFilter(const QString &filter);\n    void setDialogTitle(const QString &title);\n    bool acceptSelection(const QVariant &urls);\n    void setNameFilters(const QStringList &filters);\n\nsignals:\n    void rejected();\n    void modeChanged();\n    void dialogChanged();\n    void folderChanged();\n    void multipleChanged();\n    void lastErrorChanged();\n    void dialogTitleChanged();\n    void nameFiltersChanged();\n    void selectedUrlsChanged();\n    void picked(const QVariant &value);\n    void pathChanged(const QString &path);\n    void popupVisibleChanged(bool visible);\n    void valueChanged(const QVariant &value);\n    void selectionRejected(const QString &reason);\n};"),
         [](QWidget *parent) -> QWidget * { return new EFilePicker(parent); }},
        {QString::fromUtf8("EFloatLabel"),
         QString::fromUtf8("form"),
         QString::fromUtf8("浮动标签"),
         QString::fromUtf8("Float label"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EFloatLabel(parent);\nif (auto *label = qobject_cast<EFloatLabel *>(widget))\n    {\n  "
                           "      label->setLabel(chinese ? QStringLiteral(\"邮箱\") : QString(\"Email\"));\n        "
                           "label->setControl(new EInput(label));\n    }"),
         QString::fromUtf8(
             "class EFloatLabel : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(bool raised READ raised NOTIFY raisedChanged)\n"
             "    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)\n"
             "    Q_PROPERTY(bool fixed READ fixed WRITE setFixed NOTIFY fixedChanged)\n"
             "    Q_PROPERTY(bool filled READ filled WRITE setFilled NOTIFY filledChanged)\n"
             "    Q_PROPERTY(QWidget *target READ target WRITE setTarget NOTIFY targetChanged)\n"
             "\n"
             "public:\n"
             "    ~EFloatLabel() override;\n"
             "    explicit EFloatLabel(QWidget *parent = nullptr);\n"
             "\n"
             "    bool fixed() const;\n"
             "    bool filled() const;\n"
             "    bool raised() const;\n"
             "    QString text() const;\n"
             "    QWidget *target() const;\n"
             "    void setFixed(bool fixed);\n"
             "    void setFilled(bool filled);\n"
             "    void setTarget(QWidget *target);\n"
             "    QSize sizeHint() const override;\n"
             "    void setControl(QWidget *control);\n"
             "    void setText(const QString &text);\n"
             "    void setLabel(const QString &label);\n"
             "\n"
             "signals:\n"
             "    void fixedChanged(bool fixed);\n"
             "    void filledChanged(bool filled);\n"
             "    void raisedChanged(bool raised);\n"
             "    void targetChanged(QWidget *target);\n"
             "    void textChanged(const QString &text);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFloatLabel(parent); }},
        {QString::fromUtf8("EInputGroup"),
         QString::fromUtf8("form"),
         QString::fromUtf8("输入组合"),
         QString::fromUtf8("Input group"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EInputGroup(parent);\nif (auto *group = qobject_cast<EInputGroup *>(widget))\n    {\n        "
             "group->addWidget(new EText(\"https://\", group));\n        auto *input = new EInput(group);\n        "
             "input->setText(\"easy-ui.cn\");\n        group->addWidget(input, 1);\n    }"),
         QString::fromUtf8("class EInputGroup : public ESpace\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "EInputGroup(QWidget *parent = nullptr);\n};"),
         [](QWidget *parent) -> QWidget * { return new EInputGroup(parent); }},
        {QString::fromUtf8("ETextEditor"),
         QString::fromUtf8("form"),
         QString::fromUtf8("富文本编辑"),
         QString::fromUtf8("Text editor"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETextEditor(parent);\nif (auto *editor = qobject_cast<ETextEditor *>(widget))\n        "
             "editor->setHtml(\n            chinese\n                ? QStringLiteral(\"<h2>EUI "
             "富文本编辑器</h2><p>选中文字后设置<b>粗体</b>、颜色或列表。</p>\")\n                : QString(\"<h2>EUI "
             "rich text editor</h2><p>Select text to change <b>weight</b>, color, or lists.</p>\"));"),
         QString::fromUtf8(
             "class ETextEditor : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool readOnly READ isReadOnly WRITE "
             "setReadOnly)\n    Q_PROPERTY(QString plainText READ plainText NOTIFY textChanged)\n    Q_PROPERTY(bool "
             "showToolbar READ showToolbar WRITE setShowToolbar)\n    Q_PROPERTY(QString text READ html WRITE setHtml "
             "NOTIFY textChanged USER true)\n\npublic:\n    explicit ETextEditor(QWidget *parent = nullptr);\n\n    "
             "void redo();\n    void undo();\n    bool canRedo() const;\n    bool canUndo() const;\n    QString html() "
             "const;\n    bool isReadOnly() const;\n    bool showToolbar() const;\n    QTextEdit *editor() const;\n    "
             "QString plainText() const;\n    void setReadOnly(bool readOnly);\n    QSize sizeHint() const override;\n "
             "   QVariantMap currentFormat() const;\n    void setHtml(const QString &html);\n    void "
             "setShowToolbar(bool visible);\n    void setText(const QString &text);\n    void setPlaceholderText(const "
             "QString &text);\n    bool applyFormat(const QString &operation, const QVariant &value = "
             "QVariant());\n\nsignals:\n    void textChanged();\n    void currentFormatChanged();\n    void "
             "redoAvailable(bool available);\n    void undoAvailable(bool available);\n    void formatApplied(const "
             "QString &operation);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETextEditor(parent); }},
        {QString::fromUtf8("EColorPickerPanel"),
         QString::fromUtf8("form"),
         QString::fromUtf8("颜色面板"),
         QString::fromUtf8("Color picker panel"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *picker = new "
                           "EUI::EColorPickerPanel(parent);\npicker->setShowAlpha(true);\npicker->setColorFormat("
                           "\"rgb\");\npicker->setValue(\"#80409eff\");"),
         QString::fromUtf8(
             "class EColorPickerPanel : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(qreal hue READ hue WRITE "
             "setHue)\n    Q_PROPERTY(qreal alpha READ alpha WRITE setAlpha)\n    Q_PROPERTY(qreal brightness READ "
             "brightness WRITE setBrightness)\n    Q_PROPERTY(qreal saturation READ saturation WRITE setSaturation)\n  "
             "  Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)\n    Q_PROPERTY(QVariant value "
             "READ value WRITE setValue NOTIFY valueChanged)\n\npublic:\n    explicit EColorPickerPanel(QWidget "
             "*parent = nullptr);\n\n    void begin();\n    bool clear();\n    bool cancel();\n    bool confirm();\n   "
             " qreal hue() const;\n    bool updateColor();\n    qreal alpha() const;\n    QColor color() const;\n    "
             "bool editing() const;\n    void setHue(qreal hue);\n    bool showAlpha() const;\n    QVariant value() "
             "const;\n    qreal brightness() const;\n    qreal saturation() const;\n    void setAlpha(qreal alpha);\n  "
             "  QString colorFormat() const;\n    QVariant valueOnClear() const;\n    void setClearable(bool "
             "enabled);\n    void setShowAlpha(bool enabled);\n    QSize sizeHint() const override;\n    void "
             "begin(const QVariant &value);\n    void setShowButtons(bool enabled);\n    void setColor(const QColor "
             "&color);\n    void setBrightness(qreal brightness);\n    void setSaturation(qreal saturation);\n    void "
             "setValue(const QVariant &value);\n    void setCommitOnConfirm(bool enabled);\n    bool selectColor(const "
             "QVariant &value);\n    void setColorFormat(const QString &format);\n    void setValueOnClear(const "
             "QVariant &value);\n    void setPredefine(const QStringList &colors);\n    QString formattedColor(const "
             "QColor &color) const;\n    void setValueOnClear(std::function<QVariant()> factory);\n    QColor "
             "parseColor(const QVariant &value, const QString &format = QString()) const;\n\nsignals:\n    void "
             "cleared();\n    void canceled();\n    void picked(const QString &value);\n    void confirmed(const "
             "QVariant &value);\n    void colorChanged(const QColor &color);\n    void valueChanged(const QVariant "
             "&value);\n    void activeChanged(const QVariant &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new EColorPickerPanel(parent); }},
        {QString::fromUtf8("EFolderPicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("目录选择"),
         QString::fromUtf8("Folder picker"),
         QString::fromUtf8("#include <EFolderPicker.h>\n\nauto *control = new EUI::EFolderPicker(parent);"),
         QString::fromUtf8("class EFolderPicker : public EFilePicker\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "EFolderPicker(QWidget *parent = nullptr);\n};"),
         [](QWidget *parent) -> QWidget * { return new EFolderPicker(parent); }},
        {QString::fromUtf8("EFormList"),
         QString::fromUtf8("form"),
         QString::fromUtf8("动态表单行"),
         QString::fromUtf8("Dynamic form rows"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EFormList(parent);)cpp"),
         QString::fromUtf8("class EFormList : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int itemCount READ itemCount NOTIFY modelChanged)\n"
             "    Q_PROPERTY(QVariantList model READ model WRITE setModel NOTIFY modelChanged)\n"
             "\n"
             "public:\n"
             "    explicit EFormList(QWidget *parent = nullptr);\n"
             "\n"
             "    bool remove(int row);\n"
             "    int itemCount() const;\n"
             "    QVariantList model() const;\n"
             "    bool move(int from, int to);\n"
             "    ESchemaForm *itemAt(int row) const;\n"
             "    void setLimits(int minimum, int maximum);\n"
             "    void setModel(const QVariantList &model);\n"
             "    void setFields(const QVariantList &fields);\n"
             "    bool insert(int row, const QVariantMap &record);\n"
             "    bool update(int row, const QVariantMap &record);\n"
             "    bool add(const QVariantMap &record = QVariantMap());\n"
             "\n"
             "signals:\n"
             "    void modelChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFormList(parent); }},
        {QString::fromUtf8("ERangeInput"),
         QString::fromUtf8("form"),
         QString::fromUtf8("双端范围输入"),
         QString::fromUtf8("Range input"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ERangeInput(parent);)cpp"),
         QString::fromUtf8("class ERangeInput : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool valid READ valid NOTIFY validationChanged)\n"
             "    Q_PROPERTY(bool allowEmpty READ allowEmpty WRITE setAllowEmpty)\n"
             "    Q_PROPERTY(QVariant endValue READ endValue NOTIFY valueChanged)\n"
             "    Q_PROPERTY(QVariant startValue READ startValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    explicit ERangeInput(QWidget *parent = nullptr);\n"
             "\n"
             "    bool clear();\n"
             "    bool valid() const;\n"
             "    bool allowEmpty() const;\n"
             "    QVariant endValue() const;\n"
             "    QVariant startValue() const;\n"
             "    void setAllowEmpty(bool allow);\n"
             "    void setUnit(const QString &unit);\n"
             "    QString validationMessage() const;\n"
             "    bool setRange(double minimum, double maximum);\n"
             "    bool commit(const QVariant &start, const QVariant &end);\n"
             "\n"
             "signals:\n"
             "    void valueChanged();\n"
             "    void validationChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERangeInput(parent); }},
        {QString::fromUtf8("EChatInput"),
         QString::fromUtf8("form"),
         QString::fromUtf8("消息输入"),
         QString::fromUtf8("Chat input"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EChatInput(parent);)cpp"),
         QString::fromUtf8("class EChatInput : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool busy READ busy WRITE setBusy)\n"
             "    Q_PROPERTY(QString text READ text WRITE setText)\n"
             "    Q_PROPERTY(bool sendOnEnter READ sendOnEnter WRITE setSendOnEnter)\n"
             "\n"
             "public:\n"
             "    explicit EChatInput(QWidget *parent = nullptr);\n"
             "\n"
             "    bool send();\n"
             "    bool busy() const;\n"
             "    bool canSend() const;\n"
             "    QString text() const;\n"
             "    bool sendOnEnter() const;\n"
             "    void setBusy(bool value);\n"
             "    QPlainTextEdit *input() const;\n"
             "    QVariantList attachments() const;\n"
             "    bool removeAttachment(int index);\n"
             "    bool attach(const QVariant &file);\n"
             "    void setClearOnSend(bool enabled);\n"
             "    void setSendOnEnter(bool enabled);\n"
             "    void setText(const QString &text);\n"
             "\n"
             "signals:\n"
             "    void stopped();\n"
             "    void attachmentRequested();\n"
             "    void submitted(const QString &text, const QVariantList &attachments);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EChatInput(parent); }},
        {QString::fromUtf8("EFilterBuilder"),
         QString::fromUtf8("form"),
         QString::fromUtf8("条件构建器"),
         QString::fromUtf8("Filter builder"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EFilterBuilder(parent);)cpp"),
         QString::fromUtf8("class EFilterBuilder : public QTreeWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantMap rules READ rules NOTIFY rulesEdited)\n"
             "\n"
             "public:\n"
             "    explicit EFilterBuilder(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariantMap rules() const;\n"
             "    QByteArray toJSON() const;\n"
             "    bool restore(const QByteArray &json);\n"
             "    bool removeRule(const QList<int> &path);\n"
             "    void setFields(const QStringList &fields);\n"
             "    bool matches(const QVariantMap &record) const;\n"
             "    bool addGroup(const QString &mode, const QList<int> &parent = QList<int>());\n"
             "    bool updateRule(const QList<int> &path, const QString &key, const QVariant &value);\n"
             "    bool\n"
             "    addRule(const QString &field, const QString &op, const QVariant &value, const QList<int> &parent = QList<int>());\n"
             "\n"
             "signals:\n"
             "    void rulesEdited(const QVariantMap &tree);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFilterBuilder(parent); }},
        {QString::fromUtf8("EMultiColumnSelect"),
         QString::fromUtf8("form"),
         QString::fromUtf8("多列下拉选择"),
         QString::fromUtf8("Multi-column select"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EMultiColumnSelect(parent);)cpp"),
         QString::fromUtf8("class EMultiColumnSelect : public QComboBox\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList rows READ rows WRITE setRows)\n"
             "    Q_PROPERTY(QVariantList columns READ columns WRITE setColumns)\n"
             "    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    explicit EMultiColumnSelect(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariant value() const;\n"
             "    QVariantList rows() const;\n"
             "    bool selectRow(int index);\n"
             "    void showPopup() override;\n"
             "    QVariantList columns() const;\n"
             "    QVariantMap currentRow() const;\n"
             "    void setQuery(const QString &query);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setLabelRole(const QString &role);\n"
             "    void setRows(const QVariantList &rows);\n"
             "    void setValueRole(const QString &role);\n"
             "    void setColumns(const QVariantList &columns);\n"
             "\n"
             "signals:\n"
             "    void valueChanged(const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EMultiColumnSelect(parent); }},
        {QString::fromUtf8("ESignature"),
         QString::fromUtf8("form"),
         QString::fromUtf8("手写签名板"),
         QString::fromUtf8("Signature pad"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ESignature(parent);)cpp"),
         QString::fromUtf8("class ESignature : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(qreal penWidth READ penWidth WRITE setPenWidth)\n"
             "    Q_PROPERTY(QColor penColor READ penColor WRITE setPenColor)\n"
             "    Q_PROPERTY(int strokeCount READ strokeCount NOTIFY strokesChanged)\n"
             "\n"
             "public:\n"
             "    explicit ESignature(QWidget *parent = nullptr);\n"
             "\n"
             "    bool undo();\n"
             "    bool clear();\n"
             "    bool endStroke();\n"
             "    QImage image() const;\n"
             "    qreal penWidth() const;\n"
             "    QColor penColor() const;\n"
             "    int strokeCount() const;\n"
             "    void setPenWidth(qreal width);\n"
             "    bool addPoint(qreal x, qreal y);\n"
             "    QSize sizeHint() const override;\n"
             "    bool beginStroke(qreal x, qreal y);\n"
             "    void setPenColor(const QColor &color);\n"
             "    bool exportImage(const QString &path) const;\n"
             "\n"
             "signals:\n"
             "    void strokesChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ESignature(parent); }},
        {QString::fromUtf8("EBlockEditor"),
         QString::fromUtf8("form"),
         QString::fromUtf8("块级文档编辑器"),
         QString::fromUtf8("Block editor"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EBlockEditor(parent);)cpp"),
         QString::fromUtf8("class EBlockEditor : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList blocks READ blocks NOTIFY edited)\n"
             "    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)\n"
             "\n"
             "public:\n"
             "    explicit EBlockEditor(QWidget *parent = nullptr);\n"
             "\n"
             "    bool remove(int index);\n"
             "    bool isReadOnly() const;\n"
             "    QVariantList blocks() const;\n"
             "    bool move(int from, int to);\n"
             "    QByteArray serialize() const;\n"
             "    void setReadOnly(bool readOnly);\n"
             "    bool load(const QByteArray &json);\n"
             "    bool insert(int index, const QVariantMap &block);\n"
             "    bool updateBlock(int index, const QVariantMap &block);\n"
             "\n"
             "signals:\n"
             "    void edited(const QVariantList &blocks);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EBlockEditor(parent); }},
        {QString::fromUtf8("EPropertyGrid"),
         QString::fromUtf8("form"),
         QString::fromUtf8("属性检查器"),
         QString::fromUtf8("Property grid"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EPropertyGrid(parent);)cpp"),
         QString::fromUtf8("class EPropertyGrid : public QTreeWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList fields READ fields WRITE setFields)\n"
             "    Q_PROPERTY(QVariantMap object READ object WRITE setObject NOTIFY objectChanged)\n"
             "\n"
             "public:\n"
             "    explicit EPropertyGrid(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariantMap object() const;\n"
             "    QVariantList fields() const;\n"
             "    bool resetField(const QString &name);\n"
             "    bool modified(const QString &name) const;\n"
             "    void setObject(const QVariantMap &object);\n"
             "    void setFields(const QVariantList &fields);\n"
             "    QVariant valueFor(const QString &name) const;\n"
             "    QWidget *editorFor(const QString &name) const;\n"
             "    bool setValue(const QString &name, const QVariant &value);\n"
             "\n"
             "signals:\n"
             "    void objectChanged();\n"
             "    void edited(const QString &name, const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EPropertyGrid(parent); }},
        {QString::fromUtf8("EFontPicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("字体选择器"),
         QString::fromUtf8("Font picker"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EFontPicker(parent);)cpp"),
         QString::fromUtf8("class EFontPicker : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QFont value READ value WRITE setValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    explicit EFontPicker(QWidget *parent = nullptr);\n"
             "\n"
             "    QFont value() const;\n"
             "    QLabel *preview() const;\n"
             "    void setValue(const QFont &font);\n"
             "    void setSample(const QString &text);\n"
             "    bool choose(const QString &family, int points, int weight, bool italic = false);\n"
             "\n"
             "signals:\n"
             "    void valueChanged(const QFont &font);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFontPicker(parent); }},
        {QString::fromUtf8("ECascaderPanel"),
         QString::fromUtf8("form"),
         QString::fromUtf8("级联面板"),
         QString::fromUtf8("Cascader panel"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ECascaderPanel(parent);)cpp"),
         QString::fromUtf8("class ECascaderPanel : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    explicit ECascaderPanel(QWidget *parent = nullptr);\n"
             "\n"
             "    void clearSelection();\n"
             "    QVariant value() const;\n"
             "    ECascader *controller() const;\n"
             "    void setMultiple(bool multiple);\n"
             "    void setValue(const QVariant &value);\n"
             "    bool selectLevel(int level, int index);\n"
             "    bool commitPath(const QVariantList &path);\n"
             "    void setOptions(const QVariantList &options);\n"
             "    int checkedState(const QVariantList &path) const;\n"
             "    bool checkPath(const QVariantList &path, bool checked);\n"
             "\n"
             "signals:\n"
             "    void valueChanged(const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ECascaderPanel(parent); }},
        {QString::fromUtf8("ESchemaForm"),
         QString::fromUtf8("form"),
         QString::fromUtf8("配置表单"),
         QString::fromUtf8("Schema form"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ESchemaForm(parent);)cpp"),
         QString::fromUtf8("class ESchemaForm : public EForm\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList schema READ schema WRITE setSchema)\n"
             "\n"
             "public:\n"
             "    explicit ESchemaForm(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariantList schema() const;\n"
             "    void setSchema(const QVariantList &schema);\n"
             "    QWidget *editorFor(const QString &key) const;\n"
             "    bool edit(const QString &key, const QVariant &value);\n"
             "    void setLinkFields(std::function<QVariantMap(const QString &, const QVariant &)> link);\n"
             "    void setVisibleWhen(const QString &key, std::function<bool(const QVariantMap &)> condition);\n"
             "\n"
             "signals:\n"
             "    void edited(const QString &key, const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ESchemaForm(parent); }},
        {QString::fromUtf8("EWheelPicker"),
         QString::fromUtf8("form"),
         QString::fromUtf8("多列滚轮选择"),
         QString::fromUtf8("Wheel picker"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EWheelPicker(parent);)cpp"),
         QString::fromUtf8("class EWheelPicker : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList value READ value WRITE setValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    explicit EWheelPicker(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariantList value() const;\n"
             "    bool select(int column, int row);\n"
             "    bool step(int column, int delta);\n"
             "    void setValue(const QVariantList &value);\n"
             "    void setColumns(const QVariantList &columns);\n"
             "    void setColumnSource(int column, std::function<QVariantList(const QVariantList &)> source);\n"
             "\n"
             "signals:\n"
             "    void valueChanged(const QVariantList &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EWheelPicker(parent); }},
        {QString::fromUtf8("ETag"),
         QString::fromUtf8("data"),
         QString::fromUtf8("标签"),
         QString::fromUtf8("Tag"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETag(parent);\nif (auto *label = qobject_cast<EText *>(widget))\n        if (label->text().isEmpty())\n  "
             "          label->setText(chinese ? QStringLiteral(\"轻松构建桌面应用\")\n                                "
             "   : QString(\"Build desktop applications with ease\"));"),
         QString::fromUtf8(
             "class ETag : public EText\n{\n    Q_OBJECT\n    Q_PROPERTY(bool hit READ hit WRITE setHit)\n    "
             "Q_PROPERTY(bool round READ round WRITE setRound)\n    Q_PROPERTY(QString effect READ effect WRITE "
             "setEffect)\n    Q_PROPERTY(bool checked READ checked WRITE setChecked)\n    Q_PROPERTY(bool closable "
             "READ closable WRITE setClosable)\n    Q_PROPERTY(bool checkable READ checkable WRITE setCheckable)\n    "
             "Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)\n    Q_PROPERTY(QString avatarSource READ "
             "avatarSource WRITE setAvatarSource)\n\npublic:\n    explicit ETag(QWidget *parent = nullptr);\n\n    "
             "bool hit() const;\n    bool round() const;\n    bool checked() const;\n    bool closable() const;\n    "
             "void setHit(bool hit);\n    bool checkable() const;\n    QString effect() const;\n    int iconSource() "
             "const;\n    void setSize(ESize size);\n    void setRound(bool round);\n    QString avatarSource() "
             "const;\n    void setChecked(bool checked);\n    void setIconSource(int source);\n    void "
             "setClosable(bool closable);\n    void setStyleType(EStyle style);\n    QSize sizeHint() const "
             "override;\n    void setCheckable(bool checkable);\n    void setColor(const QColor &color);\n    void "
             "setEffect(const QString &effect);\n    void setAvatarSource(const QString &source);\n\nsignals:\n    "
             "void closed();\n    void clicked();\n    void changed(bool checked);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETag(parent); }},
        {QString::fromUtf8("ECard"),
         QString::fromUtf8("data"),
         QString::fromUtf8("卡片"),
         QString::fromUtf8("Card"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ECard(parent);\nif (auto *card = qobject_cast<ECard *>(widget))\n    {\n        "
                           "card->setTitle(chinese ? QStringLiteral(\"项目概览\") : QString(\"Project overview\"));\n  "
                           "      card->addWidget(new EText(chinese ? QStringLiteral(\"统一的组件、主题和交互。\")\n   "
                           "                                       : QString(\"Consistent components, themes, and "
                           "interactions.\"),\n                                  card));\n    }"),
         QString::fromUtf8(
             "class ECard : public EContainer\n{\n    Q_OBJECT\n\npublic:\n    explicit ECard(QWidget *parent = "
             "nullptr);\n\n    QString shadow() const;\n    QSize sizeHint() const override;\n    void setTitle(const "
             "QString &title);\n    void setFooter(const QString &footer);\n    void setFooterWidget(QWidget "
             "*widget);\n    void setHeader(const QString &header);\n    void setHeaderWidget(QWidget *widget);\n    "
             "void setShadow(const QString &shadow);\n    void addWidget(QWidget *widget, int stretch = 0);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECard(parent); }},
        {QString::fromUtf8("EBadge"),
         QString::fromUtf8("data"),
         QString::fromUtf8("徽章"),
         QString::fromUtf8("Badge"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *badge = new EUI::EBadge(parent);\nbadge->setContent(new "
                           "EUI::EButton(\"Messages\", badge));\nbadge->setValue(12);"),
         QString::fromUtf8(
             "class EBadge : public QWidget\n{\n    Q_OBJECT\n\npublic:\n    ~EBadge() override;\n    explicit "
             "EBadge(QWidget *parent = nullptr);\n\n    void setDot(bool dot);\n    bool badgeVisible() const;\n    "
             "void setShowZero(bool show);\n    QString displayValue() const;\n    void setMaximum(int maximum);\n    "
             "void setStyleType(EStyle style);\n    QSize sizeHint() const override;\n    void setBadgeHidden(bool "
             "hidden);\n    void setContent(QWidget *content);\n    void setColor(const QColor &color);\n    void "
             "setBadgeWidget(QWidget *widget);\n    void setValue(const QVariant &value);\n    void setOffset(const "
             "QPointF &offset);\n};"),
         [](QWidget *parent) -> QWidget * { return new EBadge(parent); }},
        {QString::fromUtf8("ETable"),
         QString::fromUtf8("data"),
         QString::fromUtf8("表格"),
         QString::fromUtf8("Table"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETable(parent);\nif (auto *table = qobject_cast<ETable *>(widget))\n    {\n        "
             "table->setColumns({\"name\", \"role\", \"age\"},\n                          {chinese ? "
             "QStringLiteral(\"姓名\") : QString(\"Name\"),\n                           chinese ? "
             "QStringLiteral(\"角色\") : QString(\"Role\"),\n                           chinese ? "
             "QStringLiteral(\"年龄\") : QString(\"Age\")});\n        table->setRows({QVariantMap{{\"name\", "
             "\"Alice\"}, {\"role\", \"Developer\"}, {\"age\", 28}},\n                        QVariantMap{{\"name\", "
             "\"Bob\"}, {\"role\", \"Designer\"}, {\"age\", 32}},\n                        QVariantMap{{\"name\", "
             "\"Carol\"}, {\"role\", \"Tester\"}, {\"age\", 25}}});\n        table->setSortingEnabled(true);\n        "
             "table->setMinimumHeight(180);\n    }"),
         QString::fromUtf8(
             "class ETable : public QTableWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool validating READ validating "
             "NOTIFY validatingChanged)\n    Q_PROPERTY(int currentPage READ page WRITE setPage NOTIFY pageChanged)\n  "
             "  Q_PROPERTY(QVariantList rows READ rows WRITE setRows NOTIFY rowsChanged)\n    Q_PROPERTY(bool loading "
             "READ loading WRITE setLoading NOTIFY loadingChanged)\n    Q_PROPERTY(QVariantList selectionKeys READ "
             "selectionKeys WRITE setSelectionKeys NOTIFY selectionKeysChanged)\n\npublic:\n    explicit "
             "ETable(QWidget *parent = nullptr);\n\n    bool redo();\n    bool undo();\n    void clearSort();\n    int "
             "page() const;\n    void cancelEdit();\n    bool commitEdit();\n    void revertData();\n    int total() "
             "const;\n    void clearFilter();\n    void resetSource();\n    bool canRedo() const;\n    bool canUndo() "
             "const;\n    void clearValidate();\n    bool loading() const;\n    int pageSize() const;\n    bool "
             "pasteCellArea();\n    bool editable() const;\n    int pageCount() const;\n    bool setPage(int page);\n  "
             "  bool validating() const;\n    void clearRowSelection();\n    void setTotal(int total);\n    QString "
             "emptyText() const;\n    bool removeSelectedRows();\n    QVariantList rows() const;\n    bool "
             "toggleAllSelection();\n    void setLazy(bool enabled);\n    void setPageSize(int size);\n    "
             "QVariantList sorts() const;\n    QVariantMap filters() const;\n    QVariantMap cellArea() const;\n    "
             "void setStripe(bool enabled);\n    void setLoading(bool loading);\n    void setRowHeight(int height);\n  "
             "  QString tooltipEffect() const;\n    QVariant currentRowKey() const;\n    bool moveRow(int from, int "
             "to);\n    QVariantMap saveLayout() const;\n    void setEditable(bool editable);\n    void "
             "setHistoryLimit(int count);\n    void setMultiSort(bool enabled);\n    QVariantList displayRows() "
             "const;\n    QVariantMap getRecordset() const;\n    void setHeaderHeight(int height);\n    void "
             "setKeepSource(bool enabled);\n    void setPagination(bool enabled);\n    using "
             "QTableWidget::setRowHeight;\n    void setShowFooter(bool visible);\n    void setShowHeader(bool "
             "visible);\n    void setTypingEdit(bool enabled);\n    bool showOverflowTooltip() const;\n    bool "
             "moveColumn(int from, int to);\n    QVariantList selectedRows() const;\n    void setShowSummary(bool "
             "visible);\n    void setShowToolbar(bool visible);\n    QString columnSettingsText() const;\n    "
             "QVariantMap currentRowData() const;\n    QVariantList processedRows() const;\n    QVariantList "
             "selectionKeys() const;\n    void setRowDraggable(bool enabled);\n    void setRowKey(const QString "
             "&key);\n    QVariantMap tooltipOptions() const;\n    QVariantList visibleColumns() const;\n    void "
             "setRangeSelection(bool enabled);\n    void setVirtualColumns(bool enabled);\n    bool toggleGroup(const "
             "QString &key);\n    EPagination *paginationWidget() const;\n    void setColumnDraggable(bool enabled);\n "
             "   void setLayoutKey(const QString &key);\n    bool setRadioRow(const QVariant &key);\n    QVariantList "
             "validationErrors() const;\n    QVariantList columnDefinitions() const;\n    QString copyCellArea(bool "
             "cut = false);\n    void setDefaultExpandAll(bool enabled);\n    void setEmptyText(const QString "
             "&text);\n    void setRows(const QVariantList &rows);\n    void setSelectionReserve(bool enabled);\n    "
             "void setShowOverflowTooltip(bool show);\n    bool pasteCellArea(const QString &text);\n    void "
             "setBorderMode(const QString &mode);\n    bool setCurrentRow(const QVariant &key);\n    void "
             "setKeyboardNavigation(bool enabled);\n    void setShowColumnSettings(bool visible);\n    bool "
             "setSorts(const QVariantList &sorts);\n    void setSummaryText(const QString &text);\n    bool "
             "removeRows(const QVariantList &keys);\n    void setQueryForm(const QVariantMap &form);\n    void "
             "setEditRules(const QVariantMap &rules);\n    void setTreeProps(const QVariantMap &props);\n    bool "
             "fillCellArea(const QVariantMap &source);\n    void setFooterData(const QVariantList &rows);\n    void "
             "setTooltipEffect(const QString &effect);\n    bool toggleRowSelection(const QVariant &key);\n    bool "
             "isRowSelected(const QVariant &key) const;\n    void setEditConfig(const QVariantMap &config);\n    void "
             "setGroupFields(const QStringList &fields);\n    void setMergeCells(const QVariantList &merges);\n    "
             "void setProxyConfig(const QVariantMap &config);\n    void setColumnSettingsText(const QString &text);\n  "
             "  void setExpandRowKeys(const QVariantList &keys);\n    void setSelectionKeys(const QVariantList "
             "&keys);\n    bool resizeColumn(const QString &key, int width);\n    bool restoreLayout(const QVariantMap "
             "&layout = {});\n    void setTooltipOptions(const QVariantMap &options);\n    void "
             "setMergeFooterCells(const QVariantList &merges);\n    void setColumnDefinitions(const QVariantList "
             "&columns);\n    bool validate(std::function<void(bool)> callback = {});\n    bool setColumnVisible(const "
             "QString &key, bool visible);\n    QString exportText(const QVariantMap &options = {}) const;\n    bool "
             "insertRows(const QVariantList &rows, int position = 0);\n    bool toggleRowExpansion(const QVariant "
             "&key, bool expanded);\n    bool navigateCell(int rows, int columns, bool extend = false);\n    void "
             "setFilter(const QString &key, const QVariantList &values);\n    bool importData(const QUrl &url, const "
             "QVariantMap &options = {});\n    bool importText(const QString &text, const QVariantMap &options = "
             "{});\n    bool printData(const QUrl &url, const QVariantMap &options = {}) const;\n    bool sort(const "
             "QString &property, const QString &order = \"ascending\");\n    bool exportData(const QUrl &url, const "
             "QVariantMap &options = {}) const;\n    void setColumns(const QStringList &keys, const QStringList "
             "&labels = {});\n    bool updateKeyChildren(const QVariant &key, const QVariantList &children);\n    void "
             "setColumnDelegate(const QString &key, QAbstractItemDelegate *delegate);\n    void "
             "setRowSelectable(std::function<bool(const QVariantMap &, int)> method);\n    void "
             "setRowStyle(std::function<QVariantMap(const QVariantMap &, int)> method);\n    bool selectCell(int row, "
             "int column, bool extend = false, bool append = false);\n    void "
             "setTooltipFormatter(std::function<QString(const QVariantMap &)> formatter);\n    QVariantList "
             "findCells(const QString &query, const QVariantMap &options = {}) const;\n    void setParser(const "
             "QString &key, std::function<QVariant(const QVariant &)> method);\n    bool commitProxy(const QString "
             "&action = \"query\", const QVariantMap &parameters = {});\n    void "
             "setExpandFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n    bool "
             "toggleRowSelection(const QVariant &key, bool selected, bool ignoreSelectable = false);\n    bool "
             "editCell(const QVariant &row, const QString &property, const QVariant &initialValue = {});\n    void "
             "setSpanMethod(std::function<QSize(const QVariantMap &, const QVariantMap &, int, int)> method);\n    "
             "bool replaceCells(const QString &query, const QString &replacement, const QVariantMap &options = {});\n  "
             "  void setFooterMethod(std::function<QVariantList(const QVariantList &, const QVariantList &)> "
             "method);\n    void setSummaryMethod(std::function<QVariantList(const QVariantList &, const QVariantList "
             "&)> method);\n    void setTooltipFormatter(const QString &column, std::function<QString(const "
             "QVariantMap &)> formatter);\n    void setCellStyle(std::function<QVariantMap(const QVariantMap &, const "
             "QVariantMap &, int, int)> method);\n    void setFilterMethod(const QString &key, "
             "std::function<bool(const QVariant &, const QVariantMap &)> method);\n    void setSortMethod(const "
             "QString &key, std::function<int(const QVariantMap &, const QVariantMap &)> method);\n    void "
             "setFormatter(const QString &key, std::function<QString(const QVariant &, const QVariantMap &, int)> "
             "method);\n    bool setCellValue(const QVariant &row, const QString &property, const QVariant &value, "
             "bool validateValue = true);\n    QVariant aggregate(const QString &property, const QString &method = "
             "\"sum\", const QVariantList &records = {}) const;\n    QVariantList\n    chartData(const QString "
             "&labelField, const QString &valueField, const QVariantList &records = {}) const;\n    void\n    "
             "setQuery(std::function<void(const QVariantMap &, std::function<void(const QVariant &, const QString "
             "&)>)> method);\n    void setLoad(\n        std::function<void(const QVariantMap &, "
             "std::function<void(const QVariantList &, const QString &)>)> method);\n    void setCellFactory(const "
             "QString &key,\n                        std::function<QWidget *(const QVariantMap &, const QVariantMap &, "
             "QWidget *)> factory);\n    void setProxyAction(const QString &action,\n                        "
             "std::function<void(const QVariantMap &, std::function<void(bool, const QString &)>)> method);\n    "
             "QVariantMap pivot(const QStringList &rowFields,\n                      const QString &columnField,\n     "
             "                 const QString &valueField,\n                      const QString &method = \"sum\") "
             "const;\n    bool setCells(const QVariantList &changes,\n                  std::function<void(bool)> "
             "callback = {},\n                  const QString &action              = \"edit\",\n                  bool "
             "validateValues                = true);\n    void setCellValidator(\n        const QString &key,\n        "
             "std::function<void(const QVariant &, const QVariantMap &, std::function<void(const QString &)>)> "
             "method);\n\nsignals:\n    void rowsChanged();\n    void pageChanged(int page);\n    void "
             "selectionKeysChanged();\n    void loadingChanged(bool loading);\n    void rowReordered(int from, int "
             "to);\n    void columnReordered(int from, int to);\n    void validatingChanged(bool validating);\n    "
             "void radioChange(const QVariantMap &row);\n    void sortChange(const QVariantList &sorts);\n    void "
             "queryCompleted(const QVariant &result);\n    void filterChange(const QVariantMap &filters);\n    void "
             "headerClicked(const QVariantMap &column);\n    void selectAll(const QVariantList &selection);\n    void "
             "headerContextMenu(const QVariantMap &column);\n    void rowClicked(const QVariantMap &row, int index);\n "
             "   void cellAreaChangedByUser(const QVariantMap &area);\n    void selectionChange(const QVariantList "
             "&selection);\n    void rowContextMenu(const QVariantMap &row, int index);\n    void expandChange(const "
             "QVariantMap &row, bool expanded);\n    void rowDoubleClicked(const QVariantMap &row, int index);\n    "
             "void columnVisibilityChanged(const QString &key, bool visible);\n    void edited(int row, const QString "
             "&key, const QVariant &value);\n    void sortChanged(const QString &property, const QString &order);\n    "
             "void validationFinished(bool valid, const QVariantList &errors);\n    void dataChange(const QVariantList "
             "&rows, const QString &action);\n    void editStarted(const QVariantMap &row, const QVariantMap "
             "&column);\n    void operationFailed(const QString &action, const QString &message);\n    void "
             "menuCommand(const QString &command, const QVariantMap &context);\n    void currentChange(const "
             "QVariantMap &row, const QVariantMap &oldRow);\n    void headerDragend(int newWidth, int oldWidth, const "
             "QVariantMap &column);\n    void cellClicked(const QVariantMap &row, const QVariantMap &column, int "
             "index);\n    void cellMouseLeft(const QVariantMap &row, const QVariantMap &column, int index);\n    void "
             "cellContextMenu(const QVariantMap &row, const QVariantMap &column, int index);\n    void "
             "editClosed(const QVariantMap &row, const QVariantMap &column, bool committed);\n    void "
             "cellMouseEntered(const QVariantMap &row, const QVariantMap &column, int index);\n    void "
             "cellDoubleClicked(const QVariantMap &row, const QVariantMap &column, int index);\n    void "
             "cellValueChanged(const QVariantMap &row, const QVariantMap &column, const QVariant &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETable(parent); }},
        {QString::fromUtf8("ETree"),
         QString::fromUtf8("data"),
         QString::fromUtf8("树形控件"),
         QString::fromUtf8("Tree"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QVariantList nodes = {\n     "
             "   QVariantMap{{\"key\", \"root\"},\n                    {\"value\", \"root\"},\n                    "
             "{\"label\", \"EUI\"},\n                    {\"children\",\n                     "
             "QVariantList{QVariantMap{{\"key\", \"widgets\"}, {\"value\", \"widgets\"}, {\"label\", \"Qt "
             "Widgets\"}},\n                                  QVariantMap{{\"key\", \"cpp\"}, {\"value\", \"cpp\"}, "
             "{\"label\", \"C++\"}}}}}};\n\nauto *widget = new ETree(parent);\nif (auto *tree = qobject_cast<ETree "
             "*>(widget))\n    {\n        tree->setCheckable(true);\n        tree->setNodes(nodes);\n        "
             "tree->setMinimumHeight(180);\n    }"),
         QString::fromUtf8(
             "class ETree : public QTreeWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)\n   "
             " Q_PROPERTY(QVariantList nodes READ nodes WRITE setNodes NOTIFY nodesChanged)\n    Q_PROPERTY(QString "
             "currentKey READ currentKey WRITE setCurrentKey NOTIFY currentKeyChanged)\n    Q_PROPERTY(QVariantList "
             "checkedKeys READ checkedKeys WRITE setCheckedKeys NOTIFY checkedKeysChanged)\n    "
             "Q_PROPERTY(QVariantList expandedKeys READ expandedKeys WRITE setExpandedKeys NOTIFY "
             "expandedKeysChanged)\n\npublic:\n    explicit ETree(QWidget *parent = nullptr);\n\n    bool lazy() "
             "const;\n    QString nodeKey() const;\n    QString emptyText() const;\n    bool checkStrictly() const;\n  "
             "  QString currentKey() const;\n    QVariantList nodes() const;\n    void setLazy(bool enabled);\n    "
             "void setItemHeight(int height);\n    QVariantMap currentNode() const;\n    void setAccordion(bool "
             "enabled);\n    void setDraggable(bool enabled);\n    QVariantList checkedKeys() const;\n    bool "
             "remove(const QVariant &key);\n    bool select(const QVariant &key);\n    bool toggle(const QVariant "
             "&key);\n    QVariantList expandedKeys() const;\n    void filter(const QString &value);\n    void "
             "setCheckable(bool checkable);\n    void setShowCheckbox(bool visible);\n    bool clickNode(const "
             "QVariant &key);\n    void setCheckStrictly(bool enabled);\n    QVariantList halfCheckedKeys() const;\n   "
             " void setNodeKey(const QString &role);\n    void setAutoExpandParent(bool enabled);\n    void "
             "setCheckOnClickLeaf(bool enabled);\n    void setCheckOnClickNode(bool enabled);\n    void "
             "setDefaultExpandAll(bool enabled);\n    void setEmptyText(const QString &text);\n    void "
             "setHighlightCurrent(bool enabled);\n    void setExpandOnClickNode(bool enabled);\n    void "
             "setProps(const QVariantMap &props);\n    QVariantList getHalfCheckedNodes() const;\n    void "
             "setNodes(const QVariantList &nodes);\n    bool isChecked(const QVariant &key) const;\n    bool "
             "isLoading(const QVariant &key) const;\n    bool isExpanded(const QVariant &key) const;\n    bool "
             "isHalfChecked(const QVariant &key) const;\n    void setCheckedKeys(const QVariantList &keys);\n    "
             "QVariantMap getNode(const QVariant &key) const;\n    void setExpandedKeys(const QVariantList &keys);\n   "
             " bool loadNode(const QVariant &key = QVariant());\n    bool setCheckedNodes(const QVariantList "
             "&nodes);\n    bool setExpanded(const QVariant &key, bool expanded);\n    void "
             "setNodeDelegate(QAbstractItemDelegate *delegate);\n    QVariantList getCheckedKeys(bool leafOnly = "
             "false) const;\n    bool setCheckedKeys(const QVariantList &keys, bool leafOnly);\n    bool "
             "setCurrentKey(const QString &key, bool expandParents = true);\n    void "
             "setAllowDrag(std::function<bool(const QVariantMap &)> method);\n    bool insertAfter(const QVariantMap "
             "&node, const QVariant &reference);\n    bool insertBefore(const QVariantMap &node, const QVariant "
             "&reference);\n    bool setChecked(const QVariant &key, bool checked, bool deep = false);\n    bool "
             "setCurrentNode(const QVariantMap &node, bool expandParents = true);\n    bool updateKeyChildren(const "
             "QVariant &key, const QVariantList &children);\n    bool append(const QVariantMap &node, const QVariant "
             "&parentKey = QVariant());\n    bool moveNode(const QVariant &key, const QVariant &target, const QString "
             "&position);\n    bool canDrop(const QVariant &key, const QVariant &target, const QString &position) "
             "const;\n    QVariantList getCheckedNodes(bool leafOnly = false, bool includeHalfChecked = false) "
             "const;\n    void setFilterNodeMethod(std::function<bool(const QString &, const QVariantMap &)> "
             "method);\n    void setNodeOption(const QString &name, std::function<QVariant(const QVariantMap &)> "
             "method);\n    void setAllowDrop(std::function<bool(const QVariantMap &, const QVariantMap &, const "
             "QString &)> method);\n    void setLoad(\n        std::function<void(const QVariantMap &, "
             "std::function<void(const QVariantList &, const QString &)>)> method);\n\nsignals:\n    void "
             "nodesChanged();\n    void checkedKeysChanged();\n    void expandedKeysChanged();\n    void "
             "currentKeyChanged(const QString &key);\n    void nodeDragStarted(const QVariantMap &node);\n    void "
             "nodeExpanded(const QString &key, bool expanded);\n    void loadFailed(const QVariantMap &node, const "
             "QString &error);\n    void nodeSelected(const QVariantMap &node, const QString &key);\n    void "
             "checked(const QVariantMap &node, const QVariantMap &state);\n    void currentChanged(const QVariantMap "
             "&node, const QString &key);\n    void nodeDragLeft(const QVariantMap &node, const QVariantMap "
             "&target);\n    void nodeDragOver(const QVariantMap &node, const QVariantMap &target);\n    void "
             "nodeDragEntered(const QVariantMap &node, const QVariantMap &target);\n    void checkChanged(const "
             "QVariantMap &node, bool checked, bool halfChecked);\n    void nodeContextMenu(const QVariantMap &node, "
             "const QPoint &globalPosition);\n    void nodeDropped(const QVariantMap &node, const QVariantMap &target, "
             "const QString &position);\n    void nodeDragEnded(const QVariantMap &node, const QVariantMap &target, "
             "const QString &position);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETree(parent); }},
        {QString::fromUtf8("EEmpty"),
         QString::fromUtf8("data"),
         QString::fromUtf8("空状态"),
         QString::fromUtf8("Empty"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new "
                           "EUI::EEmpty(parent);\ncontrol->setDescription(QObject::tr(\"No data\"));"),
         QString::fromUtf8(
             "class EEmpty : public QWidget\n{\n    Q_OBJECT\n\npublic:\n    explicit EEmpty(QWidget *parent = "
             "nullptr);\n\n    QString description() const;\n    void setImageSize(int size);\n    void "
             "addAction(QWidget *action);\n    QSize sizeHint() const override;\n    void setText(const QString "
             "&text);\n    void setImage(const QString &source);\n    void setImageWidget(QWidget *widget);\n    void "
             "setDescription(const QString &text);\n    void setDescriptionWidget(QWidget *widget);\n};"),
         [](QWidget *parent) -> QWidget * { return new EEmpty(parent); }},
        {QString::fromUtf8("EAvatar"),
         QString::fromUtf8("data"),
         QString::fromUtf8("头像"),
         QString::fromUtf8("Avatar"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EAvatar(parent);\nif (auto *avatar = qobject_cast<EAvatar *>(widget))\n        avatar->setName(\"Qt\");"),
         QString::fromUtf8(
             "class EAvatar : public QLabel\n{\n    Q_OBJECT\n    Q_PROPERTY(QString alt READ alt WRITE setAlt)\n    "
             "Q_PROPERTY(QString text READ text WRITE setText)\n    Q_PROPERTY(QString source READ source WRITE "
             "setSource)\n    Q_PROPERTY(QString srcset READ srcset WRITE setSrcset)\n    Q_PROPERTY(QString "
             "effectiveSource READ effectiveSource)\n    Q_PROPERTY(bool loaded READ loaded NOTIFY loadedChanged)\n    "
             "Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)\n\npublic:\n    enum FillMode\n    {\n       "
             " Stretch,\n        PreserveAspectFit,\n        PreserveAspectCrop\n    };\n    Q_ENUM(FillMode)\n\n    "
             "explicit EAvatar(QWidget *parent = nullptr);\n\n    QString alt() const;\n    bool loaded() const;\n    "
             "bool loading() const;\n    QString text() const;\n    QString shape() const;\n    int avatarSize() "
             "const;\n    int iconSource() const;\n    QString source() const;\n    QString srcset() const;\n    "
             "FillMode fillMode() const;\n    void setAvatarSize(int size);\n    QColor backgroundColor() const;\n    "
             "void setIconSource(int source);\n    QString effectiveSource() const;\n    void setAlt(const QString "
             "&alt);\n    void setFillMode(FillMode mode);\n    QSize sizeHint() const override;\n    void "
             "setName(const QString &name);\n    void setText(const QString &text);\n    void setShape(const QString "
             "&shape);\n    void setSource(const QString &source);\n    void setSrcset(const QString &srcset);\n    "
             "void setFallbackWidget(QWidget *widget);\n    void setBackgroundColor(const QColor "
             "&color);\n\nsignals:\n    void loadError();\n    void contentChanged();\n    void loadedChanged(bool "
             "loaded);\n    void loadingChanged(bool loading);\n};"),
         [](QWidget *parent) -> QWidget * { return new EAvatar(parent); }},
        {QString::fromUtf8("EList"),
         QString::fromUtf8("data"),
         QString::fromUtf8("列表"),
         QString::fromUtf8("List"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "EList(parent);\nif (auto *list = qobject_cast<EList *>(widget))\n    {\n        QStringList values = "
             "options;\n        if (qobject_cast<EListy *>(list))\n        {\n            values.clear();\n            "
             "for (int i = 0; i < 10000; ++i)\n                values << QString(\"Record %1\").arg(i + 1);\n        "
             "}\n        list->setItems(values);\n    }"),
         QString::fromUtf8(
             "class EList : public QListWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool loading READ loading WRITE "
             "setLoading)\n    Q_PROPERTY(QString errorString READ errorString NOTIFY errorChanged)\n    "
             "Q_PROPERTY(int currentPage READ page WRITE setPage NOTIFY pageChanged)\n    Q_PROPERTY(QVariantList "
             "items READ modelData WRITE setModelData NOTIFY itemsChanged)\n\npublic:\n    ~EList() override;\n    "
             "explicit EList(QWidget *parent = nullptr);\n\n    int page() const;\n    int columns() const;\n    bool "
             "sticky() const;\n    bool loading() const;\n    int pageSize() const;\n    int pageCount() const;\n    "
             "bool setPage(int page);\n    bool virtualized() const;\n    bool scrollTo(double top);\n    void "
             "setPageSize(int size);\n    QString errorString() const;\n    using QListWidget::scrollTo;\n    void "
             "setSplit(bool enabled);\n    void setOverscan(int pixels);\n    void setSticky(bool enabled);\n    void "
             "setLoading(bool loading);\n    void setVirtual(bool enabled);\n    QVariantList modelData() const;\n    "
             "void setBordered(bool enabled);\n    void setItemHeight(int height);\n    void setIndexOffset(int "
             "offset);\n    void setPagination(bool enabled);\n    QVariantList visibleRows() const;\n    void "
             "setGroup(const QString &role);\n    void setRowKey(const QString &role);\n    EPagination "
             "*paginationWidget() const;\n    void setFooterWidget(QWidget *widget);\n    void setGrid(const "
             "QVariantMap &grid);\n    void setHeaderWidget(QWidget *widget);\n    void setTextRole(const QString "
             "&role);\n    void setEmptyText(const QString &text);\n    void setFooterText(const QString &text);\n    "
             "void setHeaderText(const QString &text);\n    void setItems(const QStringList &items);\n    bool "
             "scrollTo(const QVariantMap &options);\n    void setModelData(const QVariantList &items);\n    void "
             "setGroupMethod(std::function<QVariant(const QVariant &)> method);\n    void "
             "setKeyMethod(std::function<QVariant(const QVariant &, int)> method);\n    void "
             "setItemFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory);\n    void "
             "setGroupTitleMethod(std::function<QString(const QVariant &, const QVariantList &)> method);\n    void "
             "setGroupHeaderFactory(std::function<QWidget *(const QVariant &, const QString &, QWidget *)> "
             "factory);\n\nsignals:\n    void errorChanged();\n    void itemsChanged();\n    void pageChanged(int "
             "page);\n    void itemActivated(const QVariant &item, int sourceIndex);\n};"),
         [](QWidget *parent) -> QWidget * { return new EList(parent); }},
        {QString::fromUtf8("ESkeleton"),
         QString::fromUtf8("data"),
         QString::fromUtf8("骨架屏"),
         QString::fromUtf8("Skeleton"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nauto *control = new "
             "EUI::ESkeleton(parent);\ncontrol->setRows(3);\ncontrol->setCount(2);\ncontrol->setLoading(true);"),
         QString::fromUtf8(
             "class ESkeleton : public QWidget\n{\n    Q_OBJECT\n\npublic:\n    explicit ESkeleton(QWidget *parent = "
             "nullptr);\n\n    bool loading() const;\n    void setRows(int rows);\n    void setCount(int count);\n    "
             "bool displayedLoading() const;\n    void setLoading(bool loading);\n    void setAnimated(bool "
             "animated);\n    QSize sizeHint() const override;\n    void setContent(QWidget *content);\n    void "
             "setTemplate(std::function<QWidget *(int, QWidget *)> factory);\n    void setThrottle(int leading, int "
             "trailing, bool initialValue = true);\n\nsignals:\n    void displayedLoadingChanged(bool loading);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESkeleton(parent); }},
        {QString::fromUtf8("EChart"),
         QString::fromUtf8("data"),
         QString::fromUtf8("图表"),
         QString::fromUtf8("Chart"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *widget = new "
             "EChart(parent);\nif (auto *chart = qobject_cast<EChart *>(widget))\n    chart->setModel({12, 28, 18, "
             "42, 32, 54, 38});"),
         QString::fromUtf8(
             "class EChart : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(int type READ type WRITE setType "
             "NOTIFY changed)\n    Q_PROPERTY(int chartType READ type WRITE setType "
             "NOTIFY changed)\n    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed)\n    "
             "Q_PROPERTY(QVariantList model READ model WRITE setModel NOTIFY changed)\n    Q_PROPERTY(QColor gridColor "
             "READ gridColor WRITE setGridColor NOTIFY changed)\n    Q_PROPERTY(QColor textColor READ textColor WRITE "
             "setTextColor NOTIFY changed)\n\npublic:\n    enum Type\n    {\n        Line,\n        Bar,\n        "
             "Area\n    };\n    Q_ENUM(Type)\n\n    explicit EChart(QWidget *parent = nullptr);\n\n    Type type() "
             "const;\n    QColor color() const;\n    void setType(int type);\n    void setType(Type type);\n    QColor "
             "gridColor() const;\n    QColor textColor() const;\n    QVariantList model() const;\n    QSize sizeHint() "
             "const override;\n    void setColor(const QColor &color);\n    void setGridColor(const QColor &color);\n  "
             "  void setTextColor(const QColor &color);\n    void setModel(const QVariantList &points);\n\nsignals:\n  "
             "  void changed();\n    void pointClicked(int index, const QVariant &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new EChart(parent); }},
        {QString::fromUtf8("EImage"),
         QString::fromUtf8("data"),
         QString::fromUtf8("图片"),
         QString::fromUtf8("Image"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EImage(parent);\nif (auto *image = qobject_cast<EImage *>(widget))\n    {\n        "
                           "QImage picture(400, 200, QImage::Format_RGB32);\n        "
                           "picture.fill(QColor(\"#91caff\"));\n        image->setImage(picture);\n    }"),
         QString::fromUtf8(
             "class EImage : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)\n    "
             "Q_PROPERTY(int previewIndex READ previewIndex)\n    Q_PROPERTY(bool downloadBusy READ downloadBusy)\n    "
             "Q_PROPERTY(double previewScale READ previewScale)\n    Q_PROPERTY(bool previewVisible READ "
             "previewVisible)\n    Q_PROPERTY(QString source READ source WRITE setSource)\n    Q_PROPERTY(bool preview "
             "READ preview WRITE setPreview)\n    Q_PROPERTY(double previewRotation READ previewRotation)\n    "
             "Q_PROPERTY(int status READ status NOTIFY statusChanged)\n    Q_PROPERTY(int fillMode READ fillMode WRITE "
             "setFillMode)\n    Q_PROPERTY(bool infinite READ infinite WRITE setInfinite)\n    Q_PROPERTY(QStringList "
             "previewSources READ previewSources)\n    Q_PROPERTY(double maxScale READ maxScale WRITE setMaxScale)\n   "
             " Q_PROPERTY(double minScale READ minScale WRITE setMinScale)\n    Q_PROPERTY(double zoomRate READ "
             "zoomRate WRITE setZoomRate)\n    Q_PROPERTY(int initialIndex READ initialIndex WRITE setInitialIndex)\n  "
             "  Q_PROPERTY(bool showProgress READ showProgress WRITE setShowProgress)\n    Q_PROPERTY(bool "
             "allowDownload READ allowDownload WRITE setAllowDownload)\n    Q_PROPERTY(bool showThumbnails READ "
             "showThumbnails WRITE setShowThumbnails)\n    Q_PROPERTY(bool hideOnClickModal READ hideOnClickModal "
             "WRITE setHideOnClickModal)\n    Q_PROPERTY(QString errorText READ errorText WRITE setErrorText NOTIFY "
             "errorTextChanged)\n    Q_PROPERTY(bool closeOnPressEscape READ closeOnPressEscape WRITE "
             "setCloseOnPressEscape)\n\npublic:\n    enum Status\n    {\n        Null,\n        Ready,\n        "
             "Loading,\n        Error\n    };\n    Q_ENUM(Status)\n    enum FillMode\n    {\n        Stretch,\n        "
             "PreserveAspectFit,\n        PreserveAspectCrop,\n        Tile,\n        TileVertically,\n        "
             "TileHorizontally,\n        Pad\n    };\n    Q_ENUM(FillMode)\n\n    explicit EImage(QWidget *parent = "
             "nullptr);\n\n    void loadNow();\n    bool lazy() const;\n    int status() const;\n    void "
             "closePreview();\n    void resetPreview();\n    int fillMode() const;\n    QImage image() const;\n    "
             "bool preview() const;\n    bool infinite() const;\n    QString source() const;\n    EImageViewer "
             "*viewer();\n    double maxScale() const;\n    double minScale() const;\n    void setLazy(bool lazy);\n   "
             " double zoomRate() const;\n    int initialIndex() const;\n    int previewIndex() const;\n    bool "
             "downloadBusy() const;\n    QString errorText() const;\n    bool showProgress() const;\n    bool "
             "allowDownload() const;\n    void setFillMode(int mode);\n    double previewScale() const;\n    bool "
             "previewVisible() const;\n    bool showThumbnails() const;\n    bool hideOnClickModal() const;\n    bool "
             "setActiveItem(int index);\n    void setPreview(bool preview);\n    void setZoomRate(double rate);\n    "
             "double previewRotation() const;\n    void setMaxScale(double scale);\n    void setMinScale(double "
             "scale);\n    bool closeOnPressEscape() const;\n    void setInfinite(bool infinite);\n    void "
             "setInitialIndex(int index);\n    void setShowProgress(bool show);\n    QSize sizeHint() const "
             "override;\n    bool zoomPreview(double factor);\n    bool openPreview(int index = -1);\n    bool "
             "showPreview(int index = -1);\n    void setAllowDownload(bool allow);\n    void setShowThumbnails(bool "
             "show);\n    QStringList previewSources() const;\n    void setImage(const QImage &image);\n    bool "
             "previewFlippedVertical() const;\n    void setHideOnClickModal(bool hide);\n    void "
             "setErrorWidget(QWidget *widget);\n    bool previewFlippedHorizontal() const;\n    bool "
             "rotatePreview(double angle = 90);\n    bool setSource(const QString &source);\n    void "
             "setViewerWidget(QWidget *widget);\n    void setCloseOnPressEscape(bool close);\n    void "
             "setErrorText(const QString &text);\n    void setToolbarWidget(QWidget *widget);\n    bool "
             "flipPreview(bool vertical = false);\n    void setPlaceholderWidget(QWidget *widget);\n    void "
             "setPreviewSrcList(const QStringList &sources);\n    bool downloadPreview(const QString &destination = "
             "QString());\n\nsignals:\n    void loaded();\n    void clicked();\n    void loadError();\n    void "
             "previewShown();\n    void previewClosed();\n    void errorTextChanged();\n    void statusChanged(int "
             "status);\n    void previewSwitched(int index);\n    void previewRotated(double angle);\n    void "
             "downloaded(const QUrl &destination);\n    void downloadFailed(const QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new EImage(parent); }},
        {QString::fromUtf8("ETour"),
         QString::fromUtf8("data"),
         QString::fromUtf8("漫游引导"),
         QString::fromUtf8("Tour"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open ETour\", "
                           "parent);\nauto *dialog = new ETour(button);\ndialog->addStep(button, \"Welcome\", \"This "
                           "is the tour target.\");\nQObject::connect(button, &QPushButton::clicked, dialog, [button, "
                           "dialog] { dialog->start();\n});\n"),
         QString::fromUtf8(
             "class ETour : public QDialog\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(QVariant step READ stepData NOTIFY stepChanged)\n"
             "    Q_PROPERTY(QWidget *target READ target NOTIFY targetChanged)\n"
             "    Q_PROPERTY(bool mask READ mask WRITE setMask NOTIFY maskChanged)\n"
             "    Q_PROPERTY(int stepCount READ stepCount NOTIFY stepCountChanged)\n"
             "    Q_PROPERTY(bool finalStep READ finalStep NOTIFY finalStepChanged)\n"
             "    Q_PROPERTY(qreal gapOffset READ gapOffset NOTIFY gapOffsetChanged)\n"
             "    Q_PROPERTY(qreal gapRadius READ gapRadius NOTIFY gapRadiusChanged)\n"
             "    Q_PROPERTY(QVariantMap gap READ gap WRITE setGap NOTIFY gapChanged)\n"
             "    Q_PROPERTY(QRectF highlight READ highlight NOTIFY highlightChanged)\n"
             "    Q_PROPERTY(QString type READ type WRITE setType NOTIFY typeChanged)\n"
             "    Q_PROPERTY(QVariantList steps READ steps WRITE setSteps NOTIFY stepsChanged)\n"
             "    Q_PROPERTY(QPointF cardPosition READ cardPosition NOTIFY cardPositionChanged)\n"
             "    Q_PROPERTY(bool effectiveMask READ effectiveMask NOTIFY effectiveMaskChanged)\n"
             "    Q_PROPERTY(QString effectiveType READ effectiveType NOTIFY effectiveTypeChanged)\n"
             "    Q_PROPERTY(QPointF targetPosition READ targetPosition NOTIFY targetPositionChanged)\n"
             "    Q_PROPERTY(bool showArrow READ showArrow WRITE setShowArrow NOTIFY showArrowChanged)\n"
             "    Q_PROPERTY(bool showClose READ showClose WRITE setShowClose NOTIFY showCloseChanged)\n"
             "    Q_PROPERTY(QColor maskColor READ maskColor WRITE setMaskColor NOTIFY maskColorChanged)\n"
             "    Q_PROPERTY(int currentStep READ current WRITE setCurrentStep NOTIFY currentStepChanged)\n"
             "    Q_PROPERTY(QVariant nextButtonProps READ nextButtonProps NOTIFY nextButtonPropsChanged)\n"
             "    Q_PROPERTY(QString placement READ placement WRITE setPlacement NOTIFY placementChanged)\n"
             "    Q_PROPERTY(QString effectivePlacement READ effectivePlacement NOTIFY effectivePlacementChanged)\n"
             "    Q_PROPERTY(QVariant previousButtonProps READ previousButtonProps NOTIFY previousButtonPropsChanged)\n"
             "    Q_PROPERTY(bool scrollIntoView READ scrollIntoView WRITE setScrollIntoView NOTIFY "
             "scrollIntoViewChanged)\n"
             "    Q_PROPERTY(QVariant effectiveScrollOptions READ effectiveScrollOptions NOTIFY "
             "effectiveScrollOptionsChanged)\n"
             "    Q_PROPERTY(bool closeOnPressEscape READ closeOnPressEscape WRITE setCloseOnPressEscape\n"
             "               NOTIFY closeOnPressEscapeChanged)\n"
             "    Q_PROPERTY(bool targetAreaClickable READ targetAreaClickable WRITE setTargetAreaClickable\n"
             "               NOTIFY targetAreaClickableChanged)\n"
             "    Q_PROPERTY(QVariantMap scrollIntoViewOptions READ scrollIntoViewOptions WRITE "
             "setScrollIntoViewOptions\n"
             "               NOTIFY scrollIntoViewOptionsChanged)\n"
             "\n"
             "public:\n"
             "    ~ETour() override;\n"
             "    explicit ETour(QWidget *parent = nullptr);\n"
             "\n"
             "    bool next();\n"
             "    bool start();\n"
             "    bool previous();\n"
             "    bool mask() const;\n"
             "    int current() const;\n"
             "    bool goTo(int index);\n"
             "    QString type() const;\n"
             "    int stepCount() const;\n"
             "    bool finalStep() const;\n"
             "    bool showArrow() const;\n"
             "    bool showClose() const;\n"
             "    QVariantMap gap() const;\n"
             "    qreal gapOffset() const;\n"
             "    qreal gapRadius() const;\n"
             "    void setMask(bool mask);\n"
             "    QWidget *target() const;\n"
             "    QRectF highlight() const;\n"
             "    QColor maskColor() const;\n"
             "    QString placement() const;\n"
             "    QVariant stepData() const;\n"
             "    bool effectiveMask() const;\n"
             "    QVariantList steps() const;\n"
             "    QRect highlightRect() const;\n"
             "    bool scrollIntoView() const;\n"
             "    QPointF cardPosition() const;\n"
             "    QString effectiveType() const;\n"
             "    void setCurrentStep(int index);\n"
             "    QPointF targetPosition() const;\n"
             "    bool closeOnPressEscape() const;\n"
             "    void setShowArrow(bool visible);\n"
             "    void setShowClose(bool visible);\n"
             "    QVariant nextButtonProps() const;\n"
             "    bool targetAreaClickable() const;\n"
             "    void setType(const QString &type);\n"
             "    QString effectivePlacement() const;\n"
             "    void setGap(const QVariantMap &gap);\n"
             "    QVariant previousButtonProps() const;\n"
             "    void setScrollIntoView(bool enabled);\n"
             "    void setMaskColor(const QColor &color);\n"
             "    QVariant effectiveScrollOptions() const;\n"
             "    void setCloseOnPressEscape(bool enabled);\n"
             "    void setSteps(const QVariantList &steps);\n"
             "    QVariantMap scrollIntoViewOptions() const;\n"
             "    void setTargetAreaClickable(bool enabled);\n"
             "    void setPlacement(const QString &placement);\n"
             "    void setScrollIntoViewOptions(const QVariantMap &options);\n"
             "    void setTargetResolver(std::function<QWidget *(const QVariantMap &)> resolver);\n"
             "    void addStep(QWidget *target, const QString &title, const QString &description);\n"
             "    void setIndicatorsFactory(std::function<QWidget *(int, int, QWidget *)> factory);\n"
             "    void setHeaderFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n"
             "    void setDescriptionFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n"
             "\n"
             "signals:\n"
             "    void finished();\n"
             "    void gapChanged();\n"
             "    void maskChanged();\n"
             "    void stepChanged();\n"
             "    void typeChanged();\n"
             "    void stepsChanged();\n"
             "    void targetChanged();\n"
             "    void changed(int index);\n"
             "    void finalStepChanged();\n"
             "    void gapOffsetChanged();\n"
             "    void gapRadiusChanged();\n"
             "    void highlightChanged();\n"
             "    void maskColorChanged();\n"
             "    void placementChanged();\n"
             "    void showArrowChanged();\n"
             "    void showCloseChanged();\n"
             "    void stepCountChanged();\n"
             "    void currentStepChanged();\n"
             "    void cardPositionChanged();\n"
             "    void effectiveMaskChanged();\n"
             "    void effectiveTypeChanged();\n"
             "    void scrollIntoViewChanged();\n"
             "    void targetPositionChanged();\n"
             "    void nextButtonPropsChanged();\n"
             "    void closeOnPressEscapeChanged();\n"
             "    void effectivePlacementChanged();\n"
             "    void previousButtonPropsChanged();\n"
             "    void targetAreaClickableChanged();\n"
             "    void scrollIntoViewOptionsChanged();\n"
             "    void effectiveScrollOptionsChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open ETour", parent);
             auto *dialog = new ETour(button);
             dialog->addStep(button, "Welcome", "This is the tour target.");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->start(); });
             return button;
         }},
        {QString::fromUtf8("EPagination"),
         QString::fromUtf8("data"),
         QString::fromUtf8("分页"),
         QString::fromUtf8("Pagination"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EPagination(parent);\nif (auto *pagination = qobject_cast<EPagination *>(widget))\n    "
                           "    pagination->setTotal(123);"),
         QString::fromUtf8(
             "class EPagination : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(int page READ page WRITE setPage "
             "NOTIFY pageChanged)\n    Q_PROPERTY(int pageCount READ pageCount NOTIFY pageCountChanged)\n    "
             "Q_PROPERTY(QString pageLayout READ pageLayout WRITE setPageLayout)\n    Q_PROPERTY(int total READ total "
             "WRITE setTotal NOTIFY totalChanged)\n    Q_PROPERTY(int currentPage READ page WRITE setPage NOTIFY "
             "pageChanged)\n    Q_PROPERTY(int pageSize READ pageSize WRITE setPageSize NOTIFY "
             "pageSizeChanged)\n\npublic:\n    explicit EPagination(QWidget *parent = nullptr);\n\n    bool next();\n  "
             "  bool previous();\n    int page() const;\n    int total() const;\n    int pageSize() const;\n    int "
             "pageCount() const;\n    int pagerCount() const;\n    bool setPage(int page);\n    bool showTotal() "
             "const;\n    void setSize(ESize size);\n    void setTotal(int total);\n    QString pageLayout() const;\n  "
             "  QList<int> pageSizes() const;\n    bool buttonBackground() const;\n    int explicitPageCount() "
             "const;\n    bool hideOnSinglePage() const;\n    void setPagerCount(int count);\n    void setPageSize(int "
             "pageSize);\n    void setShowTotal(bool visible);\n    QSize sizeHint() const override;\n    QList<int> "
             "visiblePages() const;\n    void setExplicitPageCount(int count);\n    void setCustomWidget(QWidget "
             "*widget);\n    void setNextText(const QString &text);\n    void setPrevText(const QString &text);\n    "
             "void setButtonBackground(bool enabled);\n    void setHideOnSinglePage(bool enabled);\n    void "
             "setPageLayout(const QString &layout);\n    void setPageSizes(const QList<int> &sizes);\n\nsignals:\n    "
             "void nextClicked(int page);\n    void pageChanged(int page);\n    void currentChange(int page);\n    "
             "void totalChanged(int total);\n    void sizeChange(int pageSize);\n    void previousClicked(int page);\n "
             "   void pageCountChanged(int count);\n    void pageSizeChanged(int pageSize);\n    void changed(int "
             "page, int pageSize);\n};"),
         [](QWidget *parent) -> QWidget * { return new EPagination(parent); }},
        {QString::fromUtf8("EResult"),
         QString::fromUtf8("data"),
         QString::fromUtf8("结果"),
         QString::fromUtf8("Result"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new "
                           "EUI::EResult(parent);\ncontrol->setResult(QObject::tr(\"Completed\"), QObject::tr(\"The "
                           "project has been saved.\"));"),
         QString::fromUtf8(
             "class EResult : public QWidget\n{\n    Q_OBJECT\n\npublic:\n    explicit EResult(QWidget *parent = "
             "nullptr);\n\n    void addAction(QWidget *action);\n    void setStyleType(EStyle style);\n    QSize "
             "sizeHint() const override;\n    void setIconWidget(QWidget *widget);\n    void setTitle(const QString "
             "&title);\n    void setTitleWidget(QWidget *widget);\n    void setSubTitle(const QString &text);\n    "
             "void setSubTitleWidget(QWidget *widget);\n    void setResult(const QString &title, const QString "
             "&description, bool success = true);\n};"),
         [](QWidget *parent) -> QWidget * { return new EResult(parent); }},
        {QString::fromUtf8("EProgress"),
         QString::fromUtf8("data"),
         QString::fromUtf8("进度条"),
         QString::fromUtf8("Progress"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EProgress(parent);\nif (auto *progress = qobject_cast<EProgress *>(widget))\n        "
                           "progress->setValue(65);"),
         QString::fromUtf8(
             "class EProgress : public QProgressBar\n{\n    Q_OBJECT\n    Q_PROPERTY(QString displayText READ "
             "displayText)\n    Q_PROPERTY(bool striped READ striped WRITE setStriped)\n    Q_PROPERTY(qreal "
             "percentage READ percentage WRITE setPercentage)\n    Q_PROPERTY(bool stripedFlow READ stripedFlow WRITE "
             "setStripedFlow)\n    Q_PROPERTY(bool indeterminate READ indeterminate WRITE setIndeterminate)\n    "
             "Q_PROPERTY(qreal progress READ progress WRITE setProgress NOTIFY progressChanged)\n\npublic:\n    "
             "explicit EProgress(QWidget *parent = nullptr);\n\n    using QProgressBar::setFormat;\n\n    bool "
             "striped() const;\n    qreal progress() const;\n    qreal percentage() const;\n    void setValue(int "
             "value);\n    bool stripedFlow() const;\n    bool indeterminate() const;\n    QString displayText() "
             "const;\n    void setProgress(qreal value);\n    void setStriped(bool striped);\n    void setDuration(int "
             "duration);\n    void setStripedFlow(bool flow);\n    void setStrokeWidth(int width);\n    void "
             "setPercentage(qreal value);\n    void setStyleType(EStyle style);\n    void setTextInside(bool "
             "inside);\n    QSize sizeHint() const override;\n    void setColor(const QColor &color);\n    void "
             "setTextWidget(QWidget *widget);\n    void setStatus(const QString &status);\n    void "
             "setIndeterminate(bool indeterminate);\n    void setStrokeLinecap(const QString &cap);\n    void "
             "setColorStops(const QVariantList &stops);\n    void setFormat(std::function<QString(qreal)> format);\n   "
             " void setColorFunction(std::function<QColor(qreal)> color);\n\nsignals:\n    void progressChanged(qreal "
             "progress);\n};"),
         [](QWidget *parent) -> QWidget * { return new EProgress(parent); }},
        {QString::fromUtf8("EQRCode"),
         QString::fromUtf8("data"),
         QString::fromUtf8("二维码"),
         QString::fromUtf8("QR code"),
         QString::fromUtf8("#include <EQRCode.h>\n\nauto *control = new EUI::EQRCode(parent);"),
         QString::fromUtf8(
             "class EQRCode : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool valid READ valid NOTIFY changed)\n  "
             "  Q_PROPERTY(int modules READ modules NOTIFY changed)\n    Q_PROPERTY(QString text READ text WRITE "
             "setText NOTIFY changed)\n    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed)\n    "
             "Q_PROPERTY(int quietZone READ quietZone WRITE setQuietZone NOTIFY changed)\n    Q_PROPERTY(int "
             "errorCorrection READ errorCorrection WRITE setErrorCorrection NOTIFY changed)\n    Q_PROPERTY(QColor "
             "backgroundColor READ backgroundColor WRITE setBackgroundColor NOTIFY changed)\n\npublic:\n    explicit "
             "EQRCode(QWidget *parent = nullptr);\n\n    bool valid() const;\n    int modules() const;\n    QColor "
             "color() const;\n    QString text() const;\n    int quietZone() const;\n    int errorCorrection() "
             "const;\n    QColor backgroundColor() const;\n    QSize sizeHint() const override;\n    void "
             "setQuietZone(int quietZone);\n    bool moduleAt(int x, int y) const;\n    bool setText(const QString "
             "&text);\n    QImage image(int size = 256) const;\n    void setColor(const QColor &color);\n    void "
             "setErrorCorrection(int correction);\n    void setBackgroundColor(const QColor &color);\n\nsignals:\n    "
             "void changed();\n};"),
         [](QWidget *parent) -> QWidget * { return new EQRCode(parent); }},
        {QString::fromUtf8("EAvatarGroup"),
         QString::fromUtf8("data"),
         QString::fromUtf8("头像组"),
         QString::fromUtf8("Avatar group"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EAvatarGroup(parent);\nif (auto *avatars = qobject_cast<EAvatarGroup *>(widget))\n     "
                           "   avatars->setNames({\"Qt\", \"EU\", \"C+\"});"),
         QString::fromUtf8(
             "class EAvatarGroup : public ESpace\n{\n    Q_OBJECT\n    Q_PROPERTY(int count READ count)\n    "
             "Q_PROPERTY(int collapsedCount READ collapsedCount)\n    Q_PROPERTY(bool collapseAvatars READ "
             "collapseAvatars WRITE setCollapseAvatars)\n    Q_PROPERTY(bool collapseAvatarsTooltip READ "
             "collapseAvatarsTooltip WRITE setCollapseAvatarsTooltip)\n\npublic:\n    explicit EAvatarGroup(QWidget "
             "*parent = nullptr);\n\n    int count() const;\n    bool openCollapsed();\n    void closeCollapsed();\n   "
             " int collapsedCount() const;\n    bool collapseAvatars() const;\n    void setAvatarSize(int size);\n    "
             "void setOverlap(int overlap);\n    QSize sizeHint() const override;\n    QList<EAvatar *> avatars() "
             "const;\n    bool collapseAvatarsTooltip() const;\n    void setShape(const QString &shape);\n    void "
             "setCollapseAvatars(bool collapse);\n    void setMaxCollapseAvatars(int maximum);\n    void "
             "setNames(const QStringList &names);\n    void setCollapseAvatarsTooltip(bool enabled);\n    void "
             "addWidget(QWidget *widget, int stretch = 0);\n};"),
         [](QWidget *parent) -> QWidget * { return new EAvatarGroup(parent); }},
        {QString::fromUtf8("EListy"),
         QString::fromUtf8("data"),
         QString::fromUtf8("虚拟列表"),
         QString::fromUtf8("Virtual list"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "EListy(parent);\nif (auto *list = qobject_cast<EList *>(widget))\n    {\n        QStringList values = "
             "options;\n        if (qobject_cast<EListy *>(list))\n        {\n            values.clear();\n            "
             "for (int i = 0; i < 10000; ++i)\n                values << QString(\"Record %1\").arg(i + 1);\n        "
             "}\n        list->setItems(values);\n    }"),
         QString::fromUtf8("class EListy : public EList\n{\n    Q_OBJECT\n\npublic:\n    explicit EListy(QWidget "
                           "*parent = nullptr);\n};"),
         [](QWidget *parent) -> QWidget * { return new EListy(parent); }},
        {QString::fromUtf8("ECalendar"),
         QString::fromUtf8("data"),
         QString::fromUtf8("日历"),
         QString::fromUtf8("Calendar"),
         QString::fromUtf8("#include <ECalendar.h>\n\nauto *control = new EUI::ECalendar(parent);"),
         QString::fromUtf8(
             "class ECalendar : public EDatePickerPanel\n{\n    Q_OBJECT\n    Q_PROPERTY(QDate selectedDay READ "
             "selectedDay)\n    Q_PROPERTY(int displayedMonths READ displayedMonths)\n    Q_PROPERTY(QVariantList "
             "range READ range WRITE setRange)\n    Q_PROPERTY(QVariantList validatedRange READ validatedRange)\n    "
             "Q_PROPERTY(QString controllerType READ controllerType WRITE setControllerType)\n\npublic:\n    explicit "
             "ECalendar(QWidget *parent = nullptr);\n\n    QDate selectedDay() const;\n    QVariantList range() "
             "const;\n    int displayedMonths() const;\n    QString controllerType() const;\n    bool pickDay(const "
             "QDate &date);\n    QSize sizeHint() const override;\n    QVariantList validatedRange() const;\n    void "
             "setHeaderWidget(QWidget *widget);\n    bool selectDate(const QVariant &value);\n    void "
             "setMaximumDate(const QDate &date);\n    void setMinimumDate(const QDate &date);\n    void setRange(const "
             "QVariantList &range);\n    bool selectDate(const QDate &date) override;\n    void "
             "setControllerType(const QString &type);\n    void markDate(const QDate &date, const QColor &color);\n    "
             "void setDisabledDate(std::function<bool(const QDate &)> disabled);\n    void "
             "setFormatter(std::function<QString(int, const QString &)> formatter);\n    void "
             "setDateCellFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n\nsignals:\n    "
             "void dateSelected(const QString &value);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECalendar(parent); }},
        {QString::fromUtf8("ECarousel"),
         QString::fromUtf8("data"),
         QString::fromUtf8("走马灯"),
         QString::fromUtf8("Carousel"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "ECarousel(parent);\nif (auto *carousel = qobject_cast<ECarousel *>(widget))\n        for (const auto "
             "&label : options)\n        {\n            auto *slide = new EText(label, carousel);\n            "
             "slide->setAlignment(Qt::AlignCenter);\n            slide->setMinimumHeight(120);\n            "
             "carousel->addSlide(slide);\n        }"),
         QString::fromUtf8(
             "class ECarousel : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(int count READ count)\n    "
             "Q_PROPERTY(bool loop READ loop WRITE setLoop)\n    Q_PROPERTY(QString type READ type WRITE setType)\n    "
             "Q_PROPERTY(QString arrow READ arrow WRITE setArrow)\n    Q_PROPERTY(int interval READ interval WRITE "
             "setInterval)\n    Q_PROPERTY(QVariantList model READ model WRITE setModel)\n    Q_PROPERTY(bool autoplay "
             "READ autoplay WRITE setAutoplay)\n    Q_PROPERTY(QString trigger READ trigger WRITE setTrigger)\n    "
             "Q_PROPERTY(double cardScale READ cardScale WRITE setCardScale)\n    Q_PROPERTY(QString direction READ "
             "direction WRITE setDirection)\n    Q_PROPERTY(bool motionBlur READ motionBlur WRITE setMotionBlur)\n    "
             "Q_PROPERTY(bool interactive READ interactive WRITE setInteractive)\n    Q_PROPERTY(int initialIndex READ "
             "initialIndex WRITE setInitialIndex)\n    Q_PROPERTY(bool pauseOnHover READ pauseOnHover WRITE "
             "setPauseOnHover)\n    Q_PROPERTY(int currentIndex READ index WRITE setCurrentIndex NOTIFY changed)\n    "
             "Q_PROPERTY(QString indicatorPosition READ indicatorPosition WRITE setIndicatorPosition)\n\npublic:\n    "
             "~ECarousel() override;\n    explicit ECarousel(QWidget *parent = nullptr);\n\n    bool next();\n    bool "
             "previous();\n    int count() const;\n    int index() const;\n    bool loop() const;\n    int interval() "
             "const;\n    QString type() const;\n    QString arrow() const;\n    bool autoplay() const;\n    bool "
             "motionBlur() const;\n    void setLoop(bool loop);\n    QString trigger() const;\n    double cardScale() "
             "const;\n    int initialIndex() const;\n    bool interactive() const;\n    void setIndex(int index);\n    "
             "QString direction() const;\n    bool pauseOnHover() const;\n    QVariantList model() const;\n    void "
             "addSlide(QWidget *slide);\n    void setMotionBlur(bool blur);\n    void setAutoplay(bool autoplay);\n    "
             "void setCardScale(double scale);\n    bool setCurrentIndex(int index);\n    void setInitialIndex(int "
             "index);\n    QSize sizeHint() const override;\n    void setPauseOnHover(bool pause);\n    QString "
             "indicatorPosition() const;\n    void setType(const QString &type);\n    void setInterval(int "
             "milliseconds);\n    void setArrow(const QString &arrow);\n    void setInteractive(bool interactive);\n   "
             " void setTrigger(const QString &trigger);\n    void setModel(const QVariantList &model);\n    bool "
             "setActiveItem(const QVariant &value);\n    void setDirection(const QString &direction);\n    void "
             "setIndicatorPosition(const QString &position);\n    void setSlideFactory(std::function<QWidget *(const "
             "QVariant &, int, QWidget *)> factory);\n\nsignals:\n    void changed(int index);\n    void "
             "indexChanged(int index, int previous);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECarousel(parent); }},
        {QString::fromUtf8("ESkeletonItem"),
         QString::fromUtf8("data"),
         QString::fromUtf8("骨架项"),
         QString::fromUtf8("Skeleton item"),
         QString::fromUtf8("#include <ESkeletonItem.h>\n\nauto *control = new EUI::ESkeletonItem(parent);"),
         QString::fromUtf8("class ESkeletonItem : public QWidget\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "ESkeletonItem(QWidget *parent = nullptr);\n\n    void setAnimated(bool animated);\n    "
                           "QSize sizeHint() const override;\n    void setVariant(const QString &variant);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESkeletonItem(parent); }},
        {QString::fromUtf8("ETimeline"),
         QString::fromUtf8("data"),
         QString::fromUtf8("时间线"),
         QString::fromUtf8("Timeline"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *widget = new "
                           "ETimeline(parent);\nwidget->setModel({QVariantMap{{\"timestamp\",\"09:00\"},{\"content\","
                           "\"Project created\"}},QVariantMap{{\"timestamp\",\"10:30\"},{\"content\",\"Components "
                           "added\"}},QVariantMap{{\"timestamp\",\"12:00\"},{\"content\",\"Build passed\"}}});"),
         QString::fromUtf8(
             "class ETimeline : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QString mode READ mode WRITE "
             "setMode)\n    Q_PROPERTY(bool reverse READ reverse WRITE setReverse)\n\npublic:\n    explicit "
             "ETimeline(QWidget *parent = nullptr);\n\n    QString mode() const;\n    bool reverse() const;\n    void "
             "setReverse(bool reverse);\n    QSize sizeHint() const override;\n    void setMode(const QString "
             "&mode);\n    QVariantList displayEvents() const;\n    bool hasHeightForWidth() const override;\n    void "
             "setItems(const QStringList &items);\n    void setModel(const QVariantList &model);\n    int "
             "heightForWidth(int width) const override;\n    void setDotFactory(std::function<QWidget *(const "
             "QVariantMap &, QWidget *)> factory);\n    void setContentFactory(std::function<QWidget *(const "
             "QVariantMap &, QWidget *)> factory);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETimeline(parent); }},
        {QString::fromUtf8("ECollapse"),
         QString::fromUtf8("data"),
         QString::fromUtf8("折叠面板"),
         QString::fromUtf8("Collapse"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *widget = new "
             "ECollapse(parent);\nwidget->setModel({QVariantMap{{\"name\",\"details\"},{\"title\",\"Project "
             "details\"},{\"content\",\"EUI-QtWidgets\"}},QVariantMap{{\"name\",\"build\"},{\"title\",\"Build "
             "system\"},{\"content\",\"CMake / C++17\"}}});\nwidget->setActiveNames({\"details\"});"),
         QString::fromUtf8(
             "class ECollapse : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(bool accordion READ accordion WRITE "
             "setAccordion)\n    Q_PROPERTY(QStringList activeNames READ activeNames WRITE "
             "setActiveNames)\n\npublic:\n    explicit ECollapse(QWidget *parent = nullptr);\n\n    bool accordion() "
             "const;\n    QStringList activeNames() const;\n    QSize sizeHint() const override;\n    QStringList "
             "pendingNames() const;\n    bool toggle(const QString &name);\n    void setAccordion(bool accordion);\n   "
             " void setModel(const QVariantList &model);\n    bool isExpanded(const QString &name) const;\n    void "
             "setActiveNames(const QStringList &names);\n    void setExpandIconPosition(const QString &position);\n    "
             "void setBeforeCollapse(std::function<bool(const QString &, bool)> guard);\n    void addPanel(const "
             "QString &title, QWidget *content, bool expanded = false);\n    void "
             "setTitleFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n    void "
             "setContentFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n    void "
             "setIconFactory(std::function<QWidget *(const QVariantMap &, bool, QWidget *)> factory);\n    void "
             "setBeforeCollapseAsync(std::function<void(const QString &, bool, std::function<void(bool)>)> "
             "guard);\n\nsignals:\n    void changed(const QStringList &names);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECollapse(parent); }},
        {QString::fromUtf8("EMediaPlayer"),
         QString::fromUtf8("data"),
         QString::fromUtf8("媒体播放器"),
         QString::fromUtf8("Media player"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EMediaPlayer(parent);\nif (auto *player = qobject_cast<EMediaPlayer *>(widget))\n    "
                           "{\n        auto *picker = new EFilePicker(player);\n        player->addWidget(picker);\n   "
                           "     QObject::connect(picker,\n                         &EFilePicker::pathChanged,\n       "
                           "                  player,\n                         [player](const QString &path) { "
                           "player->setSource(QUrl::fromLocalFile(path)); });\n    }"),
         QString::fromUtf8(
             "class EMediaPlayer : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(bool seekable READ seekable "
             "NOTIFY seekableChanged)\n    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)\n    "
             "Q_PROPERTY(qint64 position READ position NOTIFY positionChanged)\n    Q_PROPERTY(bool muted READ muted "
             "WRITE setMuted NOTIFY mutedChanged)\n    Q_PROPERTY(QUrl source READ source WRITE setSource NOTIFY "
             "sourceChanged)\n    Q_PROPERTY(QString errorString READ errorString NOTIFY errorStringChanged)\n    "
             "Q_PROPERTY(double volume READ volume WRITE setVolume NOTIFY volumeChanged)\n    Q_PROPERTY(int "
             "playbackState READ playbackState NOTIFY playbackStateChanged)\n    Q_PROPERTY(bool autoPlay READ "
             "autoPlay WRITE setAutoPlay NOTIFY autoPlayChanged)\n    Q_PROPERTY(bool controlsVisible READ "
             "controlsVisible WRITE setControlsVisible NOTIFY controlsVisibleChanged)\n\npublic:\n    ~EMediaPlayer() "
             "override;\n    explicit EMediaPlayer(QWidget *parent = nullptr);\n\n    void play();\n    void stop();\n "
             "   void pause();\n    bool muted() const;\n    QUrl source() const;\n    bool autoPlay() const;\n    "
             "bool seekable() const;\n    double volume() const;\n    bool available() const;\n    qint64 duration() "
             "const;\n    qint64 position() const;\n    int playbackState() const;\n    void setMuted(bool muted);\n   "
             " bool seek(qint64 position);\n    QString errorString() const;\n    bool controlsVisible() const;\n    "
             "void setVolume(double volume);\n    void setAutoPlay(bool autoplay);\n    QSize sizeHint() const "
             "override;\n    void setSource(const QUrl &source);\n    void setControlsVisible(bool "
             "visible);\n\nsignals:\n    void mutedChanged(bool muted);\n    void volumeChanged(double volume);\n    "
             "void error(const QString &message);\n    void autoPlayChanged(bool autoplay);\n    void failed(const "
             "QString &message);\n    void seekableChanged(bool seekable);\n    void playbackStateChanged(int "
             "state);\n    void durationChanged(qint64 duration);\n    void positionChanged(qint64 position);\n    "
             "void sourceChanged(const QUrl &source);\n    void controlsVisibleChanged(bool visible);\n    void "
             "errorStringChanged(const QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new EMediaPlayer(parent); }},
        {QString::fromUtf8("EStatistic"),
         QString::fromUtf8("data"),
         QString::fromUtf8("统计"),
         QString::fromUtf8("Statistic"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nauto *control = new EUI::EStatistic(parent);\ncontrol->setTitle(QObject::tr(\"Active "
             "users\"));\ncontrol->setValue(12345);"),
         QString::fromUtf8("class EStatistic : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool animating READ animating)\n"
             "    Q_PROPERTY(qreal displayNumber READ displayNumber)\n"
             "    Q_PROPERTY(int duration READ duration WRITE setDuration)\n"
             "    Q_PROPERTY(bool animated READ animated WRITE setAnimated)\n"
             "    Q_PROPERTY(qreal startValue READ startValue WRITE setStartValue)\n"
             "\n"
             "public:\n"
             "    explicit EStatistic(QWidget *parent = nullptr);\n"
             "\n"
             "    void stop();\n"
             "    void tick();\n"
             "    void restart();\n"
             "    int duration() const;\n"
             "    bool animated() const;\n"
             "    bool animating() const;\n"
             "    QVariant value() const;\n"
             "    qreal remaining() const;\n"
             "    qreal startValue() const;\n"
             "    qreal displayNumber() const;\n"
             "    QString displayValue() const;\n"
             "    void setAnimated(bool enabled);\n"
             "    void setDuration(int duration);\n"
             "    void setStartValue(qreal start);\n"
             "    QSize sizeHint() const override;\n"
             "    void setPrecision(int precision);\n"
             "    void setCountdown(bool countdown);\n"
             "    void setTitle(const QString &title);\n"
             "    void setTitleWidget(QWidget *widget);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setFormat(const QString &format);\n"
             "    void setPrefix(const QString &prefix);\n"
             "    void setPrefixWidget(QWidget *widget);\n"
             "    void setSuffix(const QString &suffix);\n"
             "    void setSuffixWidget(QWidget *widget);\n"
             "    void setSeparators(const QString &group, const QString &decimal);\n"
             "    void setFormatter(std::function<QString(const QVariant &)> formatter);\n"
             "\n"
             "signals:\n"
             "    void finished();\n"
             "    void changed(qreal remaining);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EStatistic(parent); }},
        {QString::fromUtf8("ECountdown"),
         QString::fromUtf8("data"),
         QString::fromUtf8("倒计时"),
         QString::fromUtf8("Countdown"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nauto *control = new "
             "EUI::ECountdown(parent);\ncontrol->setDeadline(QDateTime::currentDateTime().addSecs(3600));"),
         QString::fromUtf8("class ECountdown : public EStatistic\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "ECountdown(QWidget *parent = nullptr);\n\n    void setDeadline(const QDateTime "
                           "&deadline);\n\nsignals:\n    void finish();\n};"),
         [](QWidget *parent) -> QWidget * { return new ECountdown(parent); }},
        {QString::fromUtf8("EChip"),
         QString::fromUtf8("data"),
         QString::fromUtf8("胶囊标签"),
         QString::fromUtf8("Chip"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EChip(parent);\nif (auto *chip = qobject_cast<EChip *>(widget))\n        chip->setText(\"Qt Widgets\");"),
         QString::fromUtf8("class EChip : public ETag\n{\n    Q_OBJECT\n\npublic:\n    explicit EChip(QWidget *parent "
                           "= nullptr);\n\nsignals:\n    void removed();\n};"),
         [](QWidget *parent) -> QWidget * { return new EChip(parent); }},
        {QString::fromUtf8("ESegmented"),
         QString::fromUtf8("data"),
         QString::fromUtf8("分段控制"),
         QString::fromUtf8("Segmented"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ESegmented(parent);\nif (auto *segmented = qobject_cast<ESegmented *>(widget))\n       "
                           " segmented->setOptions({\"Day\", \"Week\", \"Month\"});"),
         QString::fromUtf8(
             "class ESegmented : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariant currentValue READ "
             "currentValue)\n    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex)\n\npublic:\n    "
             "explicit ESegmented(QWidget *parent = nullptr);\n\n    bool block() const;\n    QString value() const;\n "
             "   bool select(int index);\n    int currentIndex() const;\n    void setSize(ESize size);\n    void "
             "setBlock(bool block);\n    QVariant currentItem() const;\n    QVariant currentValue() const;\n    bool "
             "moveSelection(int offset);\n    void setCurrentIndex(int index);\n    QSize sizeHint() const override;\n "
             "   void setValue(const QString &value);\n    bool selectValue(const QVariant &value);\n    void "
             "setProps(const QVariantMap &props);\n    void setModel(const QVariantList &model);\n    void "
             "setOptions(const QStringList &options);\n    void setDirection(Qt::Orientation direction);\n    void "
             "setOptionFactory(std::function<QWidget *(const QVariant &, bool, QWidget *)> factory);\n\nsignals:\n    "
             "void changed(const QString &value);\n    void selected(const QVariant &value, int index);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESegmented(parent); }},
        {QString::fromUtf8("EStatusView"),
         QString::fromUtf8("data"),
         QString::fromUtf8("状态视图"),
         QString::fromUtf8("Status view"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EStatusView(parent);\nif (auto *state = qobject_cast<EStatusView *>(widget))\n    {\n        "
             "state->setState(EStatusView::Error);\n        QObject::connect(state,\n                         "
             "&EStatusView::retry,\n                         state,\n                         [state]\n                "
             "         {\n                             state->setState(EStatusView::Loading);\n                        "
             "     QTimer::singleShot(\n                                 500, state, [state] { state->setContent(new "
             "EText(\"Loaded successfully\", state)); });\n                         });\n    }"),
         QString::fromUtf8(
             "class EStatusView : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(QWidget *activeView READ "
             "activeView)\n    Q_PROPERTY(QString emptyText READ emptyText WRITE setEmptyText)\n    Q_PROPERTY(QString "
             "errorText READ errorText WRITE setErrorText)\n    Q_PROPERTY(QString retryText READ retryText WRITE "
             "setRetryText)\n    Q_PROPERTY(QString stateName READ stateName WRITE setStateName)\n    "
             "Q_PROPERTY(QString errorTitle READ errorTitle WRITE setErrorTitle)\n\npublic:\n    enum State\n    {\n   "
             "     Content,\n        Loading,\n        Empty,\n        Error\n    };\n\n    explicit "
             "EStatusView(QWidget *parent = nullptr);\n\n    State state() const;\n    QString emptyText() const;\n    "
             "QString errorText() const;\n    QString retryText() const;\n    QString stateName() const;\n    QString "
             "errorTitle() const;\n    QWidget *activeView() const;\n    QSize sizeHint() const override;\n    void "
             "setContent(QWidget *content);\n    void setEmptyText(const QString &text);\n    void setErrorText(const "
             "QString &text);\n    void setRetryText(const QString &text);\n    void setErrorTitle(const QString "
             "&text);\n    void setStateName(const QString &state);\n    void setState(State state, const QString "
             "&message = {});\n\nsignals:\n    void retry();\n};"),
         [](QWidget *parent) -> QWidget * { return new EStatusView(parent); }},
        {QString::fromUtf8("ECompare"),
         QString::fromUtf8("data"),
         QString::fromUtf8("对比"),
         QString::fromUtf8("Compare"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ECompare(parent);\nif (auto *compare = qobject_cast<ECompare *>(widget))\n    {\n      "
                           "  QImage before(400, 200, QImage::Format_RGB32), after(400, 200, QImage::Format_RGB32);\n  "
                           "      before.fill(QColor(\"#91caff\"));\n        after.fill(QColor(\"#d3adf7\"));\n        "
                           "compare->setImages(before, after);\n    }"),
         QString::fromUtf8(
             "class ECompare : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool hover READ hover WRITE setHover)\n "
             "   Q_PROPERTY(bool vertical READ vertical WRITE setVertical)\n    Q_PROPERTY(double value READ value "
             "WRITE setValue NOTIFY moved)\n    Q_PROPERTY(QString afterSource READ afterSource WRITE "
             "setAfterSource)\n    Q_PROPERTY(QString beforeSource READ beforeSource WRITE "
             "setBeforeSource)\n\npublic:\n    explicit ECompare(QWidget *parent = nullptr);\n\n    bool hover() "
             "const;\n    double value() const;\n    bool vertical() const;\n    void setHover(bool hover);\n    "
             "QString afterSource() const;\n    bool setValue(double value);\n    QString beforeSource() const;\n    "
             "void setVertical(bool vertical);\n    QSize sizeHint() const override;\n    void setAfterWidget(QWidget "
             "*widget);\n    void setBeforeWidget(QWidget *widget);\n    void setHandleWidget(QWidget *widget);\n    "
             "void setAfterSource(const QString &source);\n    void setBeforeSource(const QString &source);\n    void "
             "setImages(const QImage &before, const QImage &after);\n\nsignals:\n    void moved(double value);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECompare(parent); }},
        {QString::fromUtf8("EImageViewer"),
         QString::fromUtf8("data"),
         QString::fromUtf8("图片预览"),
         QString::fromUtf8("Image viewer"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EImageViewer\", "
             "parent);\nauto *dialog = new EImageViewer(button);\nQObject::connect(button, &QPushButton::clicked, "
             "dialog, [button, dialog] { dialog->open();\n});\n"),
         QString::fromUtf8(
             "class EImageViewer : public QDialog\n{\n    Q_OBJECT\n    Q_PROPERTY(double scale READ scale NOTIFY "
             "transformed)\n    Q_PROPERTY(bool infinite READ infinite WRITE setInfinite)\n    Q_PROPERTY(double "
             "maxScale READ maxScale WRITE setMaxScale)\n    Q_PROPERTY(double minScale READ minScale WRITE "
             "setMinScale)\n    Q_PROPERTY(double zoomRate READ zoomRate WRITE setZoomRate)\n    Q_PROPERTY(double "
             "rotation READ rotation NOTIFY transformed)\n    Q_PROPERTY(QStringList urlList READ urlList WRITE "
             "setUrlList)\n    Q_PROPERTY(int initialIndex READ initialIndex WRITE setInitialIndex)\n    "
             "Q_PROPERTY(bool showProgress READ showProgress WRITE setShowProgress)\n    Q_PROPERTY(bool allowDownload "
             "READ allowDownload WRITE setAllowDownload)\n    Q_PROPERTY(bool downloadBusy READ downloadBusy NOTIFY "
             "downloadBusyChanged)\n    Q_PROPERTY(bool showThumbnails READ showThumbnails WRITE setShowThumbnails)\n  "
             "  Q_PROPERTY(bool hideOnClickModal READ hideOnClickModal WRITE setHideOnClickModal)\n    Q_PROPERTY(bool "
             "closeOnPressEscape READ closeOnPressEscape WRITE setCloseOnPressEscape)\n    Q_PROPERTY(int currentIndex "
             "READ currentIndex WRITE setActiveItem NOTIFY previewSwitched)\n\npublic:\n    explicit "
             "EImageViewer(QWidget *parent = nullptr);\n\n    void zoomIn();\n    void zoomOut();\n    void "
             "resetPreview();\n    double scale() const;\n    EImage *image() const;\n    bool infinite() const;\n    "
             "double maxScale() const;\n    double minScale() const;\n    double rotation() const;\n    double "
             "zoomRate() const;\n    int currentIndex() const;\n    int initialIndex() const;\n    bool downloadBusy() "
             "const;\n    bool showProgress() const;\n    bool allowDownload() const;\n    bool showThumbnails() "
             "const;\n    QStringList urlList() const;\n    bool flippedVertical() const;\n    bool hideOnClickModal() "
             "const;\n    bool setActiveItem(int index);\n    void setZoomRate(double rate);\n    bool "
             "flippedHorizontal() const;\n    void setMaxScale(double scale);\n    void setMinScale(double scale);\n   "
             " bool closeOnPressEscape() const;\n    void setInfinite(bool infinite);\n    void setInitialIndex(int "
             "index);\n    void setShowProgress(bool show);\n    QSize sizeHint() const override;\n    bool "
             "zoomPreview(double factor);\n    bool openPreview(int index = -1);\n    void setAllowDownload(bool "
             "allow);\n    void setShowThumbnails(bool show);\n    void setHideOnClickModal(bool hide);\n    bool "
             "rotatePreview(double angle = 90);\n    bool setSource(const QString &source);\n    void "
             "setViewerWidget(QWidget *widget);\n    void setCloseOnPressEscape(bool close);\n    void "
             "setToolbarWidget(QWidget *widget);\n    bool flipPreview(bool vertical = false);\n    void "
             "setUrlList(const QStringList &sources);\n    bool downloadPreview(const QString &destination = "
             "QString());\n\nsignals:\n    void transformed();\n    void previewShown();\n    void previewClosed();\n  "
             "  void previewSwitched(int index);\n    void previewRotated(double angle);\n    void "
             "downloadBusyChanged(bool busy);\n    void downloaded(const QUrl &destination);\n    void "
             "downloadFailed(const QString &message);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EImageViewer", parent);
             auto *dialog = new EImageViewer(button);
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("EDescriptions"),
         QString::fromUtf8("data"),
         QString::fromUtf8("描述列表"),
         QString::fromUtf8("Descriptions"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EDescriptions(parent);\nif (auto *descriptions = qobject_cast<EDescriptions "
                           "*>(widget))\n        descriptions->setItems({{\"Project\", \"EUI-QtWidgets\"}, "
                           "{\"Language\", \"C++17\"}, {\"UI\", \"Qt Widgets\"}});"),
         QString::fromUtf8(
             "class EDescriptions : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(int columns READ columns WRITE "
             "setColumns)\n    Q_PROPERTY(QVariantList model READ model WRITE setModel)\n    Q_PROPERTY(QVariantMap "
             "columnMetrics READ measureColumns)\n    Q_PROPERTY(bool bordered READ bordered WRITE setBordered)\n    "
             "Q_PROPERTY(QString direction READ direction WRITE setDirection)\n    Q_PROPERTY(qreal labelWidth READ "
             "labelWidth WRITE setLabelWidth)\n\npublic:\n    explicit EDescriptions(QWidget *parent = nullptr);\n\n   "
             " int columns() const;\n    bool bordered() const;\n    qreal labelWidth() const;\n    void setSize(ESize "
             "size);\n    QString direction() const;\n    QVariantList model() const;\n    void setColumns(int "
             "columns);\n    void setBordered(bool bordered);\n    void setLabelWidth(qreal width);\n    QSize "
             "sizeHint() const override;\n    QVariantMap measureColumns() const;\n    void setExtra(const QString "
             "&extra);\n    void setTitle(const QString &title);\n    void setExtraWidget(QWidget *widget);\n    void "
             "setTitleWidget(QWidget *widget);\n    QSize minimumSizeHint() const override;\n    void setItems(const "
             "QVariantMap &items);\n    void setModel(const QVariantList &model);\n    void setDirection(const QString "
             "&direction);\n    qreal cellWidth(int index, qreal availableWidth, qreal spacing) const;\n    void "
             "setLabelFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n    void "
             "setValueFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDescriptions(parent); }},
{QString::fromUtf8("EInplace"),
 QString::fromUtf8("data"),
 QString::fromUtf8("原位编辑"),
 QString::fromUtf8("Inplace"),
 QString::fromUtf8(
     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *widget = new EInplace(parent);\nif "
     "(auto *inplace = qobject_cast<EInplace *>(widget))\n    {\n        const auto text = chinese ? "
     "QStringLiteral(\"点击编辑\") : QString(\"Click to edit\");\n        inplace->setText(text);\n        "
     "inplace->setEditorFactory([text](QWidget *parent) {\n            auto *input = new EInput(parent);\n            "
     "input->setText(text);\n            return input;\n        });\n    }"),
 QString::fromUtf8(
     "class EInplace : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QWidget *item READ item)\n    "
     "Q_PROPERTY(QString text READ text WRITE setText)\n    Q_PROPERTY(bool active READ active WRITE setActive)\n    "
     "Q_PROPERTY(bool closable READ closable WRITE setClosable)\n\npublic:\n    explicit EInplace(QWidget *parent = "
     "nullptr);\n\n    bool open();\n    bool close();\n    bool active() const;\n    QString text() const;\n    bool "
     "closable() const;\n    QWidget *item() const;\n    void setActive(bool active);\n    void setClosable(bool "
     "closable);\n    QSize sizeHint() const override;\n    void setText(const QString &text);\n    void "
     "setDisplayWidget(QWidget *widget);\n    void setEditorFactory(std::function<QWidget *(QWidget *)> "
     "factory);\n\nsignals:\n    void closed();\n    void opened();\n    void accepted(const QString &text);\n};"),
 [](QWidget *parent) -> QWidget * { return new EInplace(parent); }},
        {QString::fromUtf8("ETerminal"),
         QString::fromUtf8("data"),
         QString::fromUtf8("终端"),
         QString::fromUtf8("Terminal"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETerminal(parent);\nif (auto *terminal = qobject_cast<ETerminal *>(widget))\n    {\n        "
             "terminal->append(\"EUI command handler — help, clear\");\n        QObject::connect(terminal,\n           "
             "              &ETerminal::command,\n                         terminal,\n                         "
             "[terminal](const QString &command)\n                         {\n                             if (command "
             "== \"clear\")\n                                 terminal->clear();\n                             else\n  "
             "                               terminal->append(command == \"help\" ? \"Available: help, clear\"\n       "
             "                                                             : \"Unknown command: \" + command);\n       "
             "                  });\n    }"),
         QString::fromUtf8(
             "class ETerminal : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(bool busy READ busy)\n    "
             "Q_PROPERTY(QVariantList entries READ entries)\n    Q_PROPERTY(QString prompt READ prompt WRITE "
             "setPrompt)\n    Q_PROPERTY(QString welcome READ welcome WRITE setWelcome)\n    Q_PROPERTY(int "
             "historyLimit READ historyLimit WRITE setHistoryLimit)\n\npublic:\n    explicit ETerminal(QWidget *parent "
             "= nullptr);\n\n    void clear();\n    bool busy() const;\n    QString prompt() const;\n    QString "
             "welcome() const;\n    int historyLimit() const;\n    QLineEdit *input() const;\n    bool historyAt(int "
             "delta);\n    QStringList history() const;\n    QVariantList entries() const;\n    void "
             "setHistoryLimit(int limit);\n    QSize sizeHint() const override;\n    void append(const QString "
             "&text);\n    bool execute(const QString &command);\n    void setPrompt(const QString &prompt);\n    void "
             "setWelcome(const QString &welcome);\n    void write(const QString &text, bool error = false);\n    void "
             "setCommandHandler(std::function<QVariant(const QString &)> handler);\n    void "
             "setAsyncCommandHandler(std::function<void(const QString &, std::function<void(const QString &, bool)>)> "
             "handler);\n\nsignals:\n    void command(const QString &command);\n    void submitted(const QString "
             "&command);\n    void completed(const QString &command, const QString &output, bool error);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETerminal(parent); }},
        {QString::fromUtf8("ECodeView"),
         QString::fromUtf8("data"),
         QString::fromUtf8("代码展示"),
         QString::fromUtf8("Code view"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ECodeView(parent);\nif (auto *code = qobject_cast<ECodeView *>(widget))\n        "
                           "code->setCode(\"#include <EUI.h>\\nauto *button = new EUI::EButton(\\\"Save\\\", \"\n      "
                           "                \"parent);\\nbutton->setStyleType(EUI::EStyle::Primary);\");"),
         QString::fromUtf8(
             "class ECodeView : public QPlainTextEdit\n{\n    Q_OBJECT\n    Q_PROPERTY(int lineCount READ lineCount)\n "
             "   Q_PROPERTY(QString code READ code WRITE setCode)\n    Q_PROPERTY(QString selectedText READ "
             "selectedText)\n    Q_PROPERTY(bool showCopy READ showCopy WRITE setShowCopy)\n    Q_PROPERTY(bool "
             "highlight READ highlight WRITE setHighlight)\n    Q_PROPERTY(QString language READ language WRITE "
             "setLanguage)\n    Q_PROPERTY(qreal lineHeight READ lineHeight WRITE setLineHeight)\n    "
             "Q_PROPERTY(QVariantMap syntaxColors READ syntaxColors WRITE setSyntaxColors)\n    Q_PROPERTY(bool "
             "showLineNumbers READ showLineNumbers WRITE setShowLineNumbers)\n    Q_PROPERTY(QColor backgroundColor "
             "READ backgroundColor WRITE setBackgroundColor)\n\npublic:\n    explicit ECodeView(QWidget *parent = "
             "nullptr);\n\n    bool copy();\n    void resetScroll();\n    QString code() const;\n    int lineCount() "
             "const;\n    bool showCopy() const;\n    bool highlight() const;\n    QString language() const;\n    "
             "qreal lineHeight() const;\n    qreal contentHeight() const;\n    void setShowCopy(bool show);\n    QString "
             "selectedText() const;\n    bool showLineNumbers() const;\n    QColor backgroundColor() const;\n    QSize "
             "sizeHint() const override;\n    void setLineHeight(qreal height);\n    QVariantMap syntaxColors() "
             "const;\n    void setCode(const QString &code);\n    void setHighlight(bool highlight);\n    void "
             "setShowLineNumbers(bool show);\n    void setLanguage(const QString &language);\n    void "
             "setBackgroundColor(const QColor &color);\n    void setSyntaxColors(const QVariantMap "
             "&colors);\n\nsignals:\n    void copied(const QString &text);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECodeView(parent); }},
        {QString::fromUtf8("EECharts"),
         QString::fromUtf8("data"),
         QString::fromUtf8("Apache ECharts"),
         QString::fromUtf8("Apache ECharts"),
         QString::fromUtf8(
             "#include <EUI.h>\n#include <QJsonArray>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto "
             "*widget = new EECharts(parent);\nif (auto *chart = qobject_cast<EECharts *>(widget))\n        "
             "chart->setOption(\n            {{\"tooltip\", QJsonObject{}},\n             {\"xAxis\", "
             "QJsonObject{{\"type\", \"category\"}, {\"data\", QJsonArray{\"Mon\", \"Tue\", \"Wed\", \"Thu\", "
             "\"Fri\"}}}},\n             {\"yAxis\", QJsonObject{{\"type\", \"value\"}}},\n             {\"series\", "
             "QJsonArray{QJsonObject{{\"type\", \"bar\"}, {\"data\", QJsonArray{16, 28, 21, 35, 30}}}}}});"),
         QString::fromUtf8(
             "class EECharts : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(bool supported READ available)\n    "
             "Q_PROPERTY(bool ready READ isReady NOTIFY readyChanged)\n    Q_PROPERTY(QString renderer READ renderer "
             "WRITE setRenderer)\n    Q_PROPERTY(QString errorString READ errorString NOTIFY changed)\n    "
             "Q_PROPERTY(QJsonObject option READ option WRITE setOption NOTIFY optionChanged)\n\npublic:\n    "
             "~EECharts() override;\n    explicit EECharts(QWidget *parent = nullptr);\n\n    void clear();\n    void "
             "resize();\n    void resizeChart();\n    bool isReady() const;\n    bool available() const;\n    QString "
             "language() const;\n    QString renderer() const;\n    using EContainer::resize;\n    QJsonObject "
             "option() const;\n    QString errorString() const;\n    QSize sizeHint() const override;\n    void "
             "appendData(const QJsonObject &data);\n    void setLanguage(const QString &language);\n    void "
             "setOption(const QJsonObject &option);\n    void setRenderer(const QString &renderer);\n    void "
             "dispatchAction(const QJsonObject &action);\n    void setOption(const QJsonObject &option, const "
             "QJsonObject &settings);\n\nsignals:\n    void ready();\n    void changed();\n    void finished();\n    "
             "void loadFailed();\n    void optionChanged();\n    void readyChanged(bool ready);\n    void failed(const "
             "QString &message);\n    void clicked(const QVariantMap &parameters);\n    void dataZoomed(const "
             "QVariantMap &parameters);\n    void legendSelected(const QVariantMap &parameters);\n};"),
         [](QWidget *parent) -> QWidget * { return new EECharts(parent); }},
        {QString::fromUtf8("EOrgChart"),
         QString::fromUtf8("data"),
         QString::fromUtf8("组织图"),
         QString::fromUtf8("Org chart"),
         QString::fromUtf8(R"EUI(#include <EUI.h>

using namespace EUI;
const bool chinese = true;
auto *widget = new EOrgChart(parent);
widget->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                          : QLocale(QLocale::English, QLocale::UnitedStates));
const QVariantList nodes = {
    QVariantMap{{"key", "team"},
                {"label", EConfigProvider::textFor(widget, "DemoTeam")},
                {"children", QVariantList{
                    QVariantMap{{"key", "design"}, {"label", EConfigProvider::textFor(widget, "Design")}},
                    QVariantMap{{"key", "dev"}, {"label", EConfigProvider::textFor(widget, "DemoDevelopment")},
                                {"children", QVariantList{QVariantMap{{"key", "qa"}, {"label", EConfigProvider::textFor(widget, "DemoQualityAssurance")}}}}}}}}};

widget->setFixedHeight(270);
widget->setMaximumWidth(700);
widget->setModel(nodes);)EUI"),
         QString::fromUtf8("class EOrgChart : public ETree\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(QString errorString READ errorString)\n"
             "    Q_PROPERTY(QVariant model READ model WRITE setModel)\n"
             "    Q_PROPERTY(qreal nodeWidth READ nodeWidth WRITE setNodeWidth)\n"
             "    Q_PROPERTY(qreal nodeHeight READ nodeHeight WRITE setNodeHeight)\n"
             "    Q_PROPERTY(qreal verticalGap READ verticalGap WRITE setVerticalGap)\n"
             "    Q_PROPERTY(qreal horizontalGap READ horizontalGap WRITE setHorizontalGap)\n"
             "    Q_PROPERTY(QString selectionMode READ selectionMode WRITE setSelectionMode)\n"
             "    Q_PROPERTY(QVariantList collapsedKeys READ collapsedKeys WRITE setCollapsedKeys)\n"
             "    Q_PROPERTY(QVariantList selectedKeys READ selectedKeys WRITE setSelectedKeys NOTIFY selectionChanged)\n"
             "\n"
             "public:\n"
             "    explicit EOrgChart(QWidget *parent = nullptr);\n"
             "\n"
             "    QVariant model() const;\n"
             "    qreal nodeWidth() const;\n"
             "    qreal nodeHeight() const;\n"
             "    qreal verticalGap() const;\n"
             "    QString errorString() const;\n"
             "    qreal horizontalGap() const;\n"
             "    QString selectionMode() const;\n"
             "    void setNodeWidth(qreal width);\n"
             "    void setVerticalGap(qreal gap);\n"
             "    QSize sizeHint() const override;\n"
             "    QVariantMap chartLayout() const;\n"
             "    bool select(const QVariant &key);\n"
             "    bool toggle(const QVariant &key);\n"
             "    void setHorizontalGap(qreal gap);\n"
             "    void setNodeHeight(qreal height);\n"
             "    QVariantList selectedKeys() const;\n"
             "    QVariantList collapsedKeys() const;\n"
             "    void setModel(const QVariant &model);\n"
             "    void setSelectionMode(const QString &mode);\n"
             "    void setSelectedKeys(const QVariantList &keys);\n"
             "    void setCollapsedKeys(const QVariantList &keys);\n"
             "    void setNodeFactory(std::function<QWidget *(const QVariantMap &, bool, QWidget *)> factory);\n"
             "\n"
             "signals:\n"
             "    void nodeClicked(const QVariantMap &node);\n"
             "    void selectionChanged(const QVariantList &keys);\n"
             "    void toggled(const QVariant &key, bool collapsed);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EOrgChart(parent); }},
        {QString::fromUtf8("EDeferred"),
         QString::fromUtf8("data"),
         QString::fromUtf8("延迟加载"),
         QString::fromUtf8("Deferred"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EDeferred(parent);\nif (auto *deferred = qobject_cast<EDeferred *>(widget))\n        "
                           "deferred->setFactory([] { return new EText(\"Created when visible\"); });"),
         QString::fromUtf8(
             "class EDeferred : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(QWidget *item READ item)\n    "
             "Q_PROPERTY(Status status READ status)\n    Q_PROPERTY(bool inViewport READ inViewport)\n    "
             "Q_PROPERTY(bool once READ once WRITE setOnce)\n    Q_PROPERTY(qreal margin READ margin WRITE "
             "setMargin)\n    Q_PROPERTY(bool activated READ activated WRITE setActivated)\n    Q_PROPERTY(QWidget "
             "*viewport READ viewport WRITE setViewport)\n    Q_PROPERTY(bool asynchronous READ asynchronous WRITE "
             "setAsynchronous)\n    Q_PROPERTY(int placeholderHeight READ placeholderHeight WRITE "
             "setPlaceholderHeight)\n\npublic:\n    enum Status\n    {\n        Null,\n        Ready,\n        "
             "Loading,\n        Error\n    };\n    Q_ENUM(Status)\n\n    explicit EDeferred(QWidget *parent = "
             "nullptr);\n\n    void reset();\n    bool once() const;\n    bool loaded() const;\n    qreal margin() "
             "const;\n    QWidget *item() const;\n    Status status() const;\n    bool activated() const;\n    bool "
             "inViewport() const;\n    void setOnce(bool once);\n    void updateActivation();\n    bool asynchronous() "
             "const;\n    QWidget *viewport() const;\n    void setMargin(qreal margin);\n    int placeholderHeight() "
             "const;\n    QSize sizeHint() const override;\n    void setActivated(bool activated);\n    void "
             "setViewport(QWidget *viewport);\n    void setPlaceholderHeight(int height);\n    void "
             "setAsynchronous(bool asynchronous);\n    void setFactory(std::function<QWidget *()> "
             "factory);\n\nsignals:\n    void exited();\n    void entered();\n    void contentLoaded();\n    void "
             "statusChanged(Status status);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDeferred(parent); }},
        {QString::fromUtf8("EScheduler"),
         QString::fromUtf8("data"),
         QString::fromUtf8("排程"),
         QString::fromUtf8("Scheduler"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EScheduler(parent);\nif (auto *scheduler = qobject_cast<EScheduler *>(widget))\n    "
                           "{\n        const auto start = QDateTime(QDate::currentDate(), QTime(10, 0));\n        "
                           "scheduler->setEvents({QVariantMap{{\"key\", \"review\"},\n                                 "
                           "         {\"title\", chinese ? QStringLiteral(\"设计评审\") : QString(\"Design "
                           "review\")},\n                                          {\"start\", start},\n               "
                           "                           {\"end\", start.addSecs(3600)}}});\n    }"),
         QString::fromUtf8(
             "class EScheduler : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(QString errorString READ "
             "errorString)\n    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)\n    Q_PROPERTY(bool "
             "draggable READ draggable WRITE setDraggable)\n    Q_PROPERTY(QDate date READ date WRITE setDate NOTIFY "
             "dateChanged)\n    Q_PROPERTY(QString view READ view WRITE setView NOTIFY viewChanged)\n    "
             "Q_PROPERTY(QVariantList events READ events WRITE setEvents NOTIFY changed)\n    Q_PROPERTY(int "
             "firstDayOfWeek READ firstDayOfWeek WRITE setFirstDayOfWeek)\n\npublic:\n    explicit EScheduler(QWidget "
             "*parent = nullptr);\n\n    QDate date() const;\n    QString view() const;\n    bool readOnly() const;\n  "
             "  bool draggable() const;\n    bool navigate(int delta);\n    int firstDayOfWeek() const;\n    QString "
             "errorString() const;\n    QVariantList events() const;\n    void setDate(const QDate &date);\n    void "
             "setFirstDayOfWeek(int day);\n    void setReadOnly(bool readOnly);\n    QSize sizeHint() const "
             "override;\n    QList<QDate> visibleDays() const;\n    void setDraggable(bool draggable);\n    void "
             "setView(const QString &view);\n    bool setEvents(const QVariantList &events);\n    QVariantList "
             "eventsFor(const QDate &day) const;\n    bool dropEvent(const QVariant &key, const QDate &day);\n    bool "
             "moveEvent(const QVariant &key, const QDateTime &start);\n    bool resizeEvent(const QVariant &key, const "
             "QDateTime &end);\n    void setEventFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> "
             "factory);\n\nsignals:\n    void dateChanged(const QDate &date);\n    void slotClicked(const QDate "
             "&date);\n    void viewChanged(const QString &view);\n    void changed(const QVariantList &events);\n    "
             "void eventClicked(const QVariantMap &event);\n    void eventMoved(const QVariantMap &event, const "
             "QDateTime &oldStart);\n};"),
         [](QWidget *parent) -> QWidget * { return new EScheduler(parent); }},
        {QString::fromUtf8("EInfiniteScroll"),
         QString::fromUtf8("data"),
         QString::fromUtf8("无限滚动"),
         QString::fromUtf8("Infinite scroll"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EInfiniteScroll(parent);\nif (auto *scroll = qobject_cast<EScrollbar *>(widget))\n    {\n        auto "
             "*content = new EContainer;\n        for (int i = 0; i < 20; ++i)\n            content->addWidget(new "
             "EText(QString(\"Row %1\").arg(i + 1), content));\n        scroll->setWidget(content);\n        "
             "scroll->setMaximumHeight(220);\n        if (auto *parallax = qobject_cast<EParallaxView *>(scroll))\n    "
             "        if (auto *layer = content->findChild<EText *>())\n                parallax->addLayer(layer, "
             ".5);\n        if (auto *infinite = qobject_cast<EInfiniteScroll *>(scroll))\n        {\n            "
             "QObject::connect(infinite,\n                             &EInfiniteScroll::loadMore,\n                   "
             "          content,\n                             [infinite, content]\n                             {\n   "
             "                              for (int i = 0; i < 10; ++i)\n                                     "
             "content->addWidget(new EText(\"Loaded row\", content));\n                                 "
             "infinite->setLoading(false);\n                             });\n        }\n    }"),
         QString::fromUtf8(
             "class EInfiniteScroll : public EScrollbar\n{\n    Q_OBJECT\n    Q_PROPERTY(bool nearEnd READ nearEnd)\n  "
             "  Q_PROPERTY(int delay READ delay WRITE setDelay)\n    Q_PROPERTY(bool loading READ loading WRITE "
             "setLoading)\n    Q_PROPERTY(int distance READ distance WRITE setDistance)\n    Q_PROPERTY(QVariantList "
             "model READ model WRITE setModel)\n    Q_PROPERTY(bool finished READ finished WRITE setFinished)\n    "
             "Q_PROPERTY(bool immediate READ immediate WRITE setImmediate)\n\npublic:\n    explicit "
             "EInfiniteScroll(QWidget *parent = nullptr);\n\n    bool checkLoad();\n    int delay() const;\n    int "
             "distance() const;\n    bool loading() const;\n    bool nearEnd() const;\n    bool finished() const;\n    "
             "bool immediate() const;\n    void setDelay(int delay);\n    QVariantList model() const;\n    void "
             "setLoading(bool loading);\n    void setDistance(int distance);\n    void setFinished(bool finished);\n   "
             " QSize sizeHint() const override;\n    void setImmediate(bool immediate);\n    void finishLoad(bool done "
             "= false);\n    void setModel(const QVariantList &model);\n    void appendItems(const QVariantList "
             "&items);\n    void setItemFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> "
             "factory);\n\nsignals:\n    void loadMore();\n};"),
         [](QWidget *parent) -> QWidget * { return new EInfiniteScroll(parent); }},
        {QString::fromUtf8("EOrderList"),
         QString::fromUtf8("data"),
         QString::fromUtf8("排序列表"),
         QString::fromUtf8("Order list"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "EOrderList(parent);\nif (auto *list = qobject_cast<EOrderList *>(widget))\n        "
             "list->setItems(options);"),
         QString::fromUtf8(
             "class EOrderList : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(QVariantList model READ model "
             "WRITE setModel)\n    Q_PROPERTY(QVariantList values READ values WRITE setValues NOTIFY "
             "selectionChanged)\n\npublic:\n    explicit EOrderList(QWidget *parent = nullptr);\n\n    EListbox "
             "*view() const;\n    QStringList items() const;\n    QVariantList model() const;\n    bool move(int from, "
             "int to);\n    QVariantList values() const;\n    bool moveItem(int from, int to);\n    QSize sizeHint() "
             "const override;\n    void setFilterable(bool enabled);\n    void setLabelKey(const QString &role);\n    "
             "void setValueKey(const QString &role);\n    void setFilterText(const QString &text);\n    void "
             "setItems(const QStringList &items);\n    void setModel(const QVariantList &model);\n    void "
             "setValues(const QVariantList &values);\n    bool moveSelected(const QString &direction);\n\nsignals:\n   "
             " void changed(const QStringList &items);\n    void modelChanged(const QVariantList &model);\n    void "
             "selectionChanged(const QVariantList &values);\n};"),
         [](QWidget *parent) -> QWidget * { return new EOrderList(parent); }},
        {QString::fromUtf8("ETaskBoard"),
         QString::fromUtf8("data"),
         QString::fromUtf8("任务看板"),
         QString::fromUtf8("Task board"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETaskBoard(parent);\nif (auto *board = qobject_cast<ETaskBoard *>(widget))\n        "
             "board->setTasks({QVariantMap{{\"key\", \"a\"},\n                                     {\"title\", chinese "
             "? QStringLiteral(\"设计界面\") : QString(\"Design interface\")},\n                                     "
             "{\"status\", \"todo\"}},\n                         QVariantMap{{\"key\", \"b\"},\n                       "
             "              {\"title\", chinese ? QStringLiteral(\"实现组件\") : QString(\"Implement components\")},\n "
             "                                    {\"status\", \"doing\"}},\n                         "
             "QVariantMap{{\"key\", \"c\"},\n                                     {\"title\", chinese ? "
             "QStringLiteral(\"建立工程\") : QString(\"Create project\")},\n                                     "
             "{\"status\", \"done\"}}});"),
         QString::fromUtf8(
             "class ETaskBoard : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(QString errorString READ "
             "errorString)\n    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)\n    Q_PROPERTY(bool "
             "draggable READ draggable WRITE setDraggable)\n    Q_PROPERTY(QString keyField READ keyField WRITE "
             "setKeyField)\n    Q_PROPERTY(bool filterable READ filterable WRITE setFilterable)\n    Q_PROPERTY(int "
             "columnWidth READ columnWidth WRITE setColumnWidth)\n    Q_PROPERTY(QString filterText READ filterText "
             "WRITE setFilterText)\n    Q_PROPERTY(QString titleField READ titleField WRITE setTitleField)\n    "
             "Q_PROPERTY(QString statusField READ statusField WRITE setStatusField)\n\npublic:\n    explicit "
             "ETaskBoard(QWidget *parent = nullptr);\n\n    bool readOnly() const;\n    bool draggable() const;\n    "
             "int columnWidth() const;\n    bool filterable() const;\n    QString keyField() const;\n    QString "
             "filterText() const;\n    QVariantList tasks() const;\n    QString titleField() const;\n    QString "
             "errorString() const;\n    QString statusField() const;\n    QVariantList columns() const;\n    void "
             "setColumnWidth(int width);\n    void setReadOnly(bool readOnly);\n    QSize sizeHint() const override;\n "
             "   void setDraggable(bool draggable);\n    void setFilterable(bool filterable);\n    void "
             "setFilter(const QString &filter);\n    void setKeyField(const QString &field);\n    bool setTasks(const "
             "QVariantList &tasks);\n    void setTitleField(const QString &field);\n    void setFilterText(const "
             "QString &filter);\n    void setStatusField(const QString &field);\n    bool setColumns(const "
             "QVariantList &columns);\n    QVariantList tasksFor(const QVariant &status) const;\n    bool "
             "moveTask(const QVariant &key, const QVariant &status, int position = -1);\n    void "
             "setCardFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);\n    void "
             "setBeforeMove(std::function<bool(const QVariantMap &, const QVariant &, int)> handler);\n\nsignals:\n    "
             "void changed(const QVariantList &tasks);\n    void taskClicked(const QVariantMap &task);\n    void "
             "taskMoved(const QVariantMap &task, const QVariant &from, const QVariant &to, int position);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETaskBoard(parent); }},
        {QString::fromUtf8("EMeterGroup"),
         QString::fromUtf8("data"),
         QString::fromUtf8("分段计量"),
         QString::fromUtf8("Meter group"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EMeterGroup(parent);\nif (auto *meter = qobject_cast<EMeterGroup *>(widget))\n        "
                           "meter->setValues({QVariantMap{{\"label\", \"CPU\"}, {\"value\", 30}},\n                    "
                           "      QVariantMap{{\"label\", \"Memory\"}, {\"value\", 45}},\n                          "
                           "QVariantMap{{\"label\", \"Other\"}, {\"value\", 25}}});"),
         QString::fromUtf8(
             "class EMeterGroup : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(qreal total READ total)\n    "
             "Q_PROPERTY(qreal maximum READ maximum WRITE setMaximum)\n    Q_PROPERTY(bool circular READ circular "
             "WRITE setCircular)\n    Q_PROPERTY(bool vertical READ vertical WRITE setVertical)\n    "
             "Q_PROPERTY(QVariantList values READ values WRITE setValues)\n\npublic:\n    explicit EMeterGroup(QWidget "
             "*parent = nullptr);\n\n    qreal total() const;\n    bool circular() const;\n    qreal maximum() "
             "const;\n    bool vertical() const;\n    void setBarSize(int size);\n    QVariantList values() const;\n   "
             " void setDiameter(int diameter);\n    void setMaximum(qreal maximum);\n    void setCircular(bool "
             "circular);\n    void setLabelsOnTop(bool onTop);\n    void setVertical(bool vertical);\n    QSize "
             "sizeHint() const override;\n    qreal fractionAt(int index) const;\n    bool setValues(const "
             "QVariantList &values);\n};"),
         [](QWidget *parent) -> QWidget * { return new EMeterGroup(parent); }},
        {QString::fromUtf8("ELogViewer"),
         QString::fromUtf8("data"),
         QString::fromUtf8("日志查看器"),
         QString::fromUtf8("Log viewer"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ELogViewer(parent);)cpp"),
         QString::fromUtf8("class ELogViewer : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int pendingCount READ pendingCount)\n"
             "    Q_PROPERTY(bool follow READ follow WRITE setFollow)\n"
             "    Q_PROPERTY(int historyLimit READ historyLimit WRITE setHistoryLimit)\n"
             "\n"
             "public:\n"
             "    explicit ELogViewer(QWidget *parent = nullptr);\n"
             "\n"
             "    void clear();\n"
             "    void resume();\n"
             "    void copy() const;\n"
             "    bool follow() const;\n"
             "    int historyLimit() const;\n"
             "    int pendingCount() const;\n"
             "    QVariantList entries() const;\n"
             "    void setFollow(bool enabled);\n"
             "    QPlainTextEdit *view() const;\n"
             "    void setHistoryLimit(int count);\n"
             "    void setLevel(const QString &level);\n"
             "    QVariantList filteredEntries() const;\n"
             "    void setFilterText(const QString &text);\n"
             "    void appendBatch(const QVariantList &entries);\n"
             "    void append(const QString &text, const QString &level = QStringLiteral(\"info\"));\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ELogViewer(parent); }},
        {QString::fromUtf8("EJsonViewer"),
         QString::fromUtf8("data"),
         QString::fromUtf8("JSON 查看器"),
         QString::fromUtf8("JSON viewer"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EJsonViewer(parent);)cpp"),
         QString::fromUtf8("class EJsonViewer : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString parseError READ parseError)\n"
             "    Q_PROPERTY(QString sourceText READ sourceText WRITE setSourceText)\n"
             "\n"
             "public:\n"
             "    explicit EJsonViewer(QWidget *parent = nullptr);\n"
             "\n"
             "    bool copyPath() const;\n"
             "    QTreeWidget *tree() const;\n"
             "    QString parseError() const;\n"
             "    QString sourceText() const;\n"
             "    QString currentPath() const;\n"
             "    bool toggle(const QString &path);\n"
             "    void setValue(const QVariant &json);\n"
             "    void setFilterText(const QString &text);\n"
             "    void setSourceText(const QString &text);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EJsonViewer(parent); }},
        {QString::fromUtf8("EComment"),
         QString::fromUtf8("data"),
         QString::fromUtf8("评论"),
         QString::fromUtf8("Comment"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EComment(parent);)cpp"),
         QString::fromUtf8("class EComment : public QTreeWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString text READ text WRITE setText)\n"
             "    Q_PROPERTY(QString author READ author WRITE setAuthor)\n"
             "    Q_PROPERTY(QVariantList replies READ replies WRITE setReplies)\n"
             "\n"
             "public:\n"
             "    explicit EComment(QWidget *parent = nullptr);\n"
             "\n"
             "    QString text() const;\n"
             "    QString author() const;\n"
             "    QVariantList replies() const;\n"
             "    void setText(const QString &text);\n"
             "    void setTime(const QString &time);\n"
             "    void setAuthor(const QString &author);\n"
             "    void setActions(const QStringList &actions);\n"
             "    void setReplies(const QVariantList &replies);\n"
             "\n"
             "signals:\n"
             "    void actionTriggered(const QVariantList &path, const QString &action);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EComment(parent); }},
        {QString::fromUtf8("EChatView"),
         QString::fromUtf8("data"),
         QString::fromUtf8("会话列表"),
         QString::fromUtf8("Chat view"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EChatView(parent);)cpp"),
         QString::fromUtf8("class EChatView : public QListWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString ownRole READ ownRole WRITE setOwnRole)\n"
             "    Q_PROPERTY(QVariantList messages READ messages WRITE setMessages)\n"
             "\n"
             "public:\n"
             "    explicit EChatView(QWidget *parent = nullptr);\n"
             "\n"
             "    QString ownRole() const;\n"
             "    bool grouped(int index) const;\n"
             "    QVariantList messages() const;\n"
             "    QVariantMap messageAt(int row) const;\n"
             "    void setOwnRole(const QString &role);\n"
             "    bool append(const QVariantMap &message);\n"
             "    bool prepend(const QVariantList &older);\n"
             "    void setMessages(const QVariantList &messages);\n"
             "\n"
             "signals:\n"
             "    void historyRequested();\n"
             "    void messageClicked(int row, const QVariantMap &message);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EChatView(parent); }},
        {QString::fromUtf8("EEquation"),
         QString::fromUtf8("data"),
         QString::fromUtf8("数学公式"),
         QString::fromUtf8("Equation"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EEquation(parent);)cpp"),
         QString::fromUtf8("class EEquation : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool valid READ valid)\n"
             "    Q_PROPERTY(QString errorString READ errorString)\n"
             "    Q_PROPERTY(QString formula READ formula WRITE setFormula)\n"
             "    Q_PROPERTY(int pixelSize READ pixelSize WRITE setPixelSize)\n"
             "\n"
             "public:\n"
             "    explicit EEquation(QWidget *parent = nullptr);\n"
             "\n"
             "    bool valid() const;\n"
             "    int pixelSize() const;\n"
             "    QString formula() const;\n"
             "    QString errorString() const;\n"
             "    void setPixelSize(int size);\n"
             "    QSize sizeHint() const override;\n"
             "    void setFormula(const QString &text);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EEquation(parent); }},
        {QString::fromUtf8("EBarcode"),
         QString::fromUtf8("data"),
         QString::fromUtf8("一维条码"),
         QString::fromUtf8("Barcode"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EBarcode(parent);)cpp"),
         QString::fromUtf8("class EBarcode : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool valid READ valid)\n"
             "    Q_PROPERTY(QString digits READ digits)\n"
             "    Q_PROPERTY(QString value READ value WRITE setValue)\n"
             "    Q_PROPERTY(int moduleWidth READ moduleWidth WRITE setModuleWidth)\n"
             "\n"
             "public:\n"
             "    explicit EBarcode(QWidget *parent = nullptr);\n"
             "\n"
             "    bool valid() const;\n"
             "    QImage image() const;\n"
             "    QString value() const;\n"
             "    QString digits() const;\n"
             "    int moduleWidth() const;\n"
             "    QString modules() const;\n"
             "    void setShowText(bool show);\n"
             "    void setBarHeight(int height);\n"
             "    void setModuleWidth(int width);\n"
             "    void setQuietZone(int modules);\n"
             "    QSize sizeHint() const override;\n"
             "    void setValue(const QString &value);\n"
             "    bool exportImage(const QString &path) const;\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EBarcode(parent); }},
        {QString::fromUtf8("EUndoView"),
         QString::fromUtf8("data"),
         QString::fromUtf8("撤销历史"),
         QString::fromUtf8("Undo history"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EUndoView(parent);)cpp"),
         QString::fromUtf8("class EUndoView : public QUndoView\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int position READ position)\n"
             "    Q_PROPERTY(QVariant currentValue READ currentValue NOTIFY valueChanged)\n"
             "\n"
             "public:\n"
             "    ~EUndoView() override;\n"
             "    explicit EUndoView(QWidget *parent = nullptr);\n"
             "\n"
             "    bool redo();\n"
             "    bool undo();\n"
             "    bool goTo(int step);\n"
             "    int position() const;\n"
             "    bool setLimit(int limit);\n"
             "    QVariant currentValue() const;\n"
             "    void reset(const QVariant &initial = QVariant());\n"
             "    bool push(const QString &name, const QVariant &value);\n"
             "\n"
             "signals:\n"
             "    void valueChanged(const QVariant &value);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EUndoView(parent); }},
        {QString::fromUtf8("EMarkdown"),
         QString::fromUtf8("data"),
         QString::fromUtf8("Markdown 阅读器"),
         QString::fromUtf8("Markdown reader"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EMarkdown(parent);)cpp"),
         QString::fromUtf8("class EMarkdown : public QTextBrowser\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString text READ text WRITE setText)\n"
             "    Q_PROPERTY(bool follow READ follow WRITE setFollow)\n"
             "\n"
             "public:\n"
             "    explicit EMarkdown(QWidget *parent = nullptr);\n"
             "\n"
             "    bool follow() const;\n"
             "    QString text() const;\n"
             "    void setFollow(bool enabled);\n"
             "    QStringList codeBlocks() const;\n"
             "    bool copyCode(int index) const;\n"
             "    void append(const QString &chunk);\n"
             "    void setText(const QString &markdown);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EMarkdown(parent); }},
        {QString::fromUtf8("ERelativeTime"),
         QString::fromUtf8("data"),
         QString::fromUtf8("相对时间"),
         QString::fromUtf8("Relative time"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ERelativeTime(parent);)cpp"),
         QString::fromUtf8("class ERelativeTime : public QLabel\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QDateTime timestamp READ timestamp WRITE setTimestamp)\n"
             "\n"
             "public:\n"
             "    explicit ERelativeTime(QWidget *parent = nullptr);\n"
             "\n"
             "    QDateTime timestamp() const;\n"
             "    void setAbsoluteDays(int days);\n"
             "    void setTimestamp(const QDateTime &value);\n"
             "    QString display(const QDateTime &value, const QDateTime &now) const;\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERelativeTime(parent); }},
        {QString::fromUtf8("ETagGroup"),
         QString::fromUtf8("data"),
         QString::fromUtf8("标签组"),
         QString::fromUtf8("Tag group"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ETagGroup(parent);)cpp"),
         QString::fromUtf8("class ETagGroup : public EOverflowList\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool closable READ closable WRITE setClosable)\n"
             "\n"
             "public:\n"
             "    explicit ETagGroup(QWidget *parent = nullptr);\n"
             "\n"
             "    bool closable() const;\n"
             "    bool remove(int index);\n"
             "    void setClosable(bool enabled);\n"
             "    void setStyleType(EStyle style);\n"
             "\n"
             "signals:\n"
             "    void removed(int index, const QVariant &item);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ETagGroup(parent); }},
        {QString::fromUtf8("EMenu"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("菜单"),
         QString::fromUtf8("Menu"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EMenu\", parent);\nauto "
             "*dialog = new EMenu(button);\ndialog->setItems({QVariantMap{{\"key\", \"save\"}, {\"label\", "
             "\"Save\"}}});\nQObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { "
             "dialog->popup(button->mapToGlobal(QPoint(0, button->height())));\n});\n"),
         QString::fromUtf8(
             "class EMenu : public QMenu\n{\n    Q_OBJECT\n    Q_PROPERTY(int indent READ indent WRITE setIndent)\n    "
             "Q_PROPERTY(int iconSize READ iconSize WRITE setIconSize)\n    Q_PROPERTY(bool collapse READ collapse "
             "WRITE setCollapse)\n    Q_PROPERTY(int itemHeight READ itemHeight WRITE setItemHeight)\n    "
             "Q_PROPERTY(QString currentIndex READ currentIndex WRITE setCurrentIndex)\n    Q_PROPERTY(QStringList "
             "openedIndexes READ openedIndexes WRITE setOpenedIndexes)\npublic:\n    ~EMenu() override;\n    explicit "
             "EMenu(QWidget *parent = nullptr);\n\n    using QMenu::close;\n    int indent() const;\n    int "
             "duration() const;\n    int iconSize() const;\n    bool collapse() const;\n    bool ellipsis() const;\n   "
             " int itemHeight() const;\n    int hideTimeout() const;\n    bool inlineMode() const;\n    bool "
             "persistent() const;\n    int showTimeout() const;\n    EStyle styleType() const;\n    QColor textColor() "
             "const;\n    QColor hoverColor() const;\n    bool uniqueOpened() const;\n    qreal popperOffset() "
             "const;\n    QVariantList model() const;\n    void setIconSize(int size);\n    void setIndent(int "
             "indent);\n    QString menuTrigger() const;\n    QString currentIndex() const;\n    QString "
             "popperEffect() const;\n    QColor activeTextColor() const;\n    QColor backgroundColor() const;\n    "
             "void setDuration(int duration);\n    void setEllipsisIcon(int icon);\n    void setItemHeight(int "
             "height);\n    QVariantList allEntries() const;\n    bool collapseTransition() const;\n    bool "
             "open(const QString &index);\n    void setCollapse(bool collapse);\n    void setEllipsis(bool "
             "ellipsis);\n    void setStyleType(EStyle style);\n    QSize sizeHint() const override;\n    bool "
             "close(const QString &index);\n    bool closeOnClickOutside() const;\n    void setExpandOpenIcon(int "
             "icon);\n    void setHideTimeout(int timeout);\n    void setInlineMode(bool enabled);\n    void "
             "setShowTimeout(int timeout);\n    Qt::Orientation direction() const;\n    QStringList openedIndexes() "
             "const;\n    bool select(const QString &index);\n    void setExpandCloseIcon(int icon);\n    void "
             "setUniqueOpened(bool unique);\n    bool toggle(const QString &index);\n    void setCollapseOpenIcon(int "
             "icon);\n    void setPopperOffset(qreal offset);\n    void setCollapseCloseIcon(int icon);\n    void "
             "setPersistent(bool persistent);\n    QVariantList visibleEntries() const;\n    void setTextColor(const "
             "QColor &color);\n    void setCloseOnClickOutside(bool close);\n    void setHoverColor(const QColor "
             "&color);\n    void setItems(const QVariantList &items);\n    void setModel(const QVariantList &model);\n "
             "   bool isOpened(const QString &index) const;\n    void setCurrentIndex(const QString &index);\n    void "
             "setCollapseTransition(bool transition);\n    void setMenuTrigger(const QString &trigger);\n    void "
             "setPopperEffect(const QString &effect);\n    void setActiveTextColor(const QColor &color);\n    void "
             "setBackgroundColor(const QColor &color);\n    void setDirection(Qt::Orientation direction);\n    bool "
             "updateActiveIndex(const QString &index);\n    QVariantMap findEntry(const QString &index) const;\n    "
             "void setOpenedIndexes(const QStringList &indexes);\n    void setItemWidget(const QString &index, QWidget "
             "*widget);\n    void setCommandHandler(std::function<void(const QVariant &)> handler);\n\nsignals:\n    "
             "void closed(const QString &index);\n    void opened(const QString &index);\n    void failed(const "
             "QString &message);\n    void triggeredKey(const QVariant &key);\n    void branchClosed(const QString "
             "&index, const QStringList &path);\n    void branchOpened(const QString &index, const QStringList "
             "&path);\n    void itemSelected(const QString &index, const QStringList &path, const QVariant "
             "&item);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EMenu", parent);
             auto *dialog = new EMenu(button);
             dialog->setItems({QVariantMap{{"key", "save"}, {"label", "Save"}}});
             QObject::connect(button,
                              &QPushButton::clicked,
                              dialog,
                              [button, dialog] { dialog->popup(button->mapToGlobal(QPoint(0, button->height()))); });
             return button;
         }},
        {QString::fromUtf8("ETabs"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("标签页"),
         QString::fromUtf8("Tabs"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ETabs(parent);\nif (auto *tabs = qobject_cast<ETabs *>(widget))\n    {\n        tabs->addTab(new "
             "EText(\"Overview\"), chinese ? QStringLiteral(\"概览\") : QString(\"Overview\"));\n        "
             "tabs->addTab(new EText(\"Settings\"), chinese ? QStringLiteral(\"设置\") : QString(\"Settings\"));\n     "
             "   tabs->setClosable(true);\n    }"),
         QString::fromUtf8(
             "class ETabs : public QTabWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)\n    "
             "Q_PROPERTY(bool addable READ addable WRITE setAddable)\n    Q_PROPERTY(bool editable READ editable WRITE "
             "setEditable)\n    Q_PROPERTY(QVariant currentName READ currentName NOTIFY tabChanged)\npublic:\n    "
             "~ETabs() override;\n    explicit ETabs(QWidget *parent = nullptr);\n\n    bool lazy() const;\n    bool "
             "requestAdd();\n    bool addable() const;\n    bool stretch() const;\n    QString type() const;\n    bool "
             "editable() const;\n    bool select(int index);\n    void setLazy(bool lazy);\n    bool closeTab(int "
             "index);\n    void setSize(ESize size);\n    ESize controlSize() const;\n    QVariantList model() "
             "const;\n    QWidget *activePane() const;\n    int navigationWidth() const;\n    QVariant currentName() "
             "const;\n    void setAddable(bool addable);\n    void setStretch(bool stretch);\n    bool moveTab(int "
             "from, int to);\n    void setClosable(bool closable);\n    void setCurrentIndex(int index);\n    void "
             "setEditable(bool editable);\n    QWidget *paneAt(int index) const;\n    void setType(const QString "
             "&type);\n    void setNavigationWidth(int width);\n    bool selectName(const QVariant &name);\n    void "
             "setModel(const QVariantList &model);\n    void setTabPosition(const QString &position);\n    bool "
             "selectAdjacent(int index, int direction);\n    void setLabelWidget(int index, QWidget *widget);\n    "
             "void setTabPosition(QTabWidget::TabPosition position);\n    void setPaneFactory(int index, "
             "std::function<QWidget *(QWidget *)> factory);\n    void setBeforeLeave(std::function<bool(const QVariant "
             "&, const QVariant &)> handler);\n    void\n    setAsyncBeforeLeave(std::function<void(const QVariant &, "
             "const QVariant &, std::function<void(bool)>)> handler);\n\nsignals:\n    void tabAddRequested();\n    "
             "void tabMoved(int from, int to);\n    void selectionRejected(int index);\n    void tabChanged(const "
             "QVariant &name);\n    void tabClosed(int index, const QVariant &item);\n    void tabClicked(int index, "
             "const QVariant &item);\n    void edited(const QVariant &name, const QString &action);\n};"),
         [](QWidget *parent) -> QWidget * { return new ETabs(parent); }},
        {QString::fromUtf8("ESteps"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("步骤条"),
         QString::fromUtf8("Steps"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ESteps(parent);\nif (auto *steps = qobject_cast<ESteps *>(widget))\n        "
                           "steps->setSteps({\"Create\", \"Configure\", \"Complete\"});"),
         QString::fromUtf8(
             "class ESteps : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(int active READ current WRITE setActive "
             "NOTIFY changed)\n\npublic:\n    explicit ESteps(QWidget *parent = nullptr);\n\n    void advance();\n    "
             "int current() const;\n    bool simple() const;\n    bool select(int index);\n    void setActive(int "
             "active);\n    void setSimple(bool simple);\n    bool setCurrent(int current);\n    QSize sizeHint() "
             "const override;\n    void setAlignCenter(bool center);\n    void setClickable(bool clickable);\n    "
             "QString statusAt(int index) const;\n    void setSpace(const QVariant &space);\n    bool "
             "hasHeightForWidth() const override;\n    void setSteps(const QStringList &steps);\n    void "
             "setModel(const QVariantList &model);\n    void setFinishStatus(const QString &status);\n    int "
             "heightForWidth(int width) const override;\n    void setDirection(Qt::Orientation direction);\n    void "
             "setProcessStatus(const QString &status);\n\nsignals:\n    void changed(int current);\n    void "
             "stepClicked(int index, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESteps(parent); }},
        {QString::fromUtf8("EMenuBar"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("菜单栏"),
         QString::fromUtf8("Menu bar"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\nconst QVariantList menuItems = {\n        "
             "QVariantMap{{\"key\", \"new\"}, {\"label\", chinese ? QStringLiteral(\"新建\") : QString(\"New\")}},\n   "
             "     QVariantMap{{\"key\", \"save\"}, {\"label\", save}},\n        QVariantMap{\n            {\"key\", "
             "\"delete\"}, {\"label\", chinese ? QStringLiteral(\"删除\") : QString(\"Delete\")}, {\"disabled\", "
             "true}}};\n\nauto *widget = new EMenuBar(parent);\nif (auto *bar = qobject_cast<EMenuBar *>(widget))\n    "
             "{\n        auto *menu = new EMenu(bar);\n        menu->setTitle(\"File\");\n        "
             "menu->setItems(menuItems);\n        bar->addMenu(menu);\n    }"),
         QString::fromUtf8(
             "class EMenuBar : public QMenuBar\n{\n    Q_OBJECT\n    Q_PROPERTY(int activeIndex READ activeIndex)\n    "
             "Q_PROPERTY(QString currentIndex READ currentIndex)\npublic:\n    ~EMenuBar() override;\n    explicit "
             "EMenuBar(QWidget *parent = nullptr);\n\n    bool close();\n    bool open(int index);\n    int "
             "activeIndex() const;\n    bool move(int direction);\n    QVariantList model() const;\n    QString "
             "currentIndex() const;\n    QSize sizeHint() const override;\n    void setModel(const QVariantList "
             "&model);\n    bool trigger(const QString &index, const QVariant &item);\n\nsignals:\n    void "
             "command(const QString &index, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new EMenuBar(parent); }},
        {QString::fromUtf8("EAffix"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("固钉"),
         QString::fromUtf8("Affix"),
         QString::fromUtf8("#include <EAffix.h>\n\nauto *control = new EUI::EAffix(parent);"),
         QString::fromUtf8(
             "class EAffix : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(bool fixed READ fixed NOTIFY "
             "changed)\n    Q_PROPERTY(qreal offset READ offset WRITE setOffset)\n    Q_PROPERTY(bool teleported READ "
             "teleported WRITE setTeleported)\npublic:\n    ~EAffix() override;\n    explicit EAffix(QWidget *parent = "
             "nullptr);\n\n    void updateRoot();\n    bool fixed() const;\n    qreal offset() const;\n    bool "
             "teleported() const;\n    Qt::Edge position() const;\n    QScrollArea *target() const;\n    void "
             "setOffset(qreal offset);\n    QSize sizeHint() const override;\n    void setAppendTo(QWidget *parent);\n "
             "   void setPosition(Qt::Edge position);\n    void setTarget(QScrollArea *target);\n    void "
             "setTeleported(bool teleported);\n    void attach(QScrollArea *area, int top = 0);\n    void "
             "addWidget(QWidget *widget, int stretch = 0);\n\nsignals:\n    void changed(bool fixed);\n    void "
             "scrolled(int top, bool fixed);\n};"),
         [](QWidget *parent) -> QWidget * { return new EAffix(parent); }},
        {QString::fromUtf8("EDropdown"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("下拉菜单"),
         QString::fromUtf8("Dropdown"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\nconst QVariantList menuItems = {\n        "
             "QVariantMap{{\"key\", \"new\"}, {\"label\", chinese ? QStringLiteral(\"新建\") : QString(\"New\")}},\n   "
             "     QVariantMap{{\"key\", \"save\"}, {\"label\", save}},\n        QVariantMap{\n            {\"key\", "
             "\"delete\"}, {\"label\", chinese ? QStringLiteral(\"删除\") : QString(\"Delete\")}, {\"disabled\", "
             "true}}};\n\nauto *widget = new EDropdown(parent);\nif (auto *button = qobject_cast<QPushButton "
             "*>(widget))\n    {\n        if (button->text().isEmpty())\n            button->setText(save);\n    }\nif "
             "(auto *button = qobject_cast<EButton *>(widget))\n    {\n        if (!qobject_cast<ETextButton "
             "*>(button) && !qobject_cast<EFloatButton *>(button))\n            "
             "button->setStyleType(EStyle::Primary);\n    }\nif (auto *menu = qobject_cast<EDropdown *>(widget))\n     "
             "   menu->setItems(menuItems);"),
         QString::fromUtf8(
             "class EDropdown : public EButton\n{\n    Q_OBJECT\n    Q_PROPERTY(QString trigger READ trigger WRITE "
             "setTrigger)\n    Q_PROPERTY(bool hideOnClick READ hideOnClick WRITE setHideOnClick)\n    Q_PROPERTY(bool "
             "splitButton READ splitButton WRITE setSplitButton)\npublic:\n    ~EDropdown() override;\n    explicit "
             "EDropdown(QWidget *parent = nullptr);\n\n    bool open();\n    bool close();\n    bool isOpen() const;\n "
             "   int maxHeight() const;\n    int menuWidth() const;\n    QString effect() const;\n    bool showArrow() "
             "const;\n    int hideTimeout() const;\n    bool persistent() const;\n    int showTimeout() const;\n    "
             "QString trigger() const;\n    bool hideOnClick() const;\n    EMenu *popupMenu() const;\n    bool "
             "splitButton() const;\n    QString placement() const;\n    QVariantList model() const;\n    QWidget "
             "*reference() const;\n    void setMenuWidth(int width);\n    void setShowArrow(bool show);\n    void "
             "setMaxHeight(int height);\n    void setHideOnClick(bool hide);\n    QList<int> triggerKeys() const;\n    "
             "void setSplitButton(bool split);\n    QSize sizeHint() const override;\n    void setHideTimeout(int "
             "timeout);\n    void setShowTimeout(int timeout);\n    void setPersistent(bool persistent);\n    void "
             "setEffect(const QString &effect);\n    void setReference(QWidget *reference);\n    void setTrigger(const "
             "QString &trigger);\n    void setItems(const QVariantList &items);\n    void setModel(const QVariantList "
             "&model);\n    void setPlacement(const QString &placement);\n    void setTriggerKeys(const QList<int> "
             "&keys);\n    bool openAt(const QPoint &point, QWidget *reference = nullptr);\n\nsignals:\n    void "
             "selected(const QVariant &key);\n    void visibleChangedByUser(bool visible);\n    void command(const "
             "QVariant &value, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDropdown(parent); }},
        {QString::fromUtf8("EAnchor"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("锚点"),
         QString::fromUtf8("Anchor"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "EAnchor(parent);\nif (auto *anchor = qobject_cast<EAnchor *>(widget))\n    {\n        auto *area    = "
             "new EScrollbar(anchor);\n        auto *content = new EContainer;\n        for (const auto &label : "
             "options)\n        {\n            auto *section = new EText(label, content);\n            "
             "section->setMinimumHeight(180);\n            content->addWidget(section);\n            "
             "anchor->addAnchor(label, section, area);\n        }\n        area->setWidget(content);\n        "
             "area->setMaximumHeight(180);\n        anchor->addWidget(area);\n    }"),
         QString::fromUtf8(
             "class EAnchor : public EContainer\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(qreal bound READ bound WRITE setBound)\n"
             "    Q_PROPERTY(bool marker READ marker WRITE setMarker)\n"
             "    Q_PROPERTY(qreal offset READ offset WRITE setOffset)\n"
             "    Q_PROPERTY(int duration READ duration WRITE setDuration)\n"
             "    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentIndexChanged)\n"
             "public:\n"
             "    ~EAnchor() override;\n"
             "    explicit EAnchor(QWidget *parent = nullptr);\n"
             "\n"
             "    qreal bound() const;\n"
             "    bool marker() const;\n"
             "    int duration() const;\n"
             "    qreal offset() const;\n"
             "    QString type() const;\n"
             "    void updateCurrent();\n"
             "    int currentIndex() const;\n"
             "    bool scrollTo(int index);\n"
             "    QVariantList items() const;\n"
             "    void setBound(qreal bound);\n"
             "    void setMarker(bool marker);\n"
             "    QScrollArea *target() const;\n"
             "    bool selectScrollTop() const;\n"
             "    void setOffset(qreal offset);\n"
             "    void setDuration(int duration);\n"
             "    QSize sizeHint() const override;\n"
             "    void setType(const QString &type);\n"
             "    bool scrollTo(const QString &href);\n"
             "    void setTarget(QScrollArea *target);\n"
             "    void setSelectScrollTop(bool select);\n"
             "    QSize minimumSizeHint() const override;\n"
             "    void setModel(const QVariantList &model);\n"
             "    void setDirection(Qt::Orientation direction);\n"
             "    void setItemWidget(int index, QWidget *widget);\n"
             "    void addAnchor(const QString &label, QWidget *target, QScrollArea *area);\n"
             "\n"
             "signals:\n"
             "    void currentIndexChanged(int index);\n"
             "    void changed(int index, const QVariant &item);\n"
             "    void clicked(int index, const QVariant &item);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EAnchor(parent); }},
        {QString::fromUtf8("EBreadcrumb"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("面包屑"),
         QString::fromUtf8("Breadcrumb"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EBreadcrumb(parent);\nif (auto *breadcrumb = qobject_cast<EBreadcrumb *>(widget))\n    "
                           "    breadcrumb->setItems({\"Home\", \"Components\", \"Qt Widgets\"});"),
         QString::fromUtf8(
             "class EBreadcrumb : public ESpace\n{\n    Q_OBJECT\n\npublic:\n    explicit EBreadcrumb(QWidget *parent "
             "= nullptr);\n\n    bool clickableLast() const;\n    void setSeparatorIcon(int icon);\n    QSize "
             "sizeHint() const override;\n    void setClickableLast(bool clickable);\n    void setItems(const "
             "QStringList &items);\n    void setModel(const QVariantList &model);\n    void setSeparator(const QString "
             "&separator);\n    void setItemWidget(int index, QWidget *widget);\n\nsignals:\n    void selected(int "
             "index);\n    void clicked(int index, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new EBreadcrumb(parent); }},
        {QString::fromUtf8("EDock"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("停靠栏"),
         QString::fromUtf8("Dock"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EDock(parent);\nif (auto *dock = qobject_cast<EDock *>(widget))\n        "
                           "dock->setItems({\"⌂\", \"✉\", \"⚙\"});"),
         QString::fromUtf8(
             "class EDock : public ESpace\n{\n    Q_OBJECT\n    Q_PROPERTY(int iconSize READ iconSize WRITE "
             "setIconSize)\n    Q_PROPERTY(int itemSize READ itemSize WRITE setItemSize)\n    Q_PROPERTY(QString "
             "placement READ placement WRITE setPlacement)\n    Q_PROPERTY(qreal magnification READ magnification "
             "WRITE setMagnification)\npublic:\n    explicit EDock(QWidget *parent = nullptr);\n\n    int iconSize() "
             "const;\n    int itemSize() const;\n    bool trigger(int index);\n    QString placement() const;\n    "
             "QVariantList model() const;\n    void setIconSize(int size);\n    void setItemSize(int size);\n    qreal "
             "magnification() const;\n    QSize sizeHint() const override;\n    void setItems(const QStringList "
             "&items);\n    void setModel(const QVariantList &model);\n    void setMagnification(qreal "
             "magnification);\n    void setPlacement(const QString &placement);\n\nsignals:\n    void selected(int "
             "index);\n    void command(const QVariant &command, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDock(parent); }},
        {QString::fromUtf8("EBacktop"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("回到顶部"),
         QString::fromUtf8("Backtop"),
         QString::fromUtf8(
             "#include <EUI.h>\n#include <QScrollBar>\n\nusing namespace EUI;\n\nauto *panel = new "
             "EContainer(parent);\nauto *scroll = new EScrollbar(panel);\nauto *content = new EContainer;\nfor (int i "
             "= 0; i < 30; ++i)\n    content->addWidget(new EText(QString(\"Row %1\").arg(i + 1), "
             "content));\nscroll->setWidget(content);\nscroll->setFixedHeight(180);\npanel->addWidget(scroll);\nauto "
             "*button = new "
             "EBacktop(panel);\nbutton->setTarget(scroll);\npanel->addWidget(button);\nQTimer::singleShot(0, scroll, "
             "[scroll] { scroll->verticalScrollBar()->setValue(300); });\nreturn panel;"),
         QString::fromUtf8(
             "class EBacktop : public EButton\n{\n    Q_OBJECT\n    Q_PROPERTY(int duration READ duration "
             "WRITE setDuration)\n    Q_PROPERTY(qreal visibilityHeight READ visibilityHeight WRITE "
             "setVisibilityHeight)\n\npublic:\n    ~EBacktop() override;\n    explicit EBacktop(QWidget "
             "*parent = nullptr);\n\n    bool scrollToTop();\n    int duration() const;\n    void "
             "setDuration(int duration);\n    qreal visibilityHeight() const;\n    void "
             "setTarget(QScrollArea *area);\n    void setVisibilityHeight(qreal height);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *panel   = new EContainer(parent);
             auto *scroll  = new EScrollbar(panel);
             auto *content = new EContainer;
             for (int i = 0; i < 30; ++i)
                 content->addWidget(new EText(QString("Row %1").arg(i + 1), content));
             scroll->setWidget(content);
             scroll->setFixedHeight(180);
             panel->addWidget(scroll);
             auto *button = new EBacktop(panel);
             button->setTarget(scroll);
             panel->addWidget(button);
             QTimer::singleShot(0, scroll, [scroll] { scroll->verticalScrollBar()->setValue(300); });
             return panel;
         }},
        {QString::fromUtf8("EWizard"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("步骤向导"),
         QString::fromUtf8("Wizard"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EWizard(parent);\nif (auto *wizard = qobject_cast<EWizard *>(widget))\n    {\n        "
                           "wizard->addPage(\"Create\", new EInput(wizard));\n        wizard->addPage(\"Configure\", "
                           "new EText(\"Choose project settings\", wizard));\n        wizard->addPage(\"Complete\", "
                           "new EText(\"Ready\", wizard));\n    }"),
         QString::fromUtf8(
             "class EWizard : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(bool busy READ busy)\n    "
             "Q_PROPERTY(bool complete READ complete)\n    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)\n    "
             "Q_PROPERTY(int currentIndex READ current WRITE setCurrent NOTIFY changed)\npublic:\n    explicit "
             "EWizard(QWidget *parent = nullptr);\n\n    bool next();\n    void reset();\n    void cancel();\n    bool "
             "finish();\n    bool previous();\n    bool busy() const;\n    bool lazy() const;\n    int current() "
             "const;\n    bool hasNext() const;\n    bool complete() const;\n    void setLazy(bool lazy);\n    bool "
             "hasPrevious() const;\n    bool navigate(int index);\n    bool setCurrent(int index);\n    QWidget "
             "*currentPage() const;\n    void setAllowJump(bool allow);\n    void setShowCancel(bool visible);\n    "
             "void setNextText(const QString &text);\n    void setFinishText(const QString &text);\n    void "
             "setModel(const QVariantList &model);\n    void setPreviousText(const QString &text);\n    void "
             "setPageDisabled(int index, bool disabled);\n    void addPage(const QString &title, QWidget *page);\n    "
             "void setValidator(std::function<bool(int)> validator);\n    void setBeforeLeave(std::function<bool(int, "
             "int)> handler);\n    void addPageFactory(const QString &title, std::function<QWidget *(QWidget *)> "
             "factory);\n    void setAsyncBeforeLeave(std::function<void(int, int, std::function<void(bool)>)> "
             "handler);\n\nsignals:\n    void canceled();\n    void finished();\n    void completed();\n    void "
             "changed(int index);\n    void navigationRejected(int index, const QString &reason);\n};"),
         [](QWidget *parent) -> QWidget * { return new EWizard(parent); }},
        {QString::fromUtf8("EPageHeader"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("页头"),
         QString::fromUtf8("Page header"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EPageHeader(parent);\nif (auto *header = qobject_cast<EPageHeader *>(widget))\n    {\n "
                           "       header->setTitle(\"EUI-QtWidgets\");\n        header->setSubtitle(chinese ? "
                           "QStringLiteral(\"桌面应用组件库\") : QString(\"Desktop component library\"));\n    }"),
         QString::fromUtf8(
             "class EPageHeader : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(QString title READ title WRITE "
             "setTitle)\n    Q_PROPERTY(QString content READ content WRITE setContent)\n    Q_PROPERTY(bool showBack "
             "READ showBack WRITE setShowBack)\n    Q_PROPERTY(int iconSource READ iconSource WRITE "
             "setIconSource)\npublic:\n    explicit EPageHeader(QWidget *parent = nullptr);\n\n    bool showBack() "
             "const;\n    QString title() const;\n    int iconSource() const;\n    QString content() const;\n    void "
             "setIconSource(int icon);\n    void setShowBack(bool visible);\n    void setBodyWidget(QWidget "
             "*widget);\n    void setIconWidget(QWidget *widget);\n    void setTitle(const QString &title);\n    void "
             "setExtraWidget(QWidget *widget);\n    void setTitleWidget(QWidget *widget);\n    void "
             "setContentWidget(QWidget *widget);\n    void setContent(const QString &content);\n    void "
             "setBreadcrumbWidget(QWidget *widget);\n    void setSubtitle(const QString &subtitle);\n\nsignals:\n    "
             "void back();\n};"),
         [](QWidget *parent) -> QWidget * { return new EPageHeader(parent); }},
        {QString::fromUtf8("ESidebar"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("侧边导航"),
         QString::fromUtf8("Sidebar"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\nconst QVariantList menuItems = {\n        "
             "QVariantMap{{\"key\", \"new\"}, {\"label\", chinese ? QStringLiteral(\"新建\") : QString(\"New\")}},\n   "
             "     QVariantMap{{\"key\", \"save\"}, {\"label\", save}},\n        QVariantMap{\n            {\"key\", "
             "\"delete\"}, {\"label\", chinese ? QStringLiteral(\"删除\") : QString(\"Delete\")}, {\"disabled\", "
             "true}}};\n\nauto *widget = new ESidebar(parent);\nif (auto *sidebar = qobject_cast<ESidebar "
             "*>(widget))\n        sidebar->setItems(menuItems);"),
         QString::fromUtf8(
             "class ESidebar : public QListWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(bool open READ isOpen WRITE setOpen "
             "NOTIFY openChanged)\n    Q_PROPERTY(QString currentIndex READ currentIndex WRITE setCurrentIndex)\n    "
             "Q_PROPERTY(bool collapsed READ collapsed WRITE setCollapsed NOTIFY collapsedChanged)\npublic:\n    "
             "~ESidebar() override;\n    explicit ESidebar(QWidget *parent = nullptr);\n\n    bool toggle();\n    bool "
             "isOpen() const;\n    EMenu *menu() const;\n    QString mode() const;\n    bool overlay() const;\n    "
             "QString side() const;\n    bool iconMode() const;\n    QString title() const;\n    bool collapsed() "
             "const;\n    QWidget *panel() const;\n    bool responsive() const;\n    void setOpen(bool open);\n    "
             "QString variant() const;\n    bool openOnHover() const;\n    bool overlayMode() const;\n    qreal "
             "breakpoint() const;\n    int expandedWidth() const;\n    bool closeOnSelect() const;\n    int "
             "collapsedWidth() const;\n    QVariantList model() const;\n    QString currentIndex() const;\n    void "
             "setOverlay(bool overlay);\n    QWidget *overlayWidget() const;\n    void setOpenOnHover(bool hover);\n   "
             " QSize sizeHint() const override;\n    void setExpandedWidth(int width);\n    void setCloseOnSelect(bool "
             "close);\n    void setCollapsed(bool collapsed);\n    void setCollapsedWidth(int width);\n    void "
             "setMode(const QString &mode);\n    void setSide(const QString &side);\n    void setResponsive(bool "
             "responsive);\n    void setTitle(const QString &title);\n    void setBreakpoint(qreal breakpoint);\n    "
             "void setFooterWidget(QWidget *widget);\n    void setHeaderWidget(QWidget *widget);\n    QSize "
             "minimumSizeHint() const override;\n    void setContentWidget(QWidget *widget);\n    void "
             "setVariant(const QString &variant);\n    void setItems(const QVariantList &items);\n    void "
             "setModel(const QVariantList &model);\n    void setCurrentIndex(const QString &index);\n\nsignals:\n    "
             "void openChanged(bool open);\n    void selected(const QVariant &key);\n    void collapsedChanged(bool "
             "collapsed);\n    void itemSelected(const QString &index, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new ESidebar(parent); }},
        {QString::fromUtf8("EMegaMenu"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("多列菜单"),
         QString::fromUtf8("Mega menu"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\nconst QVariantList menuItems = {\n        "
             "QVariantMap{{\"key\", \"new\"}, {\"label\", chinese ? QStringLiteral(\"新建\") : QString(\"New\")}},\n   "
             "     QVariantMap{{\"key\", \"save\"}, {\"label\", save}},\n        QVariantMap{\n            {\"key\", "
             "\"delete\"}, {\"label\", chinese ? QStringLiteral(\"删除\") : QString(\"Delete\")}, {\"disabled\", "
             "true}}};\n\nauto *widget = new EMegaMenu(parent);\nif (auto *mega = qobject_cast<EMegaMenu *>(widget))\n "
             "       mega->setGroups({QVariantMap{{\"label\", \"Project\"}, {\"children\", menuItems}},\n              "
             "           QVariantMap{{\"label\", \"Edit\"}, {\"children\", menuItems}}});"),
         QString::fromUtf8(
             "class EMegaMenu : public EContainer\n{\n    Q_OBJECT\n    Q_PROPERTY(int activeIndex READ activeIndex)\n "
             "   Q_PROPERTY(bool vertical READ vertical WRITE setVertical)\n    Q_PROPERTY(int columnWidth READ "
             "columnWidth WRITE setColumnWidth)\npublic:\n    ~EMegaMenu() override;\n    explicit EMegaMenu(QWidget "
             "*parent = nullptr);\n\n    bool close();\n    bool open(int index);\n    bool vertical() const;\n    int "
             "activeIndex() const;\n    int columnWidth() const;\n    QVariantList model() const;\n    QVariantList "
             "groups() const;\n    QWidget *popupWidget() const;\n    void setColumnWidth(int width);\n    void "
             "setVertical(bool vertical);\n    bool trigger(const QVariant &item);\n    void setModel(const "
             "QVariantList &model);\n    void setGroups(const QVariantList &groups);\n    void "
             "setCommandHandler(std::function<void(const QVariant &)> handler);\n\nsignals:\n    void selected(const "
             "QVariant &key);\n    void failed(const QString &message);\n    void command(const QVariant &value, const "
             "QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget * { return new EMegaMenu(parent); }},
        {QString::fromUtf8("ECommandPalette"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("命令面板"),
         QString::fromUtf8("Command palette"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open ECommandPalette\", "
             "parent);\nauto *dialog = new ECommandPalette(button);\ndialog->setCommands({QVariantMap{{\"key\", "
             "\"save\"}, {\"label\", \"Save project\"}}, QVariantMap{{\"key\", \"open\"}, {\"label\", \"Open "
             "project\"}}});\nQObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { "
             "dialog->open();\n});\n"),
         QString::fromUtf8(
             "class ECommandPalette : public QDialog\n{\n    Q_OBJECT\n    Q_PROPERTY(QString query READ query WRITE "
             "setQuery)\n    Q_PROPERTY(int visibleRows READ visibleRows WRITE setVisibleRows)\n    Q_PROPERTY(int "
             "currentIndex READ currentIndex WRITE setCurrentIndex)\n    Q_PROPERTY(bool closeOnTrigger READ "
             "closeOnTrigger WRITE setCloseOnTrigger)\npublic:\n    ~ECommandPalette() override;\n    explicit "
             "ECommandPalette(QWidget *parent = nullptr);\n\n    QString query() const;\n    void resetSelection();\n  "
             "  bool trigger(int index);\n    int visibleRows() const;\n    int currentIndex() const;\n    bool "
             "closeOnTrigger() const;\n    void setVisibleRows(int rows);\n    QKeySequence shortcut() const;\n    "
             "QLineEdit *searchInput() const;\n    void setCurrentIndex(int index);\n    bool moveSelection(int "
             "direction);\n    QVariantList filteredItems() const;\n    void setCloseOnTrigger(bool close);\n    void "
             "setQuery(const QString &query);\n    void setModel(const QVariantList &commands);\n    void "
             "setPlaceholderText(const QString &text);\n    void setCommands(const QVariantList &commands);\n    void "
             "setShortcut(const QKeySequence &shortcut);\n    void setCommandHandler(std::function<void(const QVariant "
             "&)> handler);\n\nsignals:\n    void selected(const QVariant &key);\n    void failed(const QString "
             "&message);\n    void command(const QVariant &value, const QVariant &item);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open ECommandPalette", parent);
             auto *dialog = new ECommandPalette(button);
             dialog->setCommands({QVariantMap{{"key", "save"}, {"label", "Save project"}},
                                  QVariantMap{{"key", "open"}, {"label", "Open project"}}});
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("ERibbon"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("功能区"),
         QString::fromUtf8("Ribbon"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ERibbon(parent);)cpp"),
         QString::fromUtf8("class ERibbon : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList pages READ pages WRITE setPages)\n"
             "    Q_PROPERTY(QString context READ context WRITE setContext)\n"
             "    Q_PROPERTY(QVariantList quickActions READ quickActions WRITE setQuickActions)\n"
             "\n"
             "public:\n"
             "    explicit ERibbon(QWidget *parent = nullptr);\n"
             "\n"
             "    bool select(int index);\n"
             "    QString context() const;\n"
             "    int currentIndex() const;\n"
             "    QVariantList pages() const;\n"
             "    QVariantMap currentPage() const;\n"
             "    QVariantList quickActions() const;\n"
             "    QVariantList visiblePages() const;\n"
             "    bool invoke(const QVariantMap &action);\n"
             "    void setContext(const QString &context);\n"
             "    void setPages(const QVariantList &pages);\n"
             "    void setQuickActions(const QVariantList &actions);\n"
             "\n"
             "signals:\n"
             "    void pageChanged(int index);\n"
             "    void triggered(const QVariant &id);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERibbon(parent); }},
        {QString::fromUtf8("EBottomNavigation"),
         QString::fromUtf8("navigation"),
         QString::fromUtf8("底部导航"),
         QString::fromUtf8("Bottom navigation"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EBottomNavigation(parent);)cpp"),
         QString::fromUtf8("class EBottomNavigation : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList items READ items WRITE setItems)\n"
             "    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentChanged)\n"
             "\n"
             "public:\n"
             "    explicit EBottomNavigation(QWidget *parent = nullptr);\n"
             "\n"
             "    bool step(int delta);\n"
             "    bool select(int index);\n"
             "    int currentIndex() const;\n"
             "    QVariantList items() const;\n"
             "    void setItems(const QVariantList &items);\n"
             "\n"
             "signals:\n"
             "    void currentChanged(int index);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EBottomNavigation(parent); }},
        {QString::fromUtf8("EAlert"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("提示"),
         QString::fromUtf8("Alert"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EAlert(parent);\nif (auto *alert = qobject_cast<EAlert *>(widget))\n        "
                           "alert->setText(chinese ? QStringLiteral(\"项目已保存，可以继续编辑。\")\n                  "
                           "             : QString(\"Project saved. You can continue editing.\"));"),
         QString::fromUtf8("class EAlert : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit EAlert(QWidget "
                           "*parent = nullptr);\n\n    void setSeverity(EStyle severity);\n    void setText(const "
                           "QString &text);\n\nsignals:\n    void closed();\n};"),
         [](QWidget *parent) -> QWidget * { return new EAlert(parent); }},
        {QString::fromUtf8("EDrawer"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("抽屉"),
         QString::fromUtf8("Drawer"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EDrawer\", parent);\nauto "
             "*dialog = new EDrawer(button);\ndialog->setText(\"EUI Qt Widgets dialog\");\nQObject::connect(button, "
             "&QPushButton::clicked, dialog, [button, dialog] { dialog->open();\n});\n"),
         QString::fromUtf8("class EDrawer : public EDialog\n{\n    Q_OBJECT\npublic:\n    explicit EDrawer(QWidget "
                           "*parent = nullptr);\n\n    void open();\n    void setRight(bool right);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EDrawer", parent);
             auto *dialog = new EDrawer(button);
             dialog->setText("EUI Qt Widgets dialog");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("EDialog"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("对话框"),
         QString::fromUtf8("Dialog"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EDialog\", parent);\nauto "
             "*dialog = new EDialog(button);\ndialog->setText(\"EUI Qt Widgets dialog\");\nQObject::connect(button, "
             "&QPushButton::clicked, dialog, [button, dialog] { dialog->open();\n});\n"),
         QString::fromUtf8(
             "class EDialog : public QDialog\n{\n    Q_OBJECT\npublic:\n    explicit EDialog(QWidget *parent = "
             "nullptr);\n\n    void setContent(QWidget *content);\n    void setText(const QString &text);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EDialog", parent);
             auto *dialog = new EDialog(button);
             dialog->setText("EUI Qt Widgets dialog");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("ELoading"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("加载"),
         QString::fromUtf8("Loading"),
         QString::fromUtf8("#include <ELoading.h>\n\nauto *control = new EUI::ELoading(parent);\n"
                           "control->setFixedSize(32, 32);"),
         QString::fromUtf8("class ELoading : public QWidget\n{\n    Q_OBJECT\npublic:\n    explicit ELoading(QWidget "
                           "*parent = nullptr);\n\n    void setRunning(bool running);\n};"),
         [](QWidget *parent) -> QWidget * { return new ELoading(parent); }},
        {QString::fromUtf8("EPopover"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("弹出框"),
         QString::fromUtf8("Popover"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EPopover\", "
                           "parent);\nauto *dialog = new EPopover(button);\ndialog->setContent(new EText(\"Popover "
                           "content\", dialog));\nQObject::connect(button, &QPushButton::clicked, dialog, [button, "
                           "dialog] { dialog->openAt(button);\n});\n"),
         QString::fromUtf8(
             "class EPopover : public QDialog\n{\n    Q_OBJECT\npublic:\n    explicit EPopover(QWidget *parent = "
             "nullptr);\n\n    void openAt(QWidget *anchor);\n    void setContent(QWidget *content);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EPopover", parent);
             auto *dialog = new EPopover(button);
             dialog->setContent(new EText("Popover content", dialog));
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->openAt(button); });
             return button;
         }},
        {QString::fromUtf8("EMessage"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("消息提示"),
         QString::fromUtf8("Message"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"EMessage\", "
                           "parent);\nQObject::connect(button, &QPushButton::clicked, button, [button] { "
                           "EMessage::show(button->window(), \"Saved\");\n});\n"),
         QString::fromUtf8(
             "class EMessage : public QObject\n{\n    Q_OBJECT\npublic:\n    explicit EMessage(QObject *parent = "
             "nullptr);\n\n    static QWidget *show(QWidget *parent, const QString &text, int duration = 3000);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("EMessage", parent);
             QObject::connect(
                 button, &QPushButton::clicked, button, [button] { EMessage::show(button->window(), "Saved"); });
             return button;
         }},
        {QString::fromUtf8("EToolTip"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("文字提示"),
         QString::fromUtf8("Tooltip"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"EToolTip\", "
                           "parent);\nEToolTip::attach(button, \"EUI tooltip\");\n"),
         QString::fromUtf8("class EToolTip : public QObject\n{\n    Q_OBJECT\npublic:\n    explicit EToolTip(QObject "
                           "*parent = nullptr);\n\n    static void show(QWidget *target, const QString &text);\n    "
                           "static void attach(QWidget *target, const QString &text);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("EToolTip", parent);
             EToolTip::attach(button, "EUI tooltip");
             return button;
         }},
        {QString::fromUtf8("EPopconfirm"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("气泡确认"),
         QString::fromUtf8("Popconfirm"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EPopconfirm\", "
             "parent);\nauto *dialog = new EPopconfirm(button);\ndialog->setText(\"Continue this "
             "action?\");\nQObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { "
             "dialog->openAt(button);\n});\n"),
         QString::fromUtf8("class EPopconfirm : public EPopover\n{\n    Q_OBJECT\npublic:\n    explicit "
                           "EPopconfirm(QWidget *parent = nullptr);\n\n    void setText(const QString "
                           "&text);\n\nsignals:\n    void confirmed();\n    void cancelled();\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EPopconfirm", parent);
             auto *dialog = new EPopconfirm(button);
             dialog->setText("Continue this action?");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->openAt(button); });
             return button;
         }},
        {QString::fromUtf8("ENotification"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("通知"),
         QString::fromUtf8("Notification"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open ENotification\", "
             "parent);\nauto *dialog = new ENotification(button);\ndialog->setText(\"EUI Qt Widgets "
             "dialog\");\nQObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { "
             "dialog->open();\n});\n"),
         QString::fromUtf8("class ENotification : public EDialog\n{\n    Q_OBJECT\npublic:\n    explicit "
                           "ENotification(QWidget *parent = nullptr);\n\n    void notify(const QString &title, const "
                           "QString &text, int duration = 4500);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open ENotification", parent);
             auto *dialog = new ENotification(button);
             dialog->setText("EUI Qt Widgets dialog");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("EMessageBox"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("消息弹窗"),
         QString::fromUtf8("Message box"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open "
                           "EMessageBox\", parent);\nauto *dialog = new EMessageBox(button);\ndialog->setText(\"EUI Qt "
                           "Widgets dialog\");\nQObject::connect(button, &QPushButton::clicked, dialog, [button, "
                           "dialog] { dialog->open();\n});\n"),
         QString::fromUtf8("class EMessageBox : public EDialog\n{\n    Q_OBJECT\npublic:\n    explicit "
                           "EMessageBox(QWidget *parent = nullptr);\n\n    static EMessageBox *confirm(QWidget "
                           "*parent, const QString &title, const QString &text);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EMessageBox", parent);
             auto *dialog = new EMessageBox(button);
             dialog->setText("EUI Qt Widgets dialog");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("EDialogService"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("弹窗服务"),
         QString::fromUtf8("Dialog service"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"EDialogService\", "
             "parent);\nauto *service = new EDialogService(button);\nQObject::connect(button, &QPushButton::clicked, "
             "service, [service, button] { service->open(button->window(), \"Dynamic dialog\", new EInput);\n});\n"),
         QString::fromUtf8("class EDialogService : public QObject\n{\n    Q_OBJECT\npublic:\n    explicit "
                           "EDialogService(QObject *parent = nullptr);\n\n    void closeAll();\n    EDynamicDialog "
                           "*open(QWidget *parent, const QString &title, QWidget *content);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button  = new EButton("EDialogService", parent);
             auto *service = new EDialogService(button);
             QObject::connect(button,
                              &QPushButton::clicked,
                              service,
                              [service, button] { service->open(button->window(), "Dynamic dialog", new EInput); });
             return button;
         }},
        {QString::fromUtf8("EDynamicDialog"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("动态弹窗"),
         QString::fromUtf8("Dynamic dialog"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"Open EDynamicDialog\", "
             "parent);\nauto *dialog = new EDynamicDialog(button);\ndialog->setText(\"EUI Qt Widgets "
             "dialog\");\nQObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { "
             "dialog->open();\n});\n"),
         QString::fromUtf8("class EDynamicDialog : public EDialog\n{\n    Q_OBJECT\npublic:\n    explicit "
                           "EDynamicDialog(QWidget *parent = nullptr);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("Open EDynamicDialog", parent);
             auto *dialog = new EDynamicDialog(button);
             dialog->setText("EUI Qt Widgets dialog");
             QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] { dialog->open(); });
             return button;
         }},
        {QString::fromUtf8("EMarquee"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("滚动公告"),
         QString::fromUtf8("Scrolling announcement"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EMarquee(parent);)cpp"),
         QString::fromUtf8("class EMarquee : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString text READ text WRITE setText)\n"
             "    Q_PROPERTY(qreal speed READ speed WRITE setSpeed)\n"
             "    Q_PROPERTY(bool paused READ paused WRITE setPaused)\n"
             "\n"
             "public:\n"
             "    explicit EMarquee(QWidget *parent = nullptr);\n"
             "\n"
             "    bool paused() const;\n"
             "    qreal speed() const;\n"
             "    bool running() const;\n"
             "    QString text() const;\n"
             "    bool overflowing() const;\n"
             "    void setPaused(bool value);\n"
             "    void setSpeed(qreal speed);\n"
             "    QSize sizeHint() const override;\n"
             "    void setText(const QString &text);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EMarquee(parent); }},
        {QString::fromUtf8("EStatusBar"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("窗口状态栏"),
         QString::fromUtf8("Status bar"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EStatusBar(parent);)cpp"),
         QString::fromUtf8("class EStatusBar : public QStatusBar\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString text READ text WRITE setText)\n"
             "\n"
             "public:\n"
             "    explicit EStatusBar(QWidget *parent = nullptr);\n"
             "\n"
             "    QString text() const;\n"
             "    QString displayText() const;\n"
             "    void setText(const QString &text);\n"
             "    bool showMessage(const QString &message, int timeout = 0);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EStatusBar(parent); }},
        {QString::fromUtf8("ELoadingBar"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("加载进度条"),
         QString::fromUtf8("Loading bar"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ELoadingBar(parent);)cpp"),
         QString::fromUtf8("class ELoadingBar : public QProgressBar\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool failed READ failed)\n"
             "    Q_PROPERTY(int pendingCount READ pendingCount)\n"
             "\n"
             "public:\n"
             "    explicit ELoadingBar(QWidget *parent = nullptr);\n"
             "\n"
             "    bool fail();\n"
             "    void reset();\n"
             "    void start();\n"
             "    bool failed() const;\n"
             "    int pendingCount() const;\n"
             "    bool finish(bool success = true);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ELoadingBar(parent); }},
        {QString::fromUtf8("ETrigger"),
         QString::fromUtf8("feedback"),
         QString::fromUtf8("弹层触发器"),
         QString::fromUtf8("Popup trigger"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ETrigger(parent);)cpp"),
         QString::fromUtf8("class ETrigger : public QFrame\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QWidget *target READ target WRITE setTarget)\n"
             "\n"
             "public:\n"
             "    explicit ETrigger(QWidget *parent = nullptr);\n"
             "\n"
             "    bool open();\n"
             "    QWidget *target() const;\n"
             "    void setTarget(QWidget *target);\n"
             "    void setContent(QWidget *content);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ETrigger(parent); }},
        {QString::fromUtf8("EDivider"),
         QString::fromUtf8("other"),
         QString::fromUtf8("分割线"),
         QString::fromUtf8("Divider"),
         QString::fromUtf8("#include <EDivider.h>\n\nauto *control = new EUI::EDivider(parent);"),
         QString::fromUtf8(
             "class EDivider : public QFrame\n{\n    Q_OBJECT\n\npublic:\n    explicit EDivider(QWidget *parent = "
             "nullptr);\n\n    QWidget *contentWidget() const;\n    void setLineWidth(qreal width);\n    void "
             "setVertical(bool vertical);\n    QSize sizeHint() const override;\n    void setText(const QString "
             "&text);\n    void setColor(const QColor &color);\n    void setVerticalHeight(int height);\n    void "
             "setContentSpacing(int spacing);\n    void setContentWidget(QWidget *widget);\n    void "
             "setTextColor(const QColor &color);\n    void setBorderStyle(const QString &style);\n    void "
             "setContentPosition(Qt::Alignment position);\n};"),
         [](QWidget *parent) -> QWidget * { return new EDivider(parent); }},
        {QString::fromUtf8("EWatermark"),
         QString::fromUtf8("other"),
         QString::fromUtf8("水印"),
         QString::fromUtf8("Watermark"),
         QString::fromUtf8("#include <EWatermark.h>\n\nauto *control = new EUI::EWatermark(parent);"),
         QString::fromUtf8(
             "class EWatermark : public QWidget\n{\n    Q_OBJECT\npublic:\n    ~EWatermark() override;\n    explicit "
             "EWatermark(QWidget *parent = nullptr);\n\n    QUrl image() const;\n    int zIndex() const;\n    QPointF "
             "gap() const;\n    QColor color() const;\n    qreal rotate() const;\n    qreal fontGap() const;\n    "
             "qreal opacity() const;\n    QPointF offset() const;\n    QSize tileSize() const;\n    QVariant content() "
             "const;\n    void setZIndex(int index);\n    QString textAlign() const;\n    void setFontGap(qreal "
             "gap);\n    void setRotate(qreal rotate);\n    QString textBaseline() const;\n    QWidget "
             "*contentWidget() const;\n    void setOpacity(qreal opacity);\n    void setGap(const QPointF &gap);\n    "
             "void setImage(const QUrl &image);\n    void setText(const QString &text);\n    void setColor(const "
             "QColor &color);\n    void setTileSize(const QSize &size);\n    void setOffset(const QPointF &offset);\n  "
             "  void setContentWidget(QWidget *widget);\n    void setTextAlign(const QString &align);\n    void "
             "setContent(const QVariant &content);\n    void setTextBaseline(const QString &baseline);\n};"),
         [](QWidget *parent) -> QWidget * { return new EWatermark(parent); }},
        {QString::fromUtf8("EShadow"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("阴影"),
         QString::fromUtf8("Shadow"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"EShadow\", "
                           "parent);\nEShadow::apply(button);\n"),
         QString::fromUtf8("class EShadow : public QObject\n{\n    Q_OBJECT\npublic:\n    ~EShadow() override;\n    "
                           "explicit EShadow(QObject *parent = nullptr);\n\n    QColor color() const;\n    qreal "
                           "radius() const;\n    int elevation() const;\n    QWidget *target() const;\n    void "
                           "attach(QWidget *target);\n    void setRadius(qreal radius);\n    void setElevation(int "
                           "elevation);\n    void setColor(const QColor &color);\n    static void apply(QWidget "
                           "*target, int radius = 20, const QColor &color = QColor(0, 0, 0, 65));\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("EShadow", parent);
             EShadow::apply(button);
             return button;
         }},
        {QString::fromUtf8("EAnimation"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("动画"),
         QString::fromUtf8("Animation"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"EAnimation\", "
                           "parent);\nQObject::connect(button, &QPushButton::clicked, button, [button] { "
                           "EAnimation::play(button, \"shake\");\n});\n"),
         QString::fromUtf8(
             "class EAnimation : public QObject\n{\n    Q_OBJECT\npublic:\n    explicit EAnimation(QObject *parent = "
             "nullptr);\n\n    static QStringList effects();\n    static void stop(QWidget *target);\n    static "
             "QAbstractAnimation *play(QWidget *target, const QString &effect, int duration = 300);\n    static "
             "QAbstractAnimation *play(QWidget *target, const QString &effect, const QVariantMap &options);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("EAnimation", parent);
             QObject::connect(button, &QPushButton::clicked, button, [button] { EAnimation::play(button, "shake"); });
             return button;
         }},
        {QString::fromUtf8("EAcrylic"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("亚克力"),
         QString::fromUtf8("Acrylic"),
         QString::fromUtf8("#include <EAcrylic.h>\n\nauto *control = new EUI::EAcrylic(parent);"),
         QString::fromUtf8(
             "class EAcrylic : public EContainer\n{\n    Q_OBJECT\npublic:\n    ~EAcrylic() override;\n    explicit "
             "EAcrylic(QWidget *parent = nullptr);\n\n    void refresh();\n    bool live() const;\n    bool ready() "
             "const;\n    qreal radius() const;\n    int blurRadius() const;\n    void setLive(bool live);\n    QColor "
             "tintColor() const;\n    qreal tintOpacity() const;\n    qreal noiseOpacity() const;\n    QWidget "
             "*sourceItem() const;\n    void setRadius(qreal radius);\n    void setBlurRadius(int radius);\n    QSize "
             "sizeHint() const override;\n    void setTint(const QColor &color);\n    void setTintOpacity(qreal "
             "opacity);\n    void setNoiseOpacity(qreal opacity);\n    void setSourceItem(QWidget *source);\n    void "
             "setTintColor(const QColor &color);\n\nsignals:\n    void changed();\n    void readyChanged();\n};"),
         [](QWidget *parent) -> QWidget * { return new EAcrylic(parent); }},
        {QString::fromUtf8("EClip"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("圆角裁剪"),
         QString::fromUtf8("Rounded clip"),
         QString::fromUtf8("#include <EClip.h>\n\nauto *control = new EUI::EClip(parent);"),
         QString::fromUtf8("class EClip : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit EClip(QWidget "
                           "*parent = nullptr);\n\n    qreal radius() const;\n    void setRadius(qreal radius);\n    "
                           "QSize sizeHint() const override;\n};"),
         [](QWidget *parent) -> QWidget * { return new EClip(parent); }},
        {QString::fromUtf8("EBorderBeam"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("边框流光"),
         QString::fromUtf8("Border beam"),
         QString::fromUtf8("#include <EBorderBeam.h>\n\nauto *control = new EUI::EBorderBeam(parent);"),
         QString::fromUtf8(
             "class EBorderBeam : public EContainer\n{\n    Q_OBJECT\npublic:\n    ~EBorderBeam() override;\n    "
             "explicit EBorderBeam(QWidget *parent = nullptr);\n\n    int count() const;\n    qreal phase() const;\n   "
             " qreal outset() const;\n    qreal radius() const;\n    bool running() const;\n    qreal beamSize() "
             "const;\n    QVariant color() const;\n    qreal duration() const;\n    qreal lineWidth() const;\n    void "
             "setCount(int count);\n    void setSize(qreal size);\n    bool reducedMotion() const;\n    void "
             "setPhase(qreal phase);\n    void setOutset(qreal outset);\n    void setRadius(qreal radius);\n    void "
             "setRunning(bool running);\n    void setLineWidth(qreal width);\n    void setDuration(qreal seconds);\n   "
             " QSize sizeHint() const override;\n    void setReducedMotion(bool reduced);\n    void setColor(const "
             "QVariant &color);\n};"),
         [](QWidget *parent) -> QWidget * { return new EBorderBeam(parent); }},
        {QString::fromUtf8("ERipple"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("涟漪"),
         QString::fromUtf8("Ripple"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\n\nauto *button = new EButton(\"ERipple\", "
                           "parent);\nauto *ripple = new ERipple(button);\nripple->attach(button);\n"),
         QString::fromUtf8(
             "class ERipple : public QObject\n{\n    Q_OBJECT\npublic:\n    ~ERipple() override;\n    explicit "
             "ERipple(QObject *parent = nullptr);\n\n    QColor color() const;\n    int duration() const;\n    bool "
             "enabled() const;\n    QWidget *target() const;\n    void attach(QWidget *target);\n    bool pulse(qreal "
             "x, qreal y);\n    void setEnabled(bool enabled);\n    void setDuration(int duration);\n    void "
             "setColor(const QColor &color);\n\nsignals:\n    void triggered(qreal x, qreal y);\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *button = new EButton("ERipple", parent);
             auto *ripple = new ERipple(button);
             ripple->attach(button);
             return button;
         }},
        {QString::fromUtf8("EParallaxView"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("视差滚动"),
         QString::fromUtf8("Parallax view"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EParallaxView(parent);\nif (auto *scroll = qobject_cast<EScrollbar *>(widget))\n    {\n        auto "
             "*content = new EContainer;\n        for (int i = 0; i < 20; ++i)\n            content->addWidget(new "
             "EText(QString(\"Row %1\").arg(i + 1), content));\n        scroll->setWidget(content);\n        "
             "scroll->setMaximumHeight(220);\n        if (auto *parallax = qobject_cast<EParallaxView *>(scroll))\n    "
             "        if (auto *layer = content->findChild<EText *>())\n                parallax->addLayer(layer, "
             ".5);\n        if (auto *infinite = qobject_cast<EInfiniteScroll *>(scroll))\n        {\n            "
             "QObject::connect(infinite,\n                             &EInfiniteScroll::loadMore,\n                   "
             "          content,\n                             [infinite, content]\n                             {\n   "
             "                              for (int i = 0; i < 10; ++i)\n                                     "
             "content->addWidget(new EText(\"Loaded row\", content));\n                                 "
             "infinite->setLoading(false);\n                             });\n        }\n    }"),
         QString::fromUtf8(
             "class EParallaxView : public EScrollbar\n{\n    Q_OBJECT\npublic:\n    ~EParallaxView() override;\n    "
             "explicit EParallaxView(QWidget *parent = nullptr);\n\n    qreal speed() const;\n    void setSpeed(qreal "
             "speed);\n    QSize sizeHint() const override;\n    QWidget *backgroundWidget() const;\n    void "
             "setBackgroundWidget(QWidget *widget);\n    "
             "void addLayer(QWidget *layer, double factor = .5);\n};"),
         [](QWidget *parent) -> QWidget * { return new EParallaxView(parent); }},
        {QString::fromUtf8("EAnimateOnScroll"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("滚动动画"),
         QString::fromUtf8("Animate on scroll"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\n\nauto *panel = new EContainer(parent);\nauto *scroll = new "
             "EScrollbar(panel);\nauto *content = new EText(\"Scroll to reveal this content\", "
             "panel);\ncontent->setMinimumHeight(420);\nscroll->setWidget(content);\npanel->addWidget(scroll);\nauto "
             "*service = new EAnimateOnScroll(panel);\nservice->attach(content, scroll, \"fadeIn\");\nreturn panel;"),
         QString::fromUtf8(
             "class EAnimateOnScroll : public QObject\n{\n    Q_OBJECT\npublic:\n    ~EAnimateOnScroll() override;\n   "
             " explicit EAnimateOnScroll(QObject *parent = nullptr);\n\n    bool once() const;\n    int duration() "
             "const;\n    bool enabled() const;\n    qreal distance() const;\n    bool inViewport() const;\n    void "
             "setOnce(bool once);\n    QWidget *target() const;\n    bool animate(bool inside);\n    QWidget "
             "*viewport() const;\n    QString enterEffect() const;\n    QString leaveEffect() const;\n    void "
             "setEnabled(bool enabled);\n    void setDuration(int duration);\n    void setTarget(QWidget *target);\n   "
             " void setDistance(qreal distance);\n    void setViewport(QWidget *viewport);\n    void "
             "setEnterEffect(const QString &effect);\n    void setLeaveEffect(const QString &effect);\n    void "
             "attach(QWidget *target, QScrollArea *area, const QString &effect = \"fadeIn\");\n\nsignals:\n    void "
             "exited();\n    void entered();\n};"),
         [](QWidget *parent) -> QWidget *
         {
             auto *panel   = new EContainer(parent);
             auto *scroll  = new EScrollbar(panel);
             auto *content = new EText("Scroll to reveal this content", panel);
             content->setMinimumHeight(420);
             scroll->setWidget(content);
             panel->addWidget(scroll);
             auto *service = new EAnimateOnScroll(panel);
             service->attach(content, scroll, "fadeIn");
             return panel;
         }},
        {QString::fromUtf8("EImageCropper"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("图片裁剪"),
         QString::fromUtf8("Image cropper"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EImageCropper(parent);)cpp"),
         QString::fromUtf8("class EImageCropper : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QImage image READ image WRITE setImage)\n"
             "    Q_PROPERTY(QRectF cropRect READ cropRect NOTIFY cropChanged)\n"
             "    Q_PROPERTY(qreal aspectRatio READ aspectRatio WRITE setAspectRatio)\n"
             "\n"
             "public:\n"
             "    explicit EImageCropper(QWidget *parent = nullptr);\n"
             "\n"
             "    void reset();\n"
             "    QImage image() const;\n"
             "    QImage cropped() const;\n"
             "    QRectF cropRect() const;\n"
             "    bool zoom(qreal factor);\n"
             "    bool rotate(int degrees);\n"
             "    QRect sourceRect() const;\n"
             "    qreal aspectRatio() const;\n"
             "    int rotationAngle() const;\n"
             "    bool load(const QString &path);\n"
             "    QSize sizeHint() const override;\n"
             "    void setAspectRatio(qreal ratio);\n"
             "    bool setCrop(const QRectF &area);\n"
             "    void setImage(const QImage &image);\n"
             "    bool exportImage(const QString &path) const;\n"
             "\n"
             "signals:\n"
             "    void cropChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EImageCropper(parent); }},
        {QString::fromUtf8("ELottie"),
         QString::fromUtf8("visual"),
         QString::fromUtf8("Lottie 动画"),
         QString::fromUtf8("Lottie animation"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ELottie(parent);)cpp"),
         QString::fromUtf8("class ELottie : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool ready READ ready)\n"
             "    Q_PROPERTY(bool playing READ playing)\n"
             "    Q_PROPERTY(int loops READ loops WRITE setLoops)\n"
             "    Q_PROPERTY(qreal speed READ speed WRITE setSpeed)\n"
             "    Q_PROPERTY(bool autoPlay READ autoPlay WRITE setAutoPlay)\n"
             "    Q_PROPERTY(qreal progress READ progress NOTIFY progressChanged)\n"
             "\n"
             "public:\n"
             "    explicit ELottie(QWidget *parent = nullptr);\n"
             "\n"
             "    bool play();\n"
             "    void stop();\n"
             "    void pause();\n"
             "    int loops() const;\n"
             "    bool ready() const;\n"
             "    qreal frame() const;\n"
             "    qreal speed() const;\n"
             "    bool playing() const;\n"
             "    bool autoPlay() const;\n"
             "    qreal duration() const;\n"
             "    qreal progress() const;\n"
             "    void setLoops(int loops);\n"
             "    bool seek(qreal progress);\n"
             "    void setSpeed(qreal speed);\n"
             "    QString errorString() const;\n"
             "    bool load(const QString &path);\n"
             "    void setAutoPlay(bool enabled);\n"
             "    QSize sizeHint() const override;\n"
             "    bool setAnimationData(const QByteArray &json);\n"
             "\n"
             "signals:\n"
             "    void finished();\n"
             "    void progressChanged();\n"
             "    void failed(const QString &error);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ELottie(parent); }},
        {QString::fromUtf8("ESpinBox"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("数值调节"),
         QString::fromUtf8("Spinbox"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ESpinBox(parent);\nif (auto *spin = qobject_cast<ESpinBox *>(widget))\n        spin->setValue(12.5);"),
         QString::fromUtf8(
             "class ESpinBox : public QDoubleSpinBox\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(int decIcon READ decIcon WRITE setDecIcon)\n"
             "    Q_PROPERTY(int incIcon READ incIcon WRITE setIncIcon)\n"
             "    Q_PROPERTY(int iconSize READ iconSize WRITE setIconSize)\n"
             "    Q_PROPERTY(bool editable READ editable WRITE setEditable)\n"
             "    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)\n"
             "    Q_PROPERTY(bool selectByMouse READ selectByMouse WRITE setSelectByMouse)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(int indicatorWidth READ indicatorWidth WRITE setIndicatorWidth)\n"
             "    Q_PROPERTY(int indicatorHeight READ indicatorHeight WRITE setIndicatorHeight)\n"
             "    Q_PROPERTY(QVariant numberValue READ numberValue WRITE setNumberValue NOTIFY numberValueChanged USER true)\n"
             "\n"
             "public:\n"
             "    explicit ESpinBox(QWidget *parent = nullptr);\n"
             "\n"
             "    void clear();\n"
             "    bool empty() const;\n"
             "    int decIcon() const;\n"
             "    int incIcon() const;\n"
             "    int iconSize() const;\n"
             "    bool controls() const;\n"
             "    bool editable() const;\n"
             "    bool isReadOnly() const;\n"
             "    double numberTo() const;\n"
             "    void setSize(ESize size);\n"
             "    double numberFrom() const;\n"
             "    void setDecIcon(int icon);\n"
             "    void setIncIcon(int icon);\n"
             "    int indicatorWidth() const;\n"
             "    bool selectByMouse() const;\n"
             "    bool validateEvent() const;\n"
             "    int indicatorHeight() const;\n"
             "    void setValue(double value);\n"
             "    QVariant numberValue() const;\n"
             "    QVariant valueOnClear() const;\n"
             "    void setControls(bool visible);\n"
             "    void setDecimals(int decimals);\n"
             "    void setIconSize(int iconSize);\n"
             "    void setEditable(bool editable);\n"
             "    void setMaximum(double maximum);\n"
             "    void setMinimum(double minimum);\n"
             "    void setNumberStep(double step);\n"
             "    void setReadOnly(bool readOnly);\n"
             "    void setStyleType(EStyle style);\n"
             "    QSize sizeHint() const override;\n"
             "    QString controlsPosition() const;\n"
             "    void setNumberTo(double maximum);\n"
             "    void setPrecision(int precision);\n"
             "    void setIndicatorWidth(int width);\n"
             "    void setStepStrictly(bool strict);\n"
             "    void setNumberFrom(double minimum);\n"
             "    void setAlign(const QString &align);\n"
             "    void setIndicatorHeight(int height);\n"
             "    void setSelectByMouse(bool enabled);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setPrefix(const QString &prefix);\n"
             "    void setPrefixWidget(QWidget *widget);\n"
             "    void setSuffix(const QString &suffix);\n"
             "    void setSuffixWidget(QWidget *widget);\n"
             "    bool commitInput(const QString &input);\n"
             "    void setTextColor(const QColor &color);\n"
             "    void setDisabledScientific(bool disabled);\n"
             "    void setNumberValue(const QVariant &value);\n"
             "    void setValueOnClear(const QVariant &value);\n"
             "    void setPlaceholderText(const QString &text);\n"
             "    void setRange(double minimum, double maximum);\n"
             "    void setControlsPosition(const QString &position);\n"
             "    void setValueOnClear(std::function<QVariant()> factory);\n"
             "    void setFormatter(std::function<QString(double)> formatter);\n"
             "    void setParser(std::function<QVariant(const QString &)> parser);\n"
             "    void setValidationState(int state, const QString &message = QString());\n"
             "\n"
             "signals:\n"
             "    void numberModified(double value);\n"
             "    void inputRejected(const QString &text);\n"
             "    void formattingFailed(const QString &message);\n"
             "    void numberValueChanged(const QVariant &value);\n"
             "    void businessValueModified(const QVariant &value);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ESpinBox(parent); }},
        {QString::fromUtf8("EFormItem"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("表单项"),
         QString::fromUtf8("Form item"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EFormItem(parent);\nif (auto *field = qobject_cast<EFormItem *>(widget))\n    {\n      "
                           "  field->setField(\"email\", chinese ? QStringLiteral(\"邮箱\") : QString(\"Email\"), new "
                           "EInput(field));\n        field->setRequired(true);\n    }"),
         QString::fromUtf8(
             "class EFormItem : public QWidget\n{\n    Q_OBJECT\n\npublic:\n    explicit EFormItem(QWidget *parent = "
             "nullptr);\n    ~EFormItem() override;\n\n    void reset();\n    bool validate();\n    void "
             "focusControl();\n    QString key() const;\n    void clearValidation();\n    QVariant value() const;\n    "
             "QString message() const;\n    bool validating() const;\n    void setSize(ESize size);\n    void "
             "captureInitialValue();\n    int validationState() const;\n    void setLabelWidth(int width);\n    void "
             "setRequired(bool required);\n    void setResettable(bool enabled);\n    void setShowMessage(bool "
             "enabled);\n    void setInlineMessage(bool enabled);\n    void setValidateEvent(bool enabled);\n    void "
             "setLabelWidget(QWidget *widget);\n    void setValue(const QVariant &value);\n    void setError(const "
             "QString &message);\n    void setHelpText(const QString &text);\n    void setMessageWidget(QWidget "
             "*widget);\n    void setShowSuccessState(bool enabled);\n    void setValidateOnChange(bool enabled);\n    "
             "void setInheritFormConfig(bool enabled);\n    void setRules(const QVariantList &rules);\n    void "
             "setHideRequiredAsterisk(bool hidden);\n    void setLabelSuffix(const QString &suffix);\n    void "
             "setInitialValue(const QVariant &value);\n    void setLabelPosition(const QString &position);\n    void "
             "setRequiredMessage(const QString &message);\n    void setValueProperty(const QByteArray &property);\n    "
             "void setValidationRules(const QList<EFormRule> &rules);\n    void setRequiredAsteriskPosition(const "
             "QString &position);\n    void setValidator(std::function<QString(const QVariant &)> validator);\n    "
             "void setField(const QString &key, const QString &label, QWidget *control);\n    bool "
             "validateAsync(std::function<void(bool, const QString &, bool)> callback, const QString &trigger = "
             "QString());\n\nsignals:\n    void validatingChanged(bool validating);\n    void valueChanged(const "
             "QVariant &value);\n    void validated(bool valid, const QString &message);\n};"),
         [](QWidget *parent) -> QWidget * { return new EFormItem(parent); }},
        {QString::fromUtf8("ERectangle"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("矩形"),
         QString::fromUtf8("Rectangle"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ERectangle(parent);\nif (auto *rectangle = qobject_cast<ERectangle *>(widget))\n       "
                           " rectangle->setColor(QColor(\"#91caff\"));"),
         QString::fromUtf8(
             "class ERectangle : public QFrame\n{\n    Q_OBJECT\n\npublic:\n    explicit ERectangle(QWidget *parent = "
             "nullptr);\n\n    void setRadius(int radius);\n    QSize sizeHint() const override;\n    void "
             "setBorderWidth(qreal width);\n    void setColor(const QColor &color);\n    void setBorderColor(const "
             "QColor &color);\n    void setGradient(const QColor &start, const QColor &end);\n};"),
         [](QWidget *parent) -> QWidget * { return new ERectangle(parent); }},
        {QString::fromUtf8("ETextArea"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("多行输入"),
         QString::fromUtf8("Text area"),
         QString::fromUtf8("#include <EUI.h>\n\nauto *control = new "
                           "EUI::ETextArea(parent);\ncontrol->setRows(3);\ncontrol->setShowWordLimit(true);\ncontrol->"
                           "setMaximumLength(200);"),
         QString::fromUtf8(
             "class ETextArea : public QTextEdit\n"
             "{\n"
             "    Q_OBJECT\n"
             "    Q_PROPERTY(int wordCount READ wordCount)\n"
             "    Q_PROPERTY(qreal lineHeight READ lineHeight)\n"
             "    Q_PROPERTY(int minimumRows READ minimumRows)\n"
             "    Q_PROPERTY(int rows READ rows WRITE setRows)\n"
             "    Q_PROPERTY(qreal maximumRows READ maximumRows)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(qreal automaticHeight READ automaticHeight)\n"
             "    Q_PROPERTY(bool hasValidationError READ hasValidationError)\n"
             "    Q_PROPERTY(QVariant autosize READ autosize WRITE setAutosize)\n"
             "    Q_PROPERTY(QString resize READ resizeMode WRITE setResizeMode)\n"
             "    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)\n"
             "    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)\n"
             "    Q_PROPERTY(QString resizeMode READ resizeMode WRITE setResizeMode)\n"
             "    Q_PROPERTY(int maximumLength READ maximumLength WRITE setMaximumLength)\n"
             "    Q_PROPERTY(bool showWordLimit READ showWordLimit WRITE setShowWordLimit)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(bool adaptiveHeight READ adaptiveHeight WRITE setAdaptiveHeight)\n"
             "    Q_PROPERTY(int validationState READ validationState WRITE setValidationState)\n"
             "    Q_PROPERTY(QString validationMessage READ validationMessage WRITE setValidationMessage)\n"
             "    Q_PROPERTY(QString text READ toPlainText WRITE setPlainText NOTIFY textChanged USER true)\n"
             "\n"
             "public:\n"
             "    explicit ETextArea(QWidget *parent = nullptr);\n"
             "\n"
             "    int rows() const;\n"
             "    int wordCount() const;\n"
             "    void setRows(int rows);\n"
             "    int minimumRows() const;\n"
             "    qreal lineHeight() const;\n"
             "    void setSize(ESize size);\n"
             "    EStyle styleType() const;\n"
             "    QColor textColor() const;\n"
             "    QVariant autosize() const;\n"
             "    ESize controlSize() const;\n"
             "    int maximumLength() const;\n"
             "    qreal maximumRows() const;\n"
             "    QString resizeMode() const;\n"
             "    bool showWordLimit() const;\n"
             "    bool validateEvent() const;\n"
             "    bool adaptiveHeight() const;\n"
             "    int validationState() const;\n"
             "    qreal automaticHeight() const;\n"
             "    void setAutosize(bool enabled);\n"
             "    bool hasValidationError() const;\n"
             "    void setStyleType(EStyle style);\n"
             "    QSize sizeHint() const override;\n"
             "    QString validationMessage() const;\n"
             "    void setMaximumLength(int maximum);\n"
             "    void setValidationState(int state);\n"
             "    void setShowWordLimit(bool visible);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setAdaptiveHeight(bool adaptive);\n"
             "    QSize minimumSizeHint() const override;\n"
             "    void setTextColor(const QColor &color);\n"
             "    void setAutosize(const QVariant &value);\n"
             "    void setResizeMode(const QString &mode);\n"
             "    void setValidationMessage(const QString &message);\n"
             "    void setAutosize(int minimumRows, int maximumRows);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ETextArea(parent); }},
        {QString::fromUtf8("EListItem"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("列表项"),
         QString::fromUtf8("List item"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EListItem(parent);\nif (auto *card = qobject_cast<ECard *>(widget))\n    {\n        "
                           "card->setTitle(chinese ? QStringLiteral(\"项目概览\") : QString(\"Project overview\"));\n  "
                           "      card->addWidget(new EText(chinese ? QStringLiteral(\"统一的组件、主题和交互。\")\n   "
                           "                                       : QString(\"Consistent components, themes, and "
                           "interactions.\"),\n                                  card));\n    }"),
         QString::fromUtf8(
             "class EListItem : public ECard\n{\n    Q_OBJECT\n    Q_PROPERTY(bool split READ split WRITE setSplit)\n  "
             "  Q_PROPERTY(QString extra READ extra WRITE setExtra)\n    Q_PROPERTY(QString title READ title WRITE "
             "setTitle)\n    Q_PROPERTY(int itemIndex READ itemIndex WRITE setItemIndex)\n    Q_PROPERTY(QVariant "
             "itemData READ itemData WRITE setItemData)\n    Q_PROPERTY(QString description READ description WRITE "
             "setDescription)\n\npublic:\n    explicit EListItem(QWidget *parent = nullptr);\n\n    bool split() "
             "const;\n    QString extra() const;\n    int itemIndex() const;\n    QString title() const;\n    QVariant "
             "itemData() const;\n    void setSplit(bool split);\n    QString description() const;\n    void "
             "setItemIndex(int index);\n    void addAction(QWidget *action);\n    QSize sizeHint() const override;\n   "
             " void setExtra(const QString &extra);\n    void setTitle(const QString &title);\n    void "
             "setItemData(const QVariant &data);\n    void setAvatarText(const QString &text);\n    void "
             "setAvatarSource(const QString &source);\n    void setDescription(const QString &description);\n    void "
             "setActionsFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory);\n};"),
         [](QWidget *parent) -> QWidget * { return new EListItem(parent); }},
        {QString::fromUtf8("ETextButton"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("文字按钮"),
         QString::fromUtf8("Text button"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = chinese ? "
             "QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new ETextButton(parent);\nif (auto "
             "*button = qobject_cast<QPushButton *>(widget))\n    {\n        if (button->text().isEmpty())\n           "
             " button->setText(save);\n    }\nif (auto *button = qobject_cast<EButton *>(widget))\n    {\n        if "
             "(!qobject_cast<ETextButton *>(button) && !qobject_cast<EFloatButton *>(button))\n            "
             "button->setStyleType(EStyle::Primary);\n    }"),
         QString::fromUtf8(
             "class ETextButton : public EButton\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(bool isOpenBackgroundColor READ isOpenBackgroundColor WRITE setOpenBackgroundColor NOTIFY\n"
             "                   openBackgroundColorChanged)\n"
             "\n"
             "public:\n"
             "    explicit ETextButton(QWidget *parent = nullptr);\n"
             "    explicit ETextButton(const QString &text, QWidget *parent = nullptr);\n"
             "\n"
             "    bool isOpenBackgroundColor() const;\n"
             "    void setOpenBackgroundColor(bool enabled);\n"
             "\n"
             "signals:\n"
             "    void openBackgroundColorChanged();\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ETextButton(parent); }},
        {QString::fromUtf8("EFlexItem"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("弹性布局项"),
         QString::fromUtf8("Flex item"),
         QString::fromUtf8("#include <EFlexItem.h>\n\nauto *control = new EUI::EFlexItem(parent);"),
         QString::fromUtf8(
             "class EFlexItem : public EContainer\n{\n    Q_OBJECT\npublic:\n    explicit EFlexItem(QWidget *parent = "
             "nullptr);\n\n    int order() const;\n    qreal grow() const;\n    qreal basis() const;\n    qreal "
             "shrink() const;\n    qreal maxSize() const;\n    qreal minSize() const;\n    void setGrow(qreal grow);\n "
             "   void setOrder(int order);\n    QString alignSelf() const;\n    void setBasis(qreal basis);\n    void "
             "setMaxSize(qreal size);\n    void setMinSize(qreal size);\n    void setShrink(qreal shrink);\n    void "
             "setAlignSelf(const QString &align);\n};"),
         [](QWidget *parent) -> QWidget * { return new EFlexItem(parent); }},
        {QString::fromUtf8("ERadioButton"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("单选按钮"),
         QString::fromUtf8("Radio button"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = "
                           "chinese ? QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new "
                           "ERadioButton(parent);\nif (auto *button = qobject_cast<QPushButton *>(widget))\n    {\n    "
                           "    if (button->text().isEmpty())\n            button->setText(save);\n    }"),
         QString::fromUtf8(
             "class ERadioButton : public ECheckBoxButton\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)\n"
             "    Q_PROPERTY(QVariant label READ label WRITE setLabel NOTIFY labelChanged)\n"
             "    Q_PROPERTY(QVariant effectiveValue READ value NOTIFY effectiveValueChanged)\n"
             "    Q_PROPERTY(QVariant value READ keyValue WRITE setValue NOTIFY valueChanged)\n"
             "    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)\n"
             "    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)\n"
             "    Q_PROPERTY(QVariant modelValue READ modelValue WRITE setModelValue NOTIFY modelValueChanged USER true)\n"
             "\n"
             "public:\n"
             "    explicit ERadioButton(QWidget *parent = nullptr);\n"
             "\n"
             "    void toggle();\n"
             "    QVariant label() const;\n"
             "    QVariant value() const;\n"
             "    bool isCheckable() const;\n"
             "    QVariant keyValue() const;\n"
             "    QVariant modelValue() const;\n"
             "    void setChecked(bool checked);\n"
             "    void setCheckable(bool checkable);\n"
             "    void setText(const QString &text);\n"
             "    void setLabel(const QVariant &label);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setModelValue(const QVariant &value);\n"
             "\n"
             "signals:\n"
             "    void textChanged();\n"
             "    void checkedChanged();\n"
             "    void checkableChanged();\n"
             "    void effectiveValueChanged();\n"
             "    void changed(const QVariant &value);\n"
             "    void labelChanged(const QVariant &value);\n"
             "    void valueChanged(const QVariant &value);\n"
             "    void modelValueChanged(const QVariant &value);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERadioButton(parent); }},
        {QString::fromUtf8("EThemeSwitch"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("主题切换"),
         QString::fromUtf8("Theme switch"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new EThemeSwitch(parent);\nif (auto *checkbox = qobject_cast<QCheckBox *>(widget))\n       "
                           " if (!qobject_cast<ESwitch *>(checkbox))\n            checkbox->setText(chinese ? "
                           "QStringLiteral(\"接收通知\") : QString(\"Receive notifications\"));"),
         QString::fromUtf8(
             "class EThemeSwitch : public ESwitch\n{\n    Q_OBJECT\n\npublic:\n    explicit EThemeSwitch(QWidget "
             "*parent = nullptr);\n\n    int transitionDuration() const;\n    QSize sizeHint() const override;\n    "
             "void setTransitionDuration(int duration);\n    void setDarkIconColor(const QColor &color);\n    void "
             "setDarkThumbColor(const QColor &color);\n    void setDarkTrackColor(const QColor &color);\n    void "
             "setLightIconColor(const QColor &color);\n    void setDarkBorderColor(const QColor &color);\n    void "
             "setLightThumbColor(const QColor &color);\n    void setLightTrackColor(const QColor &color);\n    void "
             "setLightBorderColor(const QColor &color);\n\nsignals:\n    void themeChangeRequested();\n};"),
         [](QWidget *parent) -> QWidget * { return new EThemeSwitch(parent); }},
        {QString::fromUtf8("ERotatingIcon"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("旋转图标"),
         QString::fromUtf8("Rotating icon"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "ERotatingIcon(parent);\nif (auto *label = qobject_cast<EText *>(widget))\n        if "
             "(label->text().isEmpty())\n            label->setText(chinese ? QStringLiteral(\"轻松构建桌面应用\")\n   "
             "                                : QString(\"Build desktop applications with ease\"));\nif (auto *icon = "
             "qobject_cast<EIcon *>(widget))\n        icon->setIconSource(int(EIcons::IconType::STAR));"),
         QString::fromUtf8("class ERotatingIcon : public EIcon\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "ERotatingIcon(QWidget *parent = nullptr);\n\n    int duration() const;\n    bool running() "
                           "const;\n    QPointF origin() const;\n    void setRunning(bool running);\n    void "
                           "setDuration(int duration);\n    void setOrigin(const QPointF &origin);\n};"),
         [](QWidget *parent) -> QWidget * { return new ERotatingIcon(parent); }},
        {QString::fromUtf8("ECopyableText"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("可复制文本"),
         QString::fromUtf8("Copyable text"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ECopyableText(parent);\nif (auto *text = qobject_cast<ECopyableText *>(widget))\n      "
                           "  text->setText(\"EUI-QtWidgets\");"),
         QString::fromUtf8(
             "class ECopyableText : public QTextEdit\n{\n    Q_OBJECT\n\npublic:\n    explicit ECopyableText(QWidget "
             "*parent = nullptr);\n\n    void copy();\n    QString text() const;\n    QSize sizeHint() const "
             "override;\n    void setText(const QString &text);\n    void setColor(const QColor &color);\n    QSize "
             "minimumSizeHint() const override;\n    bool hasHeightForWidth() const override;\n    int "
             "heightForWidth(int width) const override;\n\nsignals:\n    void copied(const QString &text);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECopyableText(parent); }},
        {QString::fromUtf8("ECheckBoxButton"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("多选按钮"),
         QString::fromUtf8("Checkbox button"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QString save = "
                           "chinese ? QStringLiteral(\"保存\") : QString(\"Save\");\n\nauto *widget = new "
                           "ECheckBoxButton(parent);\nif (auto *button = qobject_cast<QPushButton *>(widget))\n    {\n "
                           "       if (button->text().isEmpty())\n            button->setText(save);\n    }"),
         QString::fromUtf8(
             "class ECheckBoxButton : public EButton\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(QColor color READ color WRITE setColor)\n"
             "    Q_PROPERTY(int radius READ radius WRITE setRadius)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(bool tristate READ isTristate WRITE setTristate)\n"
             "    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)\n"
             "    Q_PROPERTY(QVariant trueValue READ trueValue WRITE setTrueValue)\n"
             "    Q_PROPERTY(int borderWidth READ borderWidth WRITE setBorderWidth)\n"
             "    Q_PROPERTY(int optSize READ indicatorSize WRITE setIndicatorSize)\n"
             "    Q_PROPERTY(QVariant falseValue READ falseValue WRITE setFalseValue)\n"
             "    Q_PROPERTY(int optRadius READ indicatorRadius WRITE setIndicatorRadius)\n"
             "    Q_PROPERTY(bool borderVisible READ borderVisible WRITE setBorderVisible)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)\n"
             "    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged USER true)\n"
             "    Q_PROPERTY(Qt::CheckState checkState READ checkState WRITE setCheckState NOTIFY checkStateNotify)\n"
             "\n"
             "public:\n"
             "    explicit ECheckBoxButton(QWidget *parent = nullptr);\n"
             "\n"
             "    void toggle();\n"
             "    int radius() const;\n"
             "    QVariant value() const;\n"
             "    int borderWidth() const;\n"
             "    bool isTristate() const;\n"
             "    int indicatorSize() const;\n"
             "    bool borderVisible() const;\n"
             "    void setRadius(int radius);\n"
             "    QVariant trueValue() const;\n"
             "    bool validateEvent() const;\n"
             "    QVariant falseValue() const;\n"
             "    int indicatorRadius() const;\n"
             "    void setChecked(bool checked);\n"
             "    void setBorderWidth(int width);\n"
             "    void setIndicatorSize(int size);\n"
             "    void setTristate(bool tristate);\n"
             "    QSize sizeHint() const override;\n"
             "    Qt::CheckState checkState() const;\n"
             "    void setBorderVisible(bool visible);\n"
             "    void setIndicatorRadius(int radius);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setValue(const QVariant &value);\n"
             "    void setCheckState(Qt::CheckState state);\n"
             "    void setTrueValue(const QVariant &value);\n"
             "    void setFalseValue(const QVariant &value);\n"
             "    void setNextCheckState(std::function<Qt::CheckState()> nextState);\n"
             "\n"
             "signals:\n"
             "    void canceled();\n"
             "    void checkedChanged();\n"
             "    void checkStateNotify();\n"
             "    void stateChanged(int state);\n"
             "    void valueChanged(const QVariant &value);\n"
             "    void nextCheckStateFailed(const QString &message);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ECheckBoxButton(parent); }},
        {QString::fromUtf8("ERadioGroup"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("单选框组"),
         QString::fromUtf8("Radio group"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "ERadioGroup(parent);\nif (auto *group = qobject_cast<ERadioGroup *>(widget))\n    {\n        "
             "group->setOptions(options);\n        group->setValue(options.first());\n    }"),
         QString::fromUtf8(
             "class ERadioGroup : public ESpace\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(QVariantList effectiveOptions READ model)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(QVariantMap props READ props WRITE setProps)\n"
             "    Q_PROPERTY(QVariantList options READ options WRITE setModel)\n"
             "    Q_PROPERTY(bool buttonStyle READ buttonStyle WRITE setButtonStyle)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(QVariant value READ selectedValue WRITE setSelectedValue NOTIFY valueChanged USER true)\n"
             "\n"
             "public:\n"
             "    using ESpace::setSize;\n"
             "\n"
             "    explicit ERadioGroup(QWidget *parent = nullptr);\n"
             "\n"
             "    QString value() const;\n"
             "    bool buttonStyle() const;\n"
             "    void setSize(ESize size);\n"
             "    ESize controlSize() const;\n"
             "    QVariantMap props() const;\n"
             "    QVariantList model() const;\n"
             "    bool validateEvent() const;\n"
             "    QVariantList options() const;\n"
             "    QVariant selectedValue() const;\n"
             "    QSize sizeHint() const override;\n"
             "    void setButtonStyle(bool buttons);\n"
             "    bool select(const QVariant &value);\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setValue(const QString &value);\n"
             "    void setProps(const QVariantMap &props);\n"
             "    void setModel(const QVariantList &options);\n"
             "    void setOptions(const QStringList &options);\n"
             "    void setSelectedValue(const QVariant &value);\n"
             "    QList<QAbstractButton *> optionButtons() const;\n"
             "    void setOptionFactory(std::function<QAbstractButton *(const QVariant &, QWidget *)> factory);\n"
             "\n"
             "signals:\n"
             "    void changed(const QVariant &value);\n"
             "    void valueChanged(const QVariant &value);\n"
             "    void selectionRejected(const QVariant &value);\n"
             "    void optionFactoryFailed(const QString &message);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ERadioGroup(parent); }},
        {QString::fromUtf8("ECircleProgress"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("环形进度"),
         QString::fromUtf8("Circle progress"),
         QString::fromUtf8("#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = "
                           "new ECircleProgress(parent);\nif (auto *progress = qobject_cast<ECircleProgress "
                           "*>(widget))\n        progress->setPercentage(65);"),
         QString::fromUtf8(
             "class ECircleProgress : public QWidget\n{\n    Q_OBJECT\n    Q_PROPERTY(qreal percentage READ percentage "
             "WRITE setPercentage)\n    Q_PROPERTY(qreal value READ value WRITE setValue NOTIFY "
             "valueChanged)\n\npublic:\n    explicit ECircleProgress(QWidget *parent = nullptr);\n\n    qreal value() "
             "const;\n    qreal percentage() const;\n    void setValue(qreal value);\n    QString displayText() "
             "const;\n    void setDuration(int duration);\n    void setShowText(bool visible);\n    void "
             "setStyleType(EStyle style);\n    QSize sizeHint() const override;\n    void setStrokeWidth(qreal "
             "width);\n    void setClockwise(bool clockwise);\n    void setDashboard(bool dashboard);\n    void "
             "setStartAngle(qreal degrees);\n    void setColor(const QColor &color);\n    void setTextWidget(QWidget "
             "*widget);\n    void setPercentage(qreal percentage);\n    void setShowBackground(bool visible);\n    "
             "void setStatus(const QString &status);\n    void setIndeterminate(bool indeterminate);\n    void "
             "setStrokeLinecap(const QString &cap);\n    void setColorStops(const QVariantList &stops);\n    void "
             "setFormat(std::function<QString(qreal)> format);\n    void setColorFunction(std::function<QColor(qreal)> "
             "color);\n\nsignals:\n    void valueChanged(qreal value);\n};"),
         [](QWidget *parent) -> QWidget * { return new ECircleProgress(parent); }},
        {QString::fromUtf8("ECheckBoxGroup"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("多选框组"),
         QString::fromUtf8("Checkbox group"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\nconst QStringList options =\n      "
             "  chinese ? QStringList{QStringLiteral(\"北京\"), QStringLiteral(\"上海\"), QStringLiteral(\"杭州\")}\n  "
             "              : QStringList{\"Beijing\", \"Shanghai\", \"Hangzhou\"};\n\nauto *widget = new "
             "ECheckBoxGroup(parent);\nif (auto *group = qobject_cast<ECheckBoxGroup *>(widget))\n        "
             "group->setOptions(options);"),
         QString::fromUtf8(
             "class ECheckBoxGroup : public ESpace\n{\n    Q_OBJECT\n"
             "    Q_PROPERTY(int max READ maximum WRITE setMaximum)\n"
             "    Q_PROPERTY(int min READ minimum WRITE setMinimum)\n"
             "    Q_PROPERTY(ESize size READ controlSize WRITE setSize)\n"
             "    Q_PROPERTY(QVariantMap props READ props WRITE setProps)\n"
             "    Q_PROPERTY(QVariantList options READ model WRITE setModel)\n"
             "    Q_PROPERTY(bool buttonStyle READ buttonStyle WRITE setButtonStyle)\n"
             "    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)\n"
             "    Q_PROPERTY(QVariantList value READ selectedValues WRITE setSelectedValues NOTIFY valueChanged USER true)\n"
             "\n"
             "public:\n"
             "    using ESpace::setSize;\n"
             "\n"
             "    explicit ECheckBoxGroup(QWidget *parent = nullptr);\n"
             "\n"
             "    int maximum() const;\n"
             "    int minimum() const;\n"
             "    bool buttonStyle() const;\n"
             "    void setSize(ESize size);\n"
             "    ESize controlSize() const;\n"
             "    QVariantMap props() const;\n"
             "    QVariantList model() const;\n"
             "    bool validateEvent() const;\n"
             "    QStringList values() const;\n"
             "    void setMaximum(int maximum);\n"
             "    void setMinimum(int minimum);\n"
             "    QSize sizeHint() const override;\n"
             "    void setButtonStyle(bool buttons);\n"
             "    QVariantList selectedValues() const;\n"
             "    void setValidateEvent(bool enabled);\n"
             "    void setProps(const QVariantMap &props);\n"
             "    void setValues(const QStringList &values);\n"
             "    void setModel(const QVariantList &options);\n"
             "    void setOptions(const QStringList &options);\n"
             "    QList<QAbstractButton *> optionButtons() const;\n"
             "    bool toggle(const QVariant &value, bool selected);\n"
             "    void setSelectedValues(const QVariantList &values);\n"
             "    void setOptionFactory(std::function<QAbstractButton *(const QVariant &, QWidget *)> factory);\n"
             "\n"
             "signals:\n"
             "    void changed(const QVariantList &values);\n"
             "    void valueChanged(const QVariantList &value);\n"
             "    void selectionRejected(const QVariant &value);\n"
             "    void optionFactoryFailed(const QString &message);\n"
             "\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ECheckBoxGroup(parent); }},
        {QString::fromUtf8("EAdvancedRectangle"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("高级矩形"),
         QString::fromUtf8("Advanced rectangle"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EAdvancedRectangle(parent);\nif (auto *rectangle = qobject_cast<ERectangle *>(widget))\n        "
             "rectangle->setColor(QColor(\"#91caff\"));\nif (auto *gradient = qobject_cast<EAdvancedRectangle "
             "*>(widget))\n        gradient->setGradient(QColor(\"#91caff\"), QColor(\"#722ed1\"));"),
         QString::fromUtf8("class EAdvancedRectangle : public ERectangle\n{\n    Q_OBJECT\n\npublic:\n    explicit "
                           "EAdvancedRectangle(QWidget *parent = nullptr);\n\n    using ERectangle::setRadius;\n    "
                           "void setBorderStyle(Qt::PenStyle style);\n    void setRadius(const QList<int> &radii);\n   "
                           " void setDashPattern(const QVector<qreal> &pattern);\n};"),
         [](QWidget *parent) -> QWidget * { return new EAdvancedRectangle(parent); }},
        {QString::fromUtf8("EFloatButtonGroup"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("悬浮按钮组"),
         QString::fromUtf8("Float button group"),
         QString::fromUtf8(
             "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\n\nauto *widget = new "
             "EFloatButtonGroup(parent);\nif (auto *group = qobject_cast<EFloatButtonGroup *>(widget))\n    {\n        "
             "group->addWidget(new EFloatButton(group));\n        group->addWidget(new EFloatButton(group));\n    }"),
         QString::fromUtf8("class EFloatButtonGroup : public ESpace\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool arc READ arc WRITE setArc)\n"
             "    Q_PROPERTY(int arcRadius READ arcRadius WRITE setArcRadius)\n"
             "    Q_PROPERTY(qreal spanAngle READ spanAngle WRITE setSpanAngle)\n"
             "    Q_PROPERTY(qreal startAngle READ startAngle WRITE setStartAngle)\n"
             "\n"
             "public:\n"
             "    ~EFloatButtonGroup() override;\n"
             "    explicit EFloatButtonGroup(QWidget *parent = nullptr);\n"
             "\n"
             "    bool arc() const;\n"
             "    bool isOpen() const;\n"
             "    void setGap(int gap);\n"
             "    int arcRadius() const;\n"
             "    QString shape() const;\n"
             "    void setOpen(bool open);\n"
             "    qreal spanAngle() const;\n"
             "    QString trigger() const;\n"
             "    qreal startAngle() const;\n"
             "    QString placement() const;\n"
             "    void setArc(bool enabled);\n"
             "    void setButtonSize(int size);\n"
             "    void setArcRadius(int radius);\n"
             "    void setIconSource(int source);\n"
             "    void setSpanAngle(qreal angle);\n"
             "    void setStartAngle(qreal angle);\n"
             "    QSize sizeHint() const override;\n"
             "    void setCloseIconSource(int source);\n"
             "    void setShape(const QString &shape);\n"
             "    void setTrigger(const QString &trigger);\n"
             "    void setPlacement(const QString &placement);\n"
             "    void addWidget(QWidget *widget, int stretch = 0);\n"
             "\n"
             "signals:\n"
             "    void changed(bool opened);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFloatButtonGroup(parent); }},
        {QString::fromUtf8("EDashboardLayout"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("仪表板布局"),
         QString::fromUtf8("Dashboard layout"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EDashboardLayout(parent);)cpp"),
         QString::fromUtf8("class EDashboardLayout : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int columns READ columns WRITE setColumns)\n"
             "    Q_PROPERTY(bool editable READ editable WRITE setEditable)\n"
             "    Q_PROPERTY(QVariantList panels READ panels NOTIFY layoutChanged)\n"
             "\n"
             "public:\n"
             "    explicit EDashboardLayout(QWidget *parent = nullptr);\n"
             "\n"
             "    int columns() const;\n"
             "    int rowCount() const;\n"
             "    bool editable() const;\n"
             "    QVariantList panels() const;\n"
             "    void setColumns(int columns);\n"
             "    QByteArray saveLayout() const;\n"
             "    void setRowHeight(int height);\n"
             "    void setEditable(bool enabled);\n"
             "    QSize sizeHint() const override;\n"
             "    bool restoreLayout(const QByteArray &json);\n"
             "    bool setPanels(const QVariantList &panels);\n"
             "    bool movePanel(const QVariant &id, int x, int y);\n"
             "    bool setContent(const QVariant &id, QWidget *widget);\n"
             "    bool resizePanel(const QVariant &id, int width, int height);\n"
             "\n"
             "signals:\n"
             "    void layoutChanged();\n"
             "    void conflict(const QVariant &id);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EDashboardLayout(parent); }},
        {QString::fromUtf8("EPivotPanel"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("透视表"),
         QString::fromUtf8("Pivot table"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EPivotPanel(parent);)cpp"),
         QString::fromUtf8("class EPivotPanel : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList rows READ rows WRITE setRows)\n"
             "    Q_PROPERTY(QString method READ method WRITE setMethod)\n"
             "    Q_PROPERTY(QStringList fields READ fields WRITE setFields)\n"
             "    Q_PROPERTY(QVariantMap result READ result NOTIFY configured)\n"
             "\n"
             "public:\n"
             "    explicit EPivotPanel(QWidget *parent = nullptr);\n"
             "\n"
             "    ETable *table() const;\n"
             "    QString method() const;\n"
             "    QVariantList rows() const;\n"
             "    QStringList fields() const;\n"
             "    QVariantMap result() const;\n"
             "    void setMethod(const QString &method);\n"
             "    void setRows(const QVariantList &rows);\n"
             "    void setFields(const QStringList &fields);\n"
             "    bool assign(const QString &role, const QString &field);\n"
             "    bool filter(const QString &field, const QVariant &value = QVariant());\n"
             "\n"
             "signals:\n"
             "    void configured();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EPivotPanel(parent); }},
        {QString::fromUtf8("EGantt"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("甘特图"),
         QString::fromUtf8("Gantt chart"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EGantt(parent);)cpp"),
         QString::fromUtf8("class EGantt : public QAbstractScrollArea\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int dayCount READ dayCount WRITE setDayCount)\n"
             "    Q_PROPERTY(int dayWidth READ dayWidth WRITE setDayWidth)\n"
             "    Q_PROPERTY(QVariantList tasks READ tasks WRITE setTasks)\n"
             "    Q_PROPERTY(bool editable READ editable WRITE setEditable)\n"
             "    Q_PROPERTY(int rowHeight READ rowHeight WRITE setRowHeight)\n"
             "    Q_PROPERTY(QDate startDate READ startDate WRITE setStartDate)\n"
             "\n"
             "public:\n"
             "    explicit EGantt(QWidget *parent = nullptr);\n"
             "\n"
             "    int dayCount() const;\n"
             "    int dayWidth() const;\n"
             "    bool editable() const;\n"
             "    int rowHeight() const;\n"
             "    QDate startDate() const;\n"
             "    QVariantList rows() const;\n"
             "    QVariantList tasks() const;\n"
             "    void setDayCount(int value);\n"
             "    void setDayWidth(int value);\n"
             "    void setEditable(bool value);\n"
             "    void setRowHeight(int value);\n"
             "    QSize sizeHint() const override;\n"
             "    bool toggle(const QVariant &id);\n"
             "    void setStartDate(const QDate &date);\n"
             "    void setTasks(const QVariantList &value);\n"
             "    bool schedule(const QVariant &id, int start, int duration);\n"
             "\n"
             "signals:\n"
             "    void scheduleRejected(const QVariant &id);\n"
             "    void taskChanged(const QVariantMap &task);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EGantt(parent); }},
        {QString::fromUtf8("EDiagram"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("流程图编辑器"),
         QString::fromUtf8("Diagram editor"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EDiagram(parent);)cpp"),
         QString::fromUtf8("class EDiagram : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QVariantList edges READ edges)\n"
             "    Q_PROPERTY(QVariantList nodes READ nodes)\n"
             "    Q_PROPERTY(bool editable READ editable WRITE setEditable)\n"
             "\n"
             "public:\n"
             "    explicit EDiagram(QWidget *parent = nullptr);\n"
             "\n"
             "    bool undo();\n"
             "    qreal zoom() const;\n"
             "    bool editable() const;\n"
             "    bool removeSelected();\n"
             "    QByteArray save() const;\n"
             "    void setZoom(qreal value);\n"
             "    QVariantList edges() const;\n"
             "    QVariantList nodes() const;\n"
             "    void setEditable(bool value);\n"
             "    QVariantList selection() const;\n"
             "    QSize sizeHint() const override;\n"
             "    bool selectRect(const QRectF &rect);\n"
             "    bool addNode(const QVariantMap &node);\n"
             "    void setEdges(const QVariantList &value);\n"
             "    void setNodes(const QVariantList &value);\n"
             "    QVariantMap nodeFor(const QVariant &id) const;\n"
             "    bool moveNode(const QVariant &id, qreal x, qreal y);\n"
             "    bool connectNodes(const QVariant &from, const QVariant &to);\n"
             "    bool commit(const QVariantList &nodes, const QVariantList &edges);\n"
             "\n"
             "signals:\n"
             "    void connected(const QVariant &from, const QVariant &to);\n"
             "    void edited(const QVariantList &nodes, const QVariantList &edges);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EDiagram(parent); }},
        {QString::fromUtf8("ESpreadsheet"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("电子表格"),
         QString::fromUtf8("Spreadsheet"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ESpreadsheet(parent);)cpp"),
         QString::fromUtf8("class ESpreadsheet : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int currentSheet READ currentSheet)\n"
             "    Q_PROPERTY(QString currentCell READ currentCell)\n"
             "    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)\n"
             "\n"
             "public:\n"
             "    explicit ESpreadsheet(QWidget *parent = nullptr);\n"
             "\n"
             "    bool readOnly() const;\n"
             "    int currentSheet() const;\n"
             "    QString currentCell() const;\n"
             "    QStringList sheetNames() const;\n"
             "    void setReadOnly(bool readOnly);\n"
             "    bool addSheet(const QString &name);\n"
             "    bool setDimensions(int rows, int columns);\n"
             "    static QString address(int row, int column);\n"
             "    bool select(int sheet, const QString &address);\n"
             "    QString rawValue(const QString &key, int sheet = -1) const;\n"
             "    QVariant cellValue(const QString &key, int sheet = -1) const;\n"
             "    bool setCell(const QString &key, const QVariant &value, int sheet = -1);\n"
             "\n"
             "signals:\n"
             "    void edited(int sheet, const QString &address, const QString &input);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ESpreadsheet(parent); }},
        {QString::fromUtf8("EMapView"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("地图视图"),
         QString::fromUtf8("Map view"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EMapView(parent);)cpp"),
         QString::fromUtf8("class EMapView : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(qreal zoom READ zoom)\n"
             "    Q_PROPERTY(qreal latitude READ latitude)\n"
             "    Q_PROPERTY(qreal longitude READ longitude)\n"
             "    Q_PROPERTY(QVariantList hiddenLayers READ hiddenLayers)\n"
             "    Q_PROPERTY(QVariantList layers READ layers WRITE setLayers)\n"
             "    Q_PROPERTY(QVariantList markers READ markers WRITE setMarkers)\n"
             "\n"
             "public:\n"
             "    explicit EMapView(QWidget *parent = nullptr);\n"
             "\n"
             "    qreal zoom() const;\n"
             "    qreal latitude() const;\n"
             "    qreal longitude() const;\n"
             "    QVariantList layers() const;\n"
             "    QVariantList markers() const;\n"
             "    QSize sizeHint() const override;\n"
             "    QVariantList hiddenLayers() const;\n"
             "    QVariantList visibleLayers() const;\n"
             "    QVariantList visibleMarkers() const;\n"
             "    void setLayers(const QVariantList &value);\n"
             "    QPointF fromScreen(qreal x, qreal y) const;\n"
             "    void setMarkers(const QVariantList &value);\n"
             "    QPointF project(qreal longitude, qreal latitude) const;\n"
             "    bool setLayerVisible(const QVariant &id, bool visible);\n"
             "    QPointF toScreen(qreal longitude, qreal latitude) const;\n"
             "    bool setView(qreal longitude, qreal latitude, qreal zoom);\n"
             "    bool validCoordinate(qreal longitude, qreal latitude) const;\n"
             "\n"
             "signals:\n"
             "    void markerClicked(const QVariantMap &marker);\n"
             "    void viewChanged(qreal longitude, qreal latitude, qreal zoom);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EMapView(parent); }},
        {QString::fromUtf8("EDocumentEditor"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("分页文档编辑器"),
         QString::fromUtf8("Document editor"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EDocumentEditor(parent);)cpp"),
         QString::fromUtf8("class EDocumentEditor : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool partialImport READ partialImport)\n"
             "    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)\n"
             "    Q_PROPERTY(QString html READ html WRITE setHtml NOTIFY documentChanged)\n"
             "    Q_PROPERTY(QString footer READ footer WRITE setFooter NOTIFY documentChanged)\n"
             "    Q_PROPERTY(QString header READ header WRITE setHeader NOTIFY documentChanged)\n"
             "\n"
             "public:\n"
             "    explicit EDocumentEditor(QWidget *parent = nullptr);\n"
             "\n"
             "    QString html() const;\n"
             "    QString footer() const;\n"
             "    QString header() const;\n"
             "    bool isReadOnly() const;\n"
             "    bool partialImport() const;\n"
             "    ETextEditor *editor() const;\n"
             "    EPrintPreview *preview() const;\n"
             "    bool openDocx(const QUrl &file);\n"
             "    void setReadOnly(bool readOnly);\n"
             "    void setHtml(const QString &html);\n"
             "    void setFooter(const QString &footer);\n"
             "    void setHeader(const QString &header);\n"
             "    bool saveDocx(const QUrl &file, bool overwrite = false);\n"
             "\n"
             "signals:\n"
             "    void documentChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EDocumentEditor(parent); }},
        {QString::fromUtf8("EDockManager"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("可停靠工作区"),
         QString::fromUtf8("Dock manager"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EDockManager(parent);)cpp"),
         QString::fromUtf8("class EDockManager : public QMainWindow\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "public:\n"
             "    explicit EDockManager(QWidget *parent = nullptr);\n"
             "\n"
             "    QByteArray saveLayout() const;\n"
             "    QDockWidget *panel(const QString &id) const;\n"
             "    bool restoreLayout(const QByteArray &layout);\n"
             "    bool dock(const QString &id, Qt::DockWidgetArea area);\n"
             "    bool merge(const QString &first, const QString &second);\n"
             "    bool floatPanel(const QString &id, const QPoint &position);\n"
             "    bool addPanel(const QString &id,\n"
             "                  const QString &title,\n"
             "                  QWidget *content,\n"
             "                  Qt::DockWidgetArea area = Qt::LeftDockWidgetArea);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EDockManager(parent); }},
        {QString::fromUtf8("EFileExplorer"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("嵌入式文件浏览器"),
         QString::fromUtf8("File explorer"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EFileExplorer(parent);)cpp"),
         QString::fromUtf8("class EFileExplorer : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString errorString READ errorString)\n"
             "    Q_PROPERTY(QUrl rootFolder READ rootFolder WRITE setRootFolder)\n"
             "    Q_PROPERTY(QString preview READ preview NOTIFY selectionChanged)\n"
             "    Q_PROPERTY(QUrl currentFolder READ currentFolder NOTIFY folderChanged)\n"
             "    Q_PROPERTY(QUrl selectedFile READ selectedFile NOTIFY selectionChanged)\n"
             "\n"
             "public:\n"
             "    explicit EFileExplorer(QWidget *parent = nullptr);\n"
             "\n"
             "    bool up();\n"
             "    bool refresh();\n"
             "    QString preview() const;\n"
             "    QUrl rootFolder() const;\n"
             "    QUrl selectedFile() const;\n"
             "    QUrl currentFolder() const;\n"
             "    bool open(const QUrl &url);\n"
             "    QString errorString() const;\n"
             "    QVariantList entries() const;\n"
             "    void setRootFolder(const QUrl &root);\n"
             "\n"
             "signals:\n"
             "    void folderChanged();\n"
             "    void selectionChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EFileExplorer(parent); }},
        {QString::fromUtf8("ECodeEditor"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("代码编辑器"),
         QString::fromUtf8("Code editor"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::ECodeEditor(parent);)cpp"),
         QString::fromUtf8("class ECodeEditor : public QPlainTextEdit\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool highlight READ highlight WRITE setHighlight)\n"
             "    Q_PROPERTY(int lineCount READ blockCount NOTIFY textChanged)\n"
             "    Q_PROPERTY(QString text READ toPlainText WRITE setPlainText NOTIFY textChanged)\n"
             "\n"
             "public:\n"
             "    explicit ECodeEditor(QWidget *parent = nullptr);\n"
             "\n"
             "    bool highlight() const;\n"
             "    void setHighlight(bool enabled);\n"
             "    bool goTo(int line, int column = 1);\n"
             "    QVariantMap diagnosticAt(int line) const;\n"
             "    void setDiagnostics(const QVariantList &items);\n"
             "    bool findNext(const QString &text, bool matchCase = false);\n"
             "    int replaceAll(const QString &text, const QString &replacement, bool matchCase = false);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new ECodeEditor(parent); }},
        {QString::fromUtf8("EDiffViewer"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("文本差异查看器"),
         QString::fromUtf8("Diff viewer"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EDiffViewer(parent);)cpp"),
         QString::fromUtf8("class EDiffViewer : public QTableWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int changeCount READ changeCount)\n"
             "    Q_PROPERTY(QString after READ after WRITE setAfter)\n"
             "    Q_PROPERTY(QString before READ before WRITE setBefore)\n"
             "    Q_PROPERTY(bool ignoreWhitespace READ ignoreWhitespace WRITE setIgnoreWhitespace)\n"
             "\n"
             "public:\n"
             "    explicit EDiffViewer(QWidget *parent = nullptr);\n"
             "\n"
             "    bool nextChange();\n"
             "    QString after() const;\n"
             "    bool previousChange();\n"
             "    QString before() const;\n"
             "    int changeCount() const;\n"
             "    int currentChange() const;\n"
             "    bool goToChange(int index);\n"
             "    bool ignoreWhitespace() const;\n"
             "    QString rowType(int row) const;\n"
             "    void setAfter(const QString &text);\n"
             "    void setBefore(const QString &text);\n"
             "    void setIgnoreWhitespace(bool enabled);\n"
             "    void compare(const QString &before, const QString &after);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EDiffViewer(parent); }},
        {QString::fromUtf8("EPdfViewer"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("PDF 阅读器"),
         QString::fromUtf8("PDF viewer"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EPdfViewer(parent);)cpp"),
         QString::fromUtf8("class EPdfViewer : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(int page READ page NOTIFY pageChanged)\n"
             "    Q_PROPERTY(bool supported READ supported CONSTANT)\n"
             "    Q_PROPERTY(qreal zoom READ zoom NOTIFY pageChanged)\n"
             "    Q_PROPERTY(int pageCount READ pageCount NOTIFY pageChanged)\n"
             "\n"
             "public:\n"
             "    explicit EPdfViewer(QWidget *parent = nullptr);\n"
             "\n"
             "    bool findNext();\n"
             "    int page() const;\n"
             "    qreal zoom() const;\n"
             "    int pageCount() const;\n"
             "    bool supported() const;\n"
             "    bool goToPage(int page);\n"
             "    bool setZoom(qreal zoom);\n"
             "    bool open(const QUrl &source);\n"
             "    QVariantList search(const QString &text);\n"
             "\n"
             "signals:\n"
             "    void pageChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EPdfViewer(parent); }},
        {QString::fromUtf8("EPrintPreview"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("打印预览"),
         QString::fromUtf8("Print preview"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EPrintPreview(parent);)cpp"),
         QString::fromUtf8("class EPrintPreview : public QWidget\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(QString html READ html WRITE setHtml)\n"
             "    Q_PROPERTY(int page READ page NOTIFY previewChanged)\n"
             "    Q_PROPERTY(QString footer READ footer WRITE setFooter)\n"
             "    Q_PROPERTY(QString header READ header WRITE setHeader)\n"
             "    Q_PROPERTY(qreal zoom READ zoom NOTIFY previewChanged)\n"
             "    Q_PROPERTY(int pageCount READ pageCount NOTIFY previewChanged)\n"
             "\n"
             "public:\n"
             "    explicit EPrintPreview(QWidget *parent = nullptr);\n"
             "\n"
             "    bool refresh();\n"
             "    int page() const;\n"
             "    qreal zoom() const;\n"
             "    QString html() const;\n"
             "    int pageCount() const;\n"
             "    QString footer() const;\n"
             "    QString header() const;\n"
             "    bool goToPage(int page);\n"
             "    QImage pageImage() const;\n"
             "    bool setZoom(qreal zoom);\n"
             "    void setHtml(const QString &html);\n"
             "    void setFooter(const QString &footer);\n"
             "    void setHeader(const QString &header);\n"
             "    bool exportPdf(const QUrl &output) const;\n"
             "    bool printTo(const QString &printer) const;\n"
             "\n"
             "signals:\n"
             "    void previewChanged();\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EPrintPreview(parent); }},
        {QString::fromUtf8("ESystemTrayIcon"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("系统托盘"),
         QString::fromUtf8("System tray icon"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *tray = new EUI::ESystemTrayIcon(parent);
tray->setIcon(parent->windowIcon());)cpp"),
         QString::fromUtf8("class ESystemTrayIcon : public QSystemTrayIcon\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "    Q_PROPERTY(bool available READ available CONSTANT)\n"
             "    Q_PROPERTY(QVariantList actions READ actions WRITE setActions)\n"
             "\n"
             "public:\n"
             "    ~ESystemTrayIcon() override;\n"
             "    explicit ESystemTrayIcon(QObject *parent = nullptr);\n"
             "\n"
             "    bool shown() const;\n"
             "    bool available() const;\n"
             "    bool invoke(int index);\n"
             "    QVariantList actions() const;\n"
             "    void setActions(const QVariantList &actions);\n"
             "    bool notify(const QString &title, const QString &message, int duration = 5000);\n"
             "\n"
             "signals:\n"
             "    void actionTriggered(const QVariant &id);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EText(QSystemTrayIcon::isSystemTrayAvailable() ? "✓" : "—", parent); }},
        {QString::fromUtf8("EMdiArea"),
         QString::fromUtf8("extensions"),
         QString::fromUtf8("多文档工作区"),
         QString::fromUtf8("Multiple document area"),
         QString::fromUtf8(R"cpp(#include <EUI.h>

auto *control = new EUI::EMdiArea(parent);)cpp"),
         QString::fromUtf8("class EMdiArea : public QMdiArea\n"
             "{\n"
             "    Q_OBJECT\n"
             "\n"
             "public:\n"
             "    explicit EMdiArea(QWidget *parent = nullptr);\n"
             "\n"
             "    QString activeId() const;\n"
             "    bool activate(const QString &id);\n"
             "    bool arrange(const QString &mode);\n"
             "    bool closeDocument(const QString &id);\n"
             "    QMdiSubWindow *document(const QString &id) const;\n"
             "    bool setDocumentGeometry(const QString &id, const QRect &rect);\n"
             "    bool add(const QString &id, const QString &title, QWidget *content);\n"
             "};"),
         [](QWidget *parent) -> QWidget * { return new EMdiArea(parent); }},
    };
    return entries;
}
