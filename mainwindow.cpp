#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"client.h"
#include "rendez.h"
#include<QLineEdit>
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
  c.setid(ui->lineEditNom_2->text());
   c.setdate(ui->dateEdit_2->date());
    c.setTel(ui->lineEditNom_3->text());
     c.setheure(ui->timeEdit_2->text());



       rendez R;
       R.setclient(c);
       R.exec();
}
