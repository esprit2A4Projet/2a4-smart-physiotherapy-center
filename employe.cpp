#include "employe.h"
#include <QSqlQuery>
#include <QtDebug>
#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QTableView>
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
Employe::Employe()
{
id=0;
   nom=" ";
    prenom=" ";
   DateN=QDate();
  salaire=0;
   fonction=" ";
  cin="";
  Num=0;
}
bool Employe::ajouter()
{
    QSqlQuery query;
    QString res = QString::number(id);
    query.prepare("INSERT INTO CLIENTS (NOM, PRENOM, DATEN, SALAIRE, FONCTION, CIN, NUM) "
                  "VALUES (:nom, :prenon, :DateN, :salaire, :fonction, :cin, :Num)");
    query.bindValue(":nom", nom);
    query.bindValue(":prenon", prenom);
    query.bindValue(":DateN", DateN);
    query.bindValue(":salaire",salaire);
    query.bindValue(":fonction", fonction);
    query.bindValue(":cin",(cin));
    query.bindValue(":Num", static_cast<double>(Num));
    return query.exec() ;
}
QString Employe::getnom(){return nom;}
QString Employe::getprenom(){return prenom;}
QDate Employe::getDateN(){return DateN;}
float Employe::getsalaire(){return salaire;}
QString Employe::getfonction(){return fonction;}
QString Employe::getcin (){return cin;}
float Employe::getNum(){return Num;}


void Employe::setnom(QString nom){this->nom=nom;}
void Employe::setprenom(QString prenom){this->prenom=prenom;}
void Employe::setDateN(QDate DateN){this->DateN=DateN;}
void Employe::setnsalaire(float salaire){this->salaire=salaire;}
void Employe::setfonction(QString fonction){this->fonction=fonction;}
void Employe::setcin(QString cin){this->cin=cin;}
void Employe::setNum(float Num){this->Num=Num;}
QSqlQueryModel*Employe::afficher()
{
    QSqlQueryModel* model= new QSqlQueryModel();


        model->setQuery("SELECT * FROM EMPLOYE");

        model->setHeaderData(0, Qt::Horizontal, QObject::tr("NOM"));
        model->setHeaderData(1, Qt::Horizontal, QObject::tr("PRENOM"));
        model->setHeaderData(2, Qt::Horizontal, QObject::tr("SALAIRE"));
        model->setHeaderData(3, Qt::Horizontal, QObject::tr("CIN"));
        model->setHeaderData(4, Qt::Horizontal, QObject::tr("NUM"));
        model->setHeaderData(5, Qt::Horizontal, QObject::tr("FONCTION"));
        model->setHeaderData(6, Qt::Horizontal, QObject::tr("DATEN"));

        return model;

}







bool Employe::supprimer(int id)
{
   QSqlQuery query;
    QString res= QString::number(id);
        query.prepare("DELETE FROM EMPLOYE WHERE ID=:id");
        query.bindValue(":id",res);

   return query.exec();
}




bool Employe::modifier( QString nouveauNom, QString nouveauPrenom,int id)
{

       QSqlQuery query;

       query.prepare("UPDATE EMPLOYE SET NOM = :nouveauNom, PRENOM = :nouveauPrenom, WHERE ID =:id");
       if (!nouveauNom.isEmpty() && !nouveauPrenom.isEmpty()) {
                   query.bindValue(":id", id);
                   query.bindValue(":nouveauNom", nouveauNom);
                   query.bindValue(":nouveauPrenom", nouveauPrenom);

                   if (query.exec())
                   {
                       return true;
                   }
                   else
                   {
                       qDebug() << "Erreur lors de la modification : " << query.lastError().text();
                   }
               }

   return false;
}
