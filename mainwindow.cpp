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

    imageSize = 32; // model->getImageSize()
    scaleFactor = (double) canvasSize / (double) imageSize;

    penColor = QColor(0,0,0);
    ui->colorPreview->setStyleSheet("QLabel#colorPreview { background-color: rgb(0, 0, 0); }");

    QPixmap penCursorPixmap(":/icons/penCursor.svg");
    QPixmap eraserCursorPixmap(":/icons/eraserCursor.svg");

    penCursor = QCursor(penCursorPixmap, 0, 0);
    eraserCursor = QCursor(eraserCursorPixmap, 0, 0);

    setCursor(penCursor);

    connect(ui->penButton, &QPushButton::clicked, this, [this]() { setCursor(penCursor); penButtonClicked(); });
    connect(ui->eraserButton, &QPushButton::clicked, this, [this]() { setCursor(eraserCursor); eraserButtonClicked(); });
            
    ui->canvas->showFullScreen();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_selectColor_clicked()
{
    QColorDialog colorDialog;
    penColor = colorDialog.getColor(color, this, tr("Select Color"), QColorDialog::ShowAlphaChannel);
    ui->canvas->setPenColor(penColor);

    std::ostringstream rgbColorStream;
    rgbColorStream << "QLabel#colorPreview { background-color: rgba(" <<
        penColor.red() << ", " << penColor.green() << ", " <<
        penColor.blue() << ", " << penColor.alpha() << "); }";

    std::string rgbColorString = rgbColorStream.str();

    ui->colorPreview->setStyleSheet(QString::fromStdString(rgbColorString));
}

void MainWindow::eraserButtonClicked()
{
    ui->canvas->setPenColor(QColor(0, 0, 0, 0));
}

void MainWindow::penButtonClicked()
{
    ui->canvas->setPenColor(penColor);
}
