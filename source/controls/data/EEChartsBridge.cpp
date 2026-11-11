#include <QFont>
#include <QPointer>
#include <QJsonObject>
#include <QJsonDocument>
#include <QGuiApplication>

#include "EEChartsBridge.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QString json(const QVariantMap &value)
{
    return QString::fromUtf8(QJsonDocument::fromVariant(value).toJson(QJsonDocument::Compact));
}
}

EEChartsBridge::EEChartsBridge(QObject *parent) : QObject(parent)
{
    m_dark = ETheme::instance()->dark();
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                QPointer<EEChartsBridge> guard(this);
                setDark(ETheme::instance()->dark());
                if (guard)
                    m_timer.start(0);
            });
    m_timer.setSingleShot(true);
    connect(&m_timer, &QTimer::timeout, this, &EEChartsBridge::publish);
}

bool EEChartsBridge::dark() const
{
    return m_dark;
}
bool EEChartsBridge::ready() const
{
    return m_ready;
}
bool EEChartsBridge::supported() const
{
#ifdef EUI_WITH_WEBENGINE
    return true;
#else
    return false;
#endif
}
QUrl EEChartsBridge::pageUrl() const
{
    return QUrl(QStringLiteral("qrc:/eui/charts/chart.html"));
}
QString EEChartsBridge::language() const
{
    return m_language;
}
QString EEChartsBridge::renderer() const
{
    return m_renderer;
}
QVariantMap EEChartsBridge::option() const
{
    return m_option;
}
QString EEChartsBridge::errorString() const
{
    return supported() ? m_errorString : tr("Build with EUI_WITH_WEBENGINE=ON to enable Apache ECharts.");
}

void EEChartsBridge::attach()
{
    m_attached    = true;
    m_optionDirty = true;
    m_errorString.clear();
    m_timer.start(0);
    emit changed();
}

void EEChartsBridge::setDark(bool dark)
{
    if (m_dark == dark)
        return;
    m_dark = dark;
    m_timer.start(0);
    emit changed();
}

void EEChartsBridge::setLanguage(const QString &language)
{
    const QString normalized = language.startsWith(QStringLiteral("zh")) ? QStringLiteral("ZH") : QStringLiteral("EN");
    if (m_language == normalized)
        return;
    m_language = normalized;
    m_timer.start(0);
    emit changed();
}

void EEChartsBridge::setRenderer(const QString &renderer)
{
    const QString normalized = renderer == QStringLiteral("svg") ? renderer : QStringLiteral("canvas");
    if (m_renderer == normalized)
        return;
    m_renderer = normalized;
    m_timer.start(0);
    emit changed();
}

void EEChartsBridge::setOption(const QVariantMap &option)
{
    if (QJsonDocument::fromVariant(m_option) == QJsonDocument::fromVariant(option))
        return;
    setOption(option, {{QStringLiteral("notMerge"), true}});
}

void EEChartsBridge::setOption(const QVariantMap &option, const QVariantMap &settings)
{
    QPointer<EEChartsBridge> guard(this);
    if (m_attached && m_optionDirty && m_timer.isActive())
        publish();
    if (!guard)
        return;
    m_option      = option;
    m_optionDirty = true;
    m_settings    = settings;
    m_timer.start(0);
    emit optionChanged();
}

void EEChartsBridge::clear()
{
    m_option.clear();
    m_optionDirty = false;
    m_timer.stop();
    QPointer<EEChartsBridge> guard(this);
    emit optionChanged();
    if (guard && m_ready)
        emit commandRequested(QStringLiteral("clear"), QStringLiteral("{}"));
}

void EEChartsBridge::resize()
{
    if (m_ready)
        emit commandRequested(QStringLiteral("resize"), QStringLiteral("{}"));
}

void EEChartsBridge::terminate(int exitCode)
{
    m_attached = false;
    m_timer.stop();
    report(QStringLiteral("error"), tr("Chart process failed (%1)").arg(exitCode));
}

void EEChartsBridge::appendData(const QVariantMap &data)
{
    if (m_ready)
    {
        QPointer<EEChartsBridge> guard(this);
        if (m_timer.isActive())
            publish();
        if (!guard)
            return;
        emit commandRequested(QStringLiteral("appendData"), json(data));
    }
}

void EEChartsBridge::dispatchAction(const QVariantMap &action)
{
    if (m_ready)
    {
        QPointer<EEChartsBridge> guard(this);
        if (m_timer.isActive())
            publish();
        if (!guard)
            return;
        emit commandRequested(QStringLiteral("dispatchAction"), json(action));
    }
}

void EEChartsBridge::report(const QString &event, const QString &payload)
{
    QPointer<EEChartsBridge> guard(this);
    if (event == QStringLiteral("error"))
    {
        m_errorString = payload;
        if (m_ready)
        {
            m_ready = false;
            emit readyChanged();
        }
        if (!guard)
            return;
        emit changed();
        if (guard)
            emit failed(payload);
        return;
    }
    if (event == QStringLiteral("ready"))
    {
        if (!m_errorString.isEmpty())
        {
            m_errorString.clear();
            emit changed();
        }
        if (!guard)
            return;
        if (!m_ready)
        {
            m_ready = true;
            emit readyChanged();
        }
        return;
    }
    const QVariantMap parameters = QJsonDocument::fromJson(payload.toUtf8()).object().toVariantMap();
    if (event == QStringLiteral("click"))
        emit clicked(parameters);
    else if (event == QStringLiteral("datazoom"))
        emit dataZoomed(parameters);
    else if (event == QStringLiteral("legendselectchanged"))
        emit legendSelected(parameters);
    else if (event == QStringLiteral("finished"))
        emit finished();
}

QVariantMap EEChartsBridge::theme() const
{
    const auto palette = EControlStyle::tokens();
    auto color         = [](const QColor &value) { return value.name(QColor::HexRgb); };
    QVariantList colors;
    for (auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger, EStyle::Info})
        colors.append(color(EControlStyle::seed(int(style))));
    const QVariantMap text{{QStringLiteral("color"), color(palette.textRegular)},
                           {QStringLiteral("fontFamily"), QGuiApplication::font().family()}};
    const QVariantMap line{{QStringLiteral("color"), color(palette.border)}};
    const QVariantMap axis{{QStringLiteral("axisLabel"), text},
                           {QStringLiteral("axisLine"), QVariantMap{{QStringLiteral("lineStyle"), line}}},
                           {QStringLiteral("splitLine"), QVariantMap{{QStringLiteral("lineStyle"), line}}}};
    const QVariantMap titleText{{QStringLiteral("color"), color(palette.textPrimary)}};
    const QVariantMap title{{QStringLiteral("textStyle"), titleText}};
    const QVariantMap tooltip{{QStringLiteral("textStyle"), text},
                              {QStringLiteral("borderColor"), color(palette.border)},
                              {QStringLiteral("backgroundColor"), color(palette.surface)}};
    return {{QStringLiteral("color"), colors},
            {QStringLiteral("textStyle"), text},
            {QStringLiteral("categoryAxis"), axis},
            {QStringLiteral("valueAxis"), axis},
            {QStringLiteral("logAxis"), axis},
            {QStringLiteral("timeAxis"), axis},
            {QStringLiteral("legend"), QVariantMap{{QStringLiteral("textStyle"), text}}},
            {QStringLiteral("backgroundColor"), color(palette.surface)},
            {QStringLiteral("title"), title},
            {QStringLiteral("tooltip"), tooltip}};
}

void EEChartsBridge::publish()
{
    if (!m_attached)
        return;
    m_timer.stop();
    const bool applyOption = m_optionDirty;
    m_optionDirty          = false;
    emit renderRequested(json({{QStringLiteral("option"), m_option},
                               {QStringLiteral("settings"), m_settings},
                               {QStringLiteral("theme"), theme()},
                               {QStringLiteral("dark"), m_dark},
                               {QStringLiteral("applyOption"), applyOption},
                               {QStringLiteral("renderer"), m_renderer},
                               {QStringLiteral("locale"), m_language}}));
}

}
