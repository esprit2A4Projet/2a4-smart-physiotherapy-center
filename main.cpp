#include "mainwindow.h"
#include "client.h"
#include "connexion.h"
#include <QMessageBox>
#include <QApplication>

//#include <QProcess>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    Client c ;
    connexion o;
  bool test = o.createconnect();
    if(test)
    {
        w.show();
          QMessageBox::information(nullptr, QObject::tr("database is open"),
                        QObject::tr("connection successful.\n"
                                    "Click Cancel to exit."), QMessageBox::Cancel);

    }
    else{
            QMessageBox::critical(nullptr, QObject::tr("database is not open"),
                        QObject::tr("connection failed.\n"
                                    "Click Cancel to exit."), QMessageBox::Cancel);
    }

        return a.exec();



    //return a.exec();
}





