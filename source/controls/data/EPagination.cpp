#include <QEvent>
#include <QHBoxLayout>
#include <QApplication>
#include <QSignalBlocker>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EPagination::EPagination(QWidget *parent)
    : QWidget(parent), m_row(new QHBoxLayout(this)), m_totalLabel(new EText(this)), m_sizes(new ESelect(this)),
      m_jumper(new ESpinBox(this))
{
    m_totalLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_row->setSpacing(6);
    m_row->setContentsMargins(0, 0, 0, 0);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_sizes->setObjectName("paginationSizes");
    m_jumper->setObjectName("paginationJumper");
    auto *jumper = qobject_cast<ESpinBox *>(m_jumper);
    jumper->setEditable(true);
    jumper->setPrecision(0);
    jumper->setKeyboardTracking(false);
    connect(jumper, &ESpinBox::numberModified, this, [this](double value) { setPage(int(value)); });
    connect(jumper, &QAbstractSpinBox::editingFinished, this, [this, jumper] { setPage(int(jumper->value())); });
    connect(qobject_cast<ESelect *>(m_sizes),
            &ESelect::changed,
            this,
            [this](const QVariant &value)
            {
                if (!m_refreshing)
                    setPageSize(value.toInt());
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EPagination::refresh);
    setPageSizes({10, 20, 50, 100});
}
int EPagination::page() const
{
    return m_page;
}
int EPagination::total() const
{
    return m_total;
}
int EPagination::pageSize() const
{
    return m_pageSize;
}
int EPagination::pagerCount() const
{
    return m_pagerCount;
}
bool EPagination::showTotal() const
{
    return m_showTotal;
}
QString EPagination::pageLayout() const
{
    return m_layout;
}
bool EPagination::buttonBackground() const
{
    return m_background;
}
bool EPagination::hideOnSinglePage() const
{
    return m_hideSingle;
}
int EPagination::explicitPageCount() const
{
    return m_explicitCount;
}
int EPagination::pageCount() const
{
    return m_explicitCount > 0 ? m_explicitCount : qMax(1, m_total / m_pageSize + (m_total % m_pageSize != 0));
}
QList<int> EPagination::pageSizes() const
{
    QList<int> result;
    for (const auto &option : qobject_cast<ESelect *>(m_sizes)->options())
        result.append(option.toInt());
    return result;
}
QList<int> EPagination::visiblePages() const
{
    const int pages = pageCount();
    const int count = qBound(5, m_pagerCount, 21);
    QList<int> result;
    if (pages <= count)
    {
        for (int value = 1; value <= pages; ++value)
            result.append(value);
        return result;
    }
    const int half  = (count - 3) / 2;
    const int start = qBound(2, m_page - half, pages - count + 2);
    const int end   = qMin(pages - 1, start + count - 3);
    result.append(1);
    if (start > 2)
        result.append(0);
    for (int value = start; value <= end; ++value)
        result.append(value);
    if (end < pages - 1)
        result.append(0);
    result.append(pages);
    return result;
}
void EPagination::normalizePage(int oldCount)
{
    const int previous = m_page;
    m_page             = qBound(1, m_page, pageCount());
    refresh();
    if (oldCount != pageCount())
        emit pageCountChanged(pageCount());
    if (previous != m_page)
        emit pageChanged(m_page);
}
void EPagination::setTotal(int total)
{
    total = qMax(0, total);
    if (m_total == total)
        return;
    const int oldCount = pageCount();
    m_total            = total;
    normalizePage(oldCount);
    emit totalChanged(total);
}
void EPagination::setExplicitPageCount(int count)
{
    const int oldCount = pageCount();
    m_explicitCount    = qMax(0, count);
    normalizePage(oldCount);
}
void EPagination::setPageSize(int size)
{
    if (!isEnabled() || size < 1 || size == m_pageSize)
        return;
    const int oldPage  = m_page;
    const int oldCount = pageCount();
    m_pageSize         = size;
    normalizePage(oldCount);
    emit pageSizeChanged(size);
    emit sizeChange(size);
    if (oldPage != m_page)
        emit currentChange(m_page);
    emit changed(m_page, m_pageSize);
}
bool EPagination::setPage(int page)
{
    if (!isEnabled())
        return false;
    page = qBound(1, page, pageCount());
    if (page == m_page)
        return false;
    m_page = page;
    refresh();
    emit pageChanged(page);
    emit currentChange(page);
    emit changed(page, m_pageSize);
    return true;
}
bool EPagination::next()
{
    if (m_page == pageCount() || !setPage(m_page + 1))
        return false;
    emit nextClicked(m_page);
    return true;
}
bool EPagination::previous()
{
    if (m_page == 1 || !setPage(m_page - 1))
        return false;
    emit previousClicked(m_page);
    return true;
}
void EPagination::setSize(ESize size)
{
    m_size = size;
    refresh();
}
void EPagination::setPagerCount(int count)
{
    m_pagerCount = qBound(5, count, 21);
    refresh();
}
void EPagination::setShowTotal(bool visible)
{
    m_showTotal = visible;
    refresh();
}
void EPagination::setButtonBackground(bool enabled)
{
    m_background = enabled;
    refresh();
}
void EPagination::setHideOnSinglePage(bool enabled)
{
    m_hideSingle = enabled;
    refresh();
}
void EPagination::setNextText(const QString &text)
{
    m_nextText = text;
    refresh();
}
void EPagination::setPrevText(const QString &text)
{
    m_prevText = text;
    refresh();
}
void EPagination::setPageLayout(const QString &layout)
{
    m_layout = layout;
    refresh();
}
void EPagination::setPageSizes(const QList<int> &sizes)
{
    QVariantList options;
    for (int size : sizes)
        if (size > 0 && !options.contains(size))
            options.append(size);
    qobject_cast<ESelect *>(m_sizes)->setOptions(options);
    refresh();
}
void EPagination::setCustomWidget(QWidget *widget)
{
    if (m_custom == widget)
        return;
    if (m_custom)
    {
        m_row->removeWidget(m_custom);
        m_custom->hide();
        m_custom->setParent(nullptr);
    }
    m_custom = widget;
    if (widget)
        widget->setParent(this);
    refresh();
}
QSize EPagination::sizeHint() const
{
    return m_row->sizeHint();
}
bool EPagination::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if ((event->type() == QEvent::LocaleChange || event->type() == QEvent::FontChange ||
         event->type() == QEvent::Show) &&
        m_row)
        refresh();
    return result;
}
void EPagination::refresh()
{
    if (m_refreshing)
        return;
    const auto *focused     = qobject_cast<EButton *>(QApplication::focusWidget());
    const QString focusName = focused && focused->parentWidget() == this ? focused->objectName() : QString();
    const bool restoreFocus =
        focusName == "paginationPage" || focusName == "paginationNext" || focusName == "paginationPrevious";
    const QString focusText = restoreFocus ? focused->text() : QString();
    EButton *focusTarget    = nullptr;
    EButton *currentButton  = nullptr;
    m_refreshing            = true;
    while (auto *part = m_row->takeAt(0))
    {
        if (auto *widget = part->widget())
        {
            widget->hide();
            if (widget != m_sizes && widget != m_jumper && widget != m_totalLabel && widget != m_custom)
            {
                widget->setObjectName(QString());
                widget->deleteLater();
            }
        }
        delete part;
    }
    m_sizes->hide();
    m_jumper->hide();
    m_totalLabel->hide();
    if (m_custom)
        m_custom->hide();
    qobject_cast<EText *>(m_totalLabel)->setColor(ETheme::instance()->text());
    m_totalLabel->setFont(font());
    m_totalLabel->setText(EConfigProvider::textFor(this, "Total1Items").arg(m_total));
    auto *sizes = qobject_cast<ESelect *>(m_sizes);
    sizes->setSize(m_size);
    sizes->setValue(m_pageSize);
    sizes->setFixedWidth(108);
    auto *jumper = qobject_cast<ESpinBox *>(m_jumper);
    const QSignalBlocker blocker(jumper);
    jumper->setSize(m_size);
    jumper->setRange(1, pageCount());
    jumper->setValue(m_page);
    jumper->setFixedWidth(116);
    const auto button = [&](const QString &text, const QString &name, int target, bool enabled, bool active)
    {
        auto *value = new EButton(text, this);
        value->setObjectName(name);
        value->setSize(m_size);
        const int extent = 32;
        const bool defaultArrow =
            name == "paginationPrevious" && m_prevText.isEmpty() || name == "paginationNext" && m_nextText.isEmpty();
        value->setFixedWidth(name == "paginationPage" || defaultArrow ? extent
                                                                      : qMax(extent, value->sizeHint().width()));
        value->setEnabled(enabled);
        value->setTextButton(!m_background && !active);
        value->setStyleType(active ? EStyle::Primary : EStyle::Default);
        if (name == "paginationPrevious" || name == "paginationNext")
            value->setAccessibleName(
                EConfigProvider::textFor(this, name == "paginationPrevious" ? "PreviousPage" : "NextPage"));
        if (active)
            currentButton = value;
        if (enabled && name == focusName && (name != "paginationPage" || text == focusText))
            focusTarget = value;
        m_row->addWidget(value);
        value->show();
        connect(value,
                &EButton::clicked,
                this,
                [this, name, target]
                {
                    if (name == "paginationPrevious")
                        previous();
                    else if (name == "paginationNext")
                        next();
                    else
                        setPage(target);
                });
    };
    bool split = false;
    for (const auto &raw : m_layout.split(','))
    {
        const auto part = raw.trimmed();
        QWidget *widget = nullptr;
        if (part == "->")
        {
            if (!split)
            {
                m_row->addStretch();
                split = true;
            }
        }
        else if (part == "total" && m_showTotal)
            widget = m_totalLabel;
        else if (part == "sizes")
            widget = m_sizes;
        else if (part == "jumper")
            widget = m_jumper;
        else if (part == "slot")
            widget = m_custom;
        else if (part == "prev")
            button(m_prevText.isEmpty() ? EConfigProvider::textFor(this, "PreviousGlyph") : m_prevText,
                   "paginationPrevious",
                   0,
                   m_page > 1,
                   false);
        else if (part == "next")
            button(m_nextText.isEmpty() ? EConfigProvider::textFor(this, "NextGlyph") : m_nextText,
                   "paginationNext",
                   0,
                   m_page < pageCount(),
                   false);
        else if (part == "pager")
            for (int page : visiblePages())
                button(page ? QString::number(page) : QStringLiteral("…"),
                       "paginationPage",
                       page,
                       page > 0,
                       page == m_page);
        if (widget)
        {
            m_row->addWidget(widget);
            widget->show();
        }
    }
    if (!split)
        m_row->addStretch();
    const bool hidden = m_hideSingle && pageCount() <= 1;
    if (hidden || m_hiddenByCount)
        setVisible(!hidden);
    m_hiddenByCount = hidden;
    m_refreshing    = false;
    if (restoreFocus && !hidden)
        if (auto *target = focusTarget ? focusTarget : currentButton)
            target->setFocus(Qt::OtherFocusReason);
    updateGeometry();
}
}
