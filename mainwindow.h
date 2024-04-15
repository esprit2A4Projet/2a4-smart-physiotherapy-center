#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "employe.h"
#include <QMainWindow>
#include"client.h"
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButtonValider_clicked();

    void on_pushButton_13_clicked();

    void on_pushButtonmodif_clicked();

    void on_pushButton_10_clicked();

    void on_pushButton_9_clicked();

    void on_pushButton_11_clicked();
    void on_pushButton_14_clicked();
    void openCalculator();
    void exportToExcel();
    void on_quitter_2_clicked();
    void on_quitter_3_clicked();

    void on_quitter_5_clicked();
    void on_ajouter_2_clicked();
    void on_supp_clicked();
    void on_afficher_5_clicked();
    void on_modifier_2_clicked();
    void on_pushButton_8_clicked();
    void on_pushB_2_clicked();
    void on_pushButton_15_clicked();
    void on_modifier_clicked();
    void on_reset_clicked();
    void on_afficher_clicked();
    void on_supprimer_clicked();
void on_pushButton_12_clicked();
void on_ajouter_clicked();
void on_tri_clicked();
void on_rechercher_clicked();
void on_PDF_clicked();
private:
    Ui::MainWindow *ui;
 Client Etmp;
};

#endif // MAINWINDOW_H
