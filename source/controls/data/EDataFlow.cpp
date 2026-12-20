#include <cmath>
#include <QEvent>
#include <QtMath>
#include <memory>
#include <climits>
#include <QPainter>
#include <QKeyEvent>
#include <stdexcept>
#include <QJsonValue>
#include <QScrollBar>
#include <QMouseEvent>
#include <QTextCursor>
#include <QTextLayout>
#include <QApplication>
#include <QFontDatabase>
#include <QTextDocument>
#include <QPropertyAnimation>
#include <QAbstractTextDocumentLayout>

#include "EData.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EStatusView::EStatusView(QWidget *parent)
    : EContainer(parent), m_empty(new EEmpty(this)), m_error(new EResult(this)),
      m_retry(new EButton(EConfigProvider::textFor(this, "Retry"), this)), m_spinner(new ELoading(this)),
      m_loadingText(new EText(EConfigProvider::textFor(this, "Loading3"), this)), m_normalView(new QWidget(this)),
      m_loadingView(new QWidget(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_spinner->setParent(m_loadingView);
    m_spinner->setFixedSize(32, 32);
    m_spinner->setMaterial(true);
    m_loadingText->setParent(m_loadingView);
    setEmptyText(EConfigProvider::textFor(this, "NoData"));
    m_error->setStyleType(EStyle::Danger);
    setErrorTitle(EConfigProvider::textFor(this, "FailedToLoad"));
    m_retry->setStyleType(EStyle::Primary);
    m_error->addAction(m_retry);
    const auto refreshColor = [this] { m_loadingText->setColor(EControlStyle::tokens().textSecondary); };
    connect(ETheme::instance(), &ETheme::changed, this, refreshColor);
    refreshColor();
    connect(m_retry, &EButton::clicked, this, &EStatusView::retry);
    m_customEmpty = m_customErrorTitle = false;
    refresh();
}
EStatusView::State EStatusView::state() const
{
    return m_state;
}
QString EStatusView::stateName() const
{
    return m_stateName;
}
QString EStatusView::emptyText() const
{
    return m_emptyText;
}
QString EStatusView::errorText() const
{
    return m_errorText;
}
QString EStatusView::errorTitle() const
{
    return m_errorTitle;
}
QString EStatusView::retryText() const
{
    return m_retry->text();
}
QWidget *EStatusView::activeView() const
{
    return m_state == Loading ? m_loadingView
           : m_state == Empty ? static_cast<QWidget *>(m_empty)
           : m_state == Error ? static_cast<QWidget *>(m_error)
                              : m_normalView;
}
QSize EStatusView::sizeHint() const
{
    int desired = 0;
    if (m_state == Content)
        desired = m_content ? m_content->sizeHint().height() : 0;
    else if (m_state == Loading)
        desired = 32 + (m_loadingText->sizeHint().height() > 0 ? 16 + m_loadingText->sizeHint().height() : 0);
    else
    {
        auto *view         = activeView();
        const auto *column = view->layout();
        desired            = column->hasHeightForWidth() ? column->heightForWidth(width()) : view->sizeHint().height();
    }
    return QSize(360, qMax(120, desired));
}
void EStatusView::setContent(QWidget *content)
{
    if (m_content == content || (content && (content == this || content->isAncestorOf(this))))
        return;
    if (content && isAncestorOf(content) && (!m_content || !m_content->isAncestorOf(content)))
    {
        if (content->parentWidget() != this || content == m_normalView || content == m_loadingView ||
            content == m_empty || content == m_error)
            return;
    }
    QPointer<EStatusView> safe(this);
    QPointer<QWidget> previous = m_content, replacement = content;
    m_content = content;
    if (content)
        content->setParent(m_normalView);
    if (!safe)
        return;
    if (previous)
    {
        previous->setParent(nullptr);
        delete previous.data();
    }
    if (!safe || m_content != replacement)
        return;
    setState(Content);
}
void EStatusView::setStateName(const QString &state)
{
    QPointer<EStatusView> safe(this);
    setState(state == "loading" ? Loading : state == "empty" ? Empty : state == "error" ? Error : Content);
    if (safe)
        m_stateName = state;
}
void EStatusView::setEmptyText(const QString &text)
{
    m_customEmpty = true;
    m_emptyText   = text;
    m_empty->setDescription(text);
}
void EStatusView::setErrorText(const QString &text)
{
    m_errorText = text;
    m_error->setSubTitle(text);
}
void EStatusView::setErrorTitle(const QString &text)
{
    m_customErrorTitle = true;
    m_errorTitle       = text;
    m_error->setTitle(text);
}
void EStatusView::setRetryText(const QString &text)
{
    m_customRetry = true;
    m_retry->setText(text);
}
void EStatusView::setState(State state, const QString &message)
{
    m_state     = state;
    m_stateName = state == Loading ? "loading" : state == Empty ? "empty" : state == Error ? "error" : "normal";
    if (!message.isEmpty())
    {
        if (state == Loading)
        {
            m_customLoading = true;
            m_loadingText->setText(message);
        }
        else if (state == Empty)
            setEmptyText(message);
        else if (state == Error)
            setErrorText(message);
    }
    refresh();
}
bool EStatusView::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::LocaleChange)
    {
        if (!m_customEmpty)
        {
            m_emptyText = EConfigProvider::textFor(this, "NoData");
            m_empty->setDescription(m_emptyText);
        }
        if (!m_customErrorTitle)
        {
            m_errorTitle = EConfigProvider::textFor(this, "FailedToLoad");
            m_error->setTitle(m_errorTitle);
        }
        if (!m_customRetry)
            m_retry->setText(EConfigProvider::textFor(this, "Retry"));
        if (!m_customLoading)
            m_loadingText->setText(EConfigProvider::textFor(this, "Loading3"));
        refresh();
    }
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show)
        refresh();
    return result;
}
void EStatusView::refresh()
{
    QPointer<EStatusView> safe(this);
    const auto labelSize    = m_loadingText->sizeHint();
    const int loadingWidth  = qMax(32, labelSize.width());
    const int loadingHeight = 32 + (labelSize.height() > 0 ? 16 + labelSize.height() : 0);
    const QPoint loadingOrigin(qRound(width() / 2.) - qRound(loadingWidth / 2.),
                               qRound(height() / 2.) - qRound(loadingHeight / 2.));
    // The full-size backing view preserves rotating ink outside the loading column.
    m_loadingView->setGeometry(rect());
    if (!safe)
        return;
    m_spinner->move(loadingOrigin + QPoint(qRound(loadingWidth / 2.) - 16, 0));
    m_loadingText->setGeometry(QRect(loadingOrigin + QPoint(0, 48), labelSize));
    for (auto *view : {static_cast<QWidget *>(m_empty), static_cast<QWidget *>(m_error)})
    {
        const auto *column = view->layout();
        const int desired  = column->hasHeightForWidth() ? column->heightForWidth(width()) : view->sizeHint().height();
        view->setGeometry(0, qRound(height() / 2.) - qRound(desired / 2.), width(), desired);
        if (!safe)
            return;
    }
    m_normalView->setGeometry(rect());
    if (!safe)
        return;
    if (m_content)
        m_content->setGeometry(m_normalView->rect());
    if (!safe)
        return;
    m_loadingView->setVisible(m_state == Loading);
    m_empty->setVisible(m_state == Empty);
    m_error->setVisible(m_state == Error);
    m_normalView->setVisible(m_state == Content);
    if (m_content)
        m_content->show();
    if (safe)
        updateGeometry();
}
void EStatusView::drawOverflow(QPainter &painter, QWidget *host) const
{
    auto *view = activeView();
    if (!isVisibleTo(host) || !view || rect().contains(view->geometry()))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) || qobject_cast<const EClip *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    view->render(&painter, view->mapTo(host, QPoint()), {}, QWidget::DrawChildren);
    painter.restore();
}
EOrderList::EOrderList(QWidget *parent) : EContainer(parent), m_list(new EListbox(this))
{
    contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    m_list->setMultiple(true);
    m_list->setReorderable(true);
    const QStringList directions{"top", "up", "down", "bottom"};
    const QList<EIcons::IconType> icons{EIcons::IconType::ARROW_UP_TO_LINE,
                                        EIcons::IconType::ARROW_UP,
                                        EIcons::IconType::ARROW_DOWN,
                                        EIcons::IconType::ARROW_DOWN_TO_LINE};
    for (int index = 0; index < directions.size(); ++index)
    {
        auto *button = new EButton(this);
        button->setIconSource(int(icons[index]));
        button->setIconSize(18);
        button->setAccessibleName(directions[index]);
        button->setFixedSize(36, 36);
        button->setEnabled(false);
        m_buttons.append(button);
        connect(button, &EButton::clicked, this, [this, directions, index] { moveSelected(directions[index]); });
        connect(m_list,
                &EListbox::selectedValuesChanged,
                button,
                [button](const QVariantList &values) { button->setEnabled(!values.isEmpty()); });
    }
    positionContent();
    connect(m_list, &EListbox::selectedValuesChanged, this, &EOrderList::selectionChanged);
    connect(m_list,
            &EListbox::reorderRequested,
            this,
            [this]
            {
                if (m_notifying)
                    return;
                m_notifying = true;
                QTimer::singleShot(0,
                                   this,
                                   [this]
                                   {
                                       m_notifying = false;
                                       notifyReorder();
                                   });
            });
}
EListbox *EOrderList::view() const
{
    return m_list;
}
QSize EOrderList::sizeHint() const
{
    return QSize(340, 280);
}
QVariantList EOrderList::model() const
{
    return m_list->modelData();
}
QVariantList EOrderList::values() const
{
    return m_list->selectedValues();
}
QStringList EOrderList::items() const
{
    QStringList items;
    for (int index = 0; index < m_list->count(); ++index)
        items.append(m_list->item(index)->text());
    return items;
}
void EOrderList::setItems(const QStringList &items)
{
    QVariantList model;
    for (const auto &item : items)
        model.append(item);
    setModel(model);
}
void EOrderList::setModel(const QVariantList &model)
{
    m_list->setModelData(model);
}
void EOrderList::setValues(const QVariantList &values)
{
    m_list->setSelectedValues(values);
}
void EOrderList::setFilterable(bool enabled)
{
    m_list->setFilterable(enabled);
}
void EOrderList::setFilterText(const QString &text)
{
    m_list->setFilterText(text);
}
void EOrderList::setLabelKey(const QString &role)
{
    m_list->setLabelKey(role);
}
void EOrderList::setValueKey(const QString &role)
{
    m_valueKey = role;
    m_list->setValueKey(role);
}
bool EOrderList::move(int from, int to)
{
    return moveItem(from, to);
}
bool EOrderList::moveItem(int from, int to)
{
    return isEnabled() && m_list->reorder(from, to);
}
bool EOrderList::moveSelected(const QString &direction)
{
    if (!isEnabled() || !QStringList{"up", "down", "top", "bottom"}.contains(direction))
        return false;
    auto entries         = model();
    const auto selection = values();
    auto selected        = [&](const QVariant &raw)
    {
        const auto map = raw.toMap();
        const auto key = raw.userType() == QMetaType::QVariantMap ? map.value(m_valueKey, raw) : raw;
        for (const auto &value : selection)
            if (m_list->sameValue(value, key))
                return !EListbox::isTruthy(map.value("disabled"));
        return false;
    };
    if (direction == "top" || direction == "bottom")
    {
        QVariantList picked, rest;
        for (const auto &entry : entries)
        {
            if (EListbox::isTruthy(entry.toMap().value("disabled")))
                return false;
            (selected(entry) ? picked : rest).append(entry);
        }
        if (picked.isEmpty())
            return false;
        entries = direction == "top" ? picked + rest : rest + picked;
    }
    else
    {
        const bool down = direction == "down";
        for (int index = down ? entries.size() - 2 : 1; down ? index >= 0 : index < entries.size();
             index += down ? -1 : 1)
        {
            const int next = index + (down ? 1 : -1);
            if (selected(entries[index]) && !selected(entries[next]) &&
                !EListbox::isTruthy(entries[next].toMap().value("disabled")))
                entries.swapItemsAt(index, next);
        }
    }
    QPointer<EOrderList> guard(this);
    setModel(entries);
    if (guard)
        notifyReorder();
    return true;
}
void EOrderList::notifyReorder()
{
    QPointer<EOrderList> guard(this);
    emit modelChanged(model());
    if (guard)
        emit changed(items());
}

void EOrderList::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) || qobject_cast<const EClip *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    for (const auto &button : m_buttons)
        if (button && button->isVisible() && !rect().contains(button->geometry()))
            button->render(&painter, button->mapTo(host, QPoint()), {}, QWidget::DrawChildren);
    painter.restore();
}
void EOrderList::positionContent()
{
    QPointer<EOrderList> guard(this);
    m_list->setGeometry(0, 0, qMax(0, width() - 48), height());
    if (!guard)
        return;
    const int y        = qRound((height() - 162) / 2.);
    const auto buttons = m_buttons;
    for (int i = 0; i < buttons.size(); ++i)
    {
        if (buttons[i])
            buttons[i]->move(width() - 40, y + i * 42);
        if (!guard)
            return;
    }
    for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
        host->update();
}
void EOrderList::resizeEvent(QResizeEvent *event)
{
    QPointer<EOrderList> guard(this);
    EContainer::resizeEvent(event);
    if (guard)
        positionContent();
}

namespace
{
class TerminalInput : public EInput
{
public:
    explicit TerminalInput(QWidget *parent) : EInput(parent) {}

protected:
    bool event(QEvent *event) override
    {
        QPointer<TerminalInput> guard(this);
        const auto type    = event->type();
        const bool handled = EInput::event(event);
        if (guard && (type == QEvent::FocusIn || type == QEvent::FocusOut || type == QEvent::Resize))
            setTextMargins(-2, 0, 0, 0);
        return handled;
    }
};
class TerminalText : public EText
{
public:
    explicit TerminalText(QWidget *parent) : EText(parent) {}
    QSize sizeHint() const override { return QSize(width(), heightForWidth(width())); }
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override { return draw(nullptr, width); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setFont(font());
        painter.setPen(color());
        draw(&painter, width());
    }

private:
    int draw(QPainter *painter, int width) const
    {
        if (textFormat() != Qt::PlainText && Qt::mightBeRichText(text()))
        {
            QTextDocument document;
            document.setDocumentMargin(0);
            document.setDefaultFont(font());
            document.setUseDesignMetrics(true);
            auto option = document.defaultTextOption();
            option.setWrapMode(QTextOption::WrapAnywhere);
            document.setDefaultTextOption(option);
            document.setHtml(text());
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            // Qt 5 StyledText omits the extra leading added by QTextDocument.
            QTextCursor cursor(&document);
            cursor.select(QTextCursor::Document);
            auto blockFormat = cursor.blockFormat();
            blockFormat.setLineHeight(QFontMetrics(font()).height(), QTextBlockFormat::FixedHeight);
            cursor.mergeBlockFormat(blockFormat);
#endif
            document.setTextWidth(qMax(0, width));
            if (painter)
            {
                QAbstractTextDocumentLayout::PaintContext context;
                context.palette.setColor(QPalette::Text, color());
                document.documentLayout()->draw(painter, context);
            }
            return qCeil(document.size().height());
        }
        auto value = text();
        value.replace('\n', QChar::LineSeparator);
        QTextLayout layout(value, font());
        QTextOption option;
        option.setWrapMode(QTextOption::WrapAnywhere);
        option.setUseDesignMetrics(true);
        layout.setTextOption(option);
        layout.beginLayout();
        int height = 0;
        while (true)
        {
            auto line = layout.createLine();
            if (!line.isValid())
                break;
            line.setLineWidth(qMax(0, width));
            if (painter)
                EControlStyle::drawTextLine(*painter, line, QPointF(0, height));
            height += qCeil(line.height());
        }
        layout.endLayout();
        return height;
    }
};
QFont terminalFont()
{
    auto font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
#if defined(Q_OS_WIN) || defined(Q_OS_MACOS)
#ifdef Q_OS_WIN
    const auto family = QStringLiteral("Consolas");
#else
    const auto family = QStringLiteral("Menlo");
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    if (QFontDatabase::families().contains(family))
#else
    if (QFontDatabase().hasFamily(family))
#endif
        font.setFamily(family);
#endif
    font.setPixelSize(14);
    return font;
}
}
ETerminal::ETerminal(QWidget *parent)
    : EContainer(parent), m_rule(new QWidget(this)), m_input(new TerminalInput(this)), m_output(new EScrollbar(this)),
      m_promptLabel(new EText(this)), m_outputBody(new QWidget), m_welcomeLabel(new TerminalText(this))
{
    contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    static_cast<EInput *>(m_input)->setSurfaceVisible(false);
    m_input->setAccessibleName("Command");
    m_input->installEventFilter(this);
    m_welcomeLabel->setWordWrap(true);
    m_output->setWidgetResizable(false);
    m_output->setWidget(m_outputBody);
    m_rule->setAutoFillBackground(true);
    m_rule->raise();
    m_promptLabel->raise();
    m_input->raise();
    connect(m_input, &QLineEdit::returnPressed, this, [this] { execute(m_input->text()); });
    connect(m_input, &QLineEdit::textChanged, this, [this] { m_input->setTextMargins(-2, 0, 0, 0); });
    connect(ETheme::instance(), &ETheme::changed, this, &ETerminal::refreshStyle);
    refreshStyle();
}
bool ETerminal::busy() const
{
    return m_busy;
}
QSize ETerminal::sizeHint() const
{
    return QSize(480, 280);
}
QString ETerminal::prompt() const
{
    return m_prompt;
}
QString ETerminal::welcome() const
{
    return m_welcomeLabel->text();
}
QLineEdit *ETerminal::input() const
{
    return m_input;
}
int ETerminal::historyLimit() const
{
    return m_limit;
}
QVariantList ETerminal::entries() const
{
    return m_entries;
}
QStringList ETerminal::history() const
{
    return m_history;
}
void ETerminal::clear()
{
    QPointer<ETerminal> guard(this);
    ++m_generation;
    m_entries.clear();
    m_history.clear();
    m_cursor       = 0;
    m_busy         = false;
    m_pendingIndex = -1;
    m_input->setEnabled(true);
    if (guard)
        renderEntries();
}
void ETerminal::setPrompt(const QString &prompt)
{
    m_prompt = prompt;
    m_promptLabel->setText(prompt);
    renderEntries();
}
void ETerminal::setWelcome(const QString &welcome)
{
    m_welcomeLabel->setText(welcome);
    positionContent();
}
void ETerminal::setHistoryLimit(int limit)
{
    m_limit = limit;
}
void ETerminal::trimEntries()
{
    while (m_entries.size() > qMax(1, m_limit))
    {
        m_entries.removeFirst();
        --m_pendingIndex;
    }
}
void ETerminal::append(const QString &text)
{
    write(text);
}
void ETerminal::write(const QString &text, bool error)
{
    m_entries.append(QVariantMap{{"command", ""}, {"output", text}, {"error", error}});
    trimEntries();
    renderEntries();
}
bool ETerminal::historyAt(int delta)
{
    if (!isEnabled() || m_history.isEmpty())
        return false;
    QPointer<ETerminal> guard(this);
    m_cursor = int(qBound(qint64(0), qint64(m_cursor) + delta, qint64(m_history.size())));
    m_input->setText(m_cursor == m_history.size() ? QString() : m_history[m_cursor]);
    if (guard)
        m_input->setCursorPosition(m_input->text().size());
    return true;
}
void ETerminal::setCommandHandler(std::function<QVariant(const QString &)> handler)
{
    m_asyncHandler = {};
    m_handler      = std::move(handler);
}
void ETerminal::setAsyncCommandHandler(
    std::function<void(const QString &, std::function<void(const QString &, bool)>)> handler)
{
    m_handler      = {};
    m_asyncHandler = std::move(handler);
}
bool ETerminal::execute(const QString &input)
{
    const auto text = input.trimmed();
    if (!isEnabled() || m_busy || text.isEmpty())
        return false;
    if (text == "clear")
    {
        clear();
        return true;
    }
    m_history.append(text);
    while (m_history.size() > qMax(1, m_limit))
        m_history.removeFirst();
    m_cursor = m_history.size();
    m_entries.append(QVariantMap{{"command", text}, {"output", ""}, {"error", false}});
    trimEntries();
    m_pendingIndex = m_entries.size() - 1;
    QPointer<ETerminal> guard(this);
    const auto generation = ++m_generation;
    m_busy                = true;
    m_input->setEnabled(false);
    if (!guard || generation != m_generation)
        return true;
    renderEntries();
    if (!guard || generation != m_generation)
        return true;
    emit submitted(text);
    if (!guard || generation != m_generation)
        return true;
    emit command(text);
    if (!guard || generation != m_generation)
        return true;
    auto handler        = m_handler;
    auto asyncHandler   = m_asyncHandler;
    const auto finished = std::make_shared<bool>(false);
    auto finish         = [guard, generation, text, finished](const QString &output, bool error)
    {
        if (!guard || guard->m_generation != generation || *finished)
            return;
        *finished       = true;
        const int index = guard->m_pendingIndex;
        if (index >= 0 && index < guard->m_entries.size())
        {
            auto entry              = guard->m_entries[index].toMap();
            entry["output"]         = output;
            entry["error"]          = error;
            guard->m_entries[index] = entry;
        }
        guard->m_busy = false;
        guard->m_input->setEnabled(true);
        if (!guard || generation != guard->m_generation)
            return;
        guard->renderEntries();
        if (!guard || generation != guard->m_generation)
            return;
        emit guard->completed(text, output, error);
    };
    try
    {
        if (asyncHandler)
            asyncHandler(text, finish);
        else
            finish(handler                    ? handler(text).toString()
                   : text == "help"           ? "help, clear, echo <text>"
                   : text.startsWith("echo ") ? text.mid(5)
                                              : tr("Unknown command: %1").arg(text),
                   false);
    }
    catch (const std::exception &error)
    {
        finish(QString::fromUtf8(error.what()), true);
    }
    catch (...)
    {
        finish(tr("Command failed"), true);
    }
    if (guard)
        m_input->clear();
    return true;
}
void ETerminal::renderEntries()
{
    QPointer<ETerminal> guard(this);
    const auto revision = ++m_renderRevision;
    const auto previous = m_lines;
    m_lines.clear();
    for (const auto &line : previous)
    {
        delete line.data();
        if (!guard || revision != m_renderRevision)
            return;
    }
    const auto tokens = EControlStyle::tokens();
    for (const auto &raw : m_entries)
    {
        const auto entry   = raw.toMap();
        const auto command = entry.value("command").toString();
        bool first         = true;
        if (!command.isEmpty())
        {
            auto *line = new TerminalText(m_outputBody);
            line->setTextFormat(Qt::PlainText);
            line->setText(m_prompt + " " + command);
            line->setFont(terminalFont());
            line->setColor(ETheme::instance()->dark() ? QColor("#ffffff") : QColor("#141414"));
            line->setProperty("gapBefore", m_lines.isEmpty() ? 0 : 8);
            m_lines.append(line);
            first = false;
        }
        auto *line = new TerminalText(m_outputBody);
        line->setTextFormat(Qt::PlainText);
        line->setText(entry.value("output").toString());
        line->setFont(terminalFont());
        line->setColor(entry.value("error").toBool() ? EControlStyle::seed(int(EStyle::Danger)) : tokens.textSecondary);
        line->setProperty("gapBefore", m_lines.isEmpty() ? 0 : first ? 8 : 2);
        m_lines.append(line);
    }
    positionContent();
    if (guard)
        QTimer::singleShot(0, this, [this] { m_output->setScrollTop(m_output->verticalScrollBar()->maximum()); });
}
void ETerminal::positionContent()
{
    QPointer<ETerminal> guard(this);
    const int available     = qMax(0, width() - 32);
    const int welcomeHeight = m_welcomeLabel->text().isEmpty() ? 0 : m_welcomeLabel->heightForWidth(available);
    m_welcomeLabel->setGeometry(16, 16, available, welcomeHeight);
    if (!guard)
        return;
    m_welcomeLabel->setVisible(!m_welcomeLabel->text().isEmpty());
    if (!guard)
        return;
    const int inputY      = height() - 48;
    const auto promptSize = m_promptLabel->sizeHint();
    m_promptLabel->setGeometry(
        16, inputY + qFloor((32 - promptSize.height()) / 2.), promptSize.width(), promptSize.height());
    if (!guard)
        return;
    const int inputX = 24 + promptSize.width();
    m_input->setGeometry(inputX, inputY, qMax(0, width() - 16 - inputX), 32);
    if (!guard)
        return;
    m_rule->setGeometry(16, height() - 56, available, 1);
    const int top = 16 + (welcomeHeight ? welcomeHeight + 8 : 0);
    m_output->setGeometry(16, top, available, qMax(0, inputY - top - 8));
    if (!guard)
        return;
    int y = 0;
    for (const auto &line : m_lines)
    {
        if (!line)
            continue;
        y += line->property("gapBefore").toInt();
        const int lineHeight = line->heightForWidth(available);
        line->setGeometry(0, y, available, lineHeight);
        if (!guard)
            return;
        line->show();
        if (!guard)
            return;
        y += lineHeight;
    }
    m_outputBody->resize(available, y);
    update();
}
void ETerminal::refreshStyle()
{
    const auto font = terminalFont();
    m_input->setStyleSheet("QLineEdit{border:0;padding:0;min-height:0;max-height:16777215;background:transparent;}");
    m_input->setTextMargins(-2, 0, 0, 0);
    m_input->setFont(font);
    m_welcomeLabel->setFont(font);
    auto promptFont = font;
    promptFont.setBold(true);
    m_promptLabel->setFont(promptFont);
    m_promptLabel->setText(m_prompt);
    m_promptLabel->setColor(EControlStyle::seed(int(EStyle::Primary)));
    m_welcomeLabel->setColor(EControlStyle::tokens().textSecondary);
    auto palette = m_rule->palette();
    palette.setColor(QPalette::Window, EControlStyle::tokens().border);
    m_rule->setPalette(palette);
    renderEntries();
}
void ETerminal::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 6, tokens.surface, tokens.border);
}
void ETerminal::resizeEvent(QResizeEvent *event)
{
    QPointer<ETerminal> guard(this);
    EContainer::resizeEvent(event);
    if (guard)
        positionContent();
}
bool ETerminal::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_input && event->type() == QEvent::KeyPress)
    {
        const int key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Up || key == Qt::Key_Down)
            return historyAt(key == Qt::Key_Up ? -1 : 1);
    }
    return EContainer::eventFilter(object, event);
}

EInplace::EInplace(QWidget *parent) : QWidget(parent), m_close(new ETextButton(this)), m_display(new ETextButton(this))
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_close->setIconSize(16);
    m_close->setIconSource(int(EIcons::IconType::XMARK));
    m_close->setAccessibleName(EConfigProvider::textFor(this, "Close"));
    m_close->setFixedSize(32, 32);
    connect(m_display, &ETextButton::clicked, this, [this] { open(); });
    connect(m_close, &ETextButton::clicked, this, [this] { close(); });
    refresh();
}
bool EInplace::active() const
{
    return m_active;
}
bool EInplace::closable() const
{
    return m_closable;
}
QString EInplace::text() const
{
    return m_text;
}
QWidget *EInplace::item() const
{
    return m_active ? m_editor.data() : nullptr;
}
void EInplace::setText(const QString &text)
{
    m_display->setText(text);
    m_text = text;
}
void EInplace::setClosable(bool closable)
{
    m_closable = closable;
    refresh();
}
void EInplace::setActive(bool active)
{
    if (active)
    {
        if (!m_active)
            activateEditor();
    }
    else
        close();
}
QSize EInplace::sizeHint() const
{
    QPointer<const EInplace> safe(this);
    QWidget *view      = m_active ? item() ? item() : m_display : m_customDisplay ? m_customDisplay.data() : m_display;
    const auto minimum = view->minimumSize();
    const auto hint    = view->sizeHint().expandedTo(minimum);
    if (!safe)
        return {};
    return QSize(hint.width() + (m_active && item() && m_closable ? 40 : 0), qMax(32, hint.height()));
}
void EInplace::setDisplayWidget(QWidget *widget)
{
    if (m_customDisplay == widget || widget && (widget == this || widget->isAncestorOf(this) || widget == m_display ||
                                                widget == m_close || widget == m_editor))
        return;
    QPointer<EInplace> safe(this);
    QPointer<QWidget> previous = m_customDisplay, replacement = widget;
    m_customDisplay = widget;
    if (widget)
    {
        widget->setParent(this);
        if (!safe)
            return;
        if (replacement)
        {
            replacement->installEventFilter(this);
            for (auto *child : replacement->findChildren<QWidget *>())
                child->installEventFilter(this);
            replacement->setCursor(Qt::PointingHandCursor);
        }
    }
    if (previous)
    {
        previous->setParent(nullptr);
        delete previous.data();
    }
    if (safe && m_customDisplay == replacement)
        refresh();
}
void EInplace::setEditorFactory(std::function<QWidget *(QWidget *)> factory)
{
    m_factory = std::move(factory);
    ++m_revision;
    if (m_active && !m_creating)
    {
        QPointer<EInplace> safe(this);
        const auto previous = m_editor;
        m_editor            = nullptr;
        if (previous)
        {
            previous->hide();
            if (!safe)
                return;
            if (previous)
                previous->deleteLater();
        }
        createEditor();
        if (safe)
            refresh();
    }
}
bool EInplace::createEditor()
{
    if (m_creating)
        return false;
    QPointer<EInplace> safe(this);
    m_creating = true;
    while (safe)
    {
        const auto revision = m_revision;
        const auto factory  = m_factory;
        if (!factory)
        {
            m_creating = false;
            return true;
        }
        QPointer<QWidget> editor;
        try
        {
            editor = factory(this);
        }
        catch (...)
        {
            if (safe)
                m_creating = false;
            return false;
        }
        if (!safe)
        {
            if (editor && !editor->parentWidget())
                delete editor.data();
            return false;
        }
        if (editor == this ||
            editor && (editor->isAncestorOf(this) || editor == m_close || editor == m_display ||
                       editor == m_customDisplay || m_customDisplay && m_customDisplay->isAncestorOf(editor)))
        {
            m_creating = false;
            return false;
        }
        if (revision != m_revision)
        {
            if (editor)
                delete editor.data();
            continue;
        }
        m_editor = editor;
        if (editor)
        {
            editor->setParent(this);
            if (!safe)
                return false;
            if (editor)
            {
                editor->installEventFilter(this);
                for (auto *child : editor->findChildren<QWidget *>())
                    child->installEventFilter(this);
            }
        }
        m_creating = false;
        return editor;
    }
    return false;
}
bool EInplace::open()
{
    return isEnabled() && !m_active && activateEditor();
}
bool EInplace::activateEditor()
{
    if (m_creating)
        return false;
    QPointer<EInplace> safe(this);
    if (!createEditor())
        return false;
    m_active = true;
    refresh();
    if (!safe)
        return true;
    emit opened();
    if (!safe)
        return true;
    const QPointer<QWidget> editor = item();
    QTimer::singleShot(0,
                       this,
                       [safe, editor]
                       {
                           if (!safe || !safe->active() || !editor || safe->item() != editor)
                               return;
                           editor->setFocus(Qt::OtherFocusReason);
                       });
    return true;
}
bool EInplace::close()
{
    if (!m_active)
        return false;
    m_active = false;
    QPointer<EInplace> safe(this);
    const auto previous = m_editor;
    m_editor            = nullptr;
    if (previous)
    {
        previous->hide();
        if (!safe)
            return true;
        if (previous)
            previous->deleteLater();
    }
    m_display->setText(m_text);
    refresh();
    if (safe)
        emit closed();
    return true;
}
void EInplace::refresh()
{
    QPointer<EInplace> safe(this);
    m_display->setGeometry(rect());
    if (m_customDisplay)
        m_customDisplay->setGeometry(rect());
    if (!safe)
        return;
    if (m_editor)
    {
        const auto hint = m_editor->sizeHint();
        if (!safe)
            return;
        if (m_editor)
            m_editor->setGeometry(0, 0, qMax(0, width() - (m_closable ? 40 : 0)), qMax(0, hint.height()));
    }
    if (!safe)
        return;
    m_close->move(width() - 32, 0);
    m_display->setVisible(!m_active && !m_customDisplay);
    if (m_customDisplay)
        m_customDisplay->setVisible(!m_active);
    if (!safe)
        return;
    if (m_editor)
        m_editor->setVisible(m_active);
    if (!safe)
        return;
    m_close->setVisible(m_active && m_closable);
    updateGeometry();
}
bool EInplace::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
        refresh();
    return result;
}
void EInplace::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) || qobject_cast<const EClip *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    for (auto *view : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        if (view->isVisible() && !rect().contains(view->geometry()))
            view->render(&painter, view->mapTo(host, QPoint()), {}, QWidget::DrawChildren);
    painter.restore();
}
void EInplace::keyPressEvent(QKeyEvent *event)
{
    if (m_active && event->key() == Qt::Key_Escape)
    {
        close();
        event->accept();
    }
    else
        QWidget::keyPressEvent(event);
}
bool EInplace::eventFilter(QObject *object, QEvent *event)
{
    auto *widget = qobject_cast<QWidget *>(object);
    if (m_customDisplay && widget && (widget == m_customDisplay || m_customDisplay->isAncestorOf(widget)) &&
        event->type() == QEvent::MouseButtonRelease && static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
        return open();
    return QWidget::eventFilter(object, event);
}
EDeferred::EDeferred(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           watchAncestors();
                           updateActivation();
                       });
}
bool EDeferred::once() const
{
    return m_once;
}
bool EDeferred::loaded() const
{
    return m_status == Ready;
}
bool EDeferred::activated() const
{
    return m_active;
}
EDeferred::Status EDeferred::status() const
{
    return m_status;
}
qreal EDeferred::margin() const
{
    return m_margin;
}
QWidget *EDeferred::item() const
{
    return m_item;
}
QWidget *EDeferred::viewport() const
{
    return m_viewport;
}
bool EDeferred::asynchronous() const
{
    return m_async;
}
int EDeferred::placeholderHeight() const
{
    return m_placeholder;
}
QSize EDeferred::sizeHint() const
{
    return m_item ? m_item->sizeHint() : QSize(240, m_placeholder);
}
void EDeferred::setStatus(Status status)
{
    if (m_status == status)
        return;
    m_status = status;
    for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
        host->update();
    emit statusChanged(status);
}
void EDeferred::setOnce(bool once)
{
    m_once = once;
}
void EDeferred::setMargin(qreal margin)
{
    if (!std::isfinite(margin))
        return;
    m_margin = margin;
    scheduleCheck();
}
void EDeferred::setPlaceholderHeight(int height)
{
    m_placeholder = qMax(0, height);
    updateGeometry();
}
void EDeferred::setAsynchronous(bool asynchronous)
{
    m_async = asynchronous;
}
void EDeferred::setViewport(QWidget *viewport)
{
    m_viewport = viewport;
    watchAncestors();
    scheduleCheck();
}
void EDeferred::setFactory(std::function<QWidget *()> factory)
{
    m_factory = std::move(factory);
    QPointer<EDeferred> safe(this);
    const bool active = m_active;
    setActivated(false);
    if (safe && active)
        setActivated(true);
    else if (safe)
        scheduleCheck();
}
void EDeferred::reset()
{
    QPointer<EDeferred> guard(this);
    setActivated(false);
    if (guard)
        updateActivation();
}
void EDeferred::setActivated(bool activated)
{
    if (m_active == activated)
        return;
    m_active              = activated;
    const auto generation = ++m_generation;
    if (!activated)
    {
        const auto previous = m_item;
        m_item              = nullptr;
        QPointer<EDeferred> safe(this);
        if (previous)
        {
            previous->setParent(nullptr);
            delete previous.data();
        }
        if (safe && generation == m_generation && !m_active)
        {
            updateGeometry();
            setStatus(Null);
        }
        return;
    }
    if (!m_factory)
        return;
    QPointer<EDeferred> guard(this);
    setStatus(Loading);
    if (!guard || generation != m_generation)
        return;
    if (m_async)
        QTimer::singleShot(0,
                           this,
                           [this, generation]
                           {
                               if (generation == m_generation && m_active)
                                   createContent();
                           });
    else
        createContent();
}
void EDeferred::createContent()
{
    const auto factory    = m_factory;
    const auto generation = m_generation;
    QPointer<EDeferred> guard(this);
    QPointer<QWidget> content;
    try
    {
        content = factory ? factory() : nullptr;
    }
    catch (...)
    {
    }
    if (!guard)
    {
        if (content && !content->parentWidget())
            delete content.data();
        return;
    }
    if (generation != m_generation || !m_active)
    {
        if (content && content != this && !content->isAncestorOf(this))
            content->deleteLater();
        return;
    }
    if (!content || content == this || content->isAncestorOf(this))
    {
        setStatus(Error);
        return;
    }
    m_item = content;
    content->setParent(this);
    if (!guard || !content || generation != m_generation)
        return;
    positionContent();
    if (!guard || !content || generation != m_generation)
        return;
    content->show();
    if (!guard || !content || generation != m_generation)
        return;
    updateGeometry();
    setStatus(Ready);
    if (guard && generation == m_generation)
        emit contentLoaded();
}
bool EDeferred::inViewport() const
{
    if (!isVisible() || width() <= 0 || height() <= 0)
        return false;
    auto intersects = [this](QWidget *view)
    {
        if (!view || !view->isVisible())
            return false;
        const auto origin = view->mapFromGlobal(mapToGlobal(QPoint(0, 0)));
        return QRectF(origin, size())
            .intersects(QRectF(view->rect()).adjusted(-m_margin, -m_margin, m_margin, m_margin));
    };
    if (m_viewport && !intersects(m_viewport))
        return false;
    for (auto *ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
    {
        if (!ancestor->isVisible())
            return false;
        const bool clips = ancestor->isWindow() || ancestor == m_viewport || qobject_cast<EClip *>(ancestor) ||
                           !ancestor->mask().isEmpty() || !qobject_cast<EContainer *>(ancestor);
        if (clips && !intersects(ancestor))
            return false;
    }
    return true;
}
void EDeferred::updateActivation()
{
    const bool inside = inViewport();
    m_inside          = inside;
    QPointer<EDeferred> guard(this);
    if (inside)
    {
        setActivated(true);
        if (guard)
            emit entered();
    }
    else
    {
        if (!m_once)
            setActivated(false);
        if (guard)
            emit exited();
    }
}
void EDeferred::positionContent()
{
    const auto content = m_item;
    if (!content)
        return;
    QPointer<EDeferred> safe(this);
    const int minimum = content->minimumHeight();
    const int maximum = content->maximumHeight();
    const int desired = content->hasHeightForWidth() ? content->heightForWidth(width()) : content->sizeHint().height();
    if (safe && content)
        content->setGeometry(0, 0, width(), qBound(minimum, desired, maximum));
    if (safe)
        for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
            host->update();
}
void EDeferred::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host) || !m_item || rect().contains(m_item->geometry()))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) || qobject_cast<const EClip *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    m_item->render(&painter, m_item->mapTo(host, QPoint()), {}, QWidget::DrawChildren);
    painter.restore();
}
void EDeferred::watchAncestors()
{
    for (const auto &widget : m_watched)
        if (widget)
            widget->removeEventFilter(this);
    m_watched.clear();
    for (auto *ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
        m_watched.append(ancestor);
    for (auto *ancestor = m_viewport.data(); ancestor && ancestor != this && !m_watched.contains(ancestor);
         ancestor       = ancestor->parentWidget())
        m_watched.append(ancestor);
    for (const auto &widget : m_watched)
        widget->installEventFilter(this);
}
void EDeferred::scheduleCheck()
{
    if (m_pending)
        return;
    m_pending = true;
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           m_pending = false;
                           if (m_inside != inViewport())
                               updateActivation();
                       });
}
bool EDeferred::event(QEvent *event)
{
    QPointer<EDeferred> safe(this);
    const auto type    = event->type();
    const bool handled = EContainer::event(event);
    if (!safe)
        return handled;
    if (type == QEvent::LayoutRequest || type == QEvent::Resize)
        positionContent();
    if (!safe)
        return handled;
    if (type == QEvent::ParentChange)
        watchAncestors();
    if (type == QEvent::Show || type == QEvent::Hide || type == QEvent::Move || type == QEvent::Resize ||
        type == QEvent::ParentChange)
    {
        for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
            host->update();
        scheduleCheck();
    }
    return handled;
}
bool EDeferred::eventFilter(QObject *object, QEvent *event)
{
    const auto type = event->type();
    if (type == QEvent::Show || type == QEvent::Hide || type == QEvent::Move || type == QEvent::Resize ||
        type == QEvent::LayoutRequest)
        scheduleCheck();
    if (type == QEvent::ParentChange)
        QTimer::singleShot(0,
                           this,
                           [this]
                           {
                               watchAncestors();
                               scheduleCheck();
                           });
    return EContainer::eventFilter(object, event);
}
EInfiniteScroll::EInfiniteScroll(QWidget *parent)
    : EScrollbar(parent), m_flick(new QPropertyAnimation(verticalScrollBar(), "value", this))
{
    viewport()->installEventFilter(this);
    m_flick->setEasingCurve(QEasingCurve::OutQuad);
    m_throttle.setSingleShot(true);
    connect(&m_throttle, &QTimer::timeout, this, [this] { checkLoad(); });
    connect(verticalScrollBar(),
            &QScrollBar::valueChanged,
            this,
            [this](int value)
            {
                if (value > verticalScrollBar()->minimum())
                    m_interacted = true;
                queueCheck();
            });
    connect(verticalScrollBar(), &QScrollBar::rangeChanged, this, [this] { queueCheck(); });
    connect(ETheme::instance(), &ETheme::changed, this, &EInfiniteScroll::refreshFooter);
    rebuild();
}
int EInfiniteScroll::delay() const
{
    return m_delay;
}
QSize EInfiniteScroll::sizeHint() const
{
    return QSize(320, 260);
}
int EInfiniteScroll::distance() const
{
    return m_distance;
}
bool EInfiniteScroll::loading() const
{
    return m_loading;
}
bool EInfiniteScroll::finished() const
{
    return m_finished;
}
bool EInfiniteScroll::immediate() const
{
    return m_immediate;
}
QVariantList EInfiniteScroll::model() const
{
    return m_model;
}
bool EInfiniteScroll::nearEnd() const
{
    return verticalScrollBar()->value() >= verticalScrollBar()->maximum() - qMax(0, m_distance);
}
void EInfiniteScroll::setDelay(int delay)
{
    m_delay = delay;
    queueCheck();
}
void EInfiniteScroll::setDistance(int distance)
{
    m_distance = distance;
    queueCheck();
}
void EInfiniteScroll::setLoading(bool loading)
{
    m_loading = loading;
    refreshFooter();
    if (!loading)
        queueCheck();
}
void EInfiniteScroll::setFinished(bool finished)
{
    m_finished = finished;
    refreshFooter();
    if (!finished)
        queueCheck();
}
void EInfiniteScroll::setImmediate(bool immediate)
{
    m_immediate = immediate;
    queueCheck();
}
void EInfiniteScroll::finishLoad(bool done)
{
    m_finished = done;
    setLoading(false);
}
bool EInfiniteScroll::checkLoad()
{
    if (!isEnabled() || !isVisible() || m_loading || m_finished || viewport()->height() <= 0 || !nearEnd())
        return false;
    if (!m_immediate && !m_interacted && verticalScrollBar()->value() <= verticalScrollBar()->minimum())
        return false;
    const auto now       = QDateTime::currentMSecsSinceEpoch();
    const auto remaining = qint64(qMax(0, m_delay)) - (now - m_lastLoad);
    if (m_lastLoad >= 0 && remaining > 0)
    {
        m_throttle.start(int(qMin(remaining, qint64(INT_MAX))));
        return false;
    }
    m_throttle.stop();
    m_lastLoad = now;
    m_loading  = true;
    refreshFooter();
    emit loadMore();
    return true;
}
void EInfiniteScroll::setModel(const QVariantList &model)
{
    if (m_model == model)
        return;
    m_model = model;
    rebuild();
}
void EInfiniteScroll::appendItems(const QVariantList &items)
{
    m_model.append(items);
    rebuild();
}
void EInfiniteScroll::setItemFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuild();
}
void EInfiniteScroll::rebuild()
{
    const int position    = m_loading ? verticalScrollBar()->value() : 0;
    const auto generation = ++m_generation;
    QPointer<EInfiniteScroll> guard(this);
    QPointer<QWidget> body(new QWidget(this));
    auto *column = new QVBoxLayout(body);
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(0);
    column->setAlignment(Qt::AlignTop);
    const auto factory = m_factory;
    const auto entries = m_model;
    const auto current = [&] { return guard && body && generation == m_generation; };
    for (int index = 0; index < entries.size(); ++index)
    {
        QPointer<QWidget> item;
        try
        {
            item = factory ? factory(entries[index], index, body) : nullptr;
        }
        catch (...)
        {
        }
        if (!current())
        {
            if (item && !item->parentWidget())
                delete item.data();
            delete body.data();
            return;
        }
        if (!item || item == this || item == body || item == viewport() || item == widget() || item->isAncestorOf(this))
        {
            const auto raw        = entries[index];
            const auto value      = raw.userType() == QMetaType::QVariantMap ? raw.toMap().value("label") : raw;
            const auto json       = QJsonValue::fromVariant(value);
            const bool emptyLabel = raw.userType() == QMetaType::QVariantMap &&
                                    (json.isBool() && !json.toBool() || json.isDouble() && json.toDouble() == 0);
            auto *text = new EText(emptyLabel ? QString() : value.toString(), body);
            text->setMargin(12);
            auto font = text->font();
            font.setPixelSize(14);
            text->setFont(font);
            text->setColor(EControlStyle::tokens().textRegular);
            connect(ETheme::instance(),
                    &ETheme::changed,
                    text,
                    [text] { text->setColor(EControlStyle::tokens().textRegular); });
            item = text;
        }
        auto policy = item->sizePolicy();
        policy.setVerticalPolicy(QSizePolicy::Minimum);
        item->setSizePolicy(policy);
        if (!current())
        {
            delete body.data();
            return;
        }
        column->addWidget(item);
        if (!current())
        {
            delete body.data();
            return;
        }
    }
    QPointer<EText> footer(new EText(body));
    footer->setAlignment(Qt::AlignCenter);
    footer->setMargin(12);
    auto font = footer->font();
    font.setPixelSize(14);
    footer->setFont(font);
    column->addWidget(footer);
    QPointer<QWidget> previous(takeWidget());
    delete previous.data();
    if (!current())
    {
        delete body.data();
        return;
    }
    m_footer = footer;
    refreshFooter();
    setWidget(body);
    if (!current())
        return;
    column->activate();
    if (!current())
        return;
    const auto hint = body->sizeHint();
    if (!current())
        return;
    body->resize(qMax(viewport()->width(), hint.width()), hint.height());
    if (!current())
        return;
    verticalScrollBar()->setValue(position);
    if (current())
        queueCheck();
}
void EInfiniteScroll::refreshFooter()
{
    if (!m_footer)
        return;
    m_footer->setText(m_loading    ? EConfigProvider::textFor(this, "Loading3")
                      : m_finished ? EConfigProvider::textFor(this, "NoMoreData")
                                   : QString());
    m_footer->setColor(EControlStyle::tokens().textSecondary);
    m_footer->show();
}
void EInfiniteScroll::queueCheck()
{
    if (m_pending)
        return;
    m_pending = true;
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           m_pending = false;
                           checkLoad();
                       });
}
bool EInfiniteScroll::event(QEvent *event)
{
    QPointer<EInfiniteScroll> guard(this);
    const auto type    = event->type();
    const bool handled = EScrollbar::event(event);
    if (!guard)
        return handled;
    if (type == QEvent::LocaleChange)
        refreshFooter();
    if (type == QEvent::Show || type == QEvent::Resize || type == QEvent::EnabledChange)
        queueCheck();
    return handled;
}
bool EInfiniteScroll::eventFilter(QObject *object, QEvent *event)
{
    if (object != viewport() || !isEnabled())
        return EScrollbar::eventFilter(object, event);
    const auto type = event->type();
    if (type != QEvent::MouseButtonPress && type != QEvent::MouseMove && type != QEvent::MouseButtonRelease)
        return EScrollbar::eventFilter(object, event);
    auto *mouse = static_cast<QMouseEvent *>(event);
    if (type == QEvent::MouseButtonPress && mouse->button() == Qt::LeftButton)
    {
        m_flick->stop();
        m_press = m_lastPoint = mouse->pos();
        m_pressPosition       = scrollTop();
        m_dragStage           = 0;
        m_pressed             = true;
        m_dragTime            = mouse->timestamp();
        m_velocities.clear();
        return true;
    }
    if (!m_pressed)
        return EScrollbar::eventFilter(object, event);
    if (type == QEvent::MouseMove && mouse->buttons().testFlag(Qt::LeftButton))
    {
        const auto elapsed = mouse->timestamp() - m_dragTime;
        if (!elapsed)
            return true;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const qreal velocity = -mouse->point(0).velocity().y();
#else
        const qreal velocity = (m_lastPoint.y() - mouse->pos().y()) * 1000. / elapsed;
#endif
        m_velocities.append(qBound(-2500., velocity, 2500.));
        if (m_velocities.size() > 3)
            m_velocities.removeFirst();
        m_lastPoint = mouse->pos();
        m_dragTime  = mouse->timestamp();
        if (qAbs(mouse->pos().y() - m_press.y()) > QApplication::startDragDistance() || m_dragStage)
        {
            // Flickable first acquires the grab, then establishes the drag origin.
            if (m_dragStage < 2)
            {
                m_dragOrigin = mouse->pos().y();
                ++m_dragStage;
                m_interacted = true;
            }
            else
            {
                setScrollTop(m_pressPosition + m_dragOrigin - mouse->pos().y());
            }
        }
        return true;
    }
    if (type == QEvent::MouseButtonRelease && mouse->button() == Qt::LeftButton)
    {
        m_pressed = false;
        if (m_dragStage < 2 || mouse->timestamp() - m_dragTime >= 100 || m_velocities.isEmpty())
            return true;
        qreal velocity = 0;
        for (auto value : m_velocities)
            velocity += value;
        velocity /= m_velocities.size();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        if (mouse->device()->capabilities().testFlag(QInputDevice::Capability::Velocity))
            velocity = -mouse->point(0).velocity().y();
#endif
        if (qAbs(velocity) <= 75 || qAbs(mouse->pos().y() - m_press.y()) <= 15)
            return true;
        const qreal distance = velocity * qAbs(velocity) / 3000.;
        const int target     = qBound(0, qRound(scrollTop() + distance), verticalScrollBar()->maximum());
        const int duration   = int(2000. * qAbs(target - scrollTop()) / qAbs(velocity));
        m_flick->setStartValue(scrollTop());
        m_flick->setEndValue(target);
        m_flick->setDuration(duration);
        m_flick->start();
        return true;
    }
    return EScrollbar::eventFilter(object, event);
}
}
