#pragma once

#include <QUrl>
#include <QPointer>
#include <QJsonObject>

#include "../layout/ELayout.h"

namespace EUI
{
class ESlider;
class ETextButton;
class EEChartsBridge;

class EECharts : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(bool supported READ available)
    Q_PROPERTY(bool ready READ isReady NOTIFY readyChanged)
    Q_PROPERTY(QString renderer READ renderer WRITE setRenderer)
    Q_PROPERTY(QString errorString READ errorString NOTIFY changed)
    Q_PROPERTY(QJsonObject option READ option WRITE setOption NOTIFY optionChanged)

public:
    ~EECharts() override;
    explicit EECharts(QWidget *parent = nullptr);

    void clear();
    void resize();
    void resizeChart();
    bool isReady() const;
    bool available() const;
    QString language() const;
    QString renderer() const;
    using EContainer::resize;
    QJsonObject option() const;
    QString errorString() const;
    QSize sizeHint() const override;
    void appendData(const QJsonObject &data);
    void setLanguage(const QString &language);
    void setOption(const QJsonObject &option);
    void setRenderer(const QString &renderer);
    void dispatchAction(const QJsonObject &action);
    void setOption(const QJsonObject &option, const QJsonObject &settings);

signals:
    void ready();
    void changed();
    void finished();
    void loadFailed();
    void optionChanged();
    void readyChanged(bool ready);
    void failed(const QString &message);
    void clicked(const QVariantMap &parameters);
    void dataZoomed(const QVariantMap &parameters);
    void legendSelected(const QVariantMap &parameters);

protected:
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    bool m_loaded = false;
    EEChartsBridge *m_bridge;
    QPointer<QWidget> m_view;
};
class EMediaPlayer : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(bool seekable READ seekable NOTIFY seekableChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(qint64 position READ position NOTIFY positionChanged)
    Q_PROPERTY(bool muted READ muted WRITE setMuted NOTIFY mutedChanged)
    Q_PROPERTY(QUrl source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(QString errorString READ errorString NOTIFY errorStringChanged)
    Q_PROPERTY(double volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(int playbackState READ playbackState NOTIFY playbackStateChanged)
    Q_PROPERTY(bool autoPlay READ autoPlay WRITE setAutoPlay NOTIFY autoPlayChanged)
    Q_PROPERTY(bool controlsVisible READ controlsVisible WRITE setControlsVisible NOTIFY controlsVisibleChanged)

public:
    ~EMediaPlayer() override;
    explicit EMediaPlayer(QWidget *parent = nullptr);

    void play();
    void stop();
    void pause();
    bool muted() const;
    QUrl source() const;
    bool autoPlay() const;
    bool seekable() const;
    double volume() const;
    bool available() const;
    qint64 duration() const;
    qint64 position() const;
    int playbackState() const;
    void setMuted(bool muted);
    bool seek(qint64 position);
    QString errorString() const;
    bool controlsVisible() const;
    void setVolume(double volume);
    void setAutoPlay(bool autoplay);
    QSize sizeHint() const override;
    void setSource(const QUrl &source);
    void setControlsVisible(bool visible);

signals:
    void mutedChanged(bool muted);
    void volumeChanged(double volume);
    void error(const QString &message);
    void autoPlayChanged(bool autoplay);
    void failed(const QString &message);
    void seekableChanged(bool seekable);
    void playbackStateChanged(int state);
    void durationChanged(qint64 duration);
    void positionChanged(qint64 position);
    void sourceChanged(const QUrl &source);
    void controlsVisibleChanged(bool visible);
    void errorStringChanged(const QString &message);

protected:
    bool event(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void syncControls();
    void layoutControls();
    void reportError(const QString &message);

    QUrl m_source;
    QString m_error;
    ESlider *m_seek;
    ETextButton *m_mute;
    ETextButton *m_play;
    double m_volume = 1;
    bool m_muted    = false;
    bool m_autoPlay = false;
    ESlider *m_volumeSlider;
    QObject *m_audio          = nullptr;
    QObject *m_player         = nullptr;
    ESpace *m_controls        = nullptr;
    bool m_controlsVisible    = true;
    qint64 m_notifiedDuration = 0;
};
}
