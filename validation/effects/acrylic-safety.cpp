#include <QDir>
#include <QFile>
#include <QTest>
#include <QTimer>
#include <QThread>
#include <QPainter>
#include <QPointer>
#include <QRunnable>
#include <QSemaphore>
#include <functional>
#include <QJsonObject>
#include <QThreadPool>
#include <QApplication>
#include <QElapsedTimer>
#include <QJsonDocument>

#include "EAcrylic.h"

class PoolBlocker : public QRunnable
{
public:
    PoolBlocker(QSemaphore &started, QSemaphore &release);

    void run() override;

private:
    QSemaphore &m_release;
    QSemaphore &m_started;
};
PoolBlocker::PoolBlocker(QSemaphore &started, QSemaphore &release) : m_release(release), m_started(started)
{
}
void PoolBlocker::run()
{
    m_started.release();
    m_release.acquire();
}

class CallbackSource : public QWidget
{
public:
    explicit CallbackSource(QWidget *parent);

    std::function<void()> callback;

protected:
    void paintEvent(QPaintEvent *) override;
};
CallbackSource::CallbackSource(QWidget *parent) : QWidget(parent)
{
}
void CallbackSource::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::green);
    const auto handler = callback;
    if (handler)
        handler();
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("acrylic_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(600, 600);
    QPointer<QWidget> source = new QWidget(&owner);
    source->setGeometry(0, 0, 512, 512);
    source->setAutoFillBackground(true);
    auto palette = source->palette();
    palette.setColor(QPalette::Window, Qt::green);
    source->setPalette(palette);
    QWidget second(&owner);
    second.setGeometry(0, 0, 512, 512);
    second.setAutoFillBackground(true);
    palette.setColor(QPalette::Window, Qt::blue);
    second.setPalette(palette);
    QPointer<EUI::EAcrylic> acrylic = new EUI::EAcrylic(&owner);
    acrylic->setGeometry(0, 0, 512, 512);
    acrylic->setBlurRadius(128);
    bool matched = false;
    owner.show();
    QTest::qWait(10);
    if (mode == "capture-delete" || mode == "capture-reenter")
    {
        CallbackSource callbackSource(&owner);
        callbackSource.setGeometry(0, 0, 160, 80);
        callbackSource.hide();
        callbackSource.callback = [&]
        {
            callbackSource.callback = {};
            if (mode == "capture-delete")
                delete acrylic.data();
            else
                acrylic->setSourceItem(&second);
        };
        acrylic->setSourceItem(&callbackSource);
        QElapsedTimer timer;
        timer.start();
        while (timer.elapsed() < 2000 && acrylic && !acrylic->ready())
            QTest::qWait(10);
        matched = mode == "capture-delete" ? !acrylic : acrylic && acrylic->ready() && acrylic->sourceItem() == &second;
    }
    else if (mode == "ready-delete" || mode == "changed-delete" || mode == "source-ready-delete" ||
             mode == "destroyed-ready-delete")
    {
        if (mode == "destroyed-ready-delete")
        {
            acrylic->setSourceItem(source);
            QTest::qWait(100);
        }
        bool armed = true;
        if (mode == "changed-delete")
            QObject::connect(acrylic,
                             &EUI::EAcrylic::changed,
                             &owner,
                             [&]
                             {
                                 if (armed)
                                     delete acrylic.data();
                             });
        else
            QObject::connect(acrylic,
                             &EUI::EAcrylic::readyChanged,
                             &owner,
                             [&]
                             {
                                 if (armed && (mode != "ready-delete" || acrylic->ready()))
                                     delete acrylic.data();
                             });
        if (mode == "destroyed-ready-delete")
            delete source.data();
        else if (mode == "changed-delete")
            acrylic->setTintOpacity(.2);
        else
            acrylic->setSourceItem(source);
        QTest::qWait(200);
        armed   = false;
        matched = !acrylic;
    }
    else if (mode == "ready-reenter")
    {
        bool switched = false;
        QObject::connect(acrylic,
                         &EUI::EAcrylic::readyChanged,
                         &owner,
                         [&]
                         {
                             if (acrylic->ready() && !switched)
                             {
                                 switched = true;
                                 acrylic->setSourceItem(&second);
                             }
                         });
        acrylic->setSourceItem(source);
        QElapsedTimer timer;
        timer.start();
        while (timer.elapsed() < 2000 && (!switched || !acrylic->ready()))
            QTest::qWait(10);
        matched = switched && acrylic->ready() && acrylic->sourceItem() == &second;
    }
    else if (mode == "self" || mode == "ancestor")
    {
        acrylic->setSourceItem(mode == "self" ? static_cast<QWidget *>(acrylic) : &owner);
        matched = !acrylic->sourceItem() && !acrylic->ready();
    }
    else if (mode == "async" || mode == "worker-delete" || mode == "worker-clear" || mode == "worker-replace")
    {
        QSemaphore started, release;
        auto *pool         = QThreadPool::globalInstance();
        const int previous = pool->maxThreadCount();
        pool->setMaxThreadCount(1);
        pool->start(new PoolBlocker(started, release));
        if (!started.tryAcquire(1, 2000))
            qFatal("Thread pool blocker failed");
        int beats = 0, readyCount = 0;
        bool mainThread = true;
        QTimer heartbeat;
        heartbeat.setInterval(5);
        QObject::connect(&heartbeat, &QTimer::timeout, &owner, [&] { ++beats; });
        heartbeat.start();
        QObject::connect(acrylic,
                         &EUI::EAcrylic::readyChanged,
                         &owner,
                         [&]
                         {
                             if (acrylic && acrylic->ready())
                             {
                                 ++readyCount;
                                 mainThread = mainThread && QThread::currentThread() == app.thread();
                             }
                         });
        acrylic->setSourceItem(source);
        QTest::qWait(60);
        matched = !acrylic->ready() && beats >= 3;
        if (mode == "worker-delete")
            delete acrylic.data();
        if (mode == "worker-clear")
            acrylic->setSourceItem(nullptr);
        if (mode == "worker-replace")
            acrylic->setSourceItem(&second);
        release.release();
        QElapsedTimer timer;
        timer.start();
        while (timer.elapsed() < 2000 && acrylic && (mode == "async" || mode == "worker-replace") && !acrylic->ready())
            QTest::qWait(10);
        pool->waitForDone(2000);
        QTest::qWait(30);
        matched = matched && mainThread;
        if (mode == "worker-delete")
            matched = matched && !acrylic;
        else if (mode == "worker-clear")
            matched = matched && !acrylic->ready() && !acrylic->sourceItem() && readyCount == 0;
        else
            matched = matched && acrylic->ready() && readyCount == 1 &&
                      acrylic->sourceItem() == (mode == "worker-replace" ? &second : source.data());
        pool->setMaxThreadCount(previous);
    }
    else
        qFatal("Unknown acrylic safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write acrylic safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
