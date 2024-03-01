#ifndef EMPLOYE_H
#define EMPLOYE_H
#include<QString>
#include<QSqlQueryModel>
#include <QSqlQuery>
#include <QObject>
#include <QDate>
#include<QTableView>

class employe
        {
        public:
            employe();
             employe(int,QString,QString,QDate,float, QString,float,float);
             int getid();
             QString getnom();
             QString getprenom();
             QDate getDateN();
              float getsalaire();
             QString getfonction();
             float getcin();
             float getNum();
            void setcin(float);
            void setNum(float);
            void setnsalaire(float);
            void setnom(QString);
            void setprenom(QString);
            void setfonction(QString);
           void setDateN(QDate);
          bool ajouter(int id,QString nom,QString ,QDate DateN,float salaire,QString fonction,float cin,float Num);
          bool ajoutercin(float cin);
            QSqlQueryModel* afficher();
            bool supprimer(float);

          bool rechercherParId(float cin);
            void recherche(QTableView * table, QString rech);
            bool modifier(float cin, QString nouveauNom, QString nouveauPrenom);


        private:
            int id;
            float cin,salaire,Num;
            QString nom,prenom,fonction;
            QDate DateN;
        };

#endif // EMPLOYE_H
