#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"employe.h"
#include "equipement.h"
#include<QMessageBox>
#include "QDateEdit"
#include <QIntValidator>
#include"connection.h"
#include <QScrollBar>
#include <qfiledialog.h>
#include <QtPrintSupport/QPrinter>
#include <QtPrintSupport/QPrintDialog>
#include <QTextDocument>
#include <QTextStream>
#include <QDate>
#include <QComboBox>
#include <QTableView>
#include <QSqlDatabase>
#include <QDebug>
#include "employe.h"
#include <QDesktopServices>
#include <QUrl>
#include <QProcess>
#include <QAxObject>
#include <QFileDialog>
#include <QMessageBox>
#include <connection.h>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QSqlRecord>
#include <QFileDialog>
#include <QTextDocument>
#include <QTextCursor>
#include <QPrinter>
#include <QMessageBox>
#include <QWidget>
#include<QMainWindow>
#include"client.h"
#include<QAxObject>
#include<QWidget>
#include <QtPrintSupport/QPrinter>
#include <QTextDocument>
#include <QFileDialog>
#include <QTextTable>
#include <QtPrintSupport/QPrinterInfo>
#include <QPainter>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton_Cal, &QPushButton::clicked, this, &MainWindow::openCalculator);
    connect(ui->export_5, &QPushButton::clicked, this, &MainWindow::exportToExcel);

    connect(ui->quitter, &QPushButton::clicked, this, &MainWindow::on_quitter_5_clicked);
    connect(ui->tri, &QPushButton::clicked, this, &MainWindow::on_tri_clicked);
 connect(ui->re, &QPushButton::clicked, this, &MainWindow::on_rechercher_clicked);
 connect(ui->ajouter_3, &QPushButton::clicked, this, &MainWindow::on_ajouter_clicked);
 connect(ui->afficher_2, &QPushButton::clicked, this, &MainWindow::on_afficher_clicked);
 connect(ui->supprimer, &QPushButton::clicked, this, &MainWindow::on_supprimer_clicked);
 connect(ui->modifier_3, &QPushButton::clicked, this, &MainWindow::on_modifier_clicked);
    connexion C; // Create an instance of the connection class
    C.createconnect();
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButtonValider_clicked()
{
    // Retrieve data from UI elements

    QString nom = ui->lineEditNom_3->text();
    QString prenom = ui->lineEditPrenom_3->text();
    QString cin = ui->lineEditCin_3->text();
    int Num = ui->lineEditNum_3->text().toInt();
    QString DateN = ui->dateEdit_3->text();
    QString fonction = ui->comboBox_3->currentText();
    QString salaire = ui->lineEdit_4->text();

    // Create Employe object with the retrieved data
    Employe e( nom, prenom,DateN,fonction,cin,Num,salaire);

    // Add the employee to the database
    bool test = e.ajouter();

    QMessageBox msgBox;

    if (test)
       {
        QMessageBox::information(nullptr, QObject::tr("ok"),QObject::tr("ajout effectué"),QMessageBox::Cancel);
         ui->lineEditNom_3->clear();
         ui->lineEditPrenom_3->clear();
        ui->lineEditCin_3->clear();
         ui->lineEditNum_3->clear();
        ui->dateEdit_3->clear();
        ui->comboBox_3->clear();
        ui->lineEdit_4->clear();
         ui->tableView_4->setModel(e.afficher());
       }
       else
       {
            QMessageBox::critical(nullptr, QObject::tr("not ok"),QObject::tr("ajout non effectué"),QMessageBox::Cancel);
       }

    msgBox.exec();
}

void MainWindow::on_pushButton_13_clicked()
{
     Employe e;// Use the correct instance name 'e' instead of 'm'
        int id = ui->lineEditNom_11->text().toInt();
        QMessageBox msgbox;
        msgbox.setWindowTitle("supprimer");
        msgbox.setText("voulez-vous supprimer cet employé");
        msgbox.setStandardButtons(QMessageBox::Yes);
        msgbox.addButton(QMessageBox::No);

        if (msgbox.exec() == QMessageBox::Yes)
        {
            bool test = e.supprimer(id); // Use the correct instance name 'e' instead of 'emp'

            if (test)
            {
                ui->tableView_4->setModel(e.afficher());

                QMessageBox::information(nullptr, QObject::tr("supprimer un client"),
                                         QObject::tr("client supprimé.\n"
                                                     "click ok to exit"), QMessageBox::Ok);
            }
            else
            {
                QMessageBox::critical(nullptr, QObject::tr("supprimer un client"),
                                      QObject::tr("Erreur.\n"
                                                  "click cancel to exit"), QMessageBox::Cancel);
            }
        }
        else
        {
            ui->tableView_4->setModel(e.afficher());
        }
    }


void MainWindow::on_pushButtonmodif_clicked()
{
    Employe employe; // Utilisez le bon nom de classe si différent

        // Retrieve data from UI
        int idd = ui->lineEditid->text().toInt(); // Utilisez le nom du lineEdit correspondant à l'ID
        QString nouveauNom = ui->lineEditNom_10->text(); // Utilisez le nom du lineEdit correspondant au nom
        QString nouveauPrenom = ui->lineEditPrenom_6->text(); // Utilisez le nom du lineEdit correspondant au prénom
        QString dateN = ui->dateEdit_5->text(); // Utilisez le nom du lineEdit correspondant à la date
        QString nouvCin = ui->lineEditCin_4->text(); // Utilisez le nom du lineEdit correspondant au CIN
        QString nouvFonction = ui->comboBox_6->currentText();; // Utilisez le nom du lineEdit correspondant à la fonction
        int num = ui->lineEditNum_4->text().toInt(); // Utilisez le nom du lineEdit correspondant au numéro
        QString nouvSalaire = ui->lineEdit_5->text(); // Utilisez le nom du lineEdit correspondant au salaire

        // Check if any of the data fields are non-empty or non-zero
        if (idd == 0 && nouveauNom.isEmpty() && nouveauPrenom.isEmpty() && dateN.isEmpty() && nouvCin.isEmpty() && nouvFonction.isEmpty() && num == 0 && nouvSalaire.isEmpty()) {
            QMessageBox::information(nullptr, QObject::tr("No Data Entered"),
                                     QObject::tr("Please enter data before attempting to modify."), QMessageBox::Ok);
            return;  // Stop further execution if no data is entered
        }

        // Attempt to modify the data in the database
        bool test = employe.modifier(nouveauNom, nouveauPrenom, idd, dateN, nouvCin, nouvFonction, num, nouvSalaire);

        if (test) {
            // Update the table view with the modified data
            ui->tableView_4->setModel(employe.afficher());

            // Clear input fields
            ui->lineEditid->clear();
            ui->lineEditNom_10->clear();
            ui->lineEditPrenom_6->clear();
            ui->dateEdit_5->clear();
            ui->lineEditCin_4->clear();
            ui->comboBox_6->clear();
            ui->lineEditNum_4->clear();
            ui->lineEdit_5->clear();

            // Inform the user about the successful modification
            QMessageBox::information(nullptr, QObject::tr("Modifier un client"),
                                     QObject::tr("Client modifié.\nClick OK to return."), QMessageBox::Ok);
        } else {
            // Inform the user about the error in modification
            QMessageBox::critical(nullptr, QObject::tr("Modifier un client"),
                                  QObject::tr("Erreur.\nClick Cancel to exit."), QMessageBox::Cancel);
        }
}

void MainWindow::on_pushButton_10_clicked()
{
    QString cinn = ui->lineEdit_6->text();

       // Vérifier si le CIN est non vide
       if (!cinn.isEmpty()) {
           // Créer un objet Employe pour utiliser la fonction de recherche
           Employe employe;

           // Appeler la fonction de recherche
           QSqlQueryModel* model = employe.rechercherParCin(cinn);

           // Mettre à jour la vue avec les résultats de la recherche
           ui->tableView_4->setModel(model);
       } else {
           // Afficher un message si aucun CIN n'est saisi
           QMessageBox::warning(this, "Attention", "Veuillez saisir le CIN pour effectuer la recherche.");
       }
}

void MainWindow::on_pushButton_9_clicked()
{
    Employe employe;

       // Appeler la fonction de tri
       QSqlQueryModel* model = employe.trierNomsAZ();

       // Mettre à jour la vue avec les résultats triés
       ui->tableView_4->setModel(model);
}

void MainWindow::on_pushButton_11_clicked()
{
    Employe employe;

       // Appeler la fonction de statistiques
       QSqlQueryModel* model = employe.calculerStatistiquesSalaireMoyenParFonction();

       // Mettre à jour la vue avec les résultats des statistiques
       ui->tableViewStatistiques->setModel(model);
}


////////////////////////////////////////////////////////////////

void MainWindow::on_afficher_5_clicked()
{Equipement tmpequip;
ui->tableView_3->setModel(tmpequip.afficher());//refresh
}



void MainWindow::on_modifier_2_clicked()
{
    Equipement tmpequip;

    // Retrieve data from UI
    int CODE = ui->id_don_2->text().toInt();
    int ID_FOURNISSEUR = ui->iddonateurr_2->text().toInt();
    int QUANTITE = ui->quantiteedon_2->text().toInt();
    QString TYPE_CAT = ui->quantiteedon_3->text();
    int ARG_UNIT = ui->c4_5->text().toInt();
    int ARG_TOT = ui->c4_2->text().toInt();

    if (CODE == 0 && ID_FOURNISSEUR == 0 && QUANTITE == 0 && TYPE_CAT.isEmpty() && ARG_UNIT == 0 && ARG_TOT == 0) {
        QMessageBox::information(nullptr, QObject::tr("No Data Entered"),
                                 QObject::tr("Please enter data before attempting to modify."), QMessageBox::Ok);
        return;
    }


    bool test = tmpequip.modifier(CODE, ID_FOURNISSEUR, QUANTITE, TYPE_CAT, ARG_UNIT, ARG_TOT);

    if (test) {

        ui->tableView_3->setModel(tmpequip.afficher());


        ui->id_don_2->clear();
        ui->iddonateurr_2->clear();
        ui->quantiteedon_2->clear();
        ui->quantiteedon_3->clear();
        ui->c4_5->clear();
        ui->c4_2->clear();


        QMessageBox::information(nullptr, QObject::tr("Modifier un client"),
                                 QObject::tr("Client modifié.\nClick OK to return."), QMessageBox::Ok);
    } else {

        QMessageBox::critical(nullptr, QObject::tr("Modifier un client"),
                              QObject::tr("Erreur.\nClick Cancel to exit."), QMessageBox::Cancel);
    }
}



void MainWindow::on_pushB_2_clicked()//supp
{
    Equipement f;
    bool t;
    t=f.reset();
    if(t)
     {    QMessageBox::information(nullptr, QObject::tr("supp avec succes"),
                                   QObject::tr("sup successful.\n"
                                               "Click Cancel to exit."), QMessageBox::Cancel);
            ui->tableView_3->setModel(f.afficher());
               }
                   else
                       QMessageBox::critical(nullptr, QObject::tr("sup errer"),
                                   QObject::tr("sup failed.\n"
                                               "Click Cancel to exit."), QMessageBox::Cancel);
}




void MainWindow::on_pushButton_15_clicked()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("CODE"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("ARG_TOT"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("ARG_UNIT"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("QUANTITE"));

    ui->tableView_5->setModel(model);

    QSqlQuery query;

    QString orderByClause;

    if (ui->comboBox->currentText() == "CODE")
        orderByClause = "ORDER BY CODE ASC";
    else if (ui->comboBox->currentText() == "ARG_TOT")
        orderByClause = "ORDER BY ARG_TOT ASC";
    else if (ui->comboBox->currentText() == "ARG_UNIT")
        orderByClause = "ORDER BY ARG_UNIT ASC";
    else if (ui->comboBox->currentText() == "QUANTITE")
        orderByClause = "ORDER BY QUANTITE ASC";

    query.prepare("SELECT * FROM Equipement " + orderByClause);

    if (query.exec() && query.next())
    {
        model->setQuery(query);
        ui->tableView_4->setModel(model);
    }
}




void MainWindow::on_pushButton_8_clicked()
{

    Equipement P(1,1,1,"",1,1);
      // e.cleartable(ui->tableView_aff);
       QString cas =ui->lineEdit_r->text();
       P.rechercher(ui->tableView_aff,cas);

       if(ui->lineEdit_r->text().isEmpty())
       {
           ui->tableView_aff->setModel(P.afficher());
       }

}
void MainWindow::on_ajouter_2_clicked()
{
    Equipement tmpequip;
    int CODE = ui->lineedit_code->text().toInt();
    int ID_FOURNISSEUR = ui->iddonateurr->text().toInt();
    int QUANTITE = ui->quantiteedon->text().toInt();
    QString TYPE_CAT = ui->aa->text();
    int ARG_UNIT = ui->c4_4->text().toInt();
    int ARG_TOT = ui->c4->text().toInt();
    Equipement e(CODE, ID_FOURNISSEUR, QUANTITE, TYPE_CAT, ARG_UNIT, ARG_TOT);
    bool test=e.ajouter();
    if (test)
    {
        ui->tableView_3->setModel(tmpequip.afficher());
        ui->lineedit_code->clear();
        ui->iddonateurr->clear();
        ui->quantiteedon->clear();
        ui->aa->clear();
        ui->c4_4->clear();
        ui->c4->clear();
        QMessageBox::information(nullptr, QObject::tr("Success"), QObject::tr("Ajout effectué.\nClick Cancel to return."), QMessageBox::Cancel);
    }
    else
    {
        QMessageBox::critical(nullptr, QObject::tr("Critical Error"), QObject::tr("Failed to add data to the database."), QMessageBox::Cancel);
    }


}
void MainWindow::openCalculator()
{
    // Open the calculator using QProcess
    QProcess::startDetached("calc.exe");
}

void MainWindow::on_supp_clicked()
{
    Equipement tmpequip;
    int CODE =ui->lineEdit_3->text().toInt();
    QMessageBox msgbox;
    msgbox.setWindowTitle("supprimer");
    msgbox.setText("voulez_vous supprimer ce client?");
    msgbox.setStandardButtons(QMessageBox ::Yes);
    msgbox.addButton(QMessageBox::No);
    if(msgbox.exec()==QMessageBox::Yes)

    {
        bool test=tmpequip.supprimer(CODE);

    if(test)
    {
        ui->tableView_3->setModel(tmpequip.afficher());
        ui->lineEdit_3->clear();
        QMessageBox ::information(nullptr,QObject::tr("supprimer un client"),
                                          QObject::tr("client supprimé.\n"
                                              "click ok to exit"),QMessageBox::Ok);

    }
    else
    {
        QMessageBox ::critical(nullptr,QObject::tr("supprimer un client"),
                                          QObject::tr("Erreur.\n"
                                              "click cancel to exit"),QMessageBox::Cancel);
    }
    }
    else
        ui->tableView_3->setModel(tmpequip.afficher());
}


#include <QThread>


void MainWindow::exportToExcel()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Export to Excel", QString(), "Excel Files (*.xlsx)");

    if (filePath.isEmpty())
        return;

    QAxObject *excel = new QAxObject("Excel.Application", this);

    if (excel->isNull()) {
        // Handle the case when Excel is not available
        delete excel;
        return;
    }

    QAxObject *workbooks = excel->querySubObject("Workbooks");
    QAxObject *workbook = workbooks->querySubObject("Add()");
    QAxObject *worksheets = workbook->querySubObject("Worksheets(int)", 1);
    QAxObject *worksheet = worksheets->querySubObject("Cells(int, int)", 1, 1);

    Equipement tmpequip; // Assuming Equipement has appropriate data retrieval methods
    QStringList headerData = {"CODE", "ID_FOURNISSEUR", "QUANTITE", "TYPE_CAT", "ARG_UNIT", "ARG_TOT"};

    // Write headers
    int col = 1;
    foreach (const QString &header, headerData)
    {
        worksheet->querySubObject("Cells(int, int)", 1, col++)->setProperty("Value", header);
    }

    // Write data
    int row = 2; // Start from the second row
    QSqlQueryModel *model = tmpequip.afficher(); // Assuming afficher() returns the data
    for (int i = 0; i < model->rowCount(); ++i)
    {
        col = 1; // Reset column index for each row
        for (int j = 0; j < model->columnCount(); ++j)
        {
            QVariant data = model->data(model->index(i, j));
            worksheet->querySubObject("Cells(int, int)", row, col++)->setProperty("Value", data.toString());
        }
        ++row;
    }

    workbook->dynamicCall("SaveAs(const QString&)", filePath);
    workbook->dynamicCall("Close()");
    excel->dynamicCall("Quit()");

    // Introduce a delay before deleting or moving the file
    //QThread::msleep(1000); // 1000 milliseconds (1 second) delay

    delete excel;

    qDebug() << "Debug Information";


    // Now you can delete or move the file without issues
}

void MainWindow::on_quitter_5_clicked()
{
    // Close the main window
    close();
}
void MainWindow::on_quitter_2_clicked()
{
    // Close the main window
    close();
}
void MainWindow::on_quitter_3_clicked()
{
    // Close the main window
    close();
}
#include <QFileDialog>
#include <QPainter>
#include <QPrinter>
#include <QMessageBox>


void MainWindow::on_pushButton_14_clicked()
{
    // Sélectionnez le chemin du fichier PDF à enregistrer
    QString fileName = QFileDialog::getSaveFileName(this, "Enregistrer le fichier PDF", "", "Fichiers PDF (*.pdf)");

    if (!fileName.isEmpty()) {
        // Créez un QPrinter pour le fichier PDF
        QPrinter printer(QPrinter::PrinterResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setPaperSize(QPrinter::A3);
        printer.setOutputFileName(fileName);

        // Créez un QPainter pour le QPrinter
        QPainter painter(&printer);

        // Dessinez le contenu du QTableView dans le QPainter
        ui->tableView_aff->render(&painter);

        // Terminez le QPainter
        painter.end();

        QMessageBox::information(this, "Export PDF", "Exportation PDF réussie.");
    }
}
//Malek
void MainWindow::on_pushButton_12_clicked()
{
  Client c ;
  c.setID(ui->lineEditNom_2->text());
   c.setDAT(ui->dateEdit_2->date());
    c.setTEL(ui->lineEditNom_3->text());
     c.setHEURE(ui->timeEdit_2->text());



      // rendez R;
     //  R.setclient(c);
      // R.exec();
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
ui->tableView_6->setModel(tmpClie.afficher());//refresh
}
void MainWindow::on_modifier_clicked()
{
    QString ID=ui->lineEditNom_5->text();
    QDate DAT=ui->dateEdit->date();
    QString TEL=ui->lineEditNom_6->text();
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
