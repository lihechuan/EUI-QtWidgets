#pragma once

#include <QMap>
#include <QMainWindow>
#include <QVariantMap>

#include "ELayout.h"

namespace EUI
{
class EApplicationWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit EApplicationWindow(QWidget *parent = nullptr);
};
class ECol : public EContainer
{
    Q_OBJECT
public:
    explicit ECol(QWidget *parent = nullptr);

    int pull() const;
    int push() const;
    int span() const;
    int offset() const;
    void setPull(int pull);
    void setPush(int push);
    void setSpan(int span);
    void setOffset(int offset);
    QVariantMap responsiveProperties(int viewportWidth) const;
    void setResponsive(int minimumWidth, const QVariantMap &properties);

signals:
    void layoutChanged();

private:
    int m_pull   = 0;
    int m_push   = 0;
    int m_span   = 24;
    int m_offset = 0;
    QMap<int, QVariantMap> m_responsive;
};
class EAside : public EContainer
{
    Q_OBJECT
public:
    explicit EAside(QWidget *parent = nullptr);
};
class EMain : public EContainer
{
    Q_OBJECT
public:
    explicit EMain(QWidget *parent = nullptr);
};
class EHeader : public EContainer
{
    Q_OBJECT
public:
    explicit EHeader(QWidget *parent = nullptr);
};
class EFooter : public EContainer
{
    Q_OBJECT
public:
    explicit EFooter(QWidget *parent = nullptr);
};
}
