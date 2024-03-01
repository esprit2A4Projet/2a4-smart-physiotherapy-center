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
    c.setid(ui->lineEditNom_2->text());
    c.setdate(ui->dateEdit_2->date());
     c.setTel(ui->lineEditNom_3->text());
      c.setheure(ui->timeEdit_2->text());

}
