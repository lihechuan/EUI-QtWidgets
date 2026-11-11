#pragma once

#include <QColor>
#include <QObject>

namespace EUI
{
class ETheme : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY changed)
    Q_PROPERTY(QColor primary READ primary WRITE setPrimary NOTIFY changed)

public:
    explicit ETheme(QObject *parent = nullptr);

    void apply();
    bool dark() const;
    QColor text() const;
    QColor border() const;
    QColor primary() const;
    QColor surface() const;
    void setDark(bool dark);
    QColor background() const;
    static ETheme *instance();
    void setPrimary(const QColor &color);

signals:
    void changed();

private:
    bool m_dark      = false;
    QColor m_primary = QColor("#409eff");
};
}
