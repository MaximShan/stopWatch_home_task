#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <QObject>
#include <QElapsedTimer>
#include <QTimer>
#include <QList>
#include <QString>

class Stopwatch : public QObject{
    Q_OBJECT
public:
    explicit Stopwatch(QObject *parent = nullptr);
    ~Stopwatch();

    void start();
    void stop();
    void reset();
    void circle();

    double getCurrentTime() const;
    bool isRunning() const;

    QString getTimeString() const;
    QString getLastCircleString() const;

signals:
    void timeUpdated(double seconds);

private slots:
    void updateTimer();

private:
    QElapsedTimer m_elapsedTimer;
    QTimer m_updateTimer;
    double m_pausedTime;
    double m_lastCircleTime;
    bool m_running;

    QList<double> m_circles;
};

#endif // STOPWATCH_H