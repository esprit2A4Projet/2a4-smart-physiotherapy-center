#include "connection.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

connexion::connexion()
{

}
bool connexion::createconnect() {
    bool test = false;
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("test");
    db.setUserName("malak");
    db.setPassword("malak");
    if (db.open())
        test = true;

    return test;
}
void connexion::closeconexion(){ db.close();}

