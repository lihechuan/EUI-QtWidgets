#pragma once

#include <QUrl>
#include <QImage>
#include <QSizeF>
#include <QObject>
#include <QVariantList>

class QPdfDocument;

namespace EUI
{
class EPdfPages : public QObject
{
public:
    explicit EPdfPages(QObject *parent = nullptr);

    bool supported() const;
    int open(const QUrl &file);
    QSizeF size(int page) const;
    QImage image(int page, int width) const;
    QVariantList search(const QString &text) const;

private:
    QPdfDocument *m_document = nullptr;
};
}
