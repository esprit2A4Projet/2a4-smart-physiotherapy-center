#include "salle.h"
#include<QString>
#include<QSqlQuery>
#include<QSqlQueryModel>
#include<QSqlDatabase>
#include<QMessageBox>
#include<QDebug>
#include<QSqlError>
#include<QSystemTrayIcon>


salles::salles(int num, QString disponibilite, QString depart, QString fin)
{
    this->num=num;
    this->disponibilite=disponibilite;
    this->depart=depart;
    this->fin=fin;
}

bool salles::ajouter()
{
    QSqlQuery query;  //variable d'accees lel BD
    query.prepare("INSERT INTO salles (NUM,DISPONIBILITE,DEPART,FIN)"
                          "VALUES (:NUM, :DISPONIBILITE, :DEPART, :FIN)");
    query.bindValue(":NUM", num);
    query.bindValue(":DISPONIBILITE", disponibilite);
    query.bindValue(":DEPART", depart);
    query.bindValue(":FIN", fin);

    if (!query.exec()) {
        qDebug() << "Error executing SQL:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQueryModel * salles::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM salles");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Num"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Disponibilite"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Depart"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Fin"));
    return model;
}

QSqlQueryModel * salles::tnum()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("select * from salles ORDER BY num");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Num"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Disponibilite"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Depart"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Fin"));
    return model;
}

QSqlQueryModel * salles::tdepart()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("select * from salles ORDER BY depart");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Num"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Disponibilite"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Depart"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Fin"));
    return model;
}

QSqlQueryModel * salles::tfin()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("select * from salles ORDER BY fin DESC");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Num"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Disponibilite"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Depart"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Fin"));
    return model;
}

bool salles::modifier()
{
            QSqlQuery qry;
            qry.prepare("UPDATE salles set DISPONIBILITE=(?),DEPART=(?),FIN=(?) where NUM=(?) ");
            qry.addBindValue(disponibilite);
            qry.addBindValue(depart);
            qry.addBindValue(fin);
            qry.addBindValue(num);
            return  qry.exec();
}

bool salles::supprimer(int num)
{
    QSqlQuery query;
        query.prepare("Delete from salles where num = :id ");
        query.bindValue(":id",num);
        return query.exec();
}
