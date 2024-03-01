#ifndef EMPLOYE_H
#define EMPLOYE_H
#include<QString>
#include<QSqlQueryModel>
#include <QSqlQuery>
#include <QObject>
#include <QDate>
#include<QTableView>

class Employe
        {
        public:
            Employe();
             Employe(int,QString,QString,QDate,QString, QString,float,float);
             int getid(){return id;}
             QString getnom();
             QString getprenom();
             QDate getDateN();
              float getsalaire();
             QString getfonction();
             QString getcin();
             float getNum();
             void setid(int id){this->id=id;}
            void setcin(QString);
            void setNum(float);
            void setnsalaire(float);
            void setnom(QString);
            void setprenom(QString);
            void setfonction(QString);
           void setDateN(QDate);
          bool ajouter();
            bool modifier( QString nouveauNom, QString nouveauPrenom,int id);
            QSqlQueryModel* afficher();
            bool supprimer(int);






        private:
            int id;
            float salaire,Num;
            QString cin,nom,prenom,fonction;
            QDate DateN;
        };

#endif // EMPLOYE_H
