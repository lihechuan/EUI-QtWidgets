#include "EWindow.h"

namespace EUI
{
EApplicationWindow::EApplicationWindow(QWidget *parent) : QMainWindow(parent)
{
    resize(1100, 760);
}
ECol::ECol(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
}
int ECol::span() const
{
    return m_span;
}
int ECol::pull() const
{
    return m_pull;
}
int ECol::push() const
{
    return m_push;
}
int ECol::offset() const
{
    return m_offset;
}
void ECol::setSpan(int span)
{
    span = qBound(0, span, 24);
    if (span == m_span)
        return;
    m_span = span;
    emit layoutChanged();
}
void ECol::setPull(int pull)
{
    pull = qBound(0, pull, 24);
    if (pull == m_pull)
        return;
    m_pull = pull;
    emit layoutChanged();
}
void ECol::setPush(int push)
{
    push = qBound(0, push, 24);
    if (push == m_push)
        return;
    m_push = push;
    emit layoutChanged();
}
void ECol::setOffset(int offset)
{
    offset = qBound(0, offset, 24);
    if (offset == m_offset)
        return;
    m_offset = offset;
    emit layoutChanged();
}
QVariantMap ECol::responsiveProperties(int viewportWidth) const
{
    QVariantMap properties{{"span", m_span}, {"pull", m_pull}, {"push", m_push}, {"offset", m_offset}};
    for (auto rule = m_responsive.cbegin(); rule != m_responsive.cend() && rule.key() <= viewportWidth; ++rule)
        for (auto value = rule.value().cbegin(); value != rule.value().cend(); ++value)
            properties[value.key()] = value.value();
    return properties;
}
void ECol::setResponsive(int minimumWidth, const QVariantMap &properties)
{
    QVariantMap values;
    for (const auto &key :
         {QStringLiteral("span"), QStringLiteral("offset"), QStringLiteral("push"), QStringLiteral("pull")})
        if (properties.contains(key))
            values.insert(key, qBound(0, properties.value(key).toInt(), 24));
    if (values.isEmpty())
        m_responsive.remove(qMax(0, minimumWidth));
    else
        m_responsive[qMax(0, minimumWidth)] = values;
    emit layoutChanged();
}
EAside::EAside(QWidget *parent) : EContainer(parent)
{
    setFixedWidth(200);
    contentLayout()->setContentsMargins(20, 20, 20, 20);
    contentLayout()->setAlignment(Qt::AlignTop);
}
EMain::EMain(QWidget *parent) : EContainer(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    contentLayout()->setContentsMargins(20, 20, 20, 20);
    contentLayout()->setAlignment(Qt::AlignTop);
}
EHeader::EHeader(QWidget *parent) : EContainer(parent)
{
    setOrientation(Qt::Horizontal);
    setFixedHeight(60);
    contentLayout()->setContentsMargins(20, 20, 20, 20);
    contentLayout()->setAlignment(Qt::AlignTop);
}
EFooter::EFooter(QWidget *parent) : EContainer(parent)
{
    setOrientation(Qt::Horizontal);
    setFixedHeight(60);
    contentLayout()->setContentsMargins(20, 20, 20, 20);
    contentLayout()->setAlignment(Qt::AlignTop);
}
}
