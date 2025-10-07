#include "mainwindow.h"

#include <QApplication>
#include <QSharedMemory>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QSharedMemory sharedMemory;
    sharedMemory.setKey("UniqueAppInstanceKey");

    if (!sharedMemory.create(1)) {
        QThread::sleep(1);
        return 0;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
