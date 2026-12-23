#include <QPainter>
#include <QFontDatabase>
#include <QFontMetricsF>

#include "EGraphics.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
struct Box
{
    qreal width = 0;
    QPainterPath path;
};

class Formula
{
public:
    Formula(const QString &text, const QFont &font);

    int error() const;
    QPainterPath parse(int size);

private:
    Box atom(qreal size, int depth);
    Box glyph(const QString &text, qreal size) const;
    Box group(qreal size, int depth, bool index = false);
    Box sequence(qreal size, int depth, bool index = false);

    QFont m_font;
    QString m_text;
    int m_at    = 0;
    int m_error = 0;
};

Formula::Formula(const QString &text, const QFont &font) : m_font(font), m_text(text)
{
    if (text.size() > 4096)
        m_error = 4097;
}
int Formula::error() const
{
    return m_error;
}
QPainterPath Formula::parse(int size)
{
    auto result = sequence(size, 0);
    if (!m_error && m_at != m_text.size())
        m_error = m_at + 1;
    result.path.setFillRule(Qt::WindingFill);
    return result.path;
}
Box Formula::glyph(const QString &text, qreal size) const
{
    auto font = m_font;
    font.setPixelSize(qBound(6, qRound(size), 512));
    Box box;
    box.width = QFontMetricsF(font).horizontalAdvance(text);
    box.path.addText(0, 0, font, text);
    return box;
}
Box Formula::group(qreal size, int depth, bool index)
{
    if (m_error || depth > 32 || m_at >= m_text.size() || m_text.at(m_at) != (index ? '[' : '{'))
    {
        m_error = m_at + 1;
        return {};
    }
    ++m_at;
    auto box = sequence(size, depth + 1, index);
    if (m_at >= m_text.size() || m_text.at(m_at) != (index ? ']' : '}') || !box.width)
        m_error = m_at + 1;
    else
        ++m_at;
    return box;
}
Box Formula::atom(qreal size, int depth)
{
    if (depth > 32 || m_at >= m_text.size() || QString("^_}").contains(m_text.at(m_at)))
    {
        m_error = m_at + 1;
        return {};
    }
    if (m_text.at(m_at) == '{')
        return group(size, depth);
    const auto ch = m_text.at(m_at++);
    if (ch != '\\')
        return glyph(ch, size);
    const int start = m_at;
    while (m_at < m_text.size() && m_text.at(m_at).isLetter() && m_text.at(m_at).unicode() < 128)
        ++m_at;
    const auto command = m_text.mid(start, m_at - start);
    if (command.isEmpty() && m_at < m_text.size() && QString("{}^_\\ %$&#").contains(m_text.at(m_at)))
        return glyph(m_text.at(m_at++), size);
    static const QHash<QString, QString> symbols = {{"alpha", "α"},
                                                    {"beta", "β"},
                                                    {"gamma", "γ"},
                                                    {"delta", "δ"},
                                                    {"epsilon", "ϵ"},
                                                    {"theta", "θ"},
                                                    {"pi", "π"},
                                                    {"lambda", "λ"},
                                                    {"sigma", "σ"},
                                                    {"omega", "ω"},
                                                    {"mu", "μ"},
                                                    {"phi", "ϕ"},
                                                    {"Delta", "Δ"},
                                                    {"Omega", "Ω"},
                                                    {"sum", "∑"},
                                                    {"prod", "∏"},
                                                    {"int", "∫"},
                                                    {"infty", "∞"},
                                                    {"le", "≤"},
                                                    {"ge", "≥"},
                                                    {"leq", "≤"},
                                                    {"geq", "≥"},
                                                    {"neq", "≠"},
                                                    {"times", "×"},
                                                    {"div", "÷"},
                                                    {"cdot", "·"},
                                                    {"approx", "≈"},
                                                    {"pm", "±"},
                                                    {"to", "→"},
                                                    {"rightarrow", "→"},
                                                    {"partial", "∂"},
                                                    {"nabla", "∇"},
                                                    {"in", "∈"},
                                                    {"forall", "∀"},
                                                    {"exists", "∃"},
                                                    {"sin", "sin"},
                                                    {"cos", "cos"},
                                                    {"tan", "tan"},
                                                    {"lim", "lim"},
                                                    {"log", "log"},
                                                    {"ln", "ln"},
                                                    {"quad", "  "},
                                                    {"zeta", "ζ"},
                                                    {"eta", "η"},
                                                    {"iota", "ι"},
                                                    {"kappa", "κ"},
                                                    {"nu", "ν"},
                                                    {"xi", "ξ"},
                                                    {"omicron", "ο"},
                                                    {"rho", "ρ"},
                                                    {"tau", "τ"},
                                                    {"upsilon", "υ"},
                                                    {"chi", "χ"},
                                                    {"psi", "ψ"},
                                                    {"Gamma", "Γ"},
                                                    {"Theta", "Θ"},
                                                    {"Lambda", "Λ"},
                                                    {"Xi", "Ξ"},
                                                    {"Pi", "Π"},
                                                    {"Sigma", "Σ"},
                                                    {"Upsilon", "Υ"},
                                                    {"Phi", "Φ"},
                                                    {"Psi", "Ψ"},
                                                    {"varepsilon", "ε"},
                                                    {"varphi", "φ"},
                                                    {"vartheta", "ϑ"},
                                                    {"iint", "∬"},
                                                    {"iiint", "∭"},
                                                    {"oint", "∮"},
                                                    {"mp", "∓"},
                                                    {"ne", "≠"},
                                                    {"sim", "∼"},
                                                    {"equiv", "≡"},
                                                    {"propto", "∝"},
                                                    {"perp", "⊥"},
                                                    {"parallel", "∥"},
                                                    {"circ", "∘"},
                                                    {"degree", "°"},
                                                    {"leftarrow", "←"},
                                                    {"leftrightarrow", "↔"},
                                                    {"Rightarrow", "⇒"},
                                                    {"Leftarrow", "⇐"},
                                                    {"Leftrightarrow", "⇔"},
                                                    {"mapsto", "↦"},
                                                    {"notin", "∉"},
                                                    {"subset", "⊂"},
                                                    {"subseteq", "⊆"},
                                                    {"supset", "⊃"},
                                                    {"supseteq", "⊇"},
                                                    {"emptyset", "∅"},
                                                    {"cup", "∪"},
                                                    {"cap", "∩"},
                                                    {"neg", "¬"},
                                                    {"land", "∧"},
                                                    {"lor", "∨"},
                                                    {"ldots", "…"},
                                                    {"cdots", "⋯"},
                                                    {"exp", "exp"},
                                                    {"max", "max"},
                                                    {"min", "min"},
                                                    {"det", "det"},
                                                    {"cot", "cot"},
                                                    {"sec", "sec"},
                                                    {"csc", "csc"},
                                                    {"arcsin", "arcsin"},
                                                    {"arccos", "arccos"},
                                                    {"arctan", "arctan"},
                                                    {"sinh", "sinh"},
                                                    {"cosh", "cosh"},
                                                    {"tanh", "tanh"}};
    if (symbols.contains(command))
        return glyph(symbols.value(command), size);
    if (command == "text" && m_at < m_text.size() && m_text.at(m_at) == '{')
    {
        const int first = ++m_at;
        while (m_at < m_text.size() && !QStringLiteral("{}\\").contains(m_text.at(m_at)))
            ++m_at;
        if (m_at == first || m_at == m_text.size() || m_text.at(m_at) != '}')
        {
            m_error = first;
            return {};
        }
        const auto text = m_text.mid(first, m_at - first);
        ++m_at;
        return glyph(text, size);
    }
    Box box;
    if (command == "frac")
    {
        const auto top    = group(qMax(6., size * .84), depth);
        const auto bottom = group(qMax(6., size * .84), depth);
        box.width         = qMax(top.width, bottom.width) + size * .36;
        box.path.addPath(
            top.path.translated((box.width - top.width) / 2, -top.path.boundingRect().bottom() - size * .42));
        box.path.addPath(
            bottom.path.translated((box.width - bottom.width) / 2, -bottom.path.boundingRect().top() - size * .06));
        box.path.addRect(0, -size * .27, box.width, qMax(1., size * .045));
        return box;
    }
    if (command == "sqrt" || command == "overline" || command == "bar" || command == "underline")
    {
        Box degree;
        if (command == "sqrt" && m_at < m_text.size() && m_text.at(m_at) == '[')
            degree = group(qMax(6., size * .55), depth, true);
        const auto content = group(size, depth);
        const auto rect    = content.path.boundingRect();
        if (m_error)
            return {};
        if (degree.width)
        {
            box.path.addPath(degree.path.translated(0, rect.top() * .6 - degree.path.boundingRect().bottom()));
            box.width = degree.width;
        }
        if (command == "sqrt")
        {
            const auto radical = glyph(QStringLiteral("√"), qMin(512., qMax(size, rect.height() * 1.38)));
            auto root          = radical.path;
            if (!root.isEmpty())
            {
                const qreal scale = (rect.height() + size * .18) / root.boundingRect().height();
                root              = QTransform::fromScale(1., scale).map(root);
                box.path.addPath(root.translated(box.width, rect.bottom() - root.boundingRect().bottom()));
            }
            box.width += radical.width;
        }
        box.path.addPath(content.path.translated(box.width, 0));
        const auto y = command == "underline" ? rect.bottom() + size * .1 : rect.top() - size * .15;
        box.path.addRect(box.width, y, content.width, qMax(1., size * .045));
        box.width += content.width;
        return box;
    }
    m_error = start + 1;
    return {};
}
Box Formula::sequence(qreal size, int depth, bool index)
{
    Box line;
    while (!m_error && m_at < m_text.size() && m_text.at(m_at) != '}' && (!index || m_text.at(m_at) != ']'))
    {
        auto box          = atom(size, depth);
        const auto offset = box.width + size * .04;
        const auto bounds = box.path.boundingRect();
        QString scripts;
        while (!m_error && m_at < m_text.size() && QString("^_").contains(m_text.at(m_at)))
        {
            const auto kind = m_text.at(m_at++);
            if (scripts.contains(kind))
            {
                m_error = m_at;
                return {};
            }
            scripts += kind;
            const auto child = atom(qMax(6., size * .68), depth + 1);
            const auto y =
                kind == '^' ? qMin(-size * .5, bounds.top() * .72) : qMax(size * .26, bounds.bottom() + size * .1);
            box.path.addPath(child.path.translated(offset, y));
            box.width = qMax(box.width, offset + child.width);
        }
        line.path.addPath(box.path.translated(line.width, 0));
        line.width += box.width;
    }
    return line;
}
}

EEquation::EEquation(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}
QString EEquation::formula() const
{
    return m_formula;
}
QString EEquation::errorString() const
{
    return m_error;
}
bool EEquation::valid() const
{
    return m_error.isEmpty();
}
int EEquation::pixelSize() const
{
    return m_pixels;
}
void EEquation::setPixelSize(int size)
{
    m_pixels = qBound(6, size, 256);
    parse();
}
void EEquation::setFormula(const QString &text)
{
    m_formula = text;
    parse();
}
QSize EEquation::sizeHint() const
{
    if (!valid())
        return fontMetrics().size(Qt::TextSingleLine, m_error) + QSize(8, 8);
    return m_path.boundingRect().toAlignedRect().size() + QSize(8, 8);
}
void EEquation::parse()
{
    auto face = font();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    static const bool cambria = QFontDatabase::families().contains("Cambria Math");
#else
    static const bool cambria = QFontDatabase().families().contains("Cambria Math");
#endif
    if (cambria)
        face.setFamily("Cambria Math");
    Formula reader(m_formula, face);
    m_path  = reader.parse(m_pixels);
    m_error = reader.error() ? EConfigProvider::textFor(this, "EquationInvalid").arg(reader.error()) : QString();
    setAccessibleName(valid() ? m_formula : m_error);
    updateGeometry();
    update();
}
void EEquation::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (!valid())
    {
        painter.drawText(rect(), Qt::AlignCenter, m_error);
        return;
    }
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(QPointF(rect().center()) - m_path.boundingRect().center());
    painter.fillPath(m_path, palette().text());
}
}
