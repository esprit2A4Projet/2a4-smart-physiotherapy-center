#include "equipement.h"
#include <QDebug>
#include <QSqlError>
#include "QSqlQuery"
#include "QtDebug"
#include"QObject"
#include "connection.h"
#include <QSqlError>
#include <QDate>
Equipement::Equipement(int CODE, int ID_FOURNISSEUR, int QUANTITE, QString TYPE_CAT, int ARG_UNIT, int ARG_TOT)
{
    this->CODE = CODE;
    this->ID_FOURNISSEUR = ID_FOURNISSEUR;
    this->QUANTITE = QUANTITE;
    this->TYPE_CAT = TYPE_CAT;
    this->ARG_UNIT = ARG_UNIT;
    this->ARG_TOT = ARG_TOT;
}


bool Equipement::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO EQUIPEMENT (CODE, ID_FOURNISSEUR, QUANTITE, TYPE_CAT, ARG_UNIT, ARG_TOT) "
                  "VALUES (:CODE, :ID_FOURNISSEUR, :QUANTITE, :TYPE_CAT, :ARG_UNIT, :ARG_TOT)");
    query.bindValue(":CODE", CODE);
    query.bindValue(":ID_FOURNISSEUR", ID_FOURNISSEUR);
    query.bindValue(":QUANTITE", QUANTITE);
    query.bindValue(":TYPE_CAT", TYPE_CAT);
    query.bindValue(":ARG_UNIT", ARG_UNIT);
    query.bindValue(":ARG_TOT", ARG_TOT);

    return query.exec();
}

