#include <QFile>
#include <QPainter>
#include <QJsonArray>
#include <QScrollBar>
#include <QJsonObject>
#include <QMouseEvent>
#include <QPainterPath>
#include <QResizeEvent>
#include <QJsonDocument>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

namespace
{
QColor apiColor(const char *light, const char *dark)
{
    return QColor(ETheme::instance()->dark() ? dark : light);
}

QString apiText(const QJsonValue &value, bool chinese)
{
    return value.isObject() ? value.toObject().value(chinese ? "zh" : "en").toString() : value.toString();
}

class ApiTable : public QWidget
{
public:
    ApiTable(const QJsonArray &properties, bool chinese, QWidget *parent);

    QSize sizeHint() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;

protected:
    void leaveEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    struct Row
    {
        EText *badge;
        EText *owner;
        ECopyableText *name;
        ECopyableText *type;
        ECopyableText *details;
        ECopyableText *description;
        ECopyableText *defaultValue;
    };

    int arrange(int width, bool apply) const;
    void updateHover(const QPoint &position);

    int m_hover = -1;
    QList<Row> m_rows;
    QList<EText *> m_headers;
};

class ApiViewport : public QScrollArea
{
public:
    explicit ApiViewport(ApiTable *table, QWidget *parent);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void arrange();

    ApiTable *m_table;
};

ApiTable::ApiTable(const QJsonArray &properties, bool chinese, QWidget *parent) : QWidget(parent)
{
    setObjectName("galleryApiTable");
    setMouseTracking(true);
    const QStringList titles{"ApiName", "ApiDescription", "ApiDetails", "ApiDefault"};
    for (const auto &title : titles)
    {
        auto *label = new EText(galleryText(title, chinese), this);
        auto font   = label->font();
        font.setPixelSize(14);
        font.setWeight(QFont::Medium);
        label->setFont(font);
        label->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        m_headers.append(label);
    }
    for (const auto &value : properties)
    {
        const auto property = value.toObject();
        const auto copyable = [this](const QString &text, const char *name, int pixels = 14)
        {
            auto *label = new ECopyableText(this);
            label->setObjectName(name);
            label->setText(text);
            label->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
            auto font = label->font();
            font.setPixelSize(pixels);
            label->setFont(font);
            return label;
        };
        Row row{};
        row.name  = copyable(property.value("name").toString(), "galleryApiPropertyName");
        auto font = row.name->font();
        font.setWeight(QFont::Medium);
        row.name->setFont(font);
        row.type  = copyable(property.value("type").toString(), "galleryApiPropertyType", 13);
        row.owner = new EText(property.value("owner").toString(), this);
        row.owner->setObjectName("galleryApiPropertyOwner");
        font.setPixelSize(13);
        font.setWeight(QFont::Normal);
        row.owner->setFont(font);
        if (property.value("readonly").toBool())
        {
            row.badge = new EText(galleryText("ApiReadOnly", chinese), this);
            row.badge->setObjectName("galleryApiReadOnly");
            row.badge->setAlignment(Qt::AlignCenter);
            font.setPixelSize(11);
            row.badge->setFont(font);
        }
        row.description = copyable(apiText(property.value("description"), chinese), "galleryApiDescription");
        row.details     = copyable(apiText(property.value("details"), chinese), "galleryApiDetails");
        row.details->setWordWrapMode(QTextOption::WordWrap);
        if (row.details->text().isEmpty())
            row.details->setText(QStringLiteral("—"));
        row.defaultValue = copyable(apiText(property.value("default"), chinese), "galleryApiDefaultValue");
        if (row.defaultValue->text().isEmpty())
            row.defaultValue->setText(QStringLiteral("—"));
        row.defaultValue->setProperty("apiReadOnly", property.value("readonly").toBool());
        m_rows.append(row);
    }
    const auto refresh = [this]
    {
        const auto text  = apiColor("#202124", "#f3f3f3");
        const auto muted = apiColor("#686a70", "#aaaaaf");
        for (auto *header : m_headers)
            header->setColor(text);
        for (const auto &row : m_rows)
        {
            row.name->setColor(text);
            row.description->setColor(text);
            row.details->setColor(row.details->text() == QStringLiteral("—") ? muted : text);
            row.defaultValue->setColor(row.defaultValue->property("apiReadOnly").toBool() ? muted : text);
            row.type->setColor(muted);
            row.owner->setColor(muted);
            for (auto *label : {row.name, row.type, row.details, row.description, row.defaultValue})
                label->setStyleSheet(label->styleSheet() +
                                     QString("selection-color:%1;selection-background-color:%2;")
                                         .arg(text.name(), apiColor("#e7eeff", "#2b3650").name()));
            if (row.badge)
            {
                row.badge->setColor(muted);
                row.badge->setStyleSheet(
                    QString("border:1px solid %1;border-radius:4px;").arg(apiColor("#e0e0e4", "#3a3a3d").name()));
            }
        }
        update();
    };
    connect(ETheme::instance(), &ETheme::changed, this, refresh);
    for (auto *widget : findChildren<QWidget *>())
    {
        widget->setMouseTracking(true);
        widget->installEventFilter(this);
    }
    refresh();
}
QSize ApiTable::sizeHint() const
{
    return QSize(960, heightForWidth(960));
}
bool ApiTable::hasHeightForWidth() const
{
    return true;
}
int ApiTable::heightForWidth(int width) const
{
    return arrange(width, false);
}
int ApiTable::arrange(int width, bool apply) const
{
    const QList<int> widths{220, qMax(240, width - 720), 260, 240};
    int y = 48;
    int x = 16;
    for (int column = 0; column < m_headers.size(); ++column)
    {
        if (apply)
            m_headers[column]->setGeometry(x, 0, widths[column] - 32, 48);
        x += widths[column];
    }
    for (const auto &row : m_rows)
    {
        const int nameHeight        = row.name->heightForWidth(widths[0] - 32);
        const int typeHeight        = qMax(18, row.type->heightForWidth(row.type->sizeHint().width()));
        const int descriptionHeight = row.description->heightForWidth(widths[1] - 32);
        const int detailsHeight     = row.details->heightForWidth(widths[2] - 32);
        const int defaultHeight     = row.defaultValue->heightForWidth(widths[3] - 32);
        int nameColumnHeight        = nameHeight + 6 + typeHeight;
        const int typeWidth         = row.type->sizeHint().width();
        const int ownerWidth        = row.owner->sizeHint().width();
        const int badgeWidth        = row.badge ? row.badge->sizeHint().width() + 12 : 0;
        const bool ownerWrap        = typeWidth + 6 + ownerWidth > widths[0] - 32;
        const bool badgeWrap        = row.badge && typeWidth + 6 + ownerWidth + 6 + badgeWidth > widths[0] - 32;
        if (ownerWrap || badgeWrap)
            nameColumnHeight += 24;
        const int height =
            qMax(76, qMax(qMax(nameColumnHeight, descriptionHeight), qMax(detailsHeight, defaultHeight)) + 32);
        if (apply)
        {
            row.name->setGeometry(16, y + 16, widths[0] - 32, nameHeight);
            row.type->setGeometry(16, y + 16 + nameHeight + 6, typeWidth, typeHeight);
            row.owner->setGeometry(ownerWrap ? 16 : 16 + typeWidth + 6,
                                   y + 16 + nameHeight + 6 + (ownerWrap ? typeHeight + 6 : 0),
                                   ownerWidth,
                                   18);
            if (row.badge)
                row.badge->setGeometry(badgeWrap ? 16 : 16 + typeWidth + 6 + ownerWidth + 6,
                                       y + 16 + nameHeight + 6 + (badgeWrap ? typeHeight + 6 : 0),
                                       badgeWidth,
                                       18);
            row.description->setGeometry(widths[0] + 16, y + 16, widths[1] - 32, descriptionHeight);
            row.details->setGeometry(widths[0] + widths[1] + 16, y + 16, widths[2] - 32, detailsHeight);
            row.defaultValue->setGeometry(width - widths[3] + 16, y + 16, widths[3] - 32, defaultHeight);
            row.name->setProperty("apiRowTop", y);
            row.name->setProperty("apiRowHeight", height);
        }
        y += height;
    }
    return y;
}
void ApiTable::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    arrange(width(), true);
}
void ApiTable::mouseMoveEvent(QMouseEvent *event)
{
    updateHover(event->pos());
}
bool ApiTable::eventFilter(QObject *watched, QEvent *event)
{
    auto *widget = qobject_cast<QWidget *>(watched);
    if (widget && event->type() == QEvent::MouseMove)
        updateHover(widget->mapTo(this, static_cast<QMouseEvent *>(event)->pos()));
    return false;
}
void ApiTable::updateHover(const QPoint &position)
{
    int hovered = -1;
    for (int index = 0; index < m_rows.size(); ++index)
    {
        const int y      = m_rows[index].name->property("apiRowTop").toInt();
        const int height = m_rows[index].name->property("apiRowHeight").toInt();
        if (position.y() >= y && position.y() < y + height)
            hovered = index;
    }
    if (m_hover != hovered)
    {
        m_hover = hovered;
        update();
    }
}
void ApiTable::leaveEvent(QEvent *event)
{
    m_hover = -1;
    update();
    QWidget::leaveEvent(event);
}
void ApiTable::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPainterPath clip;
    clip.addRoundedRect(QRectF(rect()), 11, 11);
    painter.setClipPath(clip);
    painter.fillRect(rect(), apiColor("#ffffff", "#2b2b2b"));
    painter.fillRect(QRect(0, 0, width(), 48), apiColor("#f4f6fa", "#25282f"));
    if (m_hover >= 0)
    {
        const auto &row = m_rows[m_hover];
        painter.fillRect(
            QRect(0, row.name->property("apiRowTop").toInt(), width(), row.name->property("apiRowHeight").toInt()),
            apiColor("#f4f6fa", "#25282f"));
    }
    painter.setPen(apiColor("#e0e0e4", "#3a3a3d"));
    painter.drawLine(0, 47, width(), 47);
    for (int index = 0; index + 1 < m_rows.size(); ++index)
    {
        const int bottom = m_rows[index].name->property("apiRowTop").toInt() +
                           m_rows[index].name->property("apiRowHeight").toInt() - 1;
        painter.drawLine(16, bottom, width() - 17, bottom);
    }
}
ApiViewport::ApiViewport(ApiTable *table, QWidget *parent) : QScrollArea(parent), m_table(table)
{
    setObjectName("galleryApiTableFrame");
    setFrameShape(QFrame::NoFrame);
    setViewportMargins(0, 0, 0, 0);
    setWidgetResizable(false);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    viewport()->setAutoFillBackground(false);
    viewport()->setStyleSheet("background:transparent;");
    viewport()->installEventFilter(this);
    setWidget(table);
    const auto refresh = [this]
    {
        setStyleSheet(
            QString("QScrollArea#galleryApiTableFrame {background:%1;border:1px solid %2;border-radius:12px;}")
                .arg(apiColor("#ffffff", "#2b2b2b").name(), apiColor("#e0e0e4", "#3a3a3d").name()));
        update();
    };
    connect(ETheme::instance(), &ETheme::changed, this, refresh);
    refresh();
    arrange();
}
void ApiViewport::arrange()
{
    const int width  = qMax(960, viewport()->width());
    const int height = m_table->heightForWidth(width);
    m_table->resize(width, height);
    setFixedHeight(height + 2 + (width > viewport()->width() ? horizontalScrollBar()->sizeHint().height() : 0));
}
bool ApiViewport::eventFilter(QObject *, QEvent *event)
{
    if (event->type() == QEvent::Resize)
        arrange();
    return false;
}
}

QWidget *createExampleApi(const ExampleEntry &entry, bool chinese, QWidget *parent)
{
    static const auto documentation = []
    {
        QFile file(QStringLiteral(":/example/api.json"));
        return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object() : QJsonObject();
    }();
    auto *section = new EContainer(parent);
    section->setObjectName("galleryApiDocumentation");
    section->setSpacing(16);
    section->contentLayout()->setContentsMargins(0, 0, 0, 0);
    auto *heading = new EContainer(section);
    heading->setSpacing(8);
    heading->contentLayout()->setContentsMargins(0, 0, 0, 0);
    auto *title = new ESpace(heading);
    title->setSpacing(12);
    const auto label = [](const QString &text, QWidget *parent, int pixels, bool muted, QFont::Weight weight)
    {
        auto *widget = new EText(text, parent);
        auto font    = widget->font();
        font.setPixelSize(pixels);
        font.setWeight(weight);
        widget->setFont(font);
        const auto refresh = [widget, muted]
        { widget->setColor(muted ? apiColor("#686a70", "#aaaaaf") : apiColor("#202124", "#f3f3f3")); };
        QObject::connect(ETheme::instance(), &ETheme::changed, widget, refresh);
        refresh();
        return widget;
    };
    auto *name = label(galleryText("ApiAttributes", chinese), title, 22, false, QFont::DemiBold);
    name->setObjectName("galleryApiTitle");
    name->setFixedHeight(32);
    title->addWidget(name);
    auto *component = label(entry.name, title, 14, true, QFont::Normal);
    component->setFixedHeight(32);
    title->addWidget(component);
    const auto properties = documentation.value(entry.name).toArray();
    auto *count =
        label(galleryText("ApiPropertyCount", chinese).arg(properties.size()), title, 14, true, QFont::Normal);
    count->setFixedHeight(32);
    title->addWidget(count);
    title->contentLayout()->addStretch();
    auto *toggle = new ETextButton(chinese ? QStringLiteral("C++ 接口") : QStringLiteral("C++ API"), title);
    toggle->setObjectName("galleryApiToggle");
    toggle->setLeftIcon(true);
    toggle->setIconSource(int(EIcons::IconType::CODE));
    auto toggleFont = toggle->font();
    toggleFont.setPixelSize(13);
    toggleFont.setBold(false);
    toggle->setFont(toggleFont);
    title->addWidget(toggle);
    heading->addWidget(title);
    auto *note = label(galleryText("ApiPropertiesNote", chinese), heading, 14, true, QFont::Normal);
    note->setWordWrap(true);
    note->setLineHeight(1.45);
    heading->addWidget(note);
    section->addWidget(heading);
    section->addWidget(new ApiViewport(new ApiTable(properties, chinese, section), section));
    auto *source = new ECodeView(section);
    source->setObjectName("galleryApi");
    source->setCode(entry.api);
    source->setMinimumHeight(180);
    source->hide();
    section->addWidget(source);
    QObject::connect(toggle, &QPushButton::clicked, source, [source] { source->setVisible(source->isHidden()); });
    return section;
}
