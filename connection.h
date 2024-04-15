#ifndef CONNECTION_H
#define CONNECTION_H
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

class connexion
{
    QSqlDatabase db;
public:
    connexion();
    bool createconnect();
    void closeconexion();
};

#endif // CONNECTION_H
