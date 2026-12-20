#include <QFile>
#include <QPainter>
#include <QJsonArray>
#include <QScrollBar>
#include <QJsonObject>
#include <QMouseEvent>
#include <QPainterPath>
#include <QResizeEvent>
#include <QJsonDocument>
#include <QRegularExpression>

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
    ApiTable(const QString &name, const QJsonArray &properties, bool chinese, QWidget *parent);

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
    void resizeEvent(QResizeEvent *event) override;

private:
    void arrange();

    ApiTable *m_table;
};

ApiTable::ApiTable(const QString &name, const QJsonArray &properties, bool chinese, QWidget *parent)
    : QWidget(parent)
{
    setObjectName("galleryApiTable");
    setMouseTracking(true);
    const QStringList titles{"ApiName", "ApiDescription", "ApiDefault"};
    for (const auto &title : titles)
    {
        auto *label = new EText(galleryText(title, chinese), this);
        auto font   = label->font();
        font.setPixelSize(14);
        font.setWeight(QFont::DemiBold);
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
        font.setWeight(QFont::DemiBold);
        row.name->setFont(font);
        row.type         = copyable(property.value("type").toString(), "galleryApiPropertyType", 13);
        const auto owner = property.value("owner").toString();
        row.owner        = new EText(QStringLiteral("· ") + owner, this);
        row.owner->setVisible(owner != name);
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
        static const QRegularExpression choices(QStringLiteral(R"(^[\w.:-]+(?:\n[\w.:-]+)+$)"));
        QString details = apiText(property.value("details"), chinese);
        if (property.value("type").toString() == "bool")
            details.clear();
        else if (choices.match(details).hasMatch())
            details.replace('\n', QStringLiteral("  ·  "));
        row.description = copyable(apiText(property.value("description"), chinese), "galleryApiDescription");
        row.details     = copyable(details, "galleryApiDetails", 13);
        row.details->setVisible(!details.isEmpty());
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
            row.details->setColor(apiColor("#3267e8", "#7da5ff"));
            row.defaultValue->setColor(row.defaultValue->property("apiReadOnly").toBool() ? muted : text);
            row.type->setColor(apiColor("#088f85", "#5dd8cb"));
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
    const bool compact     = width < 740;
    const int defaultWidth = qBound(202, qRound(width * .24), 300);
    const int nameWidth    = compact ? width - defaultWidth : qBound(194, qRound(width * .23), 280);
    const int bodyWidth    = (compact ? width : width - nameWidth - defaultWidth) - 32;
    const int bodyX        = compact ? 16 : nameWidth + 16;
    const int defaultX     = width - defaultWidth + 16;
    if (apply)
    {
        m_headers[0]->setGeometry(16, 0, nameWidth - 32, 44);
        m_headers[1]->setVisible(!compact);
        m_headers[1]->setGeometry(bodyX, 0, bodyWidth, 44);
        m_headers[2]->setGeometry(defaultX, 0, defaultWidth - 32, 44);
    }
    int y = 44;
    for (const auto &row : m_rows)
    {
        const int nameHeight        = row.name->heightForWidth(nameWidth - 32);
        const int defaultHeight     = row.defaultValue->heightForWidth(defaultWidth - 32);
        const int descriptionHeight = row.description->heightForWidth(bodyWidth);
        const int detailsHeight     = row.details->isHidden() ? 0 : row.details->heightForWidth(bodyWidth);
        int x                       = 16;
        int lineHeight              = 0;
        int lineY                   = nameHeight + 4;
        QWidget *const labels[]{row.type, row.owner, row.badge};
        for (auto *label : labels)
        {
            if (!label || label->isHidden())
                continue;
            const int span   = qMin(nameWidth - 32, label->sizeHint().width() + (label == row.badge ? 12 : 0));
            const int height = label == row.type ? row.type->heightForWidth(span) : 18;
            if (x + span > nameWidth - 16)
            {
                x = 16;
                lineY += lineHeight + 6;
                lineHeight = 0;
            }
            if (apply)
                label->setGeometry(x, y + 14 + lineY, span, height);
            x += span + 6;
            lineHeight = qMax(lineHeight, height);
        }
        const int topHeight  = qMax(lineY + lineHeight, defaultHeight);
        const int bodyHeight = descriptionHeight + (detailsHeight > 0 ? detailsHeight + 6 : 0);
        const int bodyY      = y + 14 + (compact ? topHeight + 10 : 0);
        const int height     = 28 + (compact ? topHeight + 10 + bodyHeight : qMax(topHeight, bodyHeight));
        if (apply)
        {
            row.name->setGeometry(16, y + 14, nameWidth - 32, nameHeight);
            row.description->setGeometry(bodyX, bodyY, bodyWidth, descriptionHeight);
            row.details->setGeometry(bodyX, bodyY + descriptionHeight + 6, bodyWidth, detailsHeight);
            row.defaultValue->setGeometry(defaultX, y + 14, defaultWidth - 32, defaultHeight);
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
    painter.fillRect(QRect(0, 0, width(), 44), apiColor("#f4f6fa", "#25282f"));
    if (m_hover >= 0)
    {
        const auto &row = m_rows[m_hover];
        painter.fillRect(
            QRect(0, row.name->property("apiRowTop").toInt(), width(), row.name->property("apiRowHeight").toInt()),
            apiColor("#f4f6fa", "#25282f"));
    }
    painter.setPen(apiColor("#e0e0e4", "#3a3a3d"));
    painter.drawLine(0, 43, width(), 43);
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
    const int width  = qMax(440, viewport()->width());
    const int height = m_table->heightForWidth(width);
    m_table->resize(width, height);
    setFixedHeight(height + 2 + (width > viewport()->width() ? horizontalScrollBar()->sizeHint().height() : 0));
}
void ApiViewport::resizeEvent(QResizeEvent *event)
{
    QScrollArea::resizeEvent(event);
    // Changing the frame height during viewport layout leaves the previous viewport height in effect.
    if (event->oldSize().width() != event->size().width())
        QMetaObject::invokeMethod(this, &ApiViewport::arrange, Qt::QueuedConnection);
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
    section->contentLayout()->setAlignment(Qt::AlignTop);
    section->contentLayout()->setContentsMargins(0, 0, 0, 0);
    auto *title = new ESpace(section);
    title->setSpacing(12);
    title->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    const auto label =
        [title](const QString &text, int pixels, QFont::Weight weight, const char *light, const char *dark)
    {
        auto *widget = new EText(text, title);
        auto font    = widget->font();
        font.setPixelSize(pixels);
        font.setWeight(weight);
        widget->setFont(font);
        const auto refresh = [widget, light, dark] { widget->setColor(apiColor(light, dark)); };
        QObject::connect(ETheme::instance(), &ETheme::changed, widget, refresh);
        refresh();
        return widget;
    };
    auto *name = label(galleryText("ApiAttributes", chinese), 22, QFont::DemiBold, "#202124", "#f3f3f3");
    name->setObjectName("galleryApiTitle");
    name->setFixedHeight(32);
    title->addWidget(name);
    auto *component = label(entry.name, 15, QFont::Medium, "#3267e8", "#7da5ff");
    component->setFixedHeight(32);
    title->addWidget(component);
    const auto properties = documentation.value(entry.name).toArray();
    auto *count =
        label(galleryText("ApiPropertyCount", chinese).arg(properties.size()), 13, QFont::Normal, "#686a70", "#aaaaaf");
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
    section->addWidget(title);
    section->addWidget(new ApiViewport(new ApiTable(entry.name, properties, chinese, section), section));
    auto *source = new ECodeView(section);
    source->setObjectName("galleryApi");
    source->setCode(entry.api);
    source->setMinimumHeight(180);
    source->hide();
    section->addWidget(source);
    QObject::connect(toggle, &QPushButton::clicked, source, [source] { source->setVisible(source->isHidden()); });
    return section;
}
