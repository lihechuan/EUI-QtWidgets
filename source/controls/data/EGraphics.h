#pragma once

#include <QImage>
#include <QTimer>
#include <QVector>
#include <QWidget>
#include <QJsonObject>
#include <QPainterPath>
#include <QElapsedTimer>

namespace EUI
{
class EImageCropper : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QImage image READ image WRITE setImage)
    Q_PROPERTY(QRectF cropRect READ cropRect NOTIFY cropChanged)
    Q_PROPERTY(qreal aspectRatio READ aspectRatio WRITE setAspectRatio)

public:
    explicit EImageCropper(QWidget *parent = nullptr);

    void reset();
    QImage image() const;
    QImage cropped() const;
    QRectF cropRect() const;
    bool zoom(qreal factor);
    bool rotate(int degrees);
    QRect sourceRect() const;
    qreal aspectRatio() const;
    int rotationAngle() const;
    bool load(const QString &path);
    QSize sizeHint() const override;
    void setAspectRatio(qreal ratio);
    bool setCrop(const QRectF &area);
    void setImage(const QImage &image);
    bool exportImage(const QString &path) const;

signals:
    void cropChanged();

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QRectF bounds() const;
    QTransform transform() const;
    QPointF mapPoint(const QPointF &point) const;

    QRectF m_area;
    QImage m_image;
    int m_angle = 0;
    QPointF m_origin;
    QRectF m_original;
    qreal m_ratio = 0;
    bool m_moving = false;
};

class ESignature : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(qreal penWidth READ penWidth WRITE setPenWidth)
    Q_PROPERTY(QColor penColor READ penColor WRITE setPenColor)
    Q_PROPERTY(int strokeCount READ strokeCount NOTIFY strokesChanged)

public:
    explicit ESignature(QWidget *parent = nullptr);

    bool undo();
    bool clear();
    bool endStroke();
    QImage image() const;
    qreal penWidth() const;
    QColor penColor() const;
    int strokeCount() const;
    void setPenWidth(qreal width);
    bool addPoint(qreal x, qreal y);
    QSize sizeHint() const override;
    bool beginStroke(qreal x, qreal y);
    void setPenColor(const QColor &color);
    bool exportImage(const QString &path) const;

signals:
    void strokesChanged();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void draw(QPainter &painter) const;
    QPointF normalize(qreal x, qreal y) const;

    qreal m_width  = 2.5;
    bool m_drawing = false;
    QColor m_color = Qt::black;
    QList<QPolygonF> m_strokes;
};

class EBarcode : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool valid READ valid)
    Q_PROPERTY(QString digits READ digits)
    Q_PROPERTY(QString value READ value WRITE setValue)
    Q_PROPERTY(QString format READ format WRITE setFormat)
    Q_PROPERTY(int moduleWidth READ moduleWidth WRITE setModuleWidth)

public:
    explicit EBarcode(QWidget *parent = nullptr);

    bool valid() const;
    QImage image() const;
    QString value() const;
    QString digits() const;
    QString format() const;
    int moduleWidth() const;
    QString modules() const;
    void setShowText(bool show);
    void setBarHeight(int height);
    void setModuleWidth(int width);
    void setQuietZone(int modules);
    QSize sizeHint() const override;
    void setValue(const QString &value);
    void setFormat(const QString &format);
    bool exportImage(const QString &path) const;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_value;
    QString m_digits;
    int m_module     = 2;
    int m_height     = 92;
    int m_margin     = 11;
    bool m_showText  = true;
    QString m_format = "EAN-13";
};

class EEquation : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool valid READ valid)
    Q_PROPERTY(QString errorString READ errorString)
    Q_PROPERTY(QString formula READ formula WRITE setFormula)
    Q_PROPERTY(int pixelSize READ pixelSize WRITE setPixelSize)

public:
    explicit EEquation(QWidget *parent = nullptr);

    bool valid() const;
    int pixelSize() const;
    QString formula() const;
    QString errorString() const;
    void setPixelSize(int size);
    QSize sizeHint() const override;
    void setFormula(const QString &text);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void parse();

    QString m_error;
    QString m_formula;
    int m_pixels = 24;
    QPainterPath m_path;
};

class ELottie : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool ready READ ready)
    Q_PROPERTY(bool playing READ playing)
    Q_PROPERTY(int loops READ loops WRITE setLoops)
    Q_PROPERTY(qreal speed READ speed WRITE setSpeed)
    Q_PROPERTY(bool autoPlay READ autoPlay WRITE setAutoPlay)
    Q_PROPERTY(qreal progress READ progress NOTIFY progressChanged)

public:
    explicit ELottie(QWidget *parent = nullptr);

    bool play();
    void stop();
    void pause();
    int loops() const;
    bool ready() const;
    qreal frame() const;
    qreal speed() const;
    bool playing() const;
    bool autoPlay() const;
    qreal duration() const;
    qreal progress() const;
    void setLoops(int loops);
    bool seek(qreal progress);
    void setSpeed(qreal speed);
    QString errorString() const;
    bool load(const QString &path);
    void setAutoPlay(bool enabled);
    QSize sizeHint() const override;
    bool setAnimationData(const QByteArray &json);

signals:
    void finished();
    void progressChanged();
    void failed(const QString &error);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void advance();
    bool reject(const QString &key);

    int m_loop = 0;
    QTimer m_timer;
    QString m_error;
    int m_loops      = -1;
    qreal m_speed    = 1;
    bool m_auto      = true;
    qreal m_progress = 0;
    QElapsedTimer m_clock;
    QJsonObject m_document;
    QVector<QVector<int>> m_parents;
};
}
