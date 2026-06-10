#include "stopwatch.h"
#include <QDebug>


Stopwatch::Stopwatch(QObject *parent) : QObject(parent), m_pausedTime(0.0), m_lastCircleTime(0.0), m_running(false){
    connect(&m_updateTimer,&QTimer::timeout,this,&Stopwatch::updateTimer);
    m_updateTimer.setInterval(100);
}


void Stopwatch::circle() {
    if (m_running) {
        double currentTotal = getCurrentTime();
        double circleTime = currentTotal - m_lastCircleTime;
        m_circles.append(circleTime);
        m_lastCircleTime = currentTotal;
    }
}


QString Stopwatch::getTimeString() const {
    double time = getCurrentTime();
    int minutes = static_cast<int>(time) / 60;
    int seconds = static_cast<int>(time) % 60;
    int hundredths = static_cast<int>((time - static_cast<int>(time)) * 100);
    return QString("%1:%2:%3")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'))
        .arg(hundredths, 2, 10, QChar('0'));
}


QString Stopwatch::getLastCircleString() const {
    if (m_circles.isEmpty()) {
        return "Нет кругов";
    }
    double circleTime = m_circles.last();
    int minutes = static_cast<int>(circleTime) / 60;
    int seconds = static_cast<int>(circleTime) % 60;
    int hundredths = static_cast<int>((circleTime - static_cast<int>(circleTime)) * 100);
    return QString("Круг %1: %2:%3:%4")
        .arg(m_circles.size())
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'))
        .arg(hundredths, 2, 10, QChar('0'));
}


void Stopwatch::reset(){
    bool wasRunning = m_running;
    if(wasRunning){
        m_updateTimer.stop();
    }
    m_pausedTime = 0.0;
    m_lastCircleTime = 0.0;
    m_circles.clear();
    m_running = false;

    if(wasRunning){
        m_elapsedTimer.start();
        m_running = true;
        m_updateTimer.start();
    }
    emit timeUpdated(0.0);
}


Stopwatch::~Stopwatch(){
    stop();
}

void Stopwatch::start(){
    if(!m_running){
        m_elapsedTimer.start();
        m_running = true;
        m_updateTimer.start();
    }
}

void Stopwatch::stop(){
    if(m_running){
        m_pausedTime += m_elapsedTimer.elapsed()/1000.0;
        m_running = false;
        m_updateTimer.stop();
        emit timeUpdated(getCurrentTime());
    }
}

double Stopwatch::getCurrentTime() const{
    if(m_running){
        return m_pausedTime + m_elapsedTimer.elapsed()/1000.0;
    }else{
        return m_pausedTime;
    }
}

bool Stopwatch::isRunning() const {
    return m_running;
}

void Stopwatch::updateTimer(){
    if(m_running){
        emit timeUpdated(getCurrentTime());
    }
}