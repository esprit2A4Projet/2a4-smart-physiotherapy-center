#include "client.h"
#include <QSqlDatabase>
#include<QMessageBox>
#include <QDate>
#include "connexion.h"
#include<QDebug>
#include <QSqlError>
void Client::setID(QString n){ID=n;}
void Client::setDAT(QDate n) {
    DAT = n;
}



void Client::setTEL(QString n){TEL=n;}
void Client::setHEURE(QString n){HEURE=n;}


QString Client:: get_ID(){return ID;}
QDate Client:: get_DAT(){return DAT;}
QString Client:: get_TEL(){return TEL;}
QString Client:: get_HEURE(){return HEURE;}

connexion c;
bool test = c.createconnect();
Client::Client(QString ID, QDate DAT,QString TEL ,QString HEURE )
{
    this->ID=ID;
    this->DAT=DAT;
    this->TEL=TEL;
    this->HEURE=HEURE;


}

bool Client::Ajouter()
{
    QSqlQuery query;
    query.prepare ("INSERT INTO CLIENT (ID, DAT, TEL, HEURE) "
                  "VALUES (:ID, :DAT, :TEL, :HEURE)");

    // Assurez-vous que les valeurs id, date, Tel et heure sont correctement initialisées
    // avant d'appeler cette fonction.

    query.bindValue(":ID", ID);       // Assurez-vous que id est une variable membre de la classe Client
    query.bindValue(":DAT", DAT);   // Assurez-vous que date est une variable membre de la classe Client
    query.bindValue(":TEL", TEL);     // Assurez-vous que Tel est une variable membre de la classe Client
    query.bindValue(":HEURE", HEURE); // Assurez-vous que heure est une variable membre de la classe Client

    // Exécutez la requête et retournez true si elle s'est exécutée avec succès, sinon retournez false
    return query.exec();
}


QSqlQueryModel *Client::afficher()
{
  QSqlQueryModel *model=new QSqlQueryModel();
        model->setQuery("SELECT * FROM Client ");
        model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
        model->setHeaderData(1, Qt::Horizontal, QObject::tr("TEL"));
        model->setHeaderData(2, Qt::Horizontal, QObject::tr("DAT"));
        model->setHeaderData(3, Qt::Horizontal, QObject::tr("HEURE"));
               return model;
}

bool Client::supprimer(QString ID)
{
    QSqlQuery query;
        query.prepare("delete from Client where ID=:ID");
        query.bindValue(0, ID);
    return query.exec();
}
bool Client::chercher(QString ID)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM Client WHERE ID = :ID;");
    query.bindValue(":ID", IDString);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        if (count > 0) {
            qDebug() << "Record with ID:" << ID << "exists in the database.";
            return true;
        } else {
            qDebug() << "Record with ID:" << ID << "does not exist in the database.";
            return false;
        }
    } else {
        qDebug() << "Error checking database:" << query.lastError().text();
        return false;
    }
}
bool Client::modifier()
{

QSqlQuery query;
qDebug() << "Modifier function called with ID:" << ID;

if (!chercher(ID)) {
        qDebug() << "Record with ID:" << ID << "does not exist.";
        QMessageBox::critical(nullptr, QObject::tr("Record Not Found"),
                              QObject::tr("Record with the provided ID does not exist."),
                              QMessageBox::Cancel);
        return false;
    }

query.prepare("UPDATE Client SET ID=:ID,DAT=:DAT,TEL=:TEL,HEURE=:HEURE WHERE ID=:ID;");

  query.bindValue(":ID",ID);
  query.bindValue(":DAT",DAT);
  query.bindValue(":TEL",TEL);
  query.bindValue(":HEURE",HEURE);
    if (query.exec()){
            qDebug() << "Update successful";
            QSqlDatabase::database().commit();
            return true;
        }else{
            qDebug() << "Error updating database:" << query.lastError().text();
            QSqlDatabase::database().rollback();
                return false;
        }

 return query.exec();

}
bool Client::reset()
{
   QSqlQuery query;
        query.prepare("delete Client");
        query.bindValue(0, ID);
     return query.exec();
}
