#include <QFileInfo>
#ifdef EUI_HAS_PDF
#include <QtPdf/qpdfdocument.h>
#endif

#include "EPdfPages_p.h"

namespace EUI
{
EPdfPages::EPdfPages(QObject *parent) : QObject(parent)
{
#ifdef EUI_HAS_PDF
    m_document = new QPdfDocument(this);
#endif
}

bool EPdfPages::supported() const
{
    return m_document != nullptr;
}

int EPdfPages::open(const QUrl &file)
{
#ifdef EUI_HAS_PDF
    m_document->close();
    if (!file.isLocalFile() || file.hasQuery() || file.hasFragment() ||
        !file.toLocalFile().endsWith(QStringLiteral(".pdf"), Qt::CaseInsensitive) ||
        !QFileInfo(file.toLocalFile()).isFile())
        return 0;
    m_document->load(file.toLocalFile());
    return m_document->pageCount();
#else
    Q_UNUSED(file)
    return 0;
#endif
}

QSizeF EPdfPages::size(int page) const
{
#ifdef EUI_HAS_PDF
    if (page > 0 && page <= m_document->pageCount())
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        return m_document->pagePointSize(page - 1);
#else
        return m_document->pageSize(page - 1);
#endif
    }
#else
    Q_UNUSED(page)
#endif
    return {};
}

QImage EPdfPages::image(int page, int width) const
{
#ifdef EUI_HAS_PDF
    const QSizeF points = size(page);
    if (points.isEmpty() || width <= 0)
        return {};
    const auto scale = qMin(qBound(1, width, 2400) / points.width(), 3200.0 / points.height());
    return m_document->render(page - 1, (points * scale).toSize());
#else
    Q_UNUSED(page)
    Q_UNUSED(width)
    return {};
#endif
}

QVariantList EPdfPages::search(const QString &text) const
{
    QVariantList pages;
#ifdef EUI_HAS_PDF
    if (!text.isEmpty())
    {
        for (int i = 0; i < m_document->pageCount(); ++i)
            if (m_document->getAllText(i).text().contains(text, Qt::CaseInsensitive))
                pages.append(i + 1);
    }
#else
    Q_UNUSED(text)
#endif
    return pages;
}
}
