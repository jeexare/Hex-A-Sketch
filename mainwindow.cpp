// Checked by ___________________________________________________
#include "mainwindow.h"
#include <QColorDialog>
#include <QFileDialog>
#include <QKeyEvent>
#include <QPixmap>
#include "canvas.h"
#include "ui_mainwindow.h"
#include <iostream>
#include <sstream>
#include <string>

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Listens for keys to be pressed.
    this->setFocusPolicy(Qt::StrongFocus);

    popup = new newSpriteDialog();

    // Set the starting pen color to black.
    color = QColor(0, 0, 0);
    ui->colorPreview->setStyleSheet("QLabel#colorPreview { background-color: rgb(0, 0, 0); }");
    ui->canvas->showFullScreen();

    // Sets the cursors.
    QPixmap penCursorPixmap(":/resources/icons/penCursor.svg");
    QPixmap eraserCursorPixmap(":/resources/icons/eraserCursor.svg");
    penCursor = QCursor(penCursorPixmap, 2, 20);
    eraserCursor = QCursor(eraserCursorPixmap, 2, 20);
    setCursor(penCursor);

    // Makes the scrollArea scrollable.
    ui->scrollArea->setWidget(ui->scrollAreaFrameLayout);
    ui->scrollAreaFrameLayout->setLayout(ui->horizontalFrameLayout);

    // Connections for the pen/eraser tools.
    connect(ui->penButton, &QPushButton::clicked, this, [this]() {
        setCursor(penCursor);
        penButtonClicked();
    });
    connect(ui->eraserButton, &QPushButton::clicked, this, [this]() {
        setCursor(eraserCursor);
        eraserButtonClicked();
    });
    connect(ui->horizontalMirrorButton, &QPushButton::clicked, this, [this]() {
        if (ui->canvas->getMirroredHorizontal())
            horizontalMirrorButtonClicked(false);
        else
            horizontalMirrorButtonClicked(true);
    });

    connect(ui->verticalMirrorButton, &QPushButton::clicked, this, [this]() {
        if (ui->canvas->getMirroredVertical())
            verticalMirrorButtonClicked(false);
        else
            verticalMirrorButtonClicked(true);
    });

    // Popup connections.
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::showPopup);
    connect(popup, &newSpriteDialog::createNewProjectSignal, this, [this, model](int size) {
        model->clearModelSlot();
        newProject(size);
    });
    connect(this, &MainWindow::newImageSizeSignal, model, &Model::setImageSizeSlot);

    // Saving/Loading connections.
    connect(ui->actionLoad, &QAction::triggered, this, &MainWindow::loadButtonClicked);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveButtonClicked);
    connect(this, &MainWindow::loadButtonClickedSignal, model, &Model::load);
    connect(this, &MainWindow::saveButtonClickedSignal, model, &Model::save);

    // Shift control to popup window when first starting the application.
    popup->exec();

    // Sets the canvasSize according to the chosen image size from user.
    ui->canvas = new Canvas(ui->canvas, imageSize, canvasSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();

    // Connection for when user is actively drawing.
    connect(ui->canvas, &Canvas::updatePixelSignal, this, &MainWindow::updatePixelSignal);
    connect(this, &MainWindow::updatePixelSignal, model, &Model::updatePixel);
    connect(model, &Model::updatePixelSignal, this, &MainWindow::updatePixel);
    connect(this, &MainWindow::changeFrameSignal, model, &Model::changeFrame);

    connect(this, &MainWindow::newFrameButtonClickedSignal, model, &Model::addFrame);
    connect(this, &MainWindow::deleteFrameSignal, model, &Model::deleteFrame);

    timer = new QTimer(this);
    timer->setInterval(1000 / 16);

    // Connections for loading.
    connect(model, &Model::imageSizeSignal, this, &MainWindow::newProject);
    connect(model, &Model::frameIndexSignal, this, [this](int index) { currFrameIndex = index; });
    connect(model, &Model::pixelUpdatedSignal, this, &MainWindow::loadPixel);

    // Connects the fpsSlider to the time interval of the timer.
    connect(ui->fpsSlider, &QSlider::valueChanged, this, [this]() {
        timer->setInterval(1000 / ui->fpsSlider->value());
    });

    // Changes the previewFrame everytime the timer times out (FPS value).
    connect(timer, &QTimer::timeout, this, [this]() {
        if (frames.size() <= 0)
            return;

        QPixmap pixmap;
        pixmap.fill(QColor(0, 0, 0, 0));
        pixmap.convertFromImage(frames[currPreviewIndex]);
        ui->previewCanvas->setAlignment(Qt::AlignCenter);

        if (ui->previewFullSizeButton->isChecked()) {
            ui->previewCanvas->setPixmap(pixmap);
            ui->previewCanvas->setScaledContents(true);
        } else {
            ui->previewCanvas->setPixmap(pixmap.scaledToHeight(imageSize));
            ui->previewCanvas->setScaledContents(false);
        }

        if (currPreviewIndex >= frames.size() - 1)
            currPreviewIndex = 0;
        else
            currPreviewIndex++;
    });

    timer->start();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updatePixel()
{
    QImage updatedImage = ui->canvas->getImage();

    if (frames.size() <= (size_t) currFrameIndex) {
        frames.push_back(updatedImage);

        QPushButton *newFrame = new QPushButton(this);
        QPixmap pixmap;
        pixmap.fill(QColor(0, 0, 0, 0));
        pixmap.convertFromImage(updatedImage);
        QIcon ButtonIcon(pixmap);
        newFrame->setIcon(ButtonIcon);
        newFrame->setIconSize(QSize(120, 120));
        ui->horizontalFrameLayout->addWidget(newFrame);

        // Add the new frame and image to the vectors.
        frameButtons.push_back(newFrame);

        // Adjust the currently selected frame index.
        int index = frames.size() - 1;

        // Establish a connection to show the QImage corresponding to
        // each frame's button.
        connect(newFrame, &QPushButton::clicked, this, [this, index]() {
            ui->canvas->setImage(frames[index]);
            updateOnionSkin();
            currFrameIndex = index;
            emit changeFrameSignal(currFrameIndex);
        });
    } else {
        frames[currFrameIndex] = updatedImage;
        QPixmap pixmap;
        pixmap.fill(QColor(0, 0, 0, 0));
        pixmap.convertFromImage(updatedImage);
        QIcon buttonIcon(pixmap);
        frameButtons.at(currFrameIndex)->setIcon(buttonIcon);
        frameButtons.at(currFrameIndex)->setIconSize(QSize(120, 120));
    }
}

void MainWindow::on_selectColor_clicked()
{
    // Select color from color dialog.
    QColorDialog colorDialog;
    color = colorDialog.getColor(color, this, tr("Select Color"), QColorDialog::ShowAlphaChannel);
    ui->canvas->setPenColor(color);

    // Change back to pen cursor.
    setCursor(penCursor);

    // Converts from QColor to RGBA.
    std::ostringstream rgbColorStream;
    rgbColorStream << "QLabel#colorPreview { background-color: rgba(" << color.red() << ", "
                   << color.green() << ", " << color.blue() << ", " << color.alpha() << "); }";

    std::string rgbColorString = rgbColorStream.str();

    // Set the color preview box to the currently selected pen color.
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

void MainWindow::horizontalMirrorButtonClicked(bool toggled)
{
    ui->canvas->mirrorHorizontal(toggled);
}

void MainWindow::verticalMirrorButtonClicked(bool toggled)
{
    ui->canvas->mirrorVertical(toggled);
}

void MainWindow::showPopup()
{
    popup->exec();
}

void MainWindow::newProject(int valueImageSize)
{
    ui->canvas->clearImage();

    // Clears the QPushButtons from the UI.
    for (size_t i = 0; i < frameButtons.size(); i++)
        frameButtons.at(i)->deleteLater();

    currFrameIndex = 0;
    currPreviewIndex = 0;

    // Setting the imageSize according to user input
    imageSize = valueImageSize;
    emit newImageSizeSignal(imageSize);

    // Set Canvas size and reset it
    ui->canvas = new Canvas(ui->canvas, imageSize, canvasSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();

    connect(ui->canvas, &Canvas::updatePixelSignal, this, &MainWindow::updatePixelSignal);

    // Create and assign a new frame button,
    // assigning the canvas image to each new button added.
    QPushButton *newFrame = new QPushButton(this);
    QImage newImage = ui->canvas->getImage();
    QPixmap pixmap;
    pixmap.fill(QColor(0, 0, 0, 0));
    pixmap.convertFromImage(newImage);
    QIcon ButtonIcon(pixmap);
    newFrame->setIcon(ButtonIcon);
    newFrame->setIconSize(QSize(120, 120));
    ui->horizontalFrameLayout->addWidget(newFrame);

    // Establish a connection between the button and its corresponding image
    connect(newFrame, &QPushButton::clicked, this, [this]() {
        ui->canvas->setImage(frames[0]);
        updateOnionSkin();
        currFrameIndex = 0;
        emit changeFrameSignal(currFrameIndex);
    });

    // Add the initial frame and image to the vectors.
    frameButtons = {newFrame};
    frames = {newImage};
}

void MainWindow::on_addFrameButton_clicked()
{
    // Do not add a new frame if the max number of frames is hit.
    if (frameButtons.size() == 64)
        return;

    ui->canvas->clearImage();

    // Create and assign a new frame button,
    // assigning the canvas image to each new button added.
    QPushButton *newFrame = new QPushButton(this);
    QImage newImage = ui->canvas->getImage();
    QPixmap pixmap;
    pixmap.fill(QColor(0, 0, 0, 0));
    pixmap.convertFromImage(newImage);
    QIcon ButtonIcon(pixmap);
    newFrame->setIcon(ButtonIcon);
    newFrame->setIconSize(QSize(120, 120));
    ui->horizontalFrameLayout->addWidget(newFrame);

    // Add the new frame and image to the vectors.
    frameButtons.push_back(newFrame);
    frames.push_back(newImage);

    // Adjust the currently selected frame index.
    int index = frames.size() - 1;
    currFrameIndex = frames.size() - 1;

    emit newFrameButtonClickedSignal();
    emit changeFrameSignal(currFrameIndex);

    // Establish a connection to show the QImage corresponding to
    // each frame's button.
    connect(newFrame, &QPushButton::clicked, this, [this, index]() {
        ui->canvas->setImage(frames[index]);
        updateOnionSkin();
        currFrameIndex = index;
        emit changeFrameSignal(currFrameIndex);
    });
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // Listen for the user pressing "delete" or "backspace" key
    if ((event->key() == 16777219 || event->key() == 16777223) && frames.size() > 1) {
        // Deletes the UI frame element.
        frameButtons.at(currFrameIndex)->deleteLater();

        // Removes the frame from the vectors.
        frames.erase(frames.begin() + currFrameIndex);
        frameButtons.erase(frameButtons.begin() + currFrameIndex);

        // Update images in the canvas
        if (currFrameIndex != 0)
            currFrameIndex--;
        ui->canvas->setImage(frames[currFrameIndex]);
        updateOnionSkin();

        emit deleteFrameSignal();
        emit changeFrameSignal(currFrameIndex);

        // Adjust the index for each button after deletion.
        for (size_t i = currFrameIndex; i < frameButtons.size(); i++) {
            connect(frameButtons.at(i), &QPushButton::clicked, this, [this, i]() {
                ui->canvas->setImage(frames[i]);
                updateOnionSkin();
                currFrameIndex = i;
                emit changeFrameSignal(currFrameIndex);
            });
        }
    }

    QWidget::keyPressEvent(event);
}

void MainWindow::loadButtonClicked()
{
    QFileDialog fileDialog(this);

    auto fileContentReady = [this](const QString &fileName, const QByteArray &fileContent) {
        if (fileName.isEmpty())
            return;
        else
            emit loadButtonClickedSignal(fileContent);
    };
    QFileDialog::getOpenFileContent("*.ssp", fileContentReady);
}

void MainWindow::saveButtonClicked()
{
    QFileDialog fileDialog(this);

    QString fileName = QFileDialog::getSaveFileName(nullptr,
                                                    "Save Document",
                                                    QDir::homePath(),
                                                    "SSP Files (*.ssp);;All Files (*)");

    emit saveButtonClickedSignal(fileName);
}

void MainWindow::loadPixel(QColor color, QPoint point)
{
    ui->canvas->setPixel(color, point);
}

void MainWindow::onionSkinClicked(bool selected)
{
    ui->canvas->onionSkin(selected);
}

void MainWindow::onionSkinValueChanged(int value) {}

void MainWindow::updateOnionSkin()
{
    if (currFrameIndex != 0)
        ui->canvas->setOnionImage(frames[currFrameIndex - 1]);
    else
        ui->canvas->setOnionImage(frames[frames.size() - 1]);
}
