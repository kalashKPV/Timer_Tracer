#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "pathsettings.h"
#include <QMessageBox>
#include <QProcess>
#include <QSharedMemory>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(&threadStopWatch, &QThread::started, &stopWatch, &StopWatch::run);

    connect(&stopWatch, &StopWatch::sendTime, this, &MainWindow::updateTime);

    connect(&stopWatch, &StopWatch::finished, &threadStopWatch, &QThread::terminate);

    stopWatch.moveToThread(&threadStopWatch);

    connect(ui->logButton, &QPushButton::clicked, this, &MainWindow::openNotepad);

    if(stopWatch.resume()) {
        threadStopWatch.start();
    }


}

MainWindow::~MainWindow()
{
    if (threadStopWatch.isRunning()) {
        threadStopWatch.terminate();
    }
    delete ui;
}


void MainWindow::closeEvent(QCloseEvent * event)
{

    if(this->isVisible() && stopWatch.running() && !stopWatch.stop()){
        event->ignore();
        this->hide();
    } else {
        return;
    }

    // Бесконечный цикл для проверки запущенных процессов
    while (true) {
        QProcess process;
        process.start("tasklist");
        process.waitForFinished();

        QString output = process.readAllStandardOutput();
        int count = output.count("TimeTracer.exe");  // Считаем количество экземпляров 


        // Если запущено менее двух экземпляров, выходим из цикла
        if (count >= 2) {
            break;  // Выход из цикла
        }

        // Задержка перед следующей проверкой, чтобы не перегружать процессор
        QThread::sleep(1);  // Ждем 1 секунду
    }

    // Показываем главное окно после выхода из цикла
    this->show();

}


void MainWindow::updateTime(QString time) {
    ui->timer->setText(time);
}

void MainWindow::on_startButton_clicked()
{
    if(!stopWatch.running()) {
        stopWatch.setRunning(true);
        threadStopWatch.start();
    }
    stopWatch.setStop(false);
}


void MainWindow::on_StopButton_clicked()
{
    stopWatch.setStop(true);
}


void MainWindow::on_resetButton_clicked()
{
    stopWatch.setRunning(false);
    stopWatch.setStop(false);
    ui->timer->setText("00:00:00.000");
}

void MainWindow::set_path(QString path, int logTime, bool runAfterRestart)
{
    qDebug() << path;
    stopWatch.setPath(path);
    stopWatch.setLogTime(logTime);
    stopWatch.setRunAfterRestart(runAfterRestart);
    stopWatch.setNewPathToFile();
}

void MainWindow::on_settingsButton_clicked()
{
    if (!stopWatch.running()) {
        PathSettings pathSettings(stopWatch.path(), stopWatch.logTime(), stopWatch.runAfterRestart());
        connect(&pathSettings,SIGNAL(sendData(QString, int, bool)),this,SLOT(set_path(QString, int, bool)));
        pathSettings.setModal(true);
        pathSettings.exec();
    } else {
        QMessageBox::critical(this, "Stop stopwath", "Уou need to reset the stopwatch");
    }

}

void MainWindow::openNotepad() {
    QProcess::startDetached("notepad.exe", QStringList() << stopWatch.path());
}

