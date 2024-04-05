#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"client.h"
#include "rendez.h"
#include<QLineEdit>
#include<QPushButton>
#include<QMessageBox>
#include<QTableView>
#include<QAbstractItemModel>
#include<QtDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QtPrintSupport/QPrinter>
#include <QTextDocument>
#include <QFileDialog>
#include <QTextTable>
#include <QtPrintSupport/QPrinterInfo>
#include <QPainter>
#include<QPdfWriter>
#include<QStandardPaths>
#include <QSqlDatabase>
#include <QDebug>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->tri, &QPushButton::clicked, this, &MainWindow::on_tri_clicked);
 connect(ui->re, &QPushButton::clicked, this, &MainWindow::on_rechercher_clicked);
connect(ui->history, &QPushButton::clicked, this, &MainWindow::on_history_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_12_clicked()
{
  Client c ;
  c.setID(ui->lineEditNom_2->text());
   c.setDAT(ui->dateEdit_2->date());
    c.setTEL(ui->lineEditNom_3->text());
     c.setHEURE(ui->timeEdit_2->text());



       rendez R;
       R.setclient(c);
       R.exec();
}
void MainWindow::on_ajouter_clicked()
{
    QString ID=ui->lineEditNom_2->text();
    QDate DAT=ui->dateEdit_2->date();
    QString TEL=ui->lineEditNom_3->text();
    QString HEURE=ui->timeEdit_2->text();
    Client c(ID,DAT,TEL,HEURE);
    bool test=c.Ajouter();
    if(test)
    {

        QMessageBox::information(nullptr, QObject::tr("OK"),
                                 QObject::tr("Ajout effectuer\n"
                                             "Click Cancel to exit."),QMessageBox::Cancel);
    }

else
        QMessageBox::critical(nullptr,QObject::tr("Not OK"),
                              QObject::tr("Ajout non effectué.\n"
                                          "Click Cancel to exite."), QMessageBox::Cancel);
}


void MainWindow::on_supprimer_clicked()
{

    QString ID =ui->lineEditNom_6->text();
    bool test=Etmp.supprimer(ID);
    if(test)
    {
        QMessageBox::information(nullptr, QObject::tr("OK"),
                                 QObject::tr("Suppression effectuer\n"
                                             "Click Cancel to exit."),QMessageBox::Cancel);
    }

else
        QMessageBox::critical(nullptr,QObject::tr("Not OK"),
                              QObject::tr("Suppression non effectué.\n"
                                          "Click Cancel to exite."), QMessageBox::Cancel);
}
void MainWindow::on_afficher_clicked()
{Client tmpClie;
ui->tableView_3->setModel(tmpClie.afficher());//refresh
}
void MainWindow::on_modifier_clicked()
{
    QString ID=ui->lineEditNom_4->text();
    QDate DAT=ui->dateEdit->date();
    QString TEL=ui->lineEditNom_5->text();
    QString HEURE=ui->timeEdit->text();
    Client c(ID,DAT,TEL,HEURE);
    bool test=c.modifier();

        if(test)
        {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                                     QObject::tr("Modifier effectuer\n"
                                                 "Click Cancel to exit."),QMessageBox::Cancel);
        }

    else
            QMessageBox::critical(nullptr,QObject::tr("Not OK"),
                                  QObject::tr("modifier non effectué.\n"
                                              "Click Cancel to exite."), QMessageBox::Cancel);
}
void MainWindow::on_reset_clicked()
{
    Client cl;
    // Appeler la méthode reset() pour supprimer les données de la base de données
    bool success = cl.reset();

    if (success) {
        // Si la réinitialisation a réussi, mettre à jour le modèle du tableView_3
        // Vous devrez remplacer QSqlQueryModel avec le type de modèle que vous utilisez réellement.
        QSqlQueryModel *model = new QSqlQueryModel();
        model->setQuery("SELECT * FROM Client");
        ui->tableView_3->setModel(model);
    } else {
        // Gérer le cas où la réinitialisation a échoué
        qDebug() << "La réinitialisation a échoué.";
    }
}
void MainWindow::on_tri_clicked()
{
    Client cl;
    // Appeler la méthode trierParIdent() de l'objet client
    QSqlQueryModel* sortedModel = cl.trierParIdent();

    // Assurez-vous que sortedModel est valide
    if (sortedModel) {
        // Mettre à jour le modèle de votre tableView avec le modèle trié
        ui->tableView_3->setModel(sortedModel);
    } else {
        // Gérer le cas où le tri a échoué
        qDebug() << "Le tri a échoué.";
    }
}


void MainWindow::on_rechercher_clicked()
{
    // Récupérer l'identifiant à rechercher depuis l'interface utilisateur
    QString ID = ui->cherche->text(); // Utilisez le nom d'objet "cherche" pour récupérer le texte entré par l'utilisateur

    // Vérifier si l'identifiant n'est pas vide
    if (!ID.isEmpty()) {
        // Connexion à la base de données
        QSqlDatabase db = QSqlDatabase::database(); // Assurez-vous que vous avez une connexion valide à votre base de données

        if (db.isValid() && db.isOpen()) {
            QSqlQuery query;

            // Exécutez une requête SQL pour rechercher le client par identifiant
            query.prepare("SELECT * FROM Client WHERE ID = :ID");
            query.bindValue(":ID", ID);

            if (query.exec()) {
                if (query.next()) {
                    // LE CLIENT a été trouvé, remplissez l'objet client avec les données de la base de données
                    QString clientID = query.value("ID").toString();
                    QString clientTEL = query.value("TEL").toString();
                    QString clientHEURE = query.value("HEURE").toString();
                    QDate clientDAT = query.value("D").toDate();

                    // Afficher les détails du client
                    QString message = "ID: " + clientID + "\n";
                    message += "Téléphone: " + clientTEL + "\n";
                    message += "Heure: " + clientHEURE + "\n";
                    message += "Date: " + clientDAT.toString();

                    QMessageBox::information(this, "Client trouvé", message);
                } else {
                    // Le client n'a pas été trouvé, afficher un message d'erreur
                    QMessageBox::warning(this, "Client non trouvé", "Le client avec cet identifiant n'existe pas.");
                }
            } else {
                // Afficher l'erreur SQL
                qDebug() << "Erreur SQL : " << query.lastError().text();
            }
        } else {
            // Connexion à la base de données invalide ou fermée
            qDebug() << "Connexion à la base de données invalide ou fermée.";
        }
    } else {
        // L'identifiant est vide, afficher un message demandant à l'utilisateur de saisir un identifiant
        QMessageBox::warning(this, "Identifiant manquant", "Veuillez entrer un identifiant.");
    }
}
void MainWindow::on_PDF_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Enregistrer le PDF", QString(), "Fichiers PDF (*.pdf)");

    if (fileName.isEmpty()) {
        return;  // L'utilisateur a annulé la sélection du fichier
    }

    // Créez le périphérique d'impression
    QPrinter printer(QPrinter::HighResolution);

    // Définissez le nom du fichier de sortie
    printer.setOutputFileName(fileName);
    printer.setOutputFormat(QPrinter::PdfFormat);

    // Créez un document QText pour contenir le contenu du PDF
    QTextDocument doc;

    // Créez un curseur pour ajouter du texte au document
    QTextCursor cursor(&doc);

    // Ajoutez un en-tête au document
    QTextCharFormat format;
    format.setFont(QFont("Arial", 16, QFont::Bold));
    cursor.insertText("Liste des Client \n\n", format);

    // Obtenez le modèle de la table et parcourez les lignes pour ajouter les données au document
    QAbstractItemModel *model = ui->tableView_3->model(); // Modification ici pour récupérer le modèle directement

    int rowCount = model->rowCount();
    int colCount = model->columnCount();

    // Créez une table pour afficher les données
    QTextTable *table = cursor.insertTable(rowCount + 1, colCount);

    // Remplissez la première ligne avec les noms de colonnes
    for (int col = 0; col < colCount; ++col) {
        table->cellAt(0, col).firstCursorPosition().insertText(model->headerData(col, Qt::Horizontal).toString());
    }

    // Remplissez le reste de la table avec les données de la base de données
    for (int row = 0; row < rowCount; ++row) {
        for (int col = 0; col < colCount; ++col) {
            table->cellAt(row + 1, col).firstCursorPosition().insertText(model->data(model->index(row, col)).toString());
        }
    }

    // Imprimez le document sur le périphérique d'impression
    doc.print(&printer);
    QMessageBox::information(this, "Export PDF", "Exportation en PDF réussie !");
}


void MainWindow::on_history_clicked()
{
QString fileName = QFileDialog::getSaveFileName(this, "Enregistrer le PDF", QString(), "Fichiers PDF (*.pdf)");

if (fileName.isEmpty()) {
    return;  // L'utilisateur a annulé la sélection du fichier
}

// Créez le périphérique d'impression
QPrinter printer(QPrinter::HighResolution);

// Définissez le nom du fichier de sortie
printer.setOutputFileName(fileName);
printer.setOutputFormat(QPrinter::PdfFormat);

// Créez un document QText pour contenir le contenu du PDF
QTextDocument doc;

// Créez un curseur pour ajouter du texte au document
QTextCursor cursor(&doc);

// Ajoutez un en-tête au document
QTextCharFormat format;
format.setFont(QFont("Arial", 16, QFont::Bold));
cursor.insertText(" HISTORIQUE   \n\n", format);

// Obtenez le modèle de la table et parcourez les lignes pour ajouter les données au document
QAbstractItemModel *model = ui->tableView_3->model(); // Modification ici pour récupérer le modèle directement

int rowCount = model->rowCount();
int colCount = model->columnCount();

// Créez une table pour afficher les données
QTextTable *table = cursor.insertTable(rowCount + 1, colCount);

// Remplissez la première ligne avec les noms de colonnes
for (int col = 0; col < colCount; ++col) {
    table->cellAt(0, col).firstCursorPosition().insertText(model->headerData(col, Qt::Horizontal).toString());
}

// Remplissez le reste de la table avec les données de la base de données
for (int row = 0; row < rowCount; ++row) {
    for (int col = 0; col < colCount; ++col) {
        table->cellAt(row + 1, col).firstCursorPosition().insertText(model->data(model->index(row, col)).toString());
    }
}

// Imprimez le document sur le périphérique d'impression
doc.print(&printer);
QMessageBox::information(this, "Export PDF", "historique  en PDF réussie !");
}




