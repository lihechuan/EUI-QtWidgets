#include <cmath>
#include <QEvent>
#include <QPainter>
#include <QKeyEvent>
#include <QWheelEvent>

#ifdef EUI_WITH_WEBENGINE
#include <QWebChannel>
#include <QWebEnginePage>
#include <QWebEngineView>
#endif
#ifdef EUI_WITH_MULTIMEDIA
#include <QMediaPlayer>
#include <QVideoWidget>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioOutput>
#endif
#endif

#include "EMedia.h"
#include "../../EIcons.h"
#include "EEChartsBridge.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"

namespace EUI
{
namespace
{
class MediaControls : public ESpace
{
public:
    explicit MediaControls(EMediaPlayer *owner);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPointer<EMediaPlayer> m_owner;
};

class MediaSlider : public ESlider
{
public:
    MediaSlider(QWidget *parent, bool continuous);

protected:
    bool event(QEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    bool m_continuous;
};

MediaSlider::MediaSlider(QWidget *parent, bool continuous) : ESlider(parent), m_continuous(continuous)
{
}
bool MediaSlider::event(QEvent *event)
{
    const bool pointer = m_continuous && (event->type() == QEvent::MouseMove || event->type() == QEvent::MouseButtonPress ||
                                         event->type() == QEvent::MouseButtonRelease);
    const double step = numberStep();
    QPointer<MediaSlider> guard(this);
    // The volume slider has no pointer step, while its keyboard step remains 0.1.
    if (pointer)
        setNumberStep(1e-12);
    if (!guard)
        return true;
    const bool result = ESlider::event(event);
    if (guard && pointer)
        setNumberStep(step);
    return result;
}
void MediaSlider::wheelEvent(QWheelEvent *event)
{
    event->ignore();
}
void MediaSlider::keyPressEvent(QKeyEvent *event)
{
    if (!isEnabled())
        return;
    const int key = event->key();
    int direction = key == Qt::Key_Right ? 1 : key == Qt::Key_Left ? -1 : 0;
    if (!direction)
    {
        QWidget::keyPressEvent(event);
        return;
    }
    if (layoutDirection() == Qt::RightToLeft && (key == Qt::Key_Left || key == Qt::Key_Right))
        direction = -direction;
    if (invertedControls())
        direction = -direction;
    const double next = qBound(numberMinimum(), numberValue() + direction * numberStep(), numberMaximum());
    if (next != numberValue())
    {
        QPointer<MediaSlider> guard(this);
        setNumberValue(next);
        if (!guard)
            return;
        emit sliderMoved(value());
        if (!guard)
            return;
        emit moved(numberValue());
        if (!guard)
            return;
        showValueTooltip(numberValue(), handleRectFor(numberValue()).center().toPoint());
    }
    event->accept();
}
MediaControls::MediaControls(EMediaPlayer *owner) : ESpace(owner), m_owner(owner)
{
    contentLayout()->setEnabled(false);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
void MediaControls::paintEvent(QPaintEvent *event)
{
    {
        QPainter painter(this);
        painter.fillRect(QRect(0, 0, m_owner ? m_owner->width() : 0, height()), ETheme::instance()->surface());
    }
    ESpace::paintEvent(event);
}
}
EECharts::EECharts(QWidget *parent) : EContainer(parent), m_bridge(new EEChartsBridge(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    connect(m_bridge, &EEChartsBridge::changed, this, &EECharts::changed);
    connect(m_bridge, &EEChartsBridge::finished, this, &EECharts::finished);
    connect(m_bridge, &EEChartsBridge::optionChanged, this, &EECharts::optionChanged);
    connect(m_bridge, &EEChartsBridge::clicked, this, &EECharts::clicked);
    connect(m_bridge, &EEChartsBridge::dataZoomed, this, &EECharts::dataZoomed);
    connect(m_bridge, &EEChartsBridge::legendSelected, this, &EECharts::legendSelected);
    connect(m_bridge,
            &EEChartsBridge::readyChanged,
            this,
            [this]
            {
                const bool value = isReady();
                QPointer<EECharts> guard(this);
                emit readyChanged(value);
                if (guard && value)
                    emit ready();
            });
    connect(m_bridge,
            &EEChartsBridge::failed,
            this,
            [this](const QString &message)
            {
                QPointer<EECharts> guard(this);
                emit failed(message);
                if (guard)
                    emit loadFailed();
            });
#ifdef EUI_WITH_WEBENGINE
    auto *view    = new QWebEngineView(this);
    m_view        = view;
    auto *channel = new QWebChannel(view);
    channel->registerObject(QStringLiteral("chartBridge"), m_bridge);
    view->page()->setWebChannel(channel);
    view->page()->setBackgroundColor(ETheme::instance()->surface());
    view->setContextMenuPolicy(Qt::NoContextMenu);
    connect(view,
            &QWebEngineView::loadFinished,
            this,
            [this](bool okay)
            {
                if (!okay)
                    m_bridge->report(QStringLiteral("error"), tr("Failed to load the chart page."));
            });
    connect(view->page(),
            &QWebEnginePage::renderProcessTerminated,
            this,
            [this](QWebEnginePage::RenderProcessTerminationStatus, int exitCode) { m_bridge->terminate(exitCode); });
    connect(ETheme::instance(),
            &ETheme::changed,
            view,
            [view] { view->page()->setBackgroundColor(ETheme::instance()->surface()); });
    addWidget(view, 1);

#else
    auto *label = new QLabel(m_bridge->errorString(), this);
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    addWidget(label, 1);
#endif
}
EECharts::~EECharts()
{
#ifdef EUI_WITH_WEBENGINE
    if (m_view)
    {
        auto *view = static_cast<QWebEngineView *>(m_view.data());
        disconnect(view, nullptr, this, nullptr);
        disconnect(view->page(), nullptr, this, nullptr);
        delete view;
    }
#endif
}
void EECharts::showEvent(QShowEvent *event)
{
    EContainer::showEvent(event);
#ifdef EUI_WITH_WEBENGINE
    if (!m_loaded && m_view)
    {
        m_loaded = true;
        static_cast<QWebEngineView *>(m_view.data())->setUrl(m_bridge->pageUrl());
    }
#endif
}
bool EECharts::isReady() const
{
    return m_bridge->ready();
}
bool EECharts::available() const
{
    return m_view != nullptr;
}
QString EECharts::renderer() const
{
    return m_bridge->renderer();
}
QString EECharts::language() const
{
    return m_bridge->language();
}
QString EECharts::errorString() const
{
    return m_bridge->errorString();
}
QJsonObject EECharts::option() const
{
    return QJsonObject::fromVariantMap(m_bridge->option());
}
QSize EECharts::sizeHint() const
{
    return QSize(640, 360);
}
void EECharts::clear()
{
    m_bridge->clear();
}
void EECharts::resize()
{
    resizeChart();
}
void EECharts::resizeChart()
{
    m_bridge->resize();
}
void EECharts::setRenderer(const QString &renderer)
{
    m_bridge->setRenderer(renderer);
}
void EECharts::setLanguage(const QString &language)
{
    m_bridge->setLanguage(language);
}
void EECharts::setOption(const QJsonObject &option)
{
    m_bridge->setOption(option.toVariantMap());
}
void EECharts::setOption(const QJsonObject &option, const QJsonObject &settings)
{
    m_bridge->setOption(option.toVariantMap(), settings.toVariantMap());
}
void EECharts::appendData(const QJsonObject &data)
{
    m_bridge->appendData(data.toVariantMap());
}
void EECharts::dispatchAction(const QJsonObject &action)
{
    m_bridge->dispatchAction(action.toVariantMap());
}
void EECharts::resizeEvent(QResizeEvent *event)
{
    EContainer::resizeEvent(event);
    resizeChart();
}
EMediaPlayer::EMediaPlayer(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSpacing(0);
#ifdef EUI_WITH_MULTIMEDIA
    auto *player = new QMediaPlayer(this);
    m_player     = player;
    auto *video  = new QVideoWidget(this);
    auto colors  = palette();
    colors.setColor(QPalette::Window, QColor("#141414"));
    setPalette(colors);
    setAutoFillBackground(true);
    video->setAutoFillBackground(true);
    // An idle native video surface can paint black over its palette before the first source is set.
    video->hide();
    connect(this, &EMediaPlayer::sourceChanged, video, [video](const QUrl &url) { video->setVisible(!url.isEmpty()); });
    player->setVideoOutput(video);
    addWidget(video, 1);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    auto *audio = new QAudioOutput(player);
    m_audio     = audio;
    player->setAudioOutput(audio);
    connect(player,
            &QMediaPlayer::errorOccurred,
            this,
            [this](QMediaPlayer::Error code, const QString &message)
            {
                if (code != QMediaPlayer::NoError)
                    reportError(message.isEmpty() ? tr("Media playback failed (%1)").arg(int(code)) : message);
            });
    connect(player,
            &QMediaPlayer::playbackStateChanged,
            this,
            [this](QMediaPlayer::PlaybackState state)
            {
                syncControls();
                emit playbackStateChanged(int(state));
            });
    connect(audio,
            &QAudioOutput::volumeChanged,
            this,
            [this](float volume)
            {
                if (qAbs(m_volume - volume) > .000001)
                {
                    m_volume = volume;
                    syncControls();
                    emit volumeChanged(volume);
                }
            });
    connect(audio,
            &QAudioOutput::mutedChanged,
            this,
            [this](bool muted)
            {
                if (m_muted != muted)
                {
                    m_muted = muted;
                    syncControls();
                    emit mutedChanged(muted);
                }
            });
#else
    connect(player,
            QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error),
            this,
            [this, player](QMediaPlayer::Error code)
            {
                if (code != QMediaPlayer::NoError)
                {
                    const auto message = player->errorString();
                    reportError(message.isEmpty() ? tr("Media playback failed (%1)").arg(int(code)) : message);
                }
            });
    connect(player,
            &QMediaPlayer::stateChanged,
            this,
            [this](QMediaPlayer::State state)
            {
                syncControls();
                emit playbackStateChanged(int(state));
            });
    connect(player,
            &QMediaPlayer::volumeChanged,
            this,
            [this](int volume)
            {
                const double value = volume / 100.;
                if (m_volume != value)
                {
                    m_volume = value;
                    syncControls();
                    emit volumeChanged(value);
                }
            });
    connect(player,
            &QMediaPlayer::mutedChanged,
            this,
            [this](bool muted)
            {
                if (m_muted != muted)
                {
                    m_muted = muted;
                    syncControls();
                    emit mutedChanged(muted);
                }
            });
#endif
    connect(player,
            &QMediaPlayer::positionChanged,
            this,
            [this](qint64 position)
            {
                syncControls();
                emit positionChanged(position);
            });
    connect(player,
            &QMediaPlayer::durationChanged,
            this,
            [this](qint64 duration)
            {
                m_notifiedDuration = duration;
                syncControls();
                emit durationChanged(duration);
            });
    connect(player,
            &QMediaPlayer::seekableChanged,
            this,
            [this](bool seekable)
            {
                syncControls();
                emit seekableChanged(seekable);
            });
#else
    auto *label = new QLabel(tr("Build with EUI_WITH_MULTIMEDIA=ON to enable the media player."), this);
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    addWidget(label, 1);
#endif
    m_controls = new MediaControls(this);
    m_controls->setObjectName("mediaControls");
    m_controls->setFixedHeight(48);
    m_play = new ETextButton(m_controls);
    m_seek = new MediaSlider(m_controls, false);
    m_seek->setMinimumSize(0, 0);
    m_seek->setNumberStep(1000);
    m_mute = new ETextButton(m_controls);
    m_volumeSlider = new MediaSlider(m_controls, true);
    m_volumeSlider->setFixedWidth(64);
    m_volumeSlider->setNumberRange(0, 1);
    m_volumeSlider->setNumberStep(.1);
    connect(m_play, &EButton::clicked, this, [this] { playbackState() == 1 ? pause() : play(); });
    connect(m_mute, &EButton::clicked, this, [this] { setMuted(!muted()); });
    connect(m_seek, &ESlider::moved, this, [this](double position) { seek(qint64(position)); });
    connect(m_volumeSlider, &ESlider::moved, this, &EMediaPlayer::setVolume);
    syncControls();
    layoutControls();
}
EMediaPlayer::~EMediaPlayer()
{
    if (m_audio)
        disconnect(m_audio, nullptr, this, nullptr);
    if (m_player)
    {
        disconnect(m_player, nullptr, this, nullptr);
        delete m_player;
        m_player = nullptr;
    }
    delete m_controls;
}
QSize EMediaPlayer::sizeHint() const
{
    return QSize(480, 300);
}
bool EMediaPlayer::muted() const
{
    return m_muted;
}
bool EMediaPlayer::autoPlay() const
{
    return m_autoPlay;
}
bool EMediaPlayer::available() const
{
    return m_player != nullptr;
}
bool EMediaPlayer::controlsVisible() const
{
    return m_controlsVisible;
}
QUrl EMediaPlayer::source() const
{
    return m_source;
}
double EMediaPlayer::volume() const
{
    return m_volume;
}
QString EMediaPlayer::errorString() const
{
    return m_error;
}
qint64 EMediaPlayer::position() const
{
#ifdef EUI_WITH_MULTIMEDIA
    return static_cast<QMediaPlayer *>(m_player)->position();
#else
    return 0;
#endif
}
qint64 EMediaPlayer::duration() const
{
#ifdef EUI_WITH_MULTIMEDIA
    return static_cast<QMediaPlayer *>(m_player)->duration();
#else
    return 0;
#endif
}
bool EMediaPlayer::seekable() const
{
#ifdef EUI_WITH_MULTIMEDIA
    return static_cast<QMediaPlayer *>(m_player)->isSeekable();
#else
    return false;
#endif
}
int EMediaPlayer::playbackState() const
{
#ifdef EUI_WITH_MULTIMEDIA
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return int(static_cast<QMediaPlayer *>(m_player)->playbackState());
#else
    return int(static_cast<QMediaPlayer *>(m_player)->state());
#endif
#else
    return 0;
#endif
}
void EMediaPlayer::play()
{
#ifdef EUI_WITH_MULTIMEDIA
    static_cast<QMediaPlayer *>(m_player)->play();
#endif
}
void EMediaPlayer::stop()
{
#ifdef EUI_WITH_MULTIMEDIA
    static_cast<QMediaPlayer *>(m_player)->stop();
#endif
}
void EMediaPlayer::pause()
{
#ifdef EUI_WITH_MULTIMEDIA
    static_cast<QMediaPlayer *>(m_player)->pause();
#endif
}
bool EMediaPlayer::seek(qint64 position)
{
    if (!available() || !seekable())
        return false;
#ifdef EUI_WITH_MULTIMEDIA
    static_cast<QMediaPlayer *>(m_player)->setPosition(qBound(qint64(0), position, duration()));
#endif
    return true;
}
void EMediaPlayer::setSource(const QUrl &source)
{
    if (m_source == source)
        return;
    m_source            = source;
    const bool hadError = !m_error.isEmpty();
    m_error.clear();
    QPointer<EMediaPlayer> guard(this);
#ifdef EUI_WITH_MULTIMEDIA
    auto *player = static_cast<QMediaPlayer *>(m_player);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    player->setSource(source);
#else
    player->setMedia(source);
#endif
    if (!guard || m_source != source)
        return;
    if (m_autoPlay && !source.isEmpty())
        player->play();
#endif
    if (!guard || m_source != source)
        return;
    const qint64 currentDuration = duration();
    if (m_notifiedDuration != currentDuration)
    {
        m_notifiedDuration = currentDuration;
        syncControls();
        if (!guard || m_source != source)
            return;
        emit durationChanged(currentDuration);
        if (!guard || m_source != source)
            return;
    }
    if (hadError)
        emit errorStringChanged(m_error);
    if (guard && m_source == source)
        emit sourceChanged(source);
}
void EMediaPlayer::setMuted(bool muted)
{
    if (m_muted == muted)
        return;
    m_muted = muted;
    QPointer<EMediaPlayer> guard(this);
#ifdef EUI_WITH_MULTIMEDIA
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    static_cast<QAudioOutput *>(m_audio)->setMuted(muted);
#else
    static_cast<QMediaPlayer *>(m_player)->setMuted(muted);
#endif
#endif
    if (guard)
    {
        syncControls();
        emit mutedChanged(muted);
    }
}
void EMediaPlayer::setVolume(double volume)
{
    if (!std::isfinite(volume))
        return;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (volume < 0 || volume > 1)
        return;
#endif
    volume = qBound(0., volume, 1.);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    volume = qRound(volume * 100) / 100.;
#endif
    if (m_volume == volume)
        return;
    m_volume = volume;
    QPointer<EMediaPlayer> guard(this);
#ifdef EUI_WITH_MULTIMEDIA
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    static_cast<QAudioOutput *>(m_audio)->setVolume(float(volume));
#else
    static_cast<QMediaPlayer *>(m_player)->setVolume(qRound(volume * 100));
#endif
#endif
    if (guard)
    {
        syncControls();
        emit volumeChanged(volume);
    }
}
void EMediaPlayer::setAutoPlay(bool autoplay)
{
    if (m_autoPlay == autoplay)
        return;
    m_autoPlay = autoplay;
    emit autoPlayChanged(autoplay);
}
void EMediaPlayer::setControlsVisible(bool visible)
{
    if (m_controlsVisible == visible)
        return;
    m_controlsVisible = visible;
    m_controls->setVisible(visible && available() && isVisible());
    emit controlsVisibleChanged(visible);
}
void EMediaPlayer::syncControls()
{
    if (!m_controls)
        return;
    m_controls->setVisible(m_controlsVisible && available() && isVisible());
    m_play->setIconSource(int(playbackState() == 1 ? EIcons::IconType::PAUSE : EIcons::IconType::PLAY));
    m_play->setAccessibleName(playbackState() == 1 ? EConfigProvider::textFor(this, "Pause")
                                                   : EConfigProvider::textFor(this, "Play"));
    m_mute->setIconSource(int(m_muted ? EIcons::IconType::VOLUME_XMARK : EIcons::IconType::VOLUME_FILL));
    m_mute->setAccessibleName(EConfigProvider::textFor(this, "Mute"));
    m_seek->setNumberRange(0, double(duration()));
    m_seek->setEnabled(seekable());
    if (!m_seek->isSliderDown())
        m_seek->setNumberValue(double(position()));
    m_volumeSlider->setNumberValue(m_volume);
}
void EMediaPlayer::layoutControls()
{
    if (!m_controls)
        return;
    QWidget *host = parentWidget() ? parentWidget() : this;
    if (m_controls->parentWidget() != host)
        m_controls->setParent(host);
    const auto playSize = m_play->sizeHint(), muteSize = m_mute->sizeHint();
    const int seekWidth = qMax(0, width() - 184);
    const int muteX = 20 + playSize.width() + (seekWidth > 0 ? seekWidth + 12 : 0);
    const int volumeX = muteX + muteSize.width() + 12;
    const QPoint origin = host == this ? QPoint() : pos();
    m_controls->setGeometry(origin.x(), origin.y() + height() - 48, qMax(width(), volumeX + 64), 48);
    m_controls->setVisible(m_controlsVisible && available() && isVisible());
    m_controls->setEnabled(isEnabled());
    m_controls->raise();
    m_play->setGeometry(8, 8, playSize.width(), playSize.height());
    m_seek->setGeometry(20 + playSize.width(), (48 - m_seek->sizeHint().height()) / 2, seekWidth, m_seek->sizeHint().height());
    m_mute->setGeometry(muteX, 8, muteSize.width(), muteSize.height());
    m_volumeSlider->setGeometry(volumeX,
                                (48 - m_volumeSlider->sizeHint().height()) / 2,
                                64,
                                m_volumeSlider->sizeHint().height());
}
bool EMediaPlayer::event(QEvent *event)
{
    QPointer<EMediaPlayer> guard(this);
    const bool result = EContainer::event(event);
    if (guard && (event->type() == QEvent::Move || event->type() == QEvent::Show ||
                  event->type() == QEvent::Hide || event->type() == QEvent::ParentChange ||
                  event->type() == QEvent::EnabledChange))
        layoutControls();
    return result;
}
void EMediaPlayer::resizeEvent(QResizeEvent *event)
{
    EContainer::resizeEvent(event);
    layoutControls();
}
void EMediaPlayer::reportError(const QString &message)
{
    m_error = message;
    QPointer<EMediaPlayer> guard(this);
    emit errorStringChanged(message);
    if (!guard)
        return;
    emit failed(message);
    if (guard)
        emit error(message);
}
}
