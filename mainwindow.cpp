#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    model = new Model(parent);
    canvas = new Canvas(parent);

    canvasSize = canvas->getImage().width();
    imageSize = model->getImageSize();

    scaleFactor = (canvasSize / imageSize);

    colorDialog = new QColorDialog(parent);
    penCursor = new QCursor();
    eraserCursor = new QCursor();

    connect(ui->selectColor, &QPushButton::clicked,
            colorDialog, [this](){ colorDialog->open(); });
}

MainWindow::~MainWindow()
{
    delete ui;
}
