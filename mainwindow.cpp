#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"employe.h"
#include<QMessageBox>
#include "QDateEdit"
#include <QIntValidator>
#include"connection.h"
#include <QScrollBar>
#include <qfiledialog.h>
#include <QtPrintSupport/QPrinter>
#include <QtPrintSupport/QPrintDialog>
#include <QTextDocument>
#include <QTextStream>
#include <QDate>
#include <QComboBox>
#include <QTableView>

#include <QDebug>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButtonValider_clicked()
{
    Employe e;
    e.setnom(ui->lineEditNom_3->text());
    e.setprenom(ui->lineEditPrenom_3->text());
    e.setcin(ui->lineEditCin_3->text());
    e.setNum(ui->lineEditNum_3->text().toFloat());
    e.setDateN(ui->dateEdit_3->date());
    e.setfonction(ui->comboBox_3->currentText());
    e.setnsalaire(ui->lineEditMail_3->text().toFloat());
    bool test=e.ajouter();
//bool test=c.ajoutercin(cin); //TEST pour CIN
 QMessageBox msgBox;
     if(test)
     {
    ui->tableView_4->setModel(e.afficher());
       msgBox.setText("ajout avec success");}
    else
      {
         msgBox.setText("echec");
     }
     msgBox.exec();
    ui->tableClients_3->setModel(e.afficher());


}
