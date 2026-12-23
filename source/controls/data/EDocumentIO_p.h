#pragma once

#include <QUrl>
#include <QObject>
#include <QVariantMap>

namespace EUI
{
class EDocumentIO : public QObject
{
public:
    explicit EDocumentIO(QObject *parent = nullptr);

    QVariantMap readDocx(const QUrl &url) const;
    QVariantMap writeDocx(const QUrl &url, const QVariantMap &content) const;
    QVariantMap render(const QVariantMap &content, int page, qreal scale, const QUrl &output) const;
};
}
