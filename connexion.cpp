#include "connexion.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
connexion::connexion()
{

}
bool connexion::createconnect() {
    bool test = false;
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("test-db");
    db.setUserName("Malek");
    db.setPassword("Malek22");
    if (db.open())
        test = true;

    return test;
}
void connexion::closeconexion(){ db.close();}

