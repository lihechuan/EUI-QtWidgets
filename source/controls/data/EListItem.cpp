#include <QEvent>
#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QJsonValue>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EListItem::EListItem(QWidget *parent)
    : ECard(parent), m_actions(new ESpace(this)), m_avatar(new EAvatar(this)), m_extraText(new EText(this)),
      m_titleText(new EText(this)), m_description(new EText(this))
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    contentLayout()->setEnabled(false);
    contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    setMinimumSize(0, 0);
    m_actions->setSize(12);
    m_actions->installEventFilter(this);
    m_avatar->setAvatarSize(36);
    m_avatar->hide();
    m_titleText->setWordWrap(true);
    m_description->setWordWrap(true);
    auto titleFont = m_titleText->font();
    titleFont.setBold(true);
    m_titleText->setFont(titleFont);
    m_titleText->hide();
    m_description->hide();
    m_extraText->hide();
    m_actions->hide();
    connect(ETheme::instance(), &ETheme::changed, this, &EListItem::refreshStyle);
    m_separator = new QWidget(this);
    m_separator->setAutoFillBackground(true);
    m_separator->setAttribute(Qt::WA_TransparentForMouseEvents);
    refreshStyle();
}
bool EListItem::split() const
{
    return m_split;
}
int EListItem::itemIndex() const
{
    return m_index;
}
QString EListItem::title() const
{
    return m_titleText->text();
}
QString EListItem::extra() const
{
    return m_extraText->text();
}
QString EListItem::description() const
{
    return m_description->text();
}
QVariant EListItem::itemData() const
{
    return m_data;
}
QSize EListItem::sizeHint() const
{
    return QSize(320, qMax(48, rowHeight(testAttribute(Qt::WA_Resized) ? width() : 320) + 24));
}
int EListItem::textWidth(int width) const
{
    return qMax(0,
                width - 24 - (m_avatar->isHidden() ? 0 : 48) -
                    (extra().isEmpty() ? 0 : m_extraText->sizeHint().width() + 12) -
                    (m_actions->sizeHint().width() > 0 ? m_actions->sizeHint().width() + 12 : 0) -
                    (m_actionContent ? actionSize().width() + 12 : 0));
}
QSize EListItem::actionSize() const
{
    if (!m_actionContent)
        return QSize(0, 0);
    auto hint = m_actionContent->sizeHint();
    if (hint.width() < 0)
        hint.setWidth(m_actionContent->testAttribute(Qt::WA_Resized) ? m_actionContent->width() : 0);
    if (hint.height() < 0)
        hint.setHeight(m_actionContent->testAttribute(Qt::WA_Resized) ? m_actionContent->height() : 0);
    return hint.expandedTo(m_actionContent->minimumSize()).boundedTo(m_actionContent->maximumSize());
}
int EListItem::rowHeight(int width) const
{
    const int available   = textWidth(width);
    const int titleHeight = title().isEmpty() || available <= 0 ? 0 : m_titleText->heightForWidth(available);
    const int descriptionHeight =
        description().isEmpty() || available <= 0 ? 0 : m_description->heightForWidth(available);
    return qMax(titleHeight + descriptionHeight + (titleHeight && descriptionHeight ? 4 : 0),
                qMax(m_avatar->isHidden() ? 0 : 36,
                     qMax(extra().isEmpty() ? 0 : m_extraText->sizeHint().height(),
                          qMax(m_actions->sizeHint().height(), actionSize().height()))));
}
void EListItem::refreshStyle()
{
    auto palette = m_separator->palette();
    palette.setColor(QPalette::Window, ETheme::instance()->border());
    m_separator->setPalette(palette);
    m_description->setColor(EControlStyle::tokens().textSecondary);
    refreshLayout();
}
void EListItem::refreshLayout()
{
    if (m_positioning)
        return;
    QPointer<EListItem> guard(this);
    m_positioning           = true;
    const int available     = textWidth(width());
    const int contentHeight = qMax(0, height() - 24);
    const int titleHeight   = title().isEmpty() || available <= 0 ? 0 : m_titleText->heightForWidth(available);
    const int descriptionHeight =
        description().isEmpty() || available <= 0 ? 0 : m_description->heightForWidth(available);
    int x            = 12;
    const auto place = [&](QWidget *widget, int left, int top, int width, int height)
    {
        widget->setGeometry(left, top, qMax(0, width), qMax(0, height));
        return !guard.isNull();
    };
    if (!m_avatar->isHidden())
    {
        if (!place(m_avatar, x, 12 + qRound(contentHeight / 2.) - 18, 36, 36))
            return;
        x += 36;
    }
    const bool column = titleHeight > 0 || descriptionHeight > 0;
    bool preceding    = !m_avatar->isHidden();
    if (column && preceding)
        x += 12;
    m_titleText->setVisible(!title().isEmpty());
    if (!guard)
        return;
    m_description->setVisible(!description().isEmpty());
    if (!guard)
        return;
    if (!place(m_titleText, x, 12, available, titleHeight))
        return;
    if (!place(m_description,
               x,
               12 + titleHeight + (titleHeight && descriptionHeight ? 4 : 0),
               available,
               descriptionHeight))
        return;
    if (column)
    {
        x += available;
        preceding = true;
    }
    const auto extraSize = m_extraText->sizeHint();
    if (!extra().isEmpty())
    {
        if (preceding)
            x += 12;
        preceding = true;
        if (!place(m_extraText,
                   x,
                   12 + qRound(contentHeight / 2.) - qRound(extraSize.height() / 2.),
                   extraSize.width(),
                   extraSize.height()))
            return;
        x += extraSize.width();
    }
    const auto actions = m_actions->sizeHint();
    if (actions.width() > 0 && actions.height() > 0)
    {
        if (preceding)
            x += 12;
        preceding = true;
        if (!place(m_actions,
                   x,
                   12 + qRound(contentHeight / 2.) - qRound(actions.height() / 2.),
                   actions.width(),
                   actions.height()))
            return;
        x += actions.width();
    }
    if (m_actionContent)
    {
        const auto size = actionSize();
        if (preceding)
            x += 12;
        if (!place(m_actionContent,
                   x,
                   12 + qRound(contentHeight / 2.) - qRound(size.height() / 2.),
                   size.width(),
                   size.height()))
            return;
    }
    if (!place(m_separator, 0, height() - 1, width(), 1))
        return;
    m_separator->setVisible(m_split);
    m_separator->raise();
    m_positioning = false;
    updateGeometry();
    update();
    for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
        host->update();
}
bool EListItem::event(QEvent *event)
{
    QPointer<EListItem> guard(this);
    const auto type   = event->type();
    const bool result = EContainer::event(event);
    if (guard &&
        (type == QEvent::Resize || type == QEvent::Show || type == QEvent::LayoutRequest || type == QEvent::FontChange))
        refreshLayout();
    return result;
}
bool EListItem::eventFilter(QObject *, QEvent *event)
{
    QPointer<EListItem> guard(this);
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
        refreshLayout();
    return !guard;
}
void EListItem::setSplit(bool split)
{
    m_split = split;
    refreshLayout();
}
void EListItem::setTitle(const QString &title)
{
    m_titleBound = false;
    m_titleText->setText(title);
    m_titleText->setVisible(!title.isEmpty());
    refreshLayout();
}
void EListItem::setExtra(const QString &extra)
{
    m_extraText->setText(extra);
    m_extraText->setVisible(!extra.isEmpty());
    refreshLayout();
}
void EListItem::setDescription(const QString &description)
{
    m_descriptionBound = false;
    m_description->setText(description);
    m_description->setVisible(!description.isEmpty());
    refreshLayout();
}
void EListItem::setAvatarText(const QString &text)
{
    QPointer<EListItem> guard(this);
    m_avatarText = text;
    m_avatar->setText(text);
    if (!guard)
        return;
    m_avatar->setVisible(!text.isEmpty() || !m_avatarSource.isEmpty());
    refreshLayout();
}
void EListItem::setAvatarSource(const QString &source)
{
    QPointer<EListItem> guard(this);
    m_avatarBound  = false;
    m_avatarSource = source;
    m_avatar->setSource(source);
    if (!guard)
        return;
    m_avatar->setVisible(!source.isEmpty() || !m_avatarText.isEmpty());
    refreshLayout();
}
void EListItem::setItemIndex(int index)
{
    m_index = index;
    refreshActionContext();
}
void EListItem::setItemData(const QVariant &data)
{
    QPointer<EListItem> guard(this);
    m_data          = data;
    const auto text = [](const QVariant &value)
    {
        return value.userType() == QMetaType::QString ? value.toString()
               : value.isNull()                       ? QString("null")
                                                      : value.toString();
    };
    const auto truthy = [](const QVariant &value)
    {
        const auto json = QJsonValue::fromVariant(value);
        return json.isString()   ? !json.toString().isEmpty()
               : json.isBool()   ? json.toBool()
               : json.isDouble() ? json.toDouble() != 0
                                 : json.isArray() || json.isObject();
    };
    const bool object = data.userType() == QMetaType::QVariantMap;
    const auto item   = data.toMap();
    if (m_titleBound)
    {
        const auto value = object ? item.value("title", item.value("label", QString())) : data;
        const auto title = object ? text(value) : data.isNull() ? QString() : text(data);
        m_titleText->setText(title);
        m_titleText->setVisible(!title.isEmpty());
    }
    if (m_descriptionBound)
    {
        const auto value       = item.value("description");
        const auto description = object && truthy(value) ? text(value) : QString();
        m_description->setText(description);
        m_description->setVisible(!description.isEmpty());
    }
    if (m_avatarBound)
    {
        m_avatarSource = object && truthy(item.value("avatar")) ? item.value("avatar").toString() : QString();
        m_avatar->setSource(m_avatarSource);
        if (!guard)
            return;
        m_avatar->setVisible(!m_avatarSource.isEmpty() || !m_avatarText.isEmpty());
    }
    refreshActionContext();
    if (guard)
        refreshLayout();
}
void EListItem::addAction(QWidget *action)
{
    if (!action || action == this || action->isAncestorOf(this))
        return;
    QPointer<EListItem> guard(this);
    m_actions->show();
    if (!guard)
        return;
    m_actions->addWidget(action);
    if (!guard)
        return;
    action->show();
    if (guard)
        refreshLayout();
}
void EListItem::setActionsFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory)
{
    m_actionsFactory = std::move(factory);
    refreshActions();
}
void EListItem::refreshActionContext()
{
    QPointer<EListItem> guard(this);
    const auto content = m_actionContent;
    if (content)
    {
        content->setProperty("itemData", m_data);
        if (!guard || !content || content != m_actionContent)
            return;
        content->setProperty("itemIndex", m_index);
    }
}
void EListItem::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) || qobject_cast<const EClip *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    for (auto *part :
         {static_cast<QWidget *>(m_avatar), static_cast<QWidget *>(m_actions), m_actionContent.data(), m_separator})
        if (part && !part->isHidden() && !rect().contains(part->geometry()))
        {
            const qreal ratio = host->devicePixelRatioF();
            QImage image(part->size() * ratio, QImage::Format_ARGB32_Premultiplied);
            image.setDevicePixelRatio(ratio);
            image.fill(Qt::transparent);
            part->render(&image, QPoint(), {}, QWidget::DrawChildren);
            painter.drawImage(part->mapTo(host, QPoint()), image);
        }
    painter.restore();
}
void EListItem::refreshActions()
{
    QPointer<EListItem> guard(this);
    const auto revision = ++m_revision;
    const auto previous = m_actionContent;
    m_actionContent     = nullptr;
    if (previous)
    {
        previous->removeEventFilter(this);
        previous->hide();
        if (!guard)
            return;
        if (previous)
            previous->deleteLater();
    }
    if (!guard)
        return;
    const auto factory = m_actionsFactory;
    QPointer<QWidget> created;
    if (factory)
        try
        {
            created = factory(m_data, m_index, this);
        }
        catch (...)
        {
        }
    if (!guard)
    {
        if (created)
            created->deleteLater();
        return;
    }
    if (revision != m_revision)
    {
        if (created && created != m_actionContent)
            created->deleteLater();
        return;
    }
    if (created && (created == this || created->isAncestorOf(this)))
        created = nullptr;
    m_actionContent = created;
    if (created)
    {
        created->setParent(this);
        if (!guard || !created || revision != m_revision)
            return;
        created->installEventFilter(this);
        connect(created, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EListItem::refreshLayout); });
        created->show();
        if (!guard || revision != m_revision)
            return;
    }
    refreshActionContext();
    if (guard)
        refreshLayout();
}
void EListItem::paintEvent(QPaintEvent *event)
{
    EContainer::paintEvent(event);
}
}
