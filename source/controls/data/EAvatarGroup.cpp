#include <QEvent>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QApplication>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class AvatarGroupPopup : public QFrame
{
public:
    using QFrame::QFrame;

protected:
    void paintEvent(QPaintEvent *event) override;
};

void AvatarGroupPopup::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto colors = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 6, colors.surface, colors.border);
}
}
EAvatarGroup::EAvatarGroup(QWidget *parent) : ESpace(parent)
{
    m_more  = new EAvatar(this);
    m_popup = new AvatarGroupPopup(this, Qt::ToolTip);
    contentLayout()->setEnabled(false);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    m_more->setObjectName("avatarGroupCollapsed");
    m_more->hide();
    m_more->installEventFilter(this);
    m_more->setMouseTracking(true);
    m_popup->setObjectName("avatarGroupPopup");
    m_popup->setAttribute(Qt::WA_ShowWithoutActivating);
    m_popup->setAttribute(Qt::WA_TranslucentBackground);
    m_popup->setFocusPolicy(Qt::NoFocus);
    m_popup->installEventFilter(this);
    m_popup->hide();
    qApp->installEventFilter(this);
    m_close.setInterval(200);
    m_close.setSingleShot(true);
    connect(&m_close, &QTimer::timeout, this, &EAvatarGroup::closeCollapsed);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                m_more->setBackgroundColor(EControlStyle::tokens().textSecondary);
                refreshPopup();
            });
}
int EAvatarGroup::count() const
{
    return avatars().size();
}
int EAvatarGroup::collapsedCount() const
{
    return m_collapse ? qMax(0, count() - m_maximum) : 0;
}
bool EAvatarGroup::collapseAvatars() const
{
    return m_collapse;
}
bool EAvatarGroup::collapseAvatarsTooltip() const
{
    return m_tooltip;
}
QList<EAvatar *> EAvatarGroup::avatars() const
{
    QList<EAvatar *> result;
    for (const auto &avatar : m_avatars)
        if (avatar && avatar->parentWidget() == this)
            result.append(avatar);
    return result;
}
QSize EAvatarGroup::sizeHint() const
{
    const int visible = qMax(0, count() - collapsedCount()) + (collapsedCount() > 0 ? 1 : 0);
    return QSize(visible ? qMax(1, m_avatarSize + (visible - 1) * (m_avatarSize - m_overlap)) : 0, m_avatarSize);
}
void EAvatarGroup::addWidget(QWidget *widget, int)
{
    if (!widget || widget == this || widget == m_more || widget == m_popup || widget->isAncestorOf(this))
        return;
    widget->setParent(this);
    if (auto *avatar = qobject_cast<EAvatar *>(widget))
    {
        if (!m_avatars.contains(avatar))
            m_avatars.append(avatar);
    }
    syncAvatars();
}
void EAvatarGroup::setNames(const QStringList &names)
{
    const auto old = avatars();
    m_avatars.clear();
    for (auto *avatar : old)
    {
        avatar->hide();
        avatar->setParent(nullptr);
        avatar->deleteLater();
    }
    for (const auto &name : names)
    {
        auto *avatar = new EAvatar(this);
        avatar->setName(name);
        m_avatars.append(avatar);
    }
    syncAvatars();
}
void EAvatarGroup::setAvatarSize(int size)
{
    m_avatarSize = qMax(1, size);
    syncAvatars();
}
void EAvatarGroup::setOverlap(int overlap)
{
    m_overlap = qMax(0, overlap);
    syncAvatars();
}
void EAvatarGroup::setShape(const QString &shape)
{
    if (shape != "circle" && shape != "square")
        return;
    m_shape = shape;
    syncAvatars();
}
void EAvatarGroup::setCollapseAvatars(bool collapse)
{
    m_collapse = collapse;
    syncAvatars();
}
void EAvatarGroup::setMaxCollapseAvatars(int maximum)
{
    m_maximum = qMax(0, maximum);
    syncAvatars();
}
void EAvatarGroup::setCollapseAvatarsTooltip(bool enabled)
{
    m_tooltip = enabled;
    if (!enabled)
        closeCollapsed();
}
void EAvatarGroup::syncAvatars()
{
    for (auto *avatar : findChildren<EAvatar *>(QString(), Qt::FindDirectChildrenOnly))
        if (avatar != m_more && !m_avatars.contains(avatar))
            m_avatars.append(avatar);
    const auto all = avatars();
    m_avatars.clear();
    for (auto *avatar : all)
        m_avatars.append(avatar);
    for (int index = 0; index < all.size(); ++index)
    {
        auto *avatar = all[index];
        connect(avatar, &EAvatar::contentChanged, this, &EAvatarGroup::refreshPopup, Qt::UniqueConnection);
        avatar->setAvatarSize(m_avatarSize);
        avatar->setShape(m_shape);
        avatar->setVisible(!m_collapse || index < m_maximum);
    }
    m_more->setAvatarSize(m_avatarSize);
    m_more->setShape(m_shape);
    m_more->setText("+" + QString::number(collapsedCount()));
    m_more->setBackgroundColor(EControlStyle::tokens().textSecondary);
    m_more->setVisible(collapsedCount() > 0);
    if (!collapsedCount())
        closeCollapsed();
    setFixedHeight(m_avatarSize);
    setMinimumWidth(sizeHint().width());
    positionAvatars();
    updateGeometry();
    refreshPopup();
}
void EAvatarGroup::positionAvatars()
{
    int index = 0;
    for (auto *avatar : avatars())
        if (!avatar->isHidden())
        {
            avatar->move(index * (m_avatarSize - m_overlap), 0);
            avatar->raise();
            ++index;
        }
    if (!m_more->isHidden())
    {
        m_more->move(index * (m_avatarSize - m_overlap), 0);
        m_more->raise();
    }
}
void EAvatarGroup::resizeEvent(QResizeEvent *event)
{
    ESpace::resizeEvent(event);
    positionAvatars();
    refreshPopup();
}
bool EAvatarGroup::event(QEvent *event)
{
    const bool result = ESpace::event(event);
    if (event->type() == QEvent::ChildAdded || event->type() == QEvent::ChildRemoved || event->type() == QEvent::Show)
    {
        if (!m_syncPending)
        {
            m_syncPending = true;
            QTimer::singleShot(0,
                               this,
                               [this]
                               {
                                   m_syncPending = false;
                                   syncAvatars();
                               });
        }
    }
    if (event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange && !isEnabled())
        closeCollapsed();
    return result;
}
void EAvatarGroup::closeCollapsed()
{
    m_close.stop();
    if (m_popup)
        m_popup->hide();
}
void EAvatarGroup::refreshPopup()
{
    if (m_popup->isVisible())
        syncPopup();
}
void EAvatarGroup::syncPopup(bool reposition)
{
    const auto originals = avatars();
    auto copies          = m_popup->findChildren<EAvatar *>(QString(), Qt::FindDirectChildrenOnly);
    while (copies.size() > originals.size())
        delete copies.takeLast();
    while (copies.size() < originals.size())
        copies.append(new EAvatar(m_popup));
    auto *host           = window();
    const int popupWidth = qMax(0, qMin(400, qMin(host->width() - 16, count() * (m_avatarSize + 8) + 24)));
    const int columns    = qMax(1, (popupWidth - 16) / (m_avatarSize + 8));
    const int rows       = (count() + columns - 1) / columns;
    for (int index = 0; index < originals.size(); ++index)
    {
        auto *original = originals[index];
        auto *avatar   = copies[index];
        avatar->setAvatarSize(m_avatarSize);
        avatar->setShape(m_shape);
        avatar->setText(original->text());
        avatar->setFillMode(original->fillMode());
        avatar->setBackgroundColor(original->backgroundColor());
        avatar->setIconSource(original->iconSource());
        avatar->setSource(original->source());
        avatar->move(12 + (index % columns) * (m_avatarSize + 8), 12 + (index / columns) * (m_avatarSize + 8));
        avatar->show();
    }
    const QSize popupSize(popupWidth, 24 + rows * m_avatarSize + qMax(0, rows - 1) * 8);
    const bool resized = m_popup->size() != popupSize;
    m_popup->resize(popupSize);
    if (reposition || resized)
    {
        const auto origin = mapTo(host, QPoint());
        const QPoint position(qMax(8, qMin(host->width() - popupWidth - 8, origin.x())),
                              qMin(host->height() - m_popup->height() - 8, origin.y() + height() + 8));
        m_popup->move(host->mapToGlobal(position));
    }
    m_popup->update();
}
bool EAvatarGroup::openCollapsed()
{
    if (!isEnabled() || !m_tooltip || collapsedCount() == 0)
        return false;
    syncPopup(true);
    m_popup->show();
    m_close.stop();
    return true;
}
bool EAvatarGroup::eventFilter(QObject *object, QEvent *event)
{
    if ((event->type() == QEvent::Move || event->type() == QEvent::Resize) && object == window() &&
        m_popup->isVisible())
        syncPopup(true);
    if (object == m_more)
    {
        if (event->type() == QEvent::Enter)
        {
            m_close.stop();
            openCollapsed();
        }
        else if (event->type() == QEvent::Leave)
            m_close.start();
        else if (event->type() == QEvent::MouseButtonRelease &&
                 static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
        {
            openCollapsed();
            return true;
        }
    }
    if (object == m_popup)
    {
        if (event->type() == QEvent::Enter)
            m_close.stop();
        else if (event->type() == QEvent::Leave)
            m_close.start();
    }
    if (m_popup && m_popup->isVisible())
    {
        if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
        {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            auto *focused = QApplication::focusWidget();
            if (!focused || focused != m_popup && !m_popup->isAncestorOf(focused))
                return ESpace::eventFilter(object, event);
#endif
            closeCollapsed();
            return true;
        }
        if (event->type() == QEvent::MouseButtonPress)
        {
            auto *widget = qobject_cast<QWidget *>(object);
            if (widget && widget != m_popup && !m_popup->isAncestorOf(widget) && widget != m_more)
                closeCollapsed();
        }
    }
    return ESpace::eventFilter(object, event);
}
}
