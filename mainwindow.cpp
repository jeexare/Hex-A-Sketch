#include "mainwindow.h"
#include <QColorDialog>
#include "canvas.h"
#include "ui_mainwindow.h"
#include <string>
#include <sstream>

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    popup = new newSpriteDialog();

    color = QColor(0,0,0);
    ui->colorPreview->setStyleSheet("QLabel#colorPreview { background-color: rgb(0, 0, 0); }");
    ui->canvas->showFullScreen();

    QPixmap penCursorPixmap(":/icons/penCursor.svg");
    QPixmap eraserCursorPixmap(":/icons/eraserCursor.svg");
    penCursor = QCursor(penCursorPixmap, 0, 0);
    eraserCursor = QCursor(eraserCursorPixmap, 0, 0);
    setCursor(penCursor);

    connect(ui->penButton, &QPushButton::clicked, this, [this]() { setCursor(penCursor); penButtonClicked(); });
    connect(ui->eraserButton, &QPushButton::clicked, this, [this]() { setCursor(eraserCursor); eraserButtonClicked(); });
    connect(ui->canvas, &Canvas::updatePixelSignal, this, &MainWindow::updatePixel);

    // Uncomment this when Model/Frames are implemented TODOOOOOOOOOOOOOOOOOOOOOOOOOOO

    // connect(this, &MainWindow::updatePixelSignal, model, &Model::updatePixel);
    // connect(ui->actionLoad, &QAction::triggered, model, &Model::load);
    // connect(ui->actionSave, &QAction::triggered, model, &Model::save);

    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::showPopup);
    connect(popup, &newSpriteDialog::createNewProjectSignal, this, &MainWindow::newProject);

    popup->exec();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updatePixel(QColor color, QPoint point) {
    emit updatePixelSignal(color, point);
}

void MainWindow::on_selectColor_clicked()
{
    QColorDialog colorDialog;
    color = colorDialog.getColor(color, this, tr("Select Color"), QColorDialog::ShowAlphaChannel);
    ui->canvas->setPenColor(color);

    std::ostringstream rgbColorStream;
    rgbColorStream << "QLabel#colorPreview { background-color: rgba(" <<
        color.red() << ", " << color.green() << ", " <<
        color.blue() << ", " << color.alpha() << "); }";

    std::string rgbColorString = rgbColorStream.str();

    ui->colorPreview->setStyleSheet(QString::fromStdString(rgbColorString));
}

void MainWindow::eraserButtonClicked()
{
    ui->canvas->setPenColor(QColor(0, 0, 0, 0));
}

void MainWindow::penButtonClicked()
{
    ui->canvas->setPenColor(color);
}

void MainWindow::showPopup()
{
    popup->exec();
}

void MainWindow::newProject(int valueImageSize)
{
    imageSize = valueImageSize;
    scaleFactor = (double) canvasSize / (double) imageSize;

    // Send imageSize to model    TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
    // signal to model: resetModelSignal(int imageSize) -> slot in model: (int imageSize)
    // Send scaleFactor to canvas TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
}
