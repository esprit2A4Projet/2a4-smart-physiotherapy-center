#ifndef RENDEZ_H
#define RENDEZ_H
#include "client.h"
#include <QDialog>

namespace Ui {
class rendez;
}

class rendez : public QDialog
{
    Q_OBJECT

public:
    explicit rendez(QWidget *parent = nullptr);
    void setclient(Client c);
    ~rendez();

private:
    Ui::rendez *ui;
};

#endif // RENDEZ_H
