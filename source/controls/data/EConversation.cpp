#include <QPainter>
#include <QFileInfo>
#include <QKeyEvent>
#include <QScrollBar>
#include <QHeaderView>
#include <QToolButton>
#include <QInputMethodEvent>
#include <QStyledItemDelegate>

#include "EData.h"
#include "EConversation.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
class MessageDelegate : public QStyledItemDelegate
{
public:
    explicit MessageDelegate(EChatView *view);

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QSize measure(int index) const;
    EChatView *m_view;
};
MessageDelegate::MessageDelegate(EChatView *view) : QStyledItemDelegate(view), m_view(view)
{
}

QSize MessageDelegate::measure(int index) const
{
    const auto text    = m_view->messageAt(index).value("text").toString();
    const int width    = qMax(40, m_view->viewport()->width() * 3 / 4 - 24);
    const auto metrics = m_view->fontMetrics();
    const auto bounds  = metrics.boundingRect(QRect(0, 0, width, 1000000), Qt::TextWrapAnywhere, text);
    return QSize(qMin(width, qMax(12, bounds.width())) + 24, qMax(metrics.height(), bounds.height()) + 16);
}
QSize MessageDelegate::sizeHint(const QStyleOptionViewItem &, const QModelIndex &index) const
{
    const auto message = m_view->messageAt(index.row());
    const int line     = m_view->fontMetrics().height() + 3;
    const int head     = m_view->grouped(index.row()) ? 0 : line;
    const int foot     = message.value("status").toString().isEmpty() ? 0 : line;
    return QSize(m_view->viewport()->width(), head + measure(index.row()).height() + foot + 8);
}
void MessageDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const auto message = m_view->messageAt(index.row());
    const auto role    = message.value("role").toString();
    const auto sender  = message.value("sender", role).toString();
    const auto status  = message.value("status").toString();
    const auto text    = message.value("text").toString();
    const bool own     = role == m_view->ownRole();
    const auto align   = own ? Qt::AlignRight : Qt::AlignLeft;
    const auto size    = measure(index.row());
    auto rect          = option.rect.adjusted(8, 4, -8, -4);
    const int line     = m_view->fontMetrics().height() + 3;
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setFont(m_view->font());
    painter->setPen(option.palette.color(QPalette::Disabled, QPalette::Text));
    if (!m_view->grouped(index.row()))
    {
        painter->drawText(rect, align | Qt::AlignTop, sender);
        rect.adjust(0, line, 0, 0);
    }
    if (!status.isEmpty())
        painter->drawText(rect, align | Qt::AlignBottom, status);
    auto *theme       = ETheme::instance();
    QColor background = own ? theme->primary() : theme->border();
    background.setAlpha(own ? 44 : 80);
    const QRect bubble(own ? rect.right() - size.width() + 1 : rect.left(), rect.top(), size.width(), size.height());
    painter->setBrush(background);
    painter->setPen(Qt::NoPen);
    painter->drawRoundedRect(bubble, 10, 10);
    painter->setPen(theme->text());
    painter->drawText(bubble.adjusted(12, 8, -12, -8), Qt::TextWrapAnywhere | Qt::AlignLeft | Qt::AlignVCenter, text);
    painter->restore();
}
}

EChatView::EChatView(QWidget *parent) : QListWidget(parent)
{
    setItemDelegate(new MessageDelegate(this));
    setVerticalScrollMode(ScrollPerPixel);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setSelectionMode(NoSelection);
    connect(this,
            &QListWidget::itemClicked,
            this,
            [this](QListWidgetItem *item)
            {
                const int index = row(item);
                emit messageClicked(index, messageAt(index));
            });
    connect(verticalScrollBar(),
            &QScrollBar::valueChanged,
            this,
            [this](int value)
            {
                if (!value && verticalScrollBar()->maximum() > 0)
                    emit historyRequested();
            });
}
QString EChatView::ownRole() const
{
    return m_role;
}
void EChatView::setOwnRole(const QString &role)
{
    m_role = role;
    viewport()->update();
}
QVariantMap EChatView::messageAt(int row) const
{
    return item(row) ? item(row)->data(Qt::UserRole).toMap() : QVariantMap();
}
bool EChatView::grouped(int index) const
{
    if (index <= 0 || index >= count())
        return false;
    const auto a = messageAt(index - 1);
    const auto b = messageAt(index);
    return a.value("role") == b.value("role") && a.value("sender") == b.value("sender");
}
QVariantList EChatView::messages() const
{
    QVariantList list;
    for (int i = 0; i < count(); ++i)
        list.append(messageAt(i));
    return list;
}
void EChatView::insertMessage(int index, const QVariant &message)
{
    auto *row   = new QListWidgetItem;
    auto record = message.toMap();
    if (record.isEmpty())
        record["text"] = message.toString();
    row->setData(Qt::UserRole, record);
    row->setData(Qt::AccessibleTextRole, record.value("text"));
    insertItem(index, row);
}
void EChatView::setMessages(const QVariantList &messages)
{
    clear();
    for (const auto &message : messages)
        insertMessage(count(), message);
    doItemsLayout();
    scrollToBottom();
}
bool EChatView::append(const QVariantMap &message)
{
    if (message.isEmpty())
        return false;
    const bool follow = !count() || verticalScrollBar()->value() >= verticalScrollBar()->maximum();
    insertMessage(count(), message);
    doItemsLayout();
    if (follow)
        scrollToBottom();
    return true;
}
bool EChatView::prepend(const QVariantList &older)
{
    if (older.isEmpty())
        return false;
    doItemsLayout();
    auto *anchor     = itemAt(1, 1);
    const int offset = anchor ? visualItemRect(anchor).top() : 0;
    for (int i = older.size() - 1; i >= 0; --i)
        insertMessage(0, older.at(i));
    doItemsLayout();
    if (anchor)
    {
        scrollToItem(anchor, PositionAtTop);
        auto *bar = verticalScrollBar();
        bar->setValue(bar->value() + visualItemRect(anchor).top() - offset);
    }
    return true;
}
void EChatView::resizeEvent(QResizeEvent *event)
{
    const bool follow = verticalScrollBar()->value() == verticalScrollBar()->maximum();
    QListWidget::resizeEvent(event);
    doItemsLayout();
    if (follow)
        scrollToBottom();
}

EChatInput::EChatInput(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    m_files = new QHBoxLayout;
    box->addLayout(m_files);
    m_input = new QPlainTextEdit(this);
    m_input->setPlaceholderText(EConfigProvider::textFor(this, "ChatDraft"));
    m_input->setMinimumHeight(48);
    m_input->installEventFilter(this);
    box->addWidget(m_input, 1);
    auto *row = new QHBoxLayout;
    box->addLayout(row);
    auto *attach = new QToolButton(this);
    attach->setText("+ " + EConfigProvider::textFor(this, "ChatAttach"));
    m_send = new QToolButton(this);
    row->addWidget(attach);
    row->addStretch();
    row->addWidget(m_send);
    connect(attach, &QToolButton::clicked, this, &EChatInput::attachmentRequested);
    connect(m_send,
            &QToolButton::clicked,
            this,
            [this]
            {
                if (m_busy)
                    emit stopped();
                else
                    send();
            });
    connect(m_input, &QPlainTextEdit::textChanged, this, &EChatInput::refresh);
    refresh();
}
QPlainTextEdit *EChatInput::input() const
{
    return m_input;
}
bool EChatInput::busy() const
{
    return m_busy;
}
bool EChatInput::sendOnEnter() const
{
    return m_enter;
}
QString EChatInput::text() const
{
    return m_input->toPlainText();
}
QVariantList EChatInput::attachments() const
{
    return m_attachments;
}
void EChatInput::setText(const QString &text)
{
    m_input->setPlainText(text);
}
void EChatInput::setBusy(bool value)
{
    m_busy = value;
    refresh();
}
void EChatInput::setSendOnEnter(bool enabled)
{
    m_enter = enabled;
}
void EChatInput::setClearOnSend(bool enabled)
{
    m_clear = enabled;
}
bool EChatInput::canSend() const
{
    return isEnabled() && !m_busy && !m_preedit && (!text().trimmed().isEmpty() || !m_attachments.isEmpty());
}
bool EChatInput::attach(const QVariant &file)
{
    if (!file.isValid() || file.toMap().value("name", file).toString().trimmed().isEmpty())
        return false;
    m_attachments.append(file);
    updateFiles();
    return true;
}
bool EChatInput::removeAttachment(int index)
{
    if (index < 0 || index >= m_attachments.size())
        return false;
    m_attachments.removeAt(index);
    updateFiles();
    return true;
}
bool EChatInput::send()
{
    if (!canSend())
        return false;
    const auto draft = text();
    const auto files = m_attachments;
    if (m_clear)
    {
        m_input->clear();
        m_attachments.clear();
        updateFiles();
    }
    emit submitted(draft, files);
    return true;
}
void EChatInput::refresh()
{
    m_send->setText(m_busy ? QStringLiteral("■") : EConfigProvider::textFor(this, "ChatSend"));
    m_send->setEnabled(m_busy || canSend());
}
void EChatInput::updateFiles()
{
    while (auto *item = m_files->takeAt(0))
    {
        item->widget()->hide();
        item->widget()->deleteLater();
        delete item;
    }
    for (int i = 0; i < m_attachments.size(); ++i)
    {
        const auto file = m_attachments.at(i);
        auto *tag       = new ETag(this);
        tag->setText(QFileInfo(file.toMap().value("name", file).toString()).fileName());
        tag->setClosable(true);
        m_files->addWidget(tag);
        connect(tag, &ETag::closed, this, [this, i] { removeAttachment(i); });
    }
    refresh();
}
bool EChatInput::eventFilter(QObject *target, QEvent *event)
{
    if (target == m_input)
    {
        if (event->type() == QEvent::InputMethod)
        {
            m_preedit = !static_cast<QInputMethodEvent *>(event)->preeditString().isEmpty();
            refresh();
        }
        if (event->type() == QEvent::KeyPress && !m_preedit && !m_busy)
        {
            auto *key        = static_cast<QKeyEvent *>(event);
            const bool enter = key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter;
            if (enter && !(key->modifiers() & Qt::ShiftModifier) && (m_enter || key->modifiers() & Qt::ControlModifier))
            {
                if (!key->isAutoRepeat())
                    send();
                return true;
            }
        }
    }
    return QWidget::eventFilter(target, event);
}

EComment::EComment(QWidget *parent) : QTreeWidget(parent)
{
    setHeaderHidden(true);
    setSelectionMode(NoSelection);
    setIndentation(24);
    m_actions.append(EConfigProvider::textFor(this, "ChatReply"));
    rebuild();
}
QString EComment::text() const
{
    return m_thread.value("text").toString();
}
QString EComment::author() const
{
    return m_thread.value("author").toString();
}
QVariantList EComment::replies() const
{
    return m_thread.value("replies").toList();
}
void EComment::setText(const QString &text)
{
    m_thread["text"] = text;
    rebuild();
}
void EComment::setTime(const QString &time)
{
    m_thread["time"] = time;
    rebuild();
}
void EComment::setAuthor(const QString &name)
{
    m_thread["author"] = name;
    rebuild();
}
void EComment::setActions(const QStringList &actions)
{
    m_actions = actions;
    rebuild();
}
void EComment::setReplies(const QVariantList &replies)
{
    m_thread["replies"] = replies;
    rebuild();
}
void EComment::rebuild()
{
    clear();
    addComment(invisibleRootItem(), m_thread, {});
    expandAll();
}
void EComment::addComment(QTreeWidgetItem *parent, const QVariantMap &comment, const QVariantList &path)
{
    if (path.size() > 32)
        return;
    auto *item = new QTreeWidgetItem(parent);
    item->setData(0, Qt::UserRole, path);
    auto *widget = new QWidget;
    auto *layout = new QVBoxLayout(widget);
    layout->setContentsMargins(4, 5, 4, 5);
    auto *row    = new QHBoxLayout;
    auto *author = new QLabel(comment.value("author").toString(), widget);
    author->setTextFormat(Qt::PlainText);
    auto face = author->font();
    face.setBold(true);
    author->setFont(face);
    row->addWidget(author);
    auto *time = new QLabel(comment.value("time").toString(), widget);
    time->setTextFormat(Qt::PlainText);
    row->addWidget(time);
    row->addStretch();
    for (const auto &action : m_actions)
    {
        auto *button = new QToolButton(widget);
        button->setAutoRaise(true);
        button->setText(action);
        row->addWidget(button);
        connect(button, &QToolButton::clicked, this, [this, path, action] { emit actionTriggered(path, action); });
    }
    layout->addLayout(row);
    auto *text = new QLabel(comment.value("text").toString(), widget);
    text->setTextFormat(Qt::PlainText);
    text->setTextInteractionFlags(Qt::TextSelectableByMouse);
    text->setWordWrap(true);
    layout->addWidget(text);
    setItemWidget(item, 0, widget);
    const auto children = comment.value("replies").toList();
    for (int i = 0; i < children.size(); ++i)
        addComment(item, children.at(i).toMap(), path + QVariantList{i});
}
}
