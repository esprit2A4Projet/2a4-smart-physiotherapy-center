#ifndef MODIFIER_H
#define MODIFIER_H

#include <QDialog>

namespace Ui {
class Modifier;
}

class Modifier : public QDialog
{
    Q_OBJECT

public:
    explicit Modifier(QWidget *parent = nullptr);
    ~Modifier();

private:
    Ui::Modifier *ui;
};

#endif // MODIFIER_H
