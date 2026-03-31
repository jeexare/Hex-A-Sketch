// * Checked by Matthew Bigelow
#include "mainwindow.h"
#include <QColorDialog>
#include <QFileDialog>
#include <QKeyEvent>
#include <QPixmap>
#include "canvas.h"
#include "ui_mainwindow.h"

/**
 * @authors Adlyn Holmes, Akshat Dhiman, Gabriela Rubio,
 * Joshua Buckner, Matthew Bigelow, and Zachary Mattson.
 * @version 03/30/2026
 */
MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Listens for keys to be pressed.
    this->setFocusPolicy(Qt::StrongFocus);

    timer = new QTimer(this);

    popup = new newSpriteDialog();

    // Set the starting pen color to black.
    color = QColor(0, 0, 0);
    ui->colorPreview->setStyleSheet("QLabel#colorPreview { background-color: rgb(0, 0, 0); }");
    ui->canvas->showFullScreen();

    // Sets the cursors.
    QPixmap penCursorPixmap(":/resources/icons/penCursor.svg");
    QPixmap eraserCursorPixmap(":/resources/icons/eraserCursor.svg");
    penCursor = QCursor(penCursorPixmap, 2, penCursorPixmap.height() - 2);
    eraserCursor = QCursor(eraserCursorPixmap, 2, eraserCursorPixmap.height() - 2);
    ui->canvas->setCursor(penCursor);
    ui->penButton->setStyleSheet("QPushButton#penButton { background-color: rgb(45, 45, 45) }");
    ui->eraserButton->setStyleSheet("QPushButton#eraserButton { background-color: rgb(70, 70, 70) }");

    // Makes the scrollArea scrollable.
    ui->scrollArea->setWidget(ui->scrollAreaFrameLayout);
    ui->scrollAreaFrameLayout->setLayout(ui->horizontalFrameLayout);

    // Popup connections.
    connect(popup, &newSpriteDialog::createNewProjectSignal, this, [this, model](int size)
        {
            model->clearModelSlot();
            newProject(size);
        });
    connect(this, &MainWindow::newImageSizeSignal, model, &Model::setImageSizeSlot);

    // Saving/Loading connections.
    connect(this, &MainWindow::clearModelSignal, model, &Model::clearModelSlot);
    connect(this, &MainWindow::loadButtonClickedSignal, model, &Model::load);
    connect(this, &MainWindow::saveButtonClickedSignal, model, &Model::save);

    // Shift control to popup window when first starting the application.
    popup->exec();

    // Sets the canvasSize according to the chosen image size from user.
    ui->canvas = new Canvas(ui->canvas, imageSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();

    // Connection for when user is actively drawing.
    connect(ui->canvas, &Canvas::updatePixelSignal, this, &MainWindow::updatePixelSignal);
    connect(this, &MainWindow::updatePixelSignal, model, &Model::updatePixel);
    connect(model, &Model::updatePixelSignal, this, &MainWindow::updatePixel);
    connect(this, &MainWindow::changeFrameSignal, model, &Model::changeFrame);

    connect(this, &MainWindow::newFrameButtonClickedSignal, model, &Model::addFrame);
    connect(this, &MainWindow::deleteFrameSignal, model, &Model::deleteFrame);

    timer->setInterval(1000 / 16);

    // Connections for loading.
    connect(model, &Model::imageSizeSignal, this, &MainWindow::newProject);
    connect(model, &Model::frameIndexSignal, this, [this](int index)
        {
            ui->canvas->clearImage();
            currFrameIndex = index;
        });
    connect(model, &Model::pixelUpdatedSignal, this, &MainWindow::loadPixel);

    // Connects the fpsSlider to the time interval of the timer.
    connect(ui->fpsSlider, &QSlider::valueChanged, this, [this]()
            { timer->setInterval(1000 / ui->fpsSlider->value()); });

    // Changes the previewFrame everytime the timer times out (FPS value).
    connect(timer, &QTimer::timeout, this, [this]()
        {
            if (frames.size() <= 0)
                return;

            QPixmap pixmap(0, 0);
            pixmap.fill(QColor(0, 0, 0, 0));
            if (!pixmap.convertFromImage(frames[currPreviewIndex]))
                return;

            pixmap.convertFromImage(frames[currPreviewIndex]);
            ui->previewCanvas->setAlignment(Qt::AlignCenter);

            if (ui->previewFullSizeButton->isChecked())
            {
                ui->previewCanvas->setPixmap(pixmap);
                ui->previewCanvas->setScaledContents(true);
            }
            else
            {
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

    if (frames.size() <= (size_t)currFrameIndex)
    {
        frames.push_back(updatedImage);

        QPushButton *newFrame = new QPushButton(this);
        QPixmap pixmap(0, 0);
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
        connect(newFrame, &QPushButton::clicked, this, [this, index]()
            {
                ui->canvas->setImage(frames[index]);
                currFrameIndex = index;
                updateOnionSkin();
                emit changeFrameSignal(currFrameIndex);
            });
    }
    else
    {
        frames[currFrameIndex] = updatedImage;
        QPixmap pixmap(0, 0);
        pixmap.fill(QColor(0, 0, 0, 0));
        pixmap.convertFromImage(updatedImage);
        QIcon buttonIcon(pixmap);
        frameButtons.at(currFrameIndex)->setIcon(buttonIcon);
        frameButtons.at(currFrameIndex)->setIconSize(QSize(120, 120));
    }
    updateOnionSkin();
}

void MainWindow::on_selectColor_clicked()
{
    // Select color from color dialog.
    QColorDialog colorDialog;
    color = colorDialog.getColor(color, this, tr("Select Color"), QColorDialog::ShowAlphaChannel);
    ui->canvas->setPenColor(color);

    // Change back to pen cursor.
    ui->canvas->setCursor(penCursor);
    ui->penButton->setStyleSheet("QPushButton#penButton { background-color: rgb(45, 45, 45) }");
    ui->eraserButton->setStyleSheet("QPushButton#eraserButton { background-color: rgb(70, 70, 70) }");

    // Converts from QColor to RGBA.
    std::ostringstream rgbColorStream;
    rgbColorStream << "QLabel#colorPreview { background-color: rgba(" << color.red() << ", "
                   << color.green() << ", " << color.blue() << ", " << color.alpha() << "); }";

    std::string rgbColorString = rgbColorStream.str();

    // Set the color preview box to the currently selected pen color.
    ui->colorPreview->setStyleSheet(QString::fromStdString(rgbColorString));
}

void MainWindow::newProject(int valueImageSize)
{
    ui->canvas->clearImage();

    // Clears the QPushButtons from the UI.
    for (size_t i = 0; i < frameButtons.size(); i++)
    {
        ui->horizontalFrameLayout->removeWidget(frameButtons.at(i));
        delete frameButtons.at(i);
    }

    // Resetting View.
    ui->canvas->mirrorVertical(false);
    ui->verticalMirrorButton->setStyleSheet(
        "QPushButton#verticalMirrorButton { background-color: rgb(70, 70, 70) }");
    ui->canvas->mirrorHorizontal(false);
    ui->horizontalMirrorButton->setStyleSheet(
        "QPushButton#horizontalMirrorButton { background-color: rgb(70, 70, 70) }");
    ui->onionSkinToggleButton->setCheckState(Qt::Unchecked);
    ui->penButton->setStyleSheet("QPushButton#penButton { background-color: rgb(45, 45, 45) }");
    ui->eraserButton->setStyleSheet("QPushButton#eraserButton { background-color: rgb(70, 70, 70) }");
    timer->setInterval(1000 / 16);
    ui->fpsSlider->setValue(16);
    ui->fpsValueLabel->setNum(16);
    ui->onionOpacitySlider->setValue(50);
    ui->opacityValueLabel->setNum(50);

    currFrameIndex = 0;
    currPreviewIndex = 0;

    // Setting the imageSize according to user input.
    imageSize = valueImageSize;
    emit newImageSizeSignal(imageSize);

    // Set Canvas size and reset it.
    ui->canvas = new Canvas(ui->canvas, imageSize);
    ui->canvas->resize(canvasSize, canvasSize);
    ui->canvas->show();

    ui->canvas->setCursor(penCursor);

    connect(ui->canvas, &Canvas::updatePixelSignal, this, &MainWindow::updatePixelSignal);

    // Create and assign a new frame button,
    // assigning the canvas image to each new button added.
    QPushButton *newFrame = new QPushButton(this);
    QImage newImage = ui->canvas->getImage();
    QPixmap pixmap(0, 0);
    pixmap.fill(QColor(0, 0, 0, 0));
    pixmap.convertFromImage(newImage);
    QIcon ButtonIcon(pixmap);
    newFrame->setIcon(ButtonIcon);
    newFrame->setIconSize(QSize(120, 120));
    ui->horizontalFrameLayout->addWidget(newFrame);

    // Establish a connection between the button and its corresponding image.
    connect(newFrame, &QPushButton::clicked, this, [this] ()
        {
            ui->canvas->setImage(frames[0]);
            currFrameIndex = 0;
            updateOnionSkin();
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
    QPixmap pixmap(0, 0);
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

    // Update the onion skin.
    updateOnionSkin();

    emit newFrameButtonClickedSignal();
    emit changeFrameSignal(currFrameIndex);

    // Establish a connection to show the QImage corresponding to
    // each frame's button.
    connect(newFrame, &QPushButton::clicked, this, [this, index] ()
        {
            ui->canvas->setImage(frames[index]);
            currFrameIndex = index;
            updateOnionSkin();
            emit changeFrameSignal(currFrameIndex);
        });
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // Listen for the user pressing "delete" or "backspace" key.
    if ((event->key() == 16777219 || event->key() == 16777223) && frames.size() > 1)
    {
        // Deletes the UI frame element.
        ui->horizontalFrameLayout->removeWidget(frameButtons.at(currFrameIndex));
        delete frameButtons.at(currFrameIndex);

        // Removes the frame from the vectors.
        frames.erase(frames.begin() + currFrameIndex);
        frameButtons.erase(frameButtons.begin() + currFrameIndex);

        // Update images in the canvas.
        if (currFrameIndex != 0)
            currFrameIndex--;
        ui->canvas->setImage(frames[currFrameIndex]);
        updateOnionSkin();

        emit deleteFrameSignal();
        emit changeFrameSignal(currFrameIndex);

        // Adjust the index for each button after deletion.
        for (size_t i = currFrameIndex; i < frameButtons.size(); i++)
        {
            connect(frameButtons.at(i), &QPushButton::clicked, this, [this, i] ()
                {
                    ui->canvas->setImage(frames[i]);
                    updateOnionSkin();
                    currFrameIndex = i;
                    emit changeFrameSignal(currFrameIndex);
                });
        }
    }

    QWidget::keyPressEvent(event);
}

void MainWindow::loadPixel(QColor color, QPoint point)
{
    ui->canvas->setPixel(color, point);
}

void MainWindow::on_onionSkinToggleButton_toggled(bool checked)
{
    ui->canvas->onionSkin(checked);
}

void MainWindow::updateOnionSkin()
{
    if (currFrameIndex != 0)
        ui->canvas->setOnionImage(frames[currFrameIndex - 1]);
    else
        ui->canvas->setOnionImage(frames[frames.size() - 1]);
}

void MainWindow::on_verticalMirrorButton_clicked()
{
    ui->canvas->mirrorVertical(!ui->canvas->getMirroredVertical());

    if (!ui->canvas->getMirroredVertical())
        ui->verticalMirrorButton->setStyleSheet("QPushButton#verticalMirrorButton { background-color: rgb(70, 70, 70) }");
    else
        ui->verticalMirrorButton->setStyleSheet("QPushButton#verticalMirrorButton { background-color: rgb(45, 45, 45); }");
}

void MainWindow::on_horizontalMirrorButton_clicked()
{
    ui->canvas->mirrorHorizontal(!ui->canvas->getMirroredHorizontal());

    if (!ui->canvas->getMirroredHorizontal())
        ui->horizontalMirrorButton->setStyleSheet("QPushButton#horizontalMirrorButton { background-color: rgb(70, 70, 70) }");
    else
        ui->horizontalMirrorButton->setStyleSheet("QPushButton#horizontalMirrorButton { background-color: rgb(45, 45, 45); }");
}

void MainWindow::on_penButton_clicked()
{
    ui->canvas->setCursor(penCursor);
    ui->canvas->setPenColor(color);

    ui->penButton->setStyleSheet("QPushButton#penButton { background-color: rgb(45, 45, 45) }");
    ui->eraserButton->setStyleSheet("QPushButton#eraserButton { background-color: rgb(70, 70, 70) }");
}

void MainWindow::on_eraserButton_clicked()
{
    ui->canvas->setCursor(eraserCursor);
    ui->canvas->setPenColor(QColor(0, 0, 0, 0));

    ui->penButton->setStyleSheet("QPushButton#penButton { background-color: rgb(70, 70, 70) }");
    ui->eraserButton->setStyleSheet("QPushButton#eraserButton { background-color: rgb(45, 45, 45) }");
}

void MainWindow::on_onionOpacitySlider_valueChanged(int value)
{
    ui->canvas->setOnionOpacity(value);
}

void MainWindow::on_actionSave_triggered()
{
    QFileDialog fileDialog(this);

    QString fileName = QFileDialog::getSaveFileName(nullptr,
                                                    "Save Document",
                                                    QDir::homePath(),
                                                    "SSP Files (*.ssp);;All Files (*)");

    emit saveButtonClickedSignal(fileName);
}

void MainWindow::on_actionLoad_triggered()
{
    QFileDialog fileDialog(this);

    auto fileContentReady = [this](const QString &fileName, const QByteArray &fileContent)
    {
        if (fileName.isEmpty())
            return;
        else
        {
            emit clearModelSignal();
            emit loadButtonClickedSignal(fileContent);
        }
    };
    QFileDialog::getOpenFileContent("*.ssp", fileContentReady);
}

void MainWindow::on_actionNew_triggered()
{
    popup->exec();
}
