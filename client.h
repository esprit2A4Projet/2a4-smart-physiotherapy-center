#ifndef CLIENT_H
#define CLIENT_H
#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDate>

class Client
{
public:
    void setid(QString n );
    void setdate(QDate n );
    void setTel(QString n );
    void setheure(QString n );

    QString get_id();
      QString get_date();
        QString get_Tel();
          QString get_heure();
            Client();
 Client(QString id, QString date, QString Tel, QString heure);

    bool createconnect();
    bool Ajouter();
    QSqlQueryModel * afficher();
    bool supprimer();

private:
    QString id, Tel, heure, date ;


};


#endif // CLIENT_H
