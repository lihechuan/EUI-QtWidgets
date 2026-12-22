#include <QTimer>
#include <QtMath>
#include <QAction>
#include <QPainter>
#include <QKeyEvent>
#include <QShortcut>
#include <QHideEvent>
#include <QScrollBar>
#include <QShowEvent>
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QRegularExpression>
#include <QStyledItemDelegate>

#include "ENavigation.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class CommandOverlay : public QWidget
{
public:
    explicit CommandOverlay(QDialog *dialog, QWidget *owner);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;

private:
    QPointer<QDialog> m_dialog;
};
CommandOverlay::CommandOverlay(QDialog *dialog, QWidget *owner) : QWidget(owner), m_dialog(dialog)
{
}
void CommandOverlay::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    // Qt 6 Basic supplies its own Shadow role instead of inheriting the application palette.
    auto color = QT_VERSION >= QT_VERSION_CHECK(6, 0, 0) ? QColor("#28282a") : palette().color(QPalette::Shadow);
    color.setAlpha(127);
    painter.fillRect(rect(), color);
}
void CommandOverlay::mousePressEvent(QMouseEvent *)
{
    if (m_dialog)
        m_dialog->close();
}
class CommandDelegate : public QStyledItemDelegate
{
public:
    explicit CommandDelegate(QObject *parent);

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};
CommandDelegate::CommandDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}
QSize CommandDelegate::sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const
{
    return QSize(480, 52);
}
void CommandDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    const auto tokens  = EControlStyle::tokens();
    const bool enabled = index.flags().testFlag(Qt::ItemIsEnabled);
    const auto color   = enabled ? tokens.textPrimary : tokens.textDisabled;
    if (option.state.testFlag(QStyle::State_Selected))
        EControlStyle::drawSurface(*painter, option.rect, 4, tokens.surfaceHover);
    const int icon         = index.data(Qt::UserRole + 2).toInt();
    const int titleHeight  = EControlStyle::textSize(index.data().toString(), EControlStyle::font(1)).height();
    const auto description = index.data(Qt::UserRole + 1).toString();
    const int descriptionHeight =
        description.isEmpty() ? 0 : EControlStyle::textSize(description, EControlStyle::font(0)).height();
    const int totalHeight = titleHeight + (descriptionHeight ? 4 + descriptionHeight : 0);
    const int y           = option.rect.y() + qRound(option.rect.height() / 2.) - qRound(totalHeight / 2.);
    if (icon)
        EControlStyle::drawIcon(
            *painter, QRectF(option.rect.x() + 15, option.rect.y() - 1, 20, option.rect.height()), icon, color, 20);
    const int x     = option.rect.x() + 15 + (icon ? 28 : 0);
    const int width = option.rect.width() - 30 - (icon ? 28 : 0);
    painter->setPen(color);
    painter->setFont(EControlStyle::font(1));
    EControlStyle::drawText(*painter,
                            QRectF(x, y, width, titleHeight),
                            Qt::AlignLeft | Qt::AlignTop,
                            painter->fontMetrics().elidedText(index.data().toString(), Qt::ElideRight, width));
    if (descriptionHeight)
    {
        painter->setFont(EControlStyle::font(0));
        painter->setPen(tokens.textSecondary);
        EControlStyle::drawText(*painter,
                                QRectF(x, y + titleHeight + 4, width, descriptionHeight),
                                Qt::AlignLeft | Qt::AlignTop,
                                painter->fontMetrics().elidedText(description, Qt::ElideRight, width));
    }
    painter->restore();
}
}
ECommandPalette::ECommandPalette(QWidget *parent)
    : QDialog(parent), m_empty(new EText(this)), m_list(new QListWidget(this)), m_search(new EInput(this)),
      m_scroll(new EScrollbar(this))
{
    setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    if (parent)
        setLocale(parent->locale());
    setAttribute(Qt::WA_TranslucentBackground);
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(12, 12, 12, 12);
    box->setSpacing(8);
    box->addWidget(m_search);
    box->setSizeConstraint(QLayout::SetNoConstraint);
    m_scroll->setEdgeMask(false);
    m_scroll->setWidget(m_list);
    m_list->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    box->addWidget(m_scroll);
    box->addWidget(m_empty);
    m_empty->setText(EConfigProvider::textFor(this, "NoMatchingResults"));
    m_empty->setAlignment(Qt::AlignCenter);
    m_list->setItemDelegate(new CommandDelegate(m_list));
    m_list->setMouseTracking(true);
    m_list->setFrameShape(QFrame::NoFrame);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_search->setPlaceholderText(EConfigProvider::textFor(this, "CommandSearch"));
    static_cast<EInput *>(m_search)->setClearable(true);
    m_search->installEventFilter(this);
    m_list->installEventFilter(this);
    connect(m_search, &QLineEdit::textChanged, this, &ECommandPalette::filter);
    connect(m_list, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) { trigger(m_list->row(item)); });
    connect(ETheme::instance(), &ETheme::changed, this, &ECommandPalette::refreshStyle);
    setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+P")));
    refreshStyle();
    filter();
}
ECommandPalette::~ECommandPalette()
{
    for (const auto &action : m_actions)
        if (action)
            disconnect(action, nullptr, this, nullptr);
    delete m_overlay;
    delete m_shortcut;
}
QString ECommandPalette::query() const
{
    return m_search->text();
}
int ECommandPalette::currentIndex() const
{
    return m_list->currentRow();
}
int ECommandPalette::visibleRows() const
{
    return m_visibleRows;
}
bool ECommandPalette::closeOnTrigger() const
{
    return m_closeOnTrigger;
}
QVariantList ECommandPalette::filteredItems() const
{
    return m_filtered;
}
QLineEdit *ECommandPalette::searchInput() const
{
    return m_search;
}
QKeySequence ECommandPalette::shortcut() const
{
    return m_shortcut ? static_cast<QShortcut *>(m_shortcut.data())->key() : QKeySequence();
}
void ECommandPalette::setQuery(const QString &query)
{
    m_search->setText(query);
}
void ECommandPalette::setVisibleRows(int rows)
{
    m_visibleRows = qMax(1, rows);
    filter();
}
void ECommandPalette::setCloseOnTrigger(bool close)
{
    m_closeOnTrigger = close;
}
void ECommandPalette::setPlaceholderText(const QString &text)
{
    m_search->setPlaceholderText(text);
}
void ECommandPalette::setCommandHandler(std::function<void(const QVariant &)> handler)
{
    m_handler = std::move(handler);
}
void ECommandPalette::setShortcut(const QKeySequence &sequence)
{
    delete m_shortcut;
    auto *shortcut = new QShortcut(sequence, parentWidget() ? parentWidget()->window() : this);
    m_shortcut     = shortcut;
    shortcut->setEnabled(isEnabled() && !sequence.isEmpty());
    connect(shortcut,
            &QShortcut::activated,
            this,
            [this]
            {
                if (isVisible())
                    close();
                else
                    open();
            });
}
void ECommandPalette::setModel(const QVariantList &commands)
{
    setCommands(commands);
}
void ECommandPalette::setCommands(const QVariantList &commands)
{
    for (const auto &action : m_actions)
        if (action)
            disconnect(action, nullptr, this, nullptr);
    m_commands = commands;
    m_actions.clear();
    for (int index = 0; index < commands.size(); ++index)
    {
        auto *action = qobject_cast<QAction *>(commands[index].toMap().value("action").value<QObject *>());
        if (action)
        {
            m_actions.insert(index, action);
            connect(action, &QAction::changed, this, &ECommandPalette::filter);
            connect(action, &QObject::destroyed, this, &ECommandPalette::filter);
        }
    }
    filter();
}
void ECommandPalette::refreshStyle()
{
    const auto tokens = EControlStyle::tokens();
    auto colors       = palette();
    colors.setColor(QPalette::Window, tokens.surface);
    colors.setColor(QPalette::Base, tokens.surface);
    colors.setColor(QPalette::Text, tokens.textPrimary);
    setPalette(colors);
    m_list->setPalette(colors);
    m_list->setStyleSheet(QStringLiteral("QListWidget {border:0;background:transparent;outline:0;}"));
    m_list->viewport()->update();
}
void ECommandPalette::filter()
{
    m_list->clear();
    m_filtered.clear();
    const auto words =
        query().trimmed().toLower().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    for (int index = 0; index < m_commands.size(); ++index)
    {
        const auto item  = m_commands[index];
        const auto entry = item.toMap();
        if (entry.isEmpty() || entry.value("separator").toBool() || entry.value("visible", true).toBool() == false)
            continue;
        auto *action    = qobject_cast<QAction *>(m_actions.value(index).data());
        const auto text = entry.value("text", entry.value("label", action ? action->text() : QString())).toString();
        const QString searchable =
            (text + ' ' + entry.value("description").toString() + ' ' + entry.value("keywords").toString()).toLower();
        bool matches = true;
        for (const auto &word : words)
            if (!searchable.contains(word))
            {
                matches = false;
                break;
            }
        if (!matches)
            continue;
        const bool enabled = !entry.value("disabled").toBool() && entry.value("enabled", true).toBool() &&
                             (!m_actions.contains(index) || action && action->isEnabled());
        auto *row = new QListWidgetItem(text, m_list);
        row->setData(Qt::UserRole, index);
        row->setData(Qt::UserRole + 1, entry.value("description"));
        row->setData(Qt::UserRole + 2, entry.value("iconSource"));
        row->setSizeHint(QSize(480, 52));
        if (!enabled)
            row->setFlags(row->flags() & ~Qt::ItemIsEnabled);
        m_filtered.append(item);
    }
    m_empty->setVisible(m_filtered.isEmpty());
    m_scroll->setVisible(!m_filtered.isEmpty());
    m_list->setFixedHeight(m_filtered.size() * 52);
    m_scroll->setFixedHeight(qMin(m_visibleRows, int(m_filtered.size())) * 52);
    resetSelection();
    arrange();
}
void ECommandPalette::setCurrentIndex(int index)
{
    if (index == -1 ||
        (index >= 0 && index < m_list->count() && m_list->item(index)->flags().testFlag(Qt::ItemIsEnabled)))
        m_list->setCurrentRow(index);
}
void ECommandPalette::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 8, tokens.surface, tokens.border);
}
void ECommandPalette::resetSelection()
{
    m_list->setCurrentRow(-1);
    moveSelection(1);
}
bool ECommandPalette::moveSelection(int direction)
{
    if (!isEnabled() || direction == 0 || m_list->count() == 0)
        return false;
    const int count   = m_list->count();
    const int current = m_list->currentRow();
    for (int distance = 1; distance <= count; ++distance)
    {
        const int index = ((current + distance * (direction < 0 ? -1 : 1)) % count + count) % count;
        if (m_list->item(index)->flags().testFlag(Qt::ItemIsEnabled))
        {
            m_list->setCurrentRow(index);
            const int top    = index * 52;
            const int bottom = top + 52;
            m_scroll->setScrollTop(
                top < m_scroll->scrollTop() ? top : qMax(m_scroll->scrollTop(), bottom - m_scroll->height()));
            return true;
        }
    }
    return false;
}
bool ECommandPalette::trigger(int index)
{
    if (!isEnabled() || index < 0 || index >= m_list->count() ||
        !m_list->item(index)->flags().testFlag(Qt::ItemIsEnabled))
        return false;
    const int source     = m_list->item(index)->data(Qt::UserRole).toInt();
    const QVariant item  = m_commands[source];
    auto map             = item.toMap();
    auto *action         = qobject_cast<QAction *>(m_actions.value(source).data());
    const QVariant value = map.value(
        "command", map.value("key", map.value("text", map.value("label", action ? action->text() : QString()))));
    const auto handler = m_handler;
    QPointer<ECommandPalette> guard(this);
    try
    {
        if (action)
            action->trigger();
        else
        {
            if (map.value("checkable").toBool())
            {
                map.insert("checked", !map.value("checked").toBool());
                m_commands[source] = map;
            }
            if (handler)
                handler(item);
        }
    }
    catch (...)
    {
        if (guard)
            emit failed(QStringLiteral("Command handler failed"));
        return false;
    }
    if (!guard)
        return true;
    emit selected(value);
    if (!guard)
        return true;
    emit command(value, item);
    if (guard && m_closeOnTrigger)
        accept();
    return true;
}
void ECommandPalette::arrange()
{
    const int height =
        24 + m_search->sizeHint().height() + 8 +
        (m_filtered.isEmpty() ? m_empty->sizeHint().height() : qMin(m_visibleRows, int(m_filtered.size())) * 52);
    auto *owner = parentWidget() ? parentWidget()->window() : nullptr;
    resize(owner ? qMax(0, qMin(520, owner->width() - 32)) : 520, height);
    if (owner)
    {
        const qreal y = qMax(qreal(16), (owner->height() - this->height()) / 3.);
        move(owner->mapToGlobal(QPoint(qMax(0, (owner->width() - width()) / 2), qRound(y))));
        const int shift    = m_search->text().isEmpty() ? qFloor(y) - qRound(y) : 0;
        const auto margins = m_search->textMargins();
        m_search->setTextMargins(margins.left(), shift, margins.right(), -shift);
    }
    if (m_overlay && owner)
        m_overlay->setGeometry(owner->rect());
}
void ECommandPalette::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    setQuery(QString());
    resetSelection();
    if (parentWidget())
    {
        auto *owner = parentWidget()->window();
        if (!m_overlay || m_overlay->parentWidget() != owner)
        {
            delete m_overlay;
            m_overlay = new CommandOverlay(this, owner);
            m_overlay->setObjectName(QStringLiteral("euiCommandOverlay"));
            owner->installEventFilter(this);
        }
        m_overlay->setGeometry(owner->rect());
        m_overlay->show();
        m_overlay->raise();
    }
    arrange();
    m_search->setFocus();
}
void ECommandPalette::hideEvent(QHideEvent *event)
{
    if (m_overlay)
        m_overlay->hide();
    QDialog::hideEvent(event);
}
void ECommandPalette::changeEvent(QEvent *event)
{
    QDialog::changeEvent(event);
    if (event->type() == QEvent::EnabledChange)
    {
        if (m_shortcut)
            static_cast<QShortcut *>(m_shortcut.data())->setEnabled(isEnabled() && !shortcut().isEmpty());
        if (!isEnabled())
            close();
    }
}
bool ECommandPalette::eventFilter(QObject *watched, QEvent *event)
{
    if (parentWidget() && watched == parentWidget()->window() && event->type() == QEvent::Resize)
        arrange();
    if (watched == m_search &&
        (event->type() == QEvent::Resize || event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut))
        QTimer::singleShot(0, this, &ECommandPalette::arrange);
    if (event->type() == QEvent::KeyPress)
    {
        auto *key = static_cast<QKeyEvent *>(event);
        if (key->key() == Qt::Key_Up || key->key() == Qt::Key_Down)
        {
            moveSelection(key->key() == Qt::Key_Up ? -1 : 1);
            return true;
        }
        if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)
        {
            trigger(currentIndex());
            return true;
        }
    }
    return QDialog::eventFilter(watched, event);
}
}
