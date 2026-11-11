#include <QShowEvent>
#include <QSignalBlocker>

#include "EFeedback.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
class EMessageBox::State
{
public:
    EIcon *icon;
    EText *error;
    EInput *input;
    ETextArea *area;
    int iconSource   = 0;
    bool showInput   = false;
    bool completed   = true;
    bool richText    = false;
    bool distinguish = false;
    QString value;
    QString type   = QStringLiteral("text");
    QString action = QStringLiteral("close");
    QRegularExpression pattern;
    EStyle style = EStyle::Default;
    std::function<QVariant(const QString &)> validator;
    std::function<void(const QString &, const QString &)> callback;
};
EMessageBox::EMessageBox(QWidget *parent) : EDialog(parent), m_message(new State)
{
    m_message->icon = new EIcon(bodyWidget());
    m_message->icon->setIconSize(28);
    m_message->icon->setFixedSize(28, m_message->icon->sizeHint().height());
    static_cast<QVBoxLayout *>(bodyWidget()->layout())->insertWidget(0, m_message->icon);
    m_message->input = new EInput(bodyWidget());
    m_message->area  = new ETextArea(bodyWidget());
    cancelButton()->setMinimumWidth(0);
    confirmButton()->setMinimumWidth(0);
    m_message->error = new EText(bodyWidget());
    m_message->error->setWordWrap(true);
    for (auto *widget : {static_cast<QWidget *>(m_message->input),
                         static_cast<QWidget *>(m_message->area),
                         static_cast<QWidget *>(m_message->error)})
        setContent(widget);
    connect(m_message->input, &QLineEdit::textChanged, this, &EMessageBox::setInputValue);
    connect(m_message->area, &QTextEdit::textChanged, this, [this] { setInputValue(m_message->area->toPlainText()); });
    connect(m_message->input, &QLineEdit::returnPressed, this, &EMessageBox::accept);
    connect(this, &QDialog::accepted, this, [this] { emit confirmed(inputValue()); });
    connect(this, &QDialog::rejected, this, &EMessageBox::canceled);
    connect(this,
            &EDialog::closed,
            this,
            [this]
            {
                if (m_message->completed)
                    return;
                m_message->completed = true;
                const auto value     = inputValue();
                const auto rawAction = closeAction();
                const auto action =
                    rawAction == "close" && !distinguishCancelAndClose() ? QStringLiteral("cancel") : rawAction;
                const auto callback = m_message->callback;
                QPointer<EMessageBox> guard(this);
                emit completed(action, value);
                if (!guard || !callback)
                    return;
                try
                {
                    callback(value, action);
                }
                catch (...)
                {
                    if (guard)
                        emit loadFailed(QStringLiteral("Message callback failed"));
                }
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EMessageBox::refreshMessage);
    setTextFormat(Qt::PlainText);
    refreshMessage();
}
bool EMessageBox::showInput() const
{
    return m_message->showInput;
}
bool EMessageBox::roundButton() const
{
    return confirmButton()->round();
}
bool EMessageBox::cancelButtonLoading() const
{
    return cancelButton()->loading();
}
bool EMessageBox::confirmButtonLoading() const
{
    return confirmButton()->loading();
}
bool EMessageBox::distinguishCancelAndClose() const
{
    return m_message->distinguish;
}
bool EMessageBox::dangerouslyUseHTMLString() const
{
    return m_message->richText;
}
int EMessageBox::iconSource() const
{
    return m_message->iconSource;
}
ESize EMessageBox::buttonSize() const
{
    return confirmButton()->controlSize();
}
EStyle EMessageBox::styleType() const
{
    return m_message->style;
}
EStyle EMessageBox::cancelStyleType() const
{
    return cancelButton()->styleType();
}
QString EMessageBox::inputType() const
{
    return m_message->type;
}
QString EMessageBox::inputValue() const
{
    return m_message->value;
}
QString EMessageBox::inputPlaceholder() const
{
    return m_message->input->placeholderText();
}
QString EMessageBox::inputErrorMessage() const
{
    return m_message->error->text();
}
QWidget *EMessageBox::inputWidget() const
{
    return inputType() == "textarea" ? static_cast<QWidget *>(m_message->area) : m_message->input;
}
void EMessageBox::setShowInput(bool show)
{
    m_message->showInput = show;
    refreshMessage();
}
void EMessageBox::setRoundButton(bool round)
{
    confirmButton()->setRound(round);
    cancelButton()->setRound(round);
}
void EMessageBox::setButtonSize(ESize size)
{
    confirmButton()->setSize(size);
    cancelButton()->setSize(size);
}
void EMessageBox::setStyleType(EStyle style)
{
    m_message->style = style;
    refreshMessage();
}
void EMessageBox::setCancelStyleType(EStyle style)
{
    cancelButton()->setStyleType(style);
}
void EMessageBox::setIconSource(int icon)
{
    m_message->iconSource = icon;
    refreshMessage();
}
void EMessageBox::setInputType(const QString &type)
{
    if (!QStringList{"text", "textarea", "password", "number", "email", "tel", "url"}.contains(type))
        return;
    m_message->type = type;
    refreshMessage();
}
void EMessageBox::setInputValue(const QString &value)
{
    m_message->value = value;
    const QSignalBlocker inputBlock(m_message->input), areaBlock(m_message->area);
    if (m_message->input->text() != value)
        m_message->input->setText(value);
    if (m_message->area->toPlainText() != value)
        m_message->area->setPlainText(value);
}
void EMessageBox::setInputPlaceholder(const QString &text)
{
    m_message->input->setPlaceholderText(text);
    m_message->area->setPlaceholderText(text);
}
void EMessageBox::setInputErrorMessage(const QString &message)
{
    m_message->error->setText(message);
    m_message->error->setVisible(!message.isEmpty());
    m_message->input->setValidationState(message.isEmpty() ? 0 : 3, message);
}
void EMessageBox::setInputPattern(const QRegularExpression &pattern)
{
    m_message->pattern = pattern;
}
void EMessageBox::setCancelButtonLoading(bool loading)
{
    cancelButton()->setLoading(loading);
}
void EMessageBox::setConfirmButtonLoading(bool loading)
{
    confirmButton()->setLoading(loading);
}
void EMessageBox::setCancelButtonLoadingIcon(int icon)
{
    cancelButton()->setLoadingIconSource(icon);
}
void EMessageBox::setConfirmButtonLoadingIcon(int icon)
{
    confirmButton()->setLoadingIconSource(icon);
}
void EMessageBox::setDistinguishCancelAndClose(bool distinguish)
{
    m_message->distinguish = distinguish;
}
void EMessageBox::setDangerouslyUseHTMLString(bool richText)
{
    m_message->richText = richText;
    setTextFormat(richText ? Qt::RichText : Qt::PlainText);
}
void EMessageBox::setInputValidator(std::function<QVariant(const QString &)> validator)
{
    m_message->validator = std::move(validator);
}
void EMessageBox::setCallback(std::function<void(const QString &, const QString &)> callback)
{
    m_message->callback = std::move(callback);
}
void EMessageBox::setBeforeCloseHandler(std::function<bool(const QString &, EMessageBox *)> handler)
{
    EDialog::setBeforeClose([this, handler] { return !handler || handler(m_message->action, this); });
}
void EMessageBox::setAsyncBeforeCloseHandler(
    std::function<void(const QString &, EMessageBox *, std::function<void(bool)>)> handler)
{
    EDialog::setAsyncBeforeClose(
        [this, handler](std::function<void(bool)> done)
        {
            if (handler)
                handler(m_message->action, this, std::move(done));
            else
                done(true);
        });
}
void EMessageBox::refreshMessage()
{
    const auto source = iconSource() > 0
                            ? iconSource()
                            : int(styleType() == EStyle::Success   ? EIcons::IconType::CIRCLE_CHECK_FILL
                                  : styleType() == EStyle::Danger  ? EIcons::IconType::CIRCLE_XMARK_FILL
                                  : styleType() == EStyle::Warning ? EIcons::IconType::TRIANGLE_EXCLAMATION_FILL
                                                                   : EIcons::IconType::CIRCLE_Info_FILL);
    m_message->icon->setIconSource(source);
    m_message->icon->setColor(EControlStyle::seed(int(styleType())));
    m_message->icon->setVisible(iconSource() > 0 || styleType() != EStyle::Default);
    m_message->error->setColor(EControlStyle::seed(int(EStyle::Danger)));
    m_message->error->setVisible(!inputErrorMessage().isEmpty());
    m_message->input->setVisible(showInput() && inputType() != "textarea");
    m_message->area->setVisible(showInput() && inputType() == "textarea");
    m_message->input->setEchoMode(inputType() == "password" ? QLineEdit::Password : QLineEdit::Normal);
    m_message->input->setInputMethodHints(inputType() == "number"  ? Qt::ImhFormattedNumbersOnly
                                          : inputType() == "email" ? Qt::ImhEmailCharactersOnly
                                          : inputType() == "tel"   ? Qt::ImhDialableCharactersOnly
                                          : inputType() == "url"   ? Qt::ImhUrlCharactersOnly
                                                                   : Qt::ImhNone);
}
bool EMessageBox::validateInput()
{
    if (!showInput())
        return true;
    const auto pattern   = m_message->pattern;
    const auto validator = m_message->validator;
    const auto value     = inputValue();
    QVariant result      = true;
    QPointer<EMessageBox> guard(this);
    try
    {
        if (!pattern.pattern().isEmpty())
            result = pattern.isValid() && pattern.match(value).hasMatch();
        if (result.toBool() && validator)
            result = validator(value);
    }
    catch (...)
    {
        result = EConfigProvider::textFor(this, "InvalidInput");
    }
    if (!guard || value != inputValue())
        return false;
    const bool valid = !result.isValid() || result.userType() == QMetaType::Bool && result.toBool();
    setInputErrorMessage(valid                                     ? QString()
                         : result.userType() == QMetaType::QString ? result.toString()
                                                                   : EConfigProvider::textFor(this, "InvalidInput"));
    return inputErrorMessage().isEmpty();
}
bool EMessageBox::dispatch(const QString &action)
{
    if (!isEnabled() || !isVisible() || closePending() || !QStringList{"confirm", "cancel", "close"}.contains(action) ||
        action == "confirm" && confirmButtonLoading() || action == "cancel" && cancelButtonLoading())
        return false;
    m_message->action = action;
    return beginClose(action, action == "confirm" ? QDialog::Accepted : QDialog::Rejected);
}
void EMessageBox::accept()
{
    QPointer<EMessageBox> guard(this);
    if (validateInput() && guard)
        dispatch(QStringLiteral("confirm"));
}
void EMessageBox::reject()
{
    dispatch(QStringLiteral("cancel"));
}
bool EMessageBox::requestClose()
{
    return dispatch(QStringLiteral("close"));
}
bool EMessageBox::alert(const QString &message, const QString &heading)
{
    setShowCancelButton(false);
    setShowInput(false);
    setText(message);
    setTitle(heading.isEmpty() ? EConfigProvider::textFor(this, "Confirm") : heading);
    setCloseOnEscape(false);
    setCloseOnClickOutside(false);
    setInputErrorMessage({});
    return openDialog();
}
bool EMessageBox::confirm(const QString &message, const QString &heading)
{
    setShowCancelButton(true);
    setShowInput(false);
    setInputValue({});
    setText(message);
    setTitle(heading.isEmpty() ? EConfigProvider::textFor(this, "Confirm") : heading);
    setCloseOnEscape(true);
    setCloseOnClickOutside(true);
    setInputErrorMessage({});
    return openDialog();
}
bool EMessageBox::prompt(const QString &message, const QString &heading, const QString &initialValue)
{
    setShowCancelButton(true);
    setShowInput(true);
    setText(message);
    setTitle(heading.isEmpty() ? EConfigProvider::textFor(this, "Input") : heading);
    setInputValue(initialValue);
    setCloseOnEscape(true);
    setCloseOnClickOutside(true);
    setInputErrorMessage({});
    return openDialog();
}
void EMessageBox::showEvent(QShowEvent *event)
{
    m_message->completed = false;
    m_message->action    = QStringLiteral("close");
    QPointer<EMessageBox> guard(this);
    EDialog::showEvent(event);
    if (guard && showInput() && autofocus())
        inputWidget()->setFocus(Qt::PopupFocusReason);
}
EMessageBox *EMessageBox::confirm(QWidget *parent, const QString &title, const QString &text)
{
    auto *dialog = new EMessageBox(parent);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->confirm(text, title);
    return dialog;
}
}
