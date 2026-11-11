#include <cmath>
#include <QEvent>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QSignalBlocker>
#include <QRegularExpression>

#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EColorPickerPanel::EColorPickerPanel(QWidget *parent)
    : QWidget(parent), m_hex(new EInput(this)), m_clear(new ETextButton(this)), m_cancel(new ETextButton(this)),
      m_footer(new QWidget(this)), m_square(new QWidget(this)), m_confirm(new EButton(this)),
      m_presets(new QWidget(this)), m_hueSlider(new QSlider(Qt::Horizontal, this)),
      m_alphaSlider(new QSlider(Qt::Horizontal, this))
{
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(12, 12, 12, 12);
    column->setSpacing(10);
    m_square->setMinimumSize(180, 150);
    m_square->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_square->setObjectName("colorSquare");
    m_square->setFocusPolicy(Qt::StrongFocus);
    column->addWidget(m_square, 1);
    m_hueSlider->setObjectName("colorHueSlider");
    m_alphaSlider->setObjectName("colorAlphaSlider");
    for (auto *slider : {m_hueSlider, m_alphaSlider})
    {
        slider->setRange(0, 1000);
        slider->setFixedHeight(24);
        slider->installEventFilter(this);
        column->addWidget(slider);
        connect(slider,
                &QSlider::valueChanged,
                this,
                [this, slider](int value)
                {
                    if (slider == m_hueSlider)
                        m_hue = value / 1000.;
                    else
                        m_alpha = value / 1000.;
                    updateColor();
                });
    }
    m_square->installEventFilter(this);
    m_presets->setLayout(new QGridLayout);
    m_presets->layout()->setContentsMargins(0, 0, 0, 0);
    m_presets->layout()->setSpacing(6);
    qobject_cast<QGridLayout *>(m_presets->layout())->setColumnStretch(9, 1);
    column->addWidget(m_presets);
    column->addWidget(m_hex);
    auto *footer = new QHBoxLayout(m_footer);
    footer->setContentsMargins(0, 0, 0, 0);
    footer->addStretch();
    footer->addWidget(m_clear);
    footer->addWidget(m_cancel);
    footer->addWidget(m_confirm);
    m_confirm->setStyleType(EStyle::Primary);
    column->addWidget(m_footer);
    connect(m_clear, &EButton::clicked, this, &EColorPickerPanel::clear);
    connect(m_cancel, &EButton::clicked, this, &EColorPickerPanel::cancel);
    connect(m_confirm, &EButton::clicked, this, &EColorPickerPanel::confirm);
    connect(m_hex,
            &EInput::editingFinished,
            this,
            [this]
            {
                if (!selectColor(m_hex->text()))
                    syncControls();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EColorPickerPanel::refreshAppearance);
    syncControls();
    refreshAppearance();
}
QColor EColorPickerPanel::parseColor(const QVariant &value, const QString &format) const
{
    if (value.userType() == QMetaType::QColor)
        return value.value<QColor>();
    const QString input = value.toString().trimmed().toLower();
    const QString kind  = format.isEmpty() ? m_format : format.toLower();
    if (input.isEmpty())
        return QColor();
    static const QRegularExpression hex("^#[0-9a-f]+$");
    if (hex.match(input).hasMatch())
    {
        if (input.size() == 4 || input.size() == 5)
        {
            const auto channel = [&](int position) { return input.mid(position, 1).toInt(nullptr, 16) / 15.; };
            return QColor::fromRgbF(channel(1), channel(2), channel(3), input.size() == 5 ? channel(4) : 1);
        }
        if (input.size() == 9 && kind == "hex8")
            return QColor::fromRgb(input.mid(1, 2).toInt(nullptr, 16),
                                   input.mid(3, 2).toInt(nullptr, 16),
                                   input.mid(5, 2).toInt(nullptr, 16),
                                   input.mid(7, 2).toInt(nullptr, 16));
        return input.size() == 7 || input.size() == 9 ? QColor(input) : QColor();
    }
    static const QRegularExpression function("^(rgba?|hsla?|hsva?)\\(([^)]+)\\)$");
    const auto match = function.match(input);
    if (!match.hasMatch())
        return QColor(input);
    const QString type = match.captured(1);
    const auto parts   = match.captured(2).split(',');
    const bool alpha   = type.endsWith('a');
    if (parts.size() != (alpha ? 4 : 3))
        return QColor();
    bool valid        = true;
    const auto number = [&](const QString &part, qreal divisor)
    {
        QString text       = part.trimmed();
        const bool percent = text.endsWith('%');
        if (percent)
            text.chop(1);
        bool ok      = false;
        qreal result = text.toDouble(&ok) / (percent ? 100 : divisor);
        valid        = valid && ok && std::isfinite(result);
        return result;
    };
    const qreal opacity = alpha ? number(parts.at(3), 1) : 1;
    const bool rgb      = type.startsWith("rgb");
    const qreal first   = number(parts.at(0), rgb ? 255 : 360);
    const qreal second  = number(parts.at(1), rgb ? 255 : 100);
    const qreal third   = number(parts.at(2), rgb ? 255 : 100);
    if (!valid || opacity < 0 || opacity > 1 || second < 0 || second > 1 || third < 0 || third > 1 ||
        (rgb && (first < 0 || first > 1)))
        return QColor();
    if (rgb)
        return QColor::fromRgbF(first, second, third, opacity);
    const qreal hue = first - std::floor(first);
    return type.startsWith("hsv") ? QColor::fromHsvF(hue, second, third, opacity)
                                  : QColor::fromHslF(hue, second, third, opacity);
}
QString EColorPickerPanel::formattedColor(const QColor &color) const
{
    if (!color.isValid())
        return QString();
    const QString opacity = QString::number(qRound(color.alphaF() * 1000) / 1000., 'g', 4);
    if (m_format == "name")
    {
        for (const auto &name : QColor::colorNames())
            if (QColor(name) == color)
                return name;
        return color.name();
    }
    if (m_format == "rgb" || m_format == "prgb")
    {
        QStringList channels;
        for (qreal channel : {color.redF(), color.greenF(), color.blueF()})
            channels.append(QString::number(qRound(channel * (m_format == "prgb" ? 100 : 255))) +
                            (m_format == "prgb" ? "%" : ""));
        return m_showAlpha ? QString("rgba(%1, %2)").arg(channels.join(", "), opacity)
                           : QString("rgb(%1)").arg(channels.join(", "));
    }
    if (m_format == "hsl" || m_format == "hsv")
    {
        const bool hsv = m_format == "hsv";
        QStringList channels{QString::number(qRound(qMax(qreal(0), hsv ? color.hsvHueF() : color.hslHueF()) * 360)),
                             QString::number(qRound((hsv ? color.hsvSaturationF() : color.hslSaturationF()) * 100)) +
                                 "%",
                             QString::number(qRound((hsv ? color.valueF() : color.lightnessF()) * 100)) + "%"};
        if (m_showAlpha)
            channels.append(opacity);
        return m_format + (m_showAlpha ? "a(" : "(") + channels.join(", ") + ")";
    }
    if (QStringList{"hex3", "hex4", "hex6", "hex8"}.contains(m_format))
    {
        const bool compact = m_format == "hex3" || m_format == "hex4";
        QList<qreal> channels{color.redF(), color.greenF(), color.blueF()};
        if (m_format == "hex4" || m_format == "hex8")
            channels.append(color.alphaF());
        QString result("#");
        for (qreal channel : channels)
            result += QString::number(qRound(channel * (compact ? 15 : 255)), 16).rightJustified(compact ? 1 : 2, '0');
        return result;
    }
    return color.name(m_showAlpha && color.alpha() != 255 ? QColor::HexArgb : QColor::HexRgb);
}
QColor EColorPickerPanel::color() const
{
    return parseColor(m_value);
}
QVariant EColorPickerPanel::value() const
{
    return m_value;
}
qreal EColorPickerPanel::hue() const
{
    return m_hue;
}
qreal EColorPickerPanel::alpha() const
{
    return m_alpha;
}
qreal EColorPickerPanel::brightness() const
{
    return m_brightness;
}
qreal EColorPickerPanel::saturation() const
{
    return m_saturation;
}
bool EColorPickerPanel::editing() const
{
    return m_editing;
}
bool EColorPickerPanel::showAlpha() const
{
    return m_showAlpha;
}
QString EColorPickerPanel::colorFormat() const
{
    return m_format;
}
QSize EColorPickerPanel::sizeHint() const
{
    return QSize(300, m_showAlpha ? 340 : 306);
}
void EColorPickerPanel::setValue(const QVariant &value)
{
    if (value.isValid() && !value.toString().isEmpty() && !parseColor(value).isValid())
        return;
    if (m_value == value)
        return;
    const QColor before = color();
    m_value             = value;
    syncControls();
    emit valueChanged(m_value);
    if (before != color())
        emit colorChanged(color());
}
void EColorPickerPanel::setColor(const QColor &color)
{
    if (color.isValid())
        setValue(formattedColor(color));
}
void EColorPickerPanel::setHue(qreal hue)
{
    if (!std::isfinite(hue))
        return;
    m_hue = qBound(qreal(0), hue, qreal(1));
    QSignalBlocker block(m_hueSlider);
    m_hueSlider->setValue(qRound(m_hue * 1000));
    m_hueSlider->update();
    m_square->update();
    m_alphaSlider->update();
}
void EColorPickerPanel::setAlpha(qreal alpha)
{
    if (!std::isfinite(alpha))
        return;
    m_alpha = qBound(qreal(0), alpha, qreal(1));
    QSignalBlocker block(m_alphaSlider);
    m_alphaSlider->setValue(qRound(m_alpha * 1000));
    m_alphaSlider->update();
}
void EColorPickerPanel::setBrightness(qreal brightness)
{
    if (!std::isfinite(brightness))
        return;
    m_brightness = qBound(qreal(0), brightness, qreal(1));
    m_square->update();
}
void EColorPickerPanel::setSaturation(qreal saturation)
{
    if (!std::isfinite(saturation))
        return;
    m_saturation = qBound(qreal(0), saturation, qreal(1));
    m_square->update();
}
void EColorPickerPanel::setShowAlpha(bool enabled)
{
    m_showAlpha = enabled;
    m_alphaSlider->setVisible(enabled);
    updateGeometry();
}
void EColorPickerPanel::setClearable(bool enabled)
{
    m_clearable = enabled;
    m_clear->setVisible(enabled);
}
void EColorPickerPanel::setShowButtons(bool enabled)
{
    m_showButtons = enabled;
    m_footer->setVisible(enabled);
    updateGeometry();
}
void EColorPickerPanel::setCommitOnConfirm(bool enabled)
{
    m_commitOnConfirm = enabled;
}
void EColorPickerPanel::setValueOnClear(std::function<QVariant()> factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void EColorPickerPanel::setValueOnClear(const QVariant &value)
{
    setProperty("euiOwnValueOnClear", true);
    m_valueOnClear = value;
}
void EColorPickerPanel::setPredefine(const QStringList &colors)
{
    m_predefine = colors;
    refreshPresets();
}
void EColorPickerPanel::setColorFormat(const QString &format)
{
    const QString next = format.toLower();
    if (!QStringList{"hex", "hex3", "hex4", "hex6", "hex8", "name", "rgb", "prgb", "hsl", "hsv"}.contains(next))
        return;
    const auto current = color();
    m_format           = next;
    if (current.isValid())
        setValue(formattedColor(current));
}
void EColorPickerPanel::begin()
{
    m_original = m_value;
    m_editing  = true;
}
void EColorPickerPanel::begin(const QVariant &value)
{
    setValue(value);
    begin();
}
bool EColorPickerPanel::updateColor()
{
    return selectColor(QColor::fromHsvF(m_hue == 1 ? 0 : m_hue, m_saturation, m_brightness, m_showAlpha ? m_alpha : 1));
}
bool EColorPickerPanel::selectColor(const QVariant &value)
{
    const QColor parsed = parseColor(value);
    if (!isEnabled() || !parsed.isValid())
        return false;
    if (m_showButtons && !m_editing)
        begin();
    setValue(formattedColor(parsed));
    emit activeChanged(m_value);
    if (!m_commitOnConfirm)
        emit picked(m_value.toString());
    return true;
}
bool EColorPickerPanel::confirm()
{
    if (!isEnabled() || !color().isValid())
        return false;
    m_editing = false;
    emit picked(m_value.toString());
    emit confirmed(m_value);
    return true;
}
bool EColorPickerPanel::cancel()
{
    if (!m_editing)
        return false;
    m_editing = false;
    setValue(m_original);
    emit activeChanged(m_value);
    if (!m_commitOnConfirm)
        emit picked(m_value.toString());
    emit canceled();
    return true;
}
bool EColorPickerPanel::clear()
{
    if (!isEnabled())
        return false;
    QVariant next;
    const QPointer<EColorPickerPanel> guard(this);
    if (!EConfigProvider::resolveValueOnClear(valueOnClear(), next) || !guard)
        return false;
    if (next.isValid() && !next.toString().isEmpty() && !parseColor(next).isValid())
        return false;
    setValue(next);
    if (!guard)
        return true;
    m_editing = false;
    emit activeChanged(m_value);
    emit picked(m_value.toString());
    emit cleared();
    return true;
}
void EColorPickerPanel::syncControls()
{
    const auto parsed = color();
    if (parsed.isValid())
    {
        if (parsed.hsvHueF() >= 0)
            m_hue = parsed.hsvHueF();
        m_alpha      = parsed.alphaF();
        m_saturation = parsed.hsvSaturationF();
        m_brightness = parsed.valueF();
    }
    QSignalBlocker hue(m_hueSlider), alpha(m_alphaSlider);
    m_hueSlider->setValue(qRound(m_hue * 1000));
    m_alphaSlider->setValue(qRound(m_alpha * 1000));
    m_hex->setText(m_value.toString());
    m_square->update();
    m_hueSlider->update();
    m_alphaSlider->update();
}
void EColorPickerPanel::refreshPresets()
{
    while (auto *item = m_presets->layout()->takeAt(0))
    {
        delete item->widget();
        delete item;
    }
    int index = 0;
    for (const auto &value : m_predefine)
    {
        const auto color = parseColor(value);
        if (!color.isValid())
            continue;
        auto *swatch = new EButton(m_presets);
        swatch->setFixedSize(24, 24);
        swatch->setProperty("colorSwatch", color);
        swatch->setAccessibleName(value);
        swatch->setToolTip(value);
        swatch->installEventFilter(this);
        qobject_cast<QGridLayout *>(m_presets->layout())->addWidget(swatch, index / 9, index % 9);
        connect(swatch, &EButton::clicked, this, [this, value] { selectColor(value); });
        ++index;
    }
    m_presets->setVisible(index > 0);
    updateGeometry();
}
void EColorPickerPanel::refreshAppearance()
{
    const auto text = [this](const char *source) { return EPickerFormats::text(this, source); };
    m_clear->setText(text("Clear"));
    m_cancel->setText(text("Cancel"));
    m_confirm->setText(text("Confirm"));
    m_hueSlider->setAccessibleName(locale().language() == QLocale::Chinese ? QStringLiteral("色相") : QString("Hue"));
    m_alphaSlider->setAccessibleName(locale().language() == QLocale::Chinese ? QStringLiteral("透明度")
                                                                             : QString("Opacity"));
    m_square->setAccessibleName(locale().language() == QLocale::Chinese ? QStringLiteral("饱和度和明度")
                                                                        : QString("Saturation and brightness"));
    m_alphaSlider->setVisible(m_showAlpha);
    m_footer->setVisible(m_showButtons);
    m_clear->setVisible(m_clearable);
    refreshPresets();
    update();
}
void EColorPickerPanel::setChannel(QObject *object, const QPoint &point)
{
    auto *widget = qobject_cast<QWidget *>(object);
    if (!widget || !isEnabled())
        return;
    const qreal position = qBound(qreal(0), (point.x() - 3.) / qMax(1, widget->width() - 6), qreal(1));
    if (object == m_square)
    {
        m_saturation = qBound(qreal(0), point.x() / qreal(qMax(1, widget->width() - 1)), qreal(1));
        m_brightness = 1 - qBound(qreal(0), point.y() / qreal(qMax(1, widget->height() - 1)), qreal(1));
    }
    else if (object == m_hueSlider)
        m_hue = position;
    else
        m_alpha = position;
    updateColor();
}
bool EColorPickerPanel::eventFilter(QObject *object, QEvent *event)
{
    auto *widget = qobject_cast<QWidget *>(object);
    if (!widget)
        return QWidget::eventFilter(object, event);
    const QColor swatch = widget->property("colorSwatch").value<QColor>();
    if (event->type() == QEvent::Paint)
    {
        QPainter painter(widget);
        painter.setRenderHint(QPainter::Antialiasing);
        const auto checker = [&](const QRect &rect)
        {
            for (int y = rect.top(); y <= rect.bottom(); y += 6)
                for (int x = rect.left(); x <= rect.right(); x += 6)
                    painter.fillRect(QRect(x, y, qMin(6, rect.right() - x + 1), qMin(6, rect.bottom() - y + 1)),
                                     (x / 6 + y / 6) % 2 ? QColor("#bbbbbb") : QColor("#eeeeee"));
        };
        if (swatch.isValid())
        {
            const QRect rect = widget->rect().adjusted(1, 1, -1, -1);
            checker(rect);
            painter.fillRect(rect, swatch);
            EControlStyle::drawSurface(painter, rect, 3, Qt::transparent, EControlStyle::tokens().border);
            return true;
        }
        if (object == m_square)
        {
            painter.fillRect(widget->rect(), QColor::fromHsvF(m_hue == 1 ? 0 : m_hue, 1, 1));
            QLinearGradient white(0, 0, widget->width(), 0);
            white.setColorAt(0, Qt::white);
            white.setColorAt(1, Qt::transparent);
            painter.fillRect(widget->rect(), white);
            QLinearGradient black(0, 0, 0, widget->height());
            black.setColorAt(0, Qt::transparent);
            black.setColorAt(1, Qt::black);
            painter.fillRect(widget->rect(), black);
            const QPointF point(m_saturation * (widget->width() - 1), (1 - m_brightness) * (widget->height() - 1));
            painter.setPen(QPen(Qt::black, 3));
            painter.drawEllipse(point, 5, 5);
            painter.setPen(QPen(Qt::white, 2));
            painter.drawEllipse(point, 5, 5);
            return true;
        }
        const QRect track(3, (widget->height() - 12) / 2, widget->width() - 6, 12);
        QLinearGradient gradient(track.topLeft(), track.topRight());
        const bool hue = object == m_hueSlider;
        if (hue)
            for (int step = 0; step <= 6; ++step)
                gradient.setColorAt(step / 6., QColor::fromHsvF(step == 6 ? 0 : step / 6., 1, 1));
        else
        {
            checker(track);
            gradient.setColorAt(0, QColor::fromHsvF(m_hue == 1 ? 0 : m_hue, m_saturation, m_brightness, 0));
            gradient.setColorAt(1, QColor::fromHsvF(m_hue == 1 ? 0 : m_hue, m_saturation, m_brightness, 1));
        }
        painter.fillRect(track, gradient);
        const qreal x = track.left() + (hue ? m_hue : m_alpha) * track.width();
        EControlStyle::drawSurface(painter,
                                   QRectF(x - 3, 3, 6, 18),
                                   2,
                                   hue ? QColor::fromHsvF(m_hue == 1 ? 0 : m_hue, 1, 1)
                                       : EControlStyle::tokens().surface,
                                   widget->hasFocus() ? EControlStyle::seed(1) : QColor(Qt::white),
                                   2);
        return true;
    }
    if (swatch.isValid())
        return QWidget::eventFilter(object, event);
    if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseMove)
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->buttons() & Qt::LeftButton)
        {
            widget->setFocus();
            setChannel(object, mouse->pos());
            return true;
        }
    }
    if (object == m_square && event->type() == QEvent::KeyPress)
    {
        auto *key = static_cast<QKeyEvent *>(event);
        if (key->key() == Qt::Key_Left || key->key() == Qt::Key_Right)
            m_saturation = qBound(qreal(0), m_saturation + (key->key() == Qt::Key_Left ? -.01 : .01), qreal(1));
        else if (key->key() == Qt::Key_Up || key->key() == Qt::Key_Down)
            m_brightness = qBound(qreal(0), m_brightness + (key->key() == Qt::Key_Up ? .01 : -.01), qreal(1));
        else
            return QWidget::eventFilter(object, event);
        updateColor();
        return true;
    }
    return QWidget::eventFilter(object, event);
}
bool EColorPickerPanel::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::LocaleChange || event->type() == QEvent::LanguageChange)
        refreshAppearance();
    return result;
}
EColorPicker::EColorPicker(QWidget *parent)
    : EButton(parent), m_popup(new QFrame(this, Qt::Popup)), m_panel(new EColorPickerPanel(m_popup))
{
    m_popup->setObjectName("colorPickerPopup");
    auto *layout = new QVBoxLayout(m_popup);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_panel);
    m_popup->installEventFilter(this);
    m_panel->setShowButtons(true);
    m_panel->setClearable(true);
    connect(this, &EButton::clicked, this, &EColorPicker::open);
    connect(m_panel, &EColorPickerPanel::activeChanged, this, &EColorPicker::activeChanged);
    connect(m_panel,
            &EColorPickerPanel::picked,
            this,
            [this](const QString &text)
            {
                setValue(m_panel->value());
                emit picked(text);
                emit changed(m_value);
                if (m_validateEvent)
                    setProperty("euiValidationTrigger", "change");
            });
    connect(m_panel,
            &EColorPickerPanel::confirmed,
            this,
            [this](const QVariant &value)
            {
                emit confirmed(value);
                close();
            });
    connect(m_panel,
            &EColorPickerPanel::cleared,
            this,
            [this]
            {
                emit cleared();
                close();
            });
    connect(m_panel,
            &EColorPickerPanel::canceled,
            this,
            [this]
            {
                emit canceled();
                close();
            });
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    setAccessibleName(tr("Select color"));
}
QSize EColorPicker::sizeHint() const
{
    return QSize(48, EControlStyle::height(int(controlSize())));
}
QColor EColorPicker::color() const
{
    return m_panel->parseColor(m_value);
}
QVariant EColorPicker::value() const
{
    return m_value;
}
EColorPickerPanel *EColorPicker::panel() const
{
    return m_panel;
}
bool EColorPicker::popupVisible() const
{
    return m_popup->isVisible();
}
bool EColorPicker::empty() const
{
    for (const auto &value : emptyValues())
        if ((!value.isValid() && !m_value.isValid()) || value.userType() == m_value.userType() && value == m_value)
            return true;
    return false;
}
void EColorPicker::setValue(const QVariant &value)
{
    if (value.isValid() && !value.toString().isEmpty() && !m_panel->parseColor(value).isValid())
        return;
    if (m_value == value)
        return;
    const QColor before = color();
    m_value             = value;
    m_panel->setValue(value);
    update();
    emit valueChanged(m_value);
    if (before != color())
        emit colorChanged(color());
}
void EColorPicker::setColor(const QColor &color)
{
    if (color.isValid())
        setValue(m_panel->formattedColor(color));
}
void EColorPicker::setColorFormat(const QString &format)
{
    const QColor current = color();
    m_panel->setColorFormat(format);
    if (current.isValid())
        setValue(m_panel->formattedColor(current));
}
void EColorPicker::setShowAlpha(bool enabled)
{
    m_panel->setShowAlpha(enabled);
}
void EColorPicker::setShowButtons(bool enabled)
{
    m_panel->setShowButtons(enabled);
}
void EColorPicker::setClearable(bool enabled)
{
    m_panel->setClearable(enabled);
}
void EColorPicker::setCommitOnConfirm(bool enabled)
{
    m_panel->setCommitOnConfirm(enabled);
}
void EColorPicker::setValueOnClear(std::function<QVariant()> factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void EColorPicker::setValueOnClear(const QVariant &value)
{
    m_panel->setValueOnClear(value);
}
void EColorPicker::setPredefine(const QStringList &colors)
{
    m_panel->setPredefine(colors);
}
void EColorPicker::setEmptyValues(const QVariantList &values)
{
    setProperty("euiOwnEmptyValues", true);
    m_emptyValues = values;
}
void EColorPicker::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
void EColorPicker::setPlacement(const QString &placement)
{
    m_placement = placement;
}
void EColorPicker::open()
{
    if (!isEnabled() || popupVisible())
        return;
    m_panel->setLocale(locale());
    m_panel->begin(m_value);
    m_popup->adjustSize();
    EPickerFormats::position(this, m_popup, m_placement, {});
    m_popup->show();
    m_panel->setFocus();
    emit popupVisibleChanged(true);
}
void EColorPicker::close()
{
    if (popupVisible())
        m_popup->hide();
}
bool EColorPicker::clear()
{
    return m_panel->clear();
}
bool EColorPicker::cancel()
{
    return m_panel->cancel();
}
bool EColorPicker::confirm()
{
    return m_panel->confirm();
}
void EColorPicker::paintEvent(QPaintEvent *event)
{
    EButton::paintEvent(event);
    QPainter painter(this);
    const QRect rect = this->rect().adjusted(9, 7, -9, -7);
    for (int y = rect.top(); y <= rect.bottom(); y += 5)
        for (int x = rect.left(); x <= rect.right(); x += 5)
            painter.fillRect(QRect(x, y, qMin(5, rect.right() - x + 1), qMin(5, rect.bottom() - y + 1)),
                             (x / 5 + y / 5) % 2 ? QColor("#bbbbbb") : QColor("#eeeeee"));
    painter.setOpacity(isEnabled() ? 1 : .4);
    if (!empty())
        painter.fillRect(rect, color());
    EControlStyle::drawSurface(painter, rect, 2, Qt::transparent, EControlStyle::tokens().border);
}
bool EColorPicker::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_popup && event->type() == QEvent::Hide)
    {
        m_panel->cancel();
        emit popupVisibleChanged(false);
    }
    return EButton::eventFilter(object, event);
}
bool EColorPicker::event(QEvent *event)
{
    const bool result = EButton::event(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    return result;
}
QVariant EColorPickerPanel::valueOnClear() const
{
    return property("euiOwnValueOnClear").toBool() ? m_valueOnClear
                                                   : EConfigProvider::valueFor(this, "valueOnClear", m_valueOnClear);
}
QVariantList EColorPicker::emptyValues() const
{
    return property("euiOwnEmptyValues").toBool()
               ? m_emptyValues
               : EConfigProvider::valueFor(this, "emptyValues", m_emptyValues).toList();
}
}
