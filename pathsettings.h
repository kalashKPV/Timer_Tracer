#ifndef PATHSETTINGS_H
#define PATHSETTINGS_H

#include <QDialog>

namespace Ui {
class PathSettings;
}

class PathSettings : public QDialog
{
    Q_OBJECT

public:
    explicit PathSettings(QString path, int time, bool runAfterRestart,QWidget *parent = nullptr);
    ~PathSettings();

signals:
    void sendData(QString path, int time, bool runAfterRestart);

public slots:
    void onSendData();
    void onSendDefault();

private:
    Ui::PathSettings *ui;
};

#endif // PATHSETTINGS_H
