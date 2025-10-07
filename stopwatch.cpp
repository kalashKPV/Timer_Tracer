#include "stopwatch.h"
#include <QDebug>
#include <QThread>
#include <QDate>
#include <QFile>
#include <QRegularExpression>
#include <Windows.h>
#include <ctime>

StopWatch::StopWatch(QObject *parent) {
    setPathFromFile();
    systemStart();
    preparation();
}

bool StopWatch::running() const
{
    return m_running;
}

bool StopWatch::stop() const
{
    return m_stop;
}

bool StopWatch::resume() const
{
    return p_stop || p_resume == true;
}

QString StopWatch::path() const
{
    return m_path;
}

int StopWatch::logTime() const
{
    return m_logTime;
}

bool StopWatch::runAfterRestart() const
{
    return p_runAfterRestart;
}

void StopWatch::run()
{
    QDateTime ct;
    if (p_stop || p_resume) {
        ct = p_time;
    } else {
        ct = QDateTime::currentDateTimeUtc();
        QString logStart = "Start: " + ct.toString("yyyy-MM-dd hh:mm:ss.zzz") + " - 00:00:00.000";
        addLog(logStart);
    }

    while (m_running)
    {
        QDateTime ct1 = QDateTime::currentDateTimeUtc();
        int elapsed = ct.msecsTo(ct1);
        QTime elapsedTime(0, 0, 0, 0);
        if(p_stop) {
            elapsed = elapsedTime.msecsTo(p_stoptime);
        }
        elapsedTime = elapsedTime.addMSecs(elapsed);

        if(p_resume){
            QString logResume = "Resume: " + QDateTime::currentDateTimeUtc().toString("yyyy-MM-dd hh:mm:ss.zzz") + " - " + elapsedTime.toString("hh:mm:ss.zzz");
            addLog(logResume);
            p_resume = false;
        }

        int  fiveMin = m_logTime * 1000;
        if(elapsed % fiveMin < 15 && elapsed >= fiveMin){
            QString log5min = "5min: " + ct1.toString("yyyy-MM-dd hh:mm:ss.zzz") + " - " + elapsedTime.toString("hh:mm:ss.zzz");
            addLog(log5min);
        }

        emit sendTime(elapsedTime.toString("hh:mm:ss.zzz"));
        QThread::msleep(1);

        if (m_stop)
        {

            QString logStop = "Stop: " + ct1.toString("yyyy-MM-dd hh:mm:ss.zzz") + " - " + elapsedTime.toString("hh:mm:ss.zzz");
            addLog(logStop);

            p_stop = false;

            while (m_stop)QThread::msleep(1);
            ct = QDateTime::currentDateTimeUtc();
            ct = ct.addMSecs(-elapsed);
            if (m_running) {
                QString logResume = "Resume: " + QDateTime::currentDateTimeUtc().toString("yyyy-MM-dd hh:mm:ss.zzz") + " - " + elapsedTime.toString("hh:mm:ss.zzz");
                addLog(logResume);
            }


        }
    }

    QDateTime ct1 = QDateTime::currentDateTimeUtc();
    int elapsed = ct.msecsTo(ct1);
    QTime elapsedTime(0, 0, 0, 0);
    elapsedTime = elapsedTime.addMSecs(elapsed);
    QString logReset = "Reset: " + ct1.toString("yyyy-MM-dd hh:mm:ss.zzz") + " - " + elapsedTime.toString("hh:mm:ss.zzz");
    addLog(logReset);
    emit finished();
}


void StopWatch::setRunning(bool running)
{
    if (m_running == running)
        return;

    m_running = running;
    emit runningChanged(running);
}

void StopWatch::setStop(bool stop)
{
    if (m_stop == stop)
        return;

    m_stop = stop;
    emit stopChanged(stop);
}

void StopWatch::setPath(QString path)
{
    if (m_path == path)
        return;

    m_path = path;

    emit pathChanged(path);
}



void StopWatch::setRunAfterRestart(bool runAfterRestartStop)
{
    if (p_runAfterRestart == runAfterRestartStop)
        return;

    p_runAfterRestart = runAfterRestartStop;
    emit runAfterRestartChanged(runAfterRestartStop);
}

void StopWatch::setLogTime(int logTime)
{
    if (m_logTime == logTime)
        return;

    m_logTime = logTime;

    emit logTimeChanged(logTime);
}

void StopWatch::setPathFromFile()
{
    QFile file("D:\\TimerTracer\\pathFile");
    if (QFile::exists("D:\\TimerTracer\\pathFile")) {
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Не вдалося відкрити файл для читання";
            return;
        }
        QTextStream in(&file);
        QString path;
        QString logTime;
        QString runAfterRestart;
        in >> path;
        in >> logTime;
        in >> runAfterRestart;
        file.close();
        setPath(path);        
        setLogTime(logTime.toInt());
        setRunAfterRestart(runAfterRestart.toInt() == 1);
    } else {
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Не вдалося відкрити файл для запису";
        } else {
            QTextStream out(&file);
            out << "D:\\TimerTracer\\logs.txt" << "\n";
            out << m_logTime << "\n";
            out << p_runAfterRestart;
            file.close();
            setPath("D:\\TimerTracer\\logs.txt");
        }
    }
}

void StopWatch::setNewPathToFile()
{
    QFile file("D:\\TimerTracer\\pathFile");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Не вдалося відкрити файл для запису";
    } else {
        QTextStream out(&file);
        out << m_path << "\n";
        out << m_logTime << "\n";
        out << p_runAfterRestart;
        file.close();
    }

}

void StopWatch::addLog(QString log)
{
    QFile file(this->path());
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        qDebug() << "Не вдалося відкрити файл для додавання";
    } else {
        QTextStream out(&file);
        out << log << "\n";
        file.close();
    }


}

QDateTime StopWatch::restoreDateTime(QString line)
{
    int indexTime = line.indexOf(": ") + 2;
    QString time = line.mid(indexTime, indexTime + 17);
    QStringList partsTime = time.split(QRegularExpression("[- :.]"));
    QDateTime timeT((QDate(partsTime[0].toInt(), partsTime[1].toInt(), partsTime[2].toInt())),QTime(partsTime[3].toInt(), partsTime[4].toInt(), partsTime[5].toInt(), partsTime[6].toInt()));

    return timeT;
}
QTime StopWatch::restoreTime(QString line)
{
    int indexSW = line.indexOf("- ") + 2;
    QString sw = line.mid(indexSW, indexSW + 6);
    QStringList partsSW = sw.split(QRegularExpression("[:.]"));
    QTime swT(partsSW[0].toInt(), partsSW[1].toInt(), partsSW[2].toInt(),partsSW[3].toInt());

    return swT;
}

int StopWatch::systemTime(int eventID)
{
    int timeUnix = 0;
    HANDLE hEventLog = OpenEventLog(NULL, L"System");
    if (hEventLog == NULL)return 0;

    const DWORD bufferSize = 1024 * 64;
    BYTE buffer[bufferSize];
    DWORD bytesRead = 0;
    DWORD minBytesNeeded = 0;

    // Читання подій
    while (ReadEventLog(
        hEventLog,                // Журнал подій
        EVENTLOG_SEQUENTIAL_READ | EVENTLOG_BACKWARDS_READ,  // Порядок читання
        0,                         // Ігнорується з послідовним читанням
        buffer,                    // Буфер для збереження подій
        bufferSize,                // Розмір буфера
        &bytesRead,                // Кількість прочитаних байтів
        &minBytesNeeded)) {        // Мінімально необхідний розмір буфера

        EVENTLOGRECORD* record = (EVENTLOGRECORD*)buffer;
        while ((BYTE*)record < buffer + bytesRead) {
            // Отримання ідентифікатора події та часу
            if (record->EventID == eventID) {
                timeUnix = record->TimeGenerated;
                break;
            }


            // Переміщаємось до наступного запису
            record = (EVENTLOGRECORD*)((BYTE*)record + record->Length);
        }
        break;
    }

    // Закриваємо журнал подій
    CloseEventLog(hEventLog);
    return timeUnix;
}

void StopWatch::systemStart()
{
    QDateTime sysTimeOn = QDateTime::fromSecsSinceEpoch(systemTime(1), Qt::UTC);
    QDateTime timeOn = QDateTime::currentDateTimeUtc();

    int elSys = sysTimeOn.msecsTo(timeOn);
    int  fiveMin = 30 * 1000;
    if(elSys <= fiveMin){
        QDateTime sysTimeOff = QDateTime::fromSecsSinceEpoch(systemTime(42), Qt::UTC);
        QString logSystemOff = "SystemOff: " + sysTimeOff.toString("yyyy-MM-dd hh:mm:ss.zzz");
        addLog(logSystemOff);

        QString logSystemOn = "SystemOn: " + sysTimeOn.toString("yyyy-MM-dd hh:mm:ss.zzz");
        addLog(logSystemOn);
    }
}

void StopWatch::preparation()
{
    QFile file(this->path());
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Не вдалося відкрити файл для читання";
        return;
    }

    QTextStream in(&file);
    QStringList lines;

    while (!in.atEnd()) {
        QString line = in.readLine();
        lines << line;
    }
    file.close();

    for (QStringList::reverse_iterator it = lines.rbegin(); it != lines.rend(); ++it) {
        QString line = *it;
        if (line.indexOf("Reset") >= 0) {
            return;
        } else if (line.indexOf("Stop") >= 0 || line.indexOf("5min") >= 0 || line.indexOf("Resume") >= 0) {
            QDateTime timeT = restoreDateTime(line);

            QTime swT = restoreTime(line);

            QTime elTime(0, 0, 0, 0);
            int el = elTime.msecsTo(swT);
            timeT = timeT.addMSecs(-el);

            m_running = true;


            if (line.indexOf("Stop") >= 0) {
                m_stop = true;
                p_stop = true;
                p_time = timeT;
                p_stoptime = swT;
            } else {
                p_resume = true;
                p_stop = false;
                p_time = timeT;
            }
            return;


        } else if (line.indexOf("Start") >= 0) {
            QDateTime timeT = restoreDateTime(line);

            m_running = true;
            p_resume = true;
            p_time = timeT;
            return;

        } else if (line.indexOf("SystemOn") >= 0) {
            QDateTime timeOn = restoreDateTime(line);

            QString lineSystemOff = *(it+1);
            QDateTime timeOff = restoreDateTime(lineSystemOff);


            QString linePrevious = *(it+2);
            if (linePrevious.indexOf("Stop") >= 0 || !p_runAfterRestart) {
                QTime swT = restoreTime(linePrevious);

                QTime elTime(0, 0, 0, 0);
                int el = elTime.msecsTo(swT);
                if (!p_runAfterRestart) {
                    QDateTime timeT = restoreDateTime(linePrevious);
                    int els = timeT.msecsTo(timeOff);
                    el = el + els;
                    swT = swT.addMSecs(els);
                }
                QDateTime ct = QDateTime::currentDateTimeUtc();
                ct = ct.addMSecs(-el);

                m_running = true;
                m_stop = true;
                p_stop = true;
                p_time = timeOn;
                p_stoptime = swT;

            } else if (linePrevious.indexOf("Start" ) >= 0 || linePrevious.indexOf("5min") >= 0 || linePrevious.indexOf("Resume") >= 0) {
                QDateTime timeT = restoreDateTime(linePrevious);

                if(timeT.msecsTo(timeOff) < 0) {
                    timeOff = timeT;
                }

                QTime swT = restoreTime(linePrevious);

                QTime elTime(0, 0, 0, 0);
                int el = elTime.msecsTo(swT);

                int elSysOff = timeT.msecsTo(timeOff);

                int elSys = timeOff.msecsTo(timeOn);

                QDateTime ct = QDateTime::currentDateTimeUtc();
                timeOn.setOffsetFromUtc(0);
                int elSysOn = timeOn.msecsTo(ct);
                ct = ct.addMSecs(-(el + elSysOff + elSysOn));

                m_running = true;
                p_resume = true;
                p_time = ct;

                if (!(linePrevious.indexOf("Start") >= 0)) {
                    p_stop = false;
                }

            }

            return;

        }

    }


}
