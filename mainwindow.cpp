#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "equipement.h"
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
#include <QSqlQueryModel>  // Include QSqlQueryModel if not already included
#include <QSqlRecord>      // Include QSqlRecord if not already included

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton_Cal, &QPushButton::clicked, this, &MainWindow::openCalculator);
    connect(ui->export_2, &QPushButton::clicked, this, &MainWindow::exportToExcel);
    connect(ui->quitter, &QPushButton::clicked, this, &MainWindow::on_quitter_clicked);
    connection C; // Create an instance of the connection class
    C.createconnection(); // Establish the database connection
    n=0;
    c=0;
    t=10;
}



void MainWindow::on_afficher_clicked()
{Equipement tmpequip;
ui->tableView_3->setModel(tmpequip.afficher());//refresh
}




MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_modifier_clicked()
{
    Equipement tmpequip;

    // Retrieve data from UI
    int CODE = ui->id_don_2->text().toInt();
    int ID_FOURNISSEUR = ui->iddonateurr_2->text().toInt();
    int QUANTITE = ui->quantiteedon_2->text().toInt();
    QString TYPE_CAT = ui->quantiteedon_3->text();
    int ARG_UNIT = ui->c4_5->text().toInt();
    int ARG_TOT = ui->c4_2->text().toInt();

    // Check if any of the data fields are non-empty or non-zero
    if (CODE == 0 && ID_FOURNISSEUR == 0 && QUANTITE == 0 && TYPE_CAT.isEmpty() && ARG_UNIT == 0 && ARG_TOT == 0) {
        QMessageBox::information(nullptr, QObject::tr("No Data Entered"),
                                 QObject::tr("Please enter data before attempting to modify."), QMessageBox::Ok);
        return;  // Stop further execution if no data is entered
    }

    // Attempt to modify the data in the database
    bool test = tmpequip.modifier(CODE, ID_FOURNISSEUR, QUANTITE, TYPE_CAT, ARG_UNIT, ARG_TOT);

    if (test) {
        // Update the table view with the modified data
        ui->tableView_3->setModel(tmpequip.afficher());

        // Clear input fields
        ui->id_don_2->clear();
        ui->iddonateurr_2->clear();
        ui->quantiteedon_2->clear();
        ui->quantiteedon_3->clear();
        ui->c4_5->clear();
        ui->c4_2->clear();

        // Inform the user about the successful modification
        QMessageBox::information(nullptr, QObject::tr("Modifier un client"),
                                 QObject::tr("Client modifié.\nClick OK to return."), QMessageBox::Ok);
    } else {
        // Inform the user about the error in modification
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




void MainWindow::on_pushButton_trier_clicked()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("CODE"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("ARG_TOT"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("ARG_UNIT"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("QUANTITE"));

    ui->tableView_4->setModel(model);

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




void MainWindow::on_pushButton_4_clicked()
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
void MainWindow::on_ajouter_clicked()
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

void MainWindow::on_quitter_clicked()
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

void MainWindow::on_n1_clicked()
{
    if(flag==1)
    {
        n=n+(1/t);
        t=t*10;
    }else{
    n=(n*10)+1;
    ui->labe->setNum(n);
    }
}

void MainWindow::on_n2_clicked()
{
    n=(n*10)+2;
    ui->labe->setNum(n);
}

void MainWindow::on_n3_clicked()
{
    n=(n*10)+3;
    ui->labe->setNum(n);
}

void MainWindow::on_n4_clicked()
{
    n=(n*10)+4;
    ui->labe->setNum(n);
}

void MainWindow::on_n5_clicked()
{
    n=(n*10)+5;
    ui->label->setNum(n);
}

void MainWindow::on_n6_clicked()
{
    n=(n*10)+6;
    ui->labe->setNum(n);
}

void MainWindow::on_n7_clicked()
{
    n=(n*10)+7;
    ui->labe->setNum(n);
}

void MainWindow::on_n8_clicked()
{
    n=(n*10)+8;
    ui->labe->setNum(n);
}

void MainWindow::on_n9_clicked()
{
    n=(n*10)+9;
    ui->labe->setNum(n);
}

void MainWindow::on_n0_clicked()
{
    n=(n*10)+0;
    ui->labe->setNum(n);
}


void MainWindow::on_Clear_clicked()
{
    n=0;
    r=0;
    n1=0;
    ui->labe->setNum(n);
}

void MainWindow::on_add_clicked()
{
    ui->labe->setText("+");
    o='+';
    /*if(c>=1){
        n1=n1+n;
        ui->label->setNum(n1);
        n=0;
    }
    c=c+1;*/
    n1=n;
    n=0;

}

void MainWindow::on_sub_clicked()
{
    ui->labe->setText("-");
    o='-';
    /*if(c>=1){
        n1=n1-n;
        ui->label->setNum(n1);
        n=0;
    }
    c=c+1;*/
    n1=n;
    n=0;


}


void MainWindow::on_mult_clicked()
{
    ui->labe->setText("*");
    o='*';
    /*if(c>=1){
        n1=n1*n;
        ui->label->setNum(n1);
        n=0;
    }
    c=c+1;*/
    n1=n;
    n=0;

}


void MainWindow::on_div_clicked()
{
    ui->labe->setText("/");
    o='/';
    /*if(c>=1){
        n1=n1/n;
        ui->label->setNum(n1);
        n=0;
    }
    c=c+1;*/
    n1=n;
    n=0;

}

void MainWindow::on_equal_clicked()
{
    if(o=='+'){
        r=n+n1;
        n=0;
        n1=r;
        ui->labe->setNum(r);
    }else if (o=='-') {
        r=n1-n;
        n=0;
        n1=r;
        ui->labe->setNum(r);
    }else if (o=='*') {
        r=n1*n;
        n=0;
        n1=r;
        ui->labe->setNum(r);
    }else if (o=='/') {
        r=n1/n;
        n=0;
        n1=r;
        ui->labe->setNum(r);
    }
}

void MainWindow::on_Back_clicked()
{
    //n=n-10;
    ui->labe->setNum(n);
}

void MainWindow::on_pushButton_clicked()
{

}

void MainWindow::on_sin_clicked()
{
    r=sin(n);
    ui->labe->setNum(r);
}

void MainWindow::on_cos_clicked()
{
    r=cos(n);
    ui->labe->setNum(r);
}

void MainWindow::on_tan_clicked()
{
    r=tan(n);
    ui->labe->setNum(r);
}


void MainWindow::on_asin_clicked()
{
    r=asin(n);
    ui->labe->setNum(r);
}

void MainWindow::on_acos_clicked()
{
    r=acos(n);
    ui->labe->setNum(r);
}


void MainWindow::on_atan_clicked()
{
    r=atan(n);
    ui->labe->setNum(r);
}
