// * Checked by Joshua Buckner
#include "newspritedialog.h"
#include "ui_newspritedialog.h"

/**
 * @authors Adlyn Holmes, Akshat Dhiman, Gabriela Rubio,
 * Joshua Buckner, Matthew Bigelow, and Zach Mattson.
 * @version 03/30/2026
 */
newSpriteDialog::newSpriteDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::newSpriteDialog)
{
    ui->setupUi(this);

    // Associates the text in the drop-down with the image size integer value.
    ui->spriteSizeOptionBox->addItem("8x8", QVariant(8));
    ui->spriteSizeOptionBox->addItem("16x16", QVariant(16));
    ui->spriteSizeOptionBox->addItem("32x32", QVariant(32));
    ui->spriteSizeOptionBox->addItem("64x64", QVariant(64));
    ui->spriteSizeOptionBox->addItem("128x128", QVariant(128));
}

newSpriteDialog::~newSpriteDialog()
{
    delete ui;
}

void newSpriteDialog::on_newSpriteDialog_finished(int result)
{
    if (result == 1)
        emit createNewProjectSignal(ui->spriteSizeOptionBox->itemData(ui->spriteSizeOptionBox->currentIndex()).toInt());
    else
        emit createNewProjectSignal(32);
}

