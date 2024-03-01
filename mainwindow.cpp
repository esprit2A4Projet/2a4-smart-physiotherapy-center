#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "patient.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableViewPatients->setModel(Etmp.afficher());
}
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_Ajouter_clicked()
{
    QString nom=ui->lineEditNom->text();
    QString prenom=ui->lineEditPrenom->text();
    int num=ui->lineEditTel->text().toInt();
    QDate dateN=ui->dateEditDateN->date();
    QString adress=ui->lineEditAdress->text();
    QString typeRed=ui->lineEditTypeRed->text();

    Patient t(nom,prenom,num,dateN,adress,typeRed);

    bool test=t.ajouter();

    if(test){
        ui->tableViewPatients->setModel(Etmp.afficher());
        QMessageBox::information(nullptr, QObject::tr("OK"),
                                 QObject::tr("Ajout effectué\n"
                                 "Click Cancel to exit."), QMessageBox::Cancel);
    }
    else{
        QMessageBox::critical(nullptr, QObject::tr("Declined"),
                             QObject::tr("Ajout non effectue.\n"
                                         "Click Cancel to exit."),QMessageBox::Cancel);
    }
}
