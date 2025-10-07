#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <QObject>
#include <QDateTime>
#include <QTime>

class StopWatch : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool running READ running WRITE setRunning NOTIFY runningChanged)
    Q_PROPERTY(bool stop READ stop WRITE setStop NOTIFY stopChanged)
    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged)

    bool m_running = false;
    bool m_stop = false;
    bool p_stop = false;
    bool p_resume = false;
    QDateTime p_time;
    QTime p_stoptime;
    QString m_path;

    int m_logTime = 300;
    bool p_runAfterRestart = false;

public:
    StopWatch(QObject *parent = nullptr);
    bool running() const;
    bool stop() const;

    bool resume() const;
    QString path() const;
    void setNewPathToFile();

    bool runAfterRestart() const;
    int logTime() const;

signals:
    void finished();
    void runningChanged(bool running);
    void stopChanged(bool stop);
    void sendTime(QString time);
    void pathChanged(QString path);


    void runAfterRestartChanged(bool runAfterRestart);
    void logTimeChanged(int logTime);

public slots:
    void run();
    void setRunning(bool running);
    void setStop(bool stop);
    void setPath(QString path);


    void setRunAfterRestart(bool runAfterRestart);
    void setLogTime(int logTime);

private:
    void setPathFromFile();
    void addLog(QString log);
    int systemTime(int eventID);
    void systemStart();
    void preparation();
    QDateTime restoreDateTime(QString line);
    QTime restoreTime(QString line);

};

#endif // STOPWATCH_H
