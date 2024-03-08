#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"client.h"
#include "rendez.h"
#include<QLineEdit>
#include<QPushButton>
#include<QMessageBox>
#include<QTableView>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_12_clicked()
{
  Client c ;
  c.setID(ui->lineEditNom_2->text());
   c.setDAT(ui->dateEdit_2->date());
    c.setTEL(ui->lineEditNom_3->text());
     c.setHEURE(ui->timeEdit_2->text());



       rendez R;
       R.setclient(c);
       R.exec();
}
void MainWindow::on_ajouter_clicked()
{
    QString ID=ui->lineEditNom_2->text();
    QDate DAT=ui->dateEdit_2->date();
    QString TEL=ui->lineEditNom_3->text();
    QString HEURE=ui->timeEdit_2->text();
    Client c(ID,DAT,TEL,HEURE);
    bool test=c.Ajouter();
    if(test)
    {
        QMessageBox::information(nullptr, QObject::tr("OK"),
                                 QObject::tr("Ajout effectuer\n"
                                             "Click Cancel to exit."),QMessageBox::Cancel);
    }

else
        QMessageBox::critical(nullptr,QObject::tr("Not OK"),
                              QObject::tr("Ajout non effectué.\n"
                                          "Click Cancel to exite."), QMessageBox::Cancel);
}
void MainWindow::on_pushButton_supprimer_clicked()
{

    QString ID =ui->lineEditNom_2->text();
    bool test=Etmp.supprimer(ID);
    if(test)
    {
        QMessageBox::information(nullptr, QObject::tr("OK"),
                                 QObject::tr("Suppression effectuer\n"
                                             "Click Cancel to exit."),QMessageBox::Cancel);
    }

else
        QMessageBox::critical(nullptr,QObject::tr("Not OK"),
                              QObject::tr("Suppression non effectué.\n"
                                          "Click Cancel to exite."), QMessageBox::Cancel);
}

