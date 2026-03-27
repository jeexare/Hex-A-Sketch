#include "mainwindow.h"
#include <QColorDialog>
#include "canvas.h"
#include "ui_mainwindow.h"
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    int imageSize = 50;
    int defaultCanvasSize = ui->canvas->size().height();
    canvasSize = defaultCanvasSize - defaultCanvasSize % imageSize;

    std::cout << "Image Size: " << imageSize << std::endl;
    std::cout << "Canvas Size: " << canvasSize << std::endl;

    ui->canvas = new Canvas(ui->canvas, imageSize, canvasSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_selectColor_clicked()
{
    QColorDialog colorDialog;
    color = colorDialog.getColor(color, this, tr("Select Color"), QColorDialog::ShowAlphaChannel);
    ui->canvas->setPenColor(color);
}

void MainWindow::on_eraserButton_clicked()
{
    ui->canvas->setPenColor(QColor(0, 0, 0, 0));
}

void MainWindow::on_penButton_clicked()
{
    temp = ui->canvas->getImage();
}

void MainWindow::on_verticalMirrorButton_clicked()
{
    ui->canvas->mirrorVertical(true);
}

void MainWindow::on_horizontalMirrorButton_clicked()
{
    ui->canvas->mirrorHorizontal(true);
}
