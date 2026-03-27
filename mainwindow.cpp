#include "mainwindow.h"
#include <QColorDialog>
#include "canvas.h"
#include "ui_mainwindow.h"
#include <string>
#include <sstream>
#include <QDebug>
#include <QPixmap>
#include <iostream>
#include <QKeyEvent>

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setFocusPolicy(Qt::StrongFocus);
    // QKeyEvent* pressEvent = new QKeyEvent(QEvent::KeyPress, Qt::Key_Delete, Qt::NoModifier);

    popup = new newSpriteDialog();

    color = QColor(0,0,0);
    ui->colorPreview->setStyleSheet("QLabel#colorPreview { background-color: rgb(0, 0, 0); }");
    ui->canvas->showFullScreen();

    // Sets the cursors
    QPixmap penCursorPixmap(":/icons/penCursor.svg");
    QPixmap eraserCursorPixmap(":/icons/eraserCursor.svg");
    penCursor = QCursor(penCursorPixmap, 0, 0);
    eraserCursor = QCursor(eraserCursorPixmap, 0, 0);
    setCursor(penCursor);

    // Makes the scrollArea scrollable
    ui->scrollArea->setWidget(ui->scrollAreaFrameLayout);
    ui->scrollAreaFrameLayout->setLayout(ui->horizontalFrameLayout);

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

    int defaultCanvasSize = ui->canvas->size().height();
    canvasSize = defaultCanvasSize - defaultCanvasSize % imageSize;

    ui->canvas = new Canvas(ui->canvas, imageSize, canvasSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updatePixel() {
    QImage updatedImage = ui->canvas->getImage();

    ui->canvas->setImage(updatedImage);

    frames[currFrameIndex] = updatedImage;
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
    currFrameIndex = 0;

    imageSize = valueImageSize;

    int defaultCanvasSize = ui->canvas->size().height();
    canvasSize = defaultCanvasSize - defaultCanvasSize % imageSize;

    ui->canvas = new Canvas(ui->canvas, imageSize, canvasSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();

    // TODO: CLEAR THE MODEL TOO.
    // canvasSize = 500 - (500 % imageSize);

    qDebug() << canvasSize;

    emit newImageSizeSignal(imageSize);
    // ui->canvas->setImageSize(imageSize);
    // ui->canvas->setCanvasSize(canvasSize);
    // Resize the canvasSize on the UI TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO

    QPushButton* newFrame = new QPushButton(this);
    QImage newImage = ui->canvas->getImage();
    QPixmap pixmap;
    pixmap.convertFromImage(newImage);
    QIcon ButtonIcon(pixmap);
    newFrame->setIcon(ButtonIcon);
    newFrame->setIconSize(QSize(120, 120));

    ui->horizontalFrameLayout->addWidget(newFrame);

    frameButtons = { newFrame };
    frames = { newImage };
}

void MainWindow::on_pushButton_clicked()
{
    ui->canvas->clearImage();

    QPushButton* newFrame = new QPushButton(this);
    QImage newImage = ui->canvas->getImage();

    QPixmap pixmap;
    pixmap.convertFromImage(newImage);
    QIcon ButtonIcon(pixmap);
    newFrame->setIcon(ButtonIcon);
    newFrame->setIconSize(QSize(120, 120));


    ui->horizontalFrameLayout->addWidget(newFrame);

    frameButtons.push_back(newFrame);
    frames.push_back(newImage);

    int index = frames.size() - 1;
    currFrameIndex++;

    connect(newFrame, &QPushButton::clicked, this, [this, index]() {
        ui->canvas->setImage(frames[index]);
        currFrameIndex = index;
        emit changeFrameSignal(currFrameIndex);
    });
}

void MainWindow::keyPressEvent(QKeyEvent *event) {

    if ((event->key() == 16777219 || event->key() == 16777223) && frames.size() > 1) {
        frameButtons.at(currFrameIndex)->deleteLater();

        frames.erase(frames.begin() + currFrameIndex);
        frameButtons.erase(frameButtons.begin() + currFrameIndex);

        currFrameIndex--;
    }

    qDebug() << "number of frames " << frames.size();
    qDebug() << "currFrameIndex: " << currFrameIndex;

    QWidget::keyPressEvent(event);
}

