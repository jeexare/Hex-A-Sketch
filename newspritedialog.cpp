#include "newspritedialog.h"
#include "ui_newspritedialog.h"

newSpriteDialog::newSpriteDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::newSpriteDialog)
{
    ui->setupUi(this);
}

newSpriteDialog::~newSpriteDialog()
{
    delete ui;
}
