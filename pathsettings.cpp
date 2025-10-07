#include "pathsettings.h"
#include "ui_pathsettings.h"

PathSettings::PathSettings(QString path, int time, bool runAfterRestart,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PathSettings)
{
    ui->setupUi(this);
    connect(ui->saveBtn, SIGNAL(clicked()), this, SLOT(onSendData()));
    connect(ui->defaultBtn, SIGNAL(clicked()), this, SLOT(onSendDefault()));

    ui->linePath->setText(path);
    ui->lineTime->setText(QString::number(time));
    ui->checkBox->setChecked(runAfterRestart);
}

PathSettings::~PathSettings()
{
    delete ui;
}

void PathSettings::onSendData()
{
    emit sendData( ui->linePath->text(), ui->lineTime->text().toInt(), ui->checkBox->isChecked());
}

void PathSettings::onSendDefault()
{
    emit sendData("D:\\TimerTracer\\logs.txt", 300, false);
}
