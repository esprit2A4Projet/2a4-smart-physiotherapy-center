#ifndef PATIENT_H
#define PATIENT_H
#include <QString>
#include <QDate>
#include <QSqlQuery>
#include <QSqlQueryModel>


class Patient
{
public:
    Patient(){}
    Patient(QString,QString,int,QDate,QString,QString);
private:
    QString nom,prenom,adress,typeRed;
    int num,id;
    QDate dateN;
public:
    //setters
    void setNom(QString n);
    void setPrenom(QString n);
    void setAdress(QString n);
    void setTypeRed(QString n);
    void setNum(int n);
    void setDate(QDate n);
    void setID(int n);

    //getters
    QString getNom();
    QString getPrenom();
    QString getAdress();
    QString getTypeRed();
    int getNum();
    int getId();
    QDate getDate();

    //CRUD
    bool ajouter();
    QSqlQueryModel * afficher();
    bool supprimer(int);
};

#endif // PATIENT_H
