#include "mainwindow.h"
#include <QColorDialog>
#include "canvas.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->canvas->showFullScreen();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_selectColor_clicked()
{
    QColorDialog colorDialog;
    QColor color = colorDialog.getColor(Qt::white,
                                        this,
                                        tr("Select Color"),
                                        QColorDialog::ShowAlphaChannel);
    ui->canvas->setPenColor(color);
}
