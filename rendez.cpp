#include "rendez.h"
#include "ui_rendez.h"
#include "mainwindow.h"
rendez::rendez(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::rendez)
{
    ui->setupUi(this);
}

rendez::~rendez()
{
    delete ui;
}
void rendez::setclient(Client c)
{
    c.setID(ui->lineEditNom_2->text());
    c.setDAT(ui->dateEdit_2->date());
     c.setTEL(ui->lineEditNom_3->text());
      c.setHEURE(ui->timeEdit_2->text());

}
