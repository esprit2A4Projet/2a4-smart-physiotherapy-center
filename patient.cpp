#include "patient.h"

Patient::Patient(QString nom,QString prenom,int num,QDate dateN,QString adress,QString typeRed)
{
   this->nom=nom;
   this->prenom=prenom;
   this->num=num;
   this->dateN=dateN;
   this->adress=adress;
   this->typeRed=typeRed;
}

//getters
int Patient::getId(){
    return id;
}
QString Patient::getNom(){
    return nom;
}
QString Patient::getPrenom(){
    return prenom;
}
QString Patient::getTypeRed(){
    return typeRed;
}
QString Patient::getAdress(){
    return adress;
}
int Patient::getNum(){
    return num;
}
QDate Patient::getDate(){
    return dateN;
}

//setters
void Patient::setID(int n){
    id=n;
}
void Patient::setNom(QString n){
    nom=n;
}
void Patient::setPrenom(QString n){
    prenom=n;
}
void Patient::setTypeRed(QString n){
    typeRed=n;
}
void Patient::setAdress(QString n){
    adress=n;
}
void Patient::setNum(int n){
    num=n;
}
void Patient::setDate(QDate n){
    dateN=n;
}

//CRUD
bool Patient::ajouter(){
    QSqlQuery query;

    //QString res = QString::number(num);

    query.prepare("insert into patients(nom,prenom,num,adresse,type_reeducation,date_naissance)" "values (:nom,:prenom,:num,:adress,:type_red,:dateN)");

    query.bindValue(":nom",nom);
    query.bindValue(":prenom",prenom);
    query.bindValue(":num",num);
    query.bindValue(":adress",adress);
    query.bindValue(":type_red",typeRed);
    query.bindValue(":dateN",dateN);

    return query.exec();
}

bool Patient::supprimer(int id){
    QSqlQuery query;
    QString res=QString::number(id);

    query.prepare("delete from patients where id_patient= :id");
    query.bindValue(":id",res);

    return query.exec();
}

QSqlQueryModel * Patient::afficher(){
    QSqlQueryModel * model=new QSqlQueryModel();

    model->setQuery("select * from patients");
    model->setHeaderData(0,Qt::Horizontal,QObject::tr("ID_PATIENT"));
    model->setHeaderData(1,Qt::Horizontal,QObject::tr("NOM"));
    model->setHeaderData(2,Qt::Horizontal,QObject::tr("PRENOM"));
    model->setHeaderData(3,Qt::Horizontal,QObject::tr("NUM"));
    model->setHeaderData(4,Qt::Horizontal,QObject::tr("DATE_NAISSANCE"));
    model->setHeaderData(5,Qt::Horizontal,QObject::tr("ADRESSE"));
    model->setHeaderData(6,Qt::Horizontal,QObject::tr("TYPE_REEDUCATION"));

    return model;
}


