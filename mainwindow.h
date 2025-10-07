#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QThread>
#include "stopwatch.h"
#include <QCloseEvent>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent * event);

private slots:
    void on_startButton_clicked();

    void on_StopButton_clicked();

    void updateTime(QString time);

    void on_resetButton_clicked();

    void set_path(QString path, int logTime, bool runAfterRestart);

    void on_settingsButton_clicked();

    void openNotepad();

private:
    Ui::MainWindow *ui;
    QThread threadStopWatch;
    StopWatch stopWatch;
};
#endif // MAINWINDOW_H
