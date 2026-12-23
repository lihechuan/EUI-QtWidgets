#pragma once

#include <QUrl>
#include <QObject>
#include <QVariantMap>

namespace EUI
{
class EFileBrowser : public QObject
{
public:
    explicit EFileBrowser(QObject *parent = nullptr);

    QVariantMap inspect(const QUrl &root, const QUrl &location) const;
};
}
