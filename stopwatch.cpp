#include "stopwatch.h"

Stopwatch::Stopwatch(QObject *parent) : QObject(parent), m_pausedTime(0.0), m_running(false){
    connect(&m_updateTimer,&QTimer::timeout,this,&Stopwatch::updateTimer);
    m_updateTimer.setInterval(100);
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
        m_pausedTime +=m_elapsedTimer.elapsed()/1000.0;
        m_running = false;
        m_updateTimer.stop();
        emit timeUpdated(getCurrentTime());
    }
}

void Stopwatch::reset(){
    bool wasRunning = m_running;
    if(wasRunning){
        m_updateTimer.stop();
    }
    m_pausedTime = 0.0;
    m_running = false;

    if(wasRunning){
        m_elapsedTimer.start();
        m_running = true;
        m_updateTimer.start();
    }
    emit timeUpdated(0.0);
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