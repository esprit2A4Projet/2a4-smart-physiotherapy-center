#include "client.h"
#include <QSqlDatabase>
#include <QDate>
#include "connexion.h"
Client::Client()
{
id="";
date="";
Tel="";
heure="";
}
void Client::setid(QString n){id=n;}
void Client::setdate(QDate n) {
    date = n.toString("yyyy-MM-dd"); // Conversion de QDate en QString
}



void Client::setTel(QString n){Tel=n;}
void Client::setheure(QString n){heure=n;}


QString Client:: get_id(){return id;}
QString Client:: get_date(){return date;}
QString Client:: get_Tel(){return Tel;}
QString Client:: get_heure(){return heure;}

connexion c;
bool test = c.createconnect();
Client::Client(QString id, QString date,QString Tel ,QString heure )
{
    this->id=id;
    this->date=date;
    this->Tel=Tel;
    this->heure=heure;


}

bool Client::Ajouter()
{

    QSqlQuery query;
  QString id_string = id;
    QString date_string = date;

         query.prepare("INSERT INTO EMPLOYE (id,date,Tel,heure) "
                       "VALUES (:id,:date,:Tel,:heure )");
         query.bindValue(":id",id);
         query.bindValue(":date",date);
         query.bindValue(":Tel",Tel);
         query.bindValue(":heure",heure);


      return query.exec();

}

QSqlQueryModel *Client::afficher()
{
  QSqlQueryModel *model=new QSqlQueryModel();
        model->setQuery("SELECT * FROM Client ");
        model->setHeaderData(0, Qt::Horizontal, QObject::tr("id"));
        model->setHeaderData(1, Qt::Horizontal, QObject::tr("Tel"));
        model->setHeaderData(2, Qt::Horizontal, QObject::tr("date"));
        model->setHeaderData(3, Qt::Horizontal, QObject::tr("heure"));
               return model;
}

bool Client::supprimer()
{
    QSqlQuery query;
        query.prepare("delete from Client where id=:id");
        query.bindValue(0, id);
    return query.exec();
}

