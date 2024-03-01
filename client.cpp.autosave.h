#include "client.h"

Client::Client()
{
id="";
date="";
Tel="";
heure="";
}
void Client::setid(QString n){id=n;}
void Client::setdate(QString n){date=n;}
void Client::setTel(QString n){Tel=n;}
void Client::setheure(QString n){heure=n;}


QString Client:: get_id(){return id;}
QString Client:: get_date(){return date;}
QString Client:: get_Tel(){return Tel;}
QString Client:: get_heure(){return heure;}
bool Client::createconnect()
{
   bool test=false;
   QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
   db.setDatabaseName("test");
    db.setUserName("Malek");
     db.setPassword("Malek22");

     if (db.open())
         test=true;


     return test;
}
