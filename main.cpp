#include "mainwindow.h"
#include "connection.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
        connection C;
    MainWindow w;

    bool test = C.createconnection();

    if (test)
    {
        w.show();
        QMessageBox::information(nullptr, QObject::tr("Data is open"),
                                 QObject::tr("Connection successful\nClick OK to continue."), QMessageBox::Ok);

    }
    else
    {
        QMessageBox::critical(nullptr, QObject::tr("Data is not open"),
                              QObject::tr("Error in connection\nClick Cancel to exit."), QMessageBox::Cancel);
    }

    return a.exec();
}
