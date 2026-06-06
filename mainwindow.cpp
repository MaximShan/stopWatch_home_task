#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QString>
#include <QTextCursor>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow), m_stopwatch(new Stopwatch(this))
    , m_lapCount(0)
    , m_lastLapTime(0.0)
    , m_totalTime(0.0)
{
    ui->setupUi(this);
    setWindowTitle("Секундомер");

    ui->pb_lapButton->setEnabled(false);

    connect(ui->pb_startStopButton, &QPushButton::clicked,
            this, &MainWindow::onStartStopButtonClicked);
    connect(ui->pb_clearButton, &QPushButton::clicked,
            this, &MainWindow::onClearButtonClicked);
    connect(ui->pb_lapButton, &QPushButton::clicked,
            this, &MainWindow::onLapButtonClicked);
    connect(m_stopwatch, &Stopwatch::timeUpdated,
            this, &MainWindow::onTimeUpdated);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onStartStopButtonClicked()
{
    if (m_stopwatch->isRunning()) {
        m_stopwatch->stop();
        ui->pb_startStopButton->setText("Старт");
        ui->pb_lapButton->setEnabled(false);
    } else {
        m_stopwatch->start();
        ui->pb_startStopButton->setText("Стоп");
        ui->pb_lapButton->setEnabled(true);
    }
}

void MainWindow::onClearButtonClicked()
{
    m_stopwatch->reset();
    m_lapCount = 0;
    m_lastLapTime = 0.0;
    m_totalTime = 0.0;
    ui->tb_textBrowser->clear();
    ui->lb_timeLabel->setText("0.0");

    if (!m_stopwatch->isRunning()) {
        ui->pb_lapButton->setEnabled(false);
        ui->pb_startStopButton->setText("Старт");
    }
}

void MainWindow::onLapButtonClicked()
{
    if (!m_stopwatch->isRunning()) {
        return;
    }

    double currentTime = m_stopwatch->getCurrentTime();
    double lapTime;

    if (m_lapCount == 0) {
        lapTime = currentTime;
    } else {
        lapTime = currentTime - m_lastLapTime;
    }

    m_lapCount++;
    m_lastLapTime = currentTime;

    QString lapText = QString("Круг %1, время: %2 сек")
                          .arg(m_lapCount)
                          .arg(lapTime, 0, 'f', 1);

    ui->tb_textBrowser->append(lapText);

    QTextCursor cursor = ui->tb_textBrowser->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->tb_textBrowser->setTextCursor(cursor);
}

void MainWindow::onTimeUpdated(double seconds)
{
    m_totalTime = seconds;
    QString timeText = QString::number(seconds, 'f', 1);
    ui->lb_timeLabel->setText(timeText);
}
