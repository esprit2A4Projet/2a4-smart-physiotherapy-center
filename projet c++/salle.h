#ifndef SALLES_H
#define SALLES_H
#include<QString>
#include<QSqlQueryModel>
#include <ctime>

class salles
{
    int num;
    QString disponibilite,depart, fin;
public:
    //constructeurs
    salles(){}
    salles(int,QString,QString,QString);
    //getters
    int getNum(){return num;}
    QString getDisponibilite(){return disponibilite;}
    QString getDepart(){return depart;}
    QString getFin(){return fin;}

    //setters
    void setNum(int n){num=n;}
    void setDisponibilite(QString dispo){disponibilite=dispo;}
    void setDepart(QString d){depart=d;}
    void setFin(QString f){fin=f;}
    //fonctionnalite de base
    bool ajouter();
    QSqlQueryModel * afficher();
    QSqlQueryModel * tnum();
    QSqlQueryModel * tdepart();
    QSqlQueryModel * tfin();
    bool modifier();
    bool supprimer(int id);
};

#endif // SALLES_H
