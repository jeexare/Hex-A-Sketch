#include "mainwindow.h"
#include <QColorDialog>
#include "canvas.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    imageSize = 32; // model->getImageSize()
    scaleFactor = (double) canvasSize / (double) imageSize;

    QPixmap penCursorPixmap(":/icons/penCursor.svg");
    QPixmap eraserCursorPixmap(":/icons/eraserCursor.svg");

    penCursor = QCursor(penCursorPixmap, 0, 0);
    eraserCursor = QCursor(eraserCursorPixmap, 0, 0);

    connect(ui->penButton, &QPushButton::clicked, this, [this]() { setCursor(penCursor); });
    connect(ui->eraserButton, &QPushButton::clicked, this, [this]() { setCursor(eraserCursor); });
            
    ui->canvas->showFullScreen();
    color = Qt::white;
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
