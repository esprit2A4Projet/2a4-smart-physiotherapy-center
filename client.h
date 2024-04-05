#ifndef CLIENT_H
#define CLIENT_H
#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDate>
#include <QTime>
#include<QSqlQuery>
#include<QList>

struct ClientInfo {
    QString ID;

    QString TEL;
    QDate DAT;
    QString HEURE;
};

class Client
{
public:
    void setID(QString n );
    void setDAT(QDate n );
    void setTEL(QString n );
    void setHEURE(QString n );

    QString get_ID();
      QDate get_DAT();
        QString get_TEL();
          QString get_HEURE();

          Client(){}
          Client (QString,QDate,QString,QString);
    bool createconnect();
    bool Ajouter();

    QSqlQueryModel * afficher();
    bool supprimer(QString ID);
    bool chercher(QString ID);
    bool modifier();
    bool reset();
QSqlQueryModel* trierParIdent();
  Client rechercherclientParIdentifiant(QString ID);
  QString fetchClientInfoFromDatabase(QString id);
  void sendEmail();
  QString getAllClients(QString id);
    bool history( QString& ID, QString& TEL, QDate& DAT, QString& HEURE);
  bool retrieveHistoryFromDatabase( QString& ID, QString& TEL, QDate& DAT, QString& HEURE);
   void sendNewClientEmail(const QString &ID, const QDate &DAT, const QString &TEL, const QString &HEURE);

private:
    QString ID, TEL, HEURE;
    QDate DAT;
QString IDString;
 void sendEmail(const QString &email, const QString &subject, const QString &body);

};

#endif // CLIENT_H

