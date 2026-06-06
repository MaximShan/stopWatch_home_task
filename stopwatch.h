#ifndef STOPWATCH_H
#define STOPWATCH_H


#include <QObject>
#include <QElapsedTimer>
#include <QTimer>

class Stopwatch : public QObject{
    Q_OBJECT
public:
    explicit Stopwatch(QObject *parent = nullptr);
    ~Stopwatch();

    void start();
    void stop();
    void reset();
    double getCurrentTime() const;
    bool isRunning() const;
signals:
    void timeUpdated(double seconds);

private slots:
    void updateTimer();

private:
    QElapsedTimer m_elapsedTimer;
    QTimer m_updateTimer;
    double m_pausedTime;
    bool m_running;
};

#endif // STOPWATCH_H
