#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDesktopServices>
#include <QUrl>
#include <QProcess>
#include <QAxObject>
#include <QFileDialog>
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton_Cal, &QPushButton::clicked, this, &MainWindow::openCalculator);
    connect(ui->export_2, &QPushButton::clicked, this, &MainWindow::exportToExcel);
    connect(ui->quitter, &QPushButton::clicked, this, &MainWindow::on_quitter_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openCalculator()
{
    // Open the calculator using QProcess
    QProcess::startDetached("calc.exe");
}
void MainWindow::exportToExcel()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Export to Excel", QString(), "Excel Files (*.xlsx)");

    if (filePath.isEmpty())
        return;

    QAxObject *excel = new QAxObject("Excel.Application", this);

    if (!excel->isNull())
    {
        QAxObject *workbooks = excel->querySubObject("Workbooks");
        QAxObject *workbook = workbooks->querySubObject("Add()");
        QAxObject *worksheets = workbook->querySubObject("Worksheets(int)", 1);
        QAxObject *worksheet = worksheets->querySubObject("Cells(int, int)", 1, 1);

        // Replace this part with your actual data export logic
        QStringList headerData = {"Column1", "Column2", "Column3"};
        QStringList rowData1 = {"Data1", "Data2", "Data3"};
        QStringList rowData2 = {"Data4", "Data5", "Data6"};

        int row = 1;

        // Write headers
        foreach (const QString &header, headerData)
        {
            worksheet->setProperty("Value", header);
            worksheet = worksheet->querySubObject("Next()");
        }

        // Write data
        ++row; // Move to the next row
        worksheet = worksheets->querySubObject("Cells(int, int)", row, 1);

        foreach (const QString &data, rowData1)
        {
            worksheet->setProperty("Value", data);
            worksheet = worksheet->querySubObject("Next()");
        }

        ++row; // Move to the next row
        worksheet = worksheets->querySubObject("Cells(int, int)", row, 1);

        foreach (const QString &data, rowData2)
        {
            worksheet->setProperty("Value", data);
            worksheet = worksheet->querySubObject("Next()");
        }

        workbook->dynamicCall("SaveAs(const QString&)", filePath);
        workbook->dynamicCall("Close()");
        excel->dynamicCall("Quit()");

        delete excel;
    }
}
void MainWindow::on_quitter_clicked()
{
    // Close the main window
    close();
}
