#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "client.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_12_clicked();
    void on_ajouter_clicked();
    void on_pushButton_supprimer_clicked();

private:
    Ui::MainWindow *ui;
    Client Etmp;
};
#endif // MAINWINDOW_H
