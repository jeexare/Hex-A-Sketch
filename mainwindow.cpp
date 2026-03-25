#include "mainwindow.h"
#include <QColorDialog>
#include "canvas.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    canvasSize = canvas->getImage().width();
    imageSize = model->getImageSize();

    scaleFactor = (canvasSize / imageSize);

    colorDialog = new QColorDialog(parent);
    penCursor = new QCursor();
    eraserCursor = new QCursor();

    connect(ui->selectColor, &QPushButton::clicked,
            colorDialog, [this](){ colorDialog->open(); });
            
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
