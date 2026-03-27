#include "canvas.h"
#include <iostream>

Canvas::Canvas(QWidget *parent)
    : QWidget{parent}
{}

Canvas::Canvas(QWidget *parent, int imageSize, int canvasSize)
    : QWidget{parent}
{
    this->imageSize = imageSize;
    this->canvasSize = canvasSize;
    scaleFactor = (double) canvasSize / imageSize;

    // backgroundImage = QImage("qrc:/Background/transparent.jpg");
    isDrawing = false;
    modified = false;
    penColor = Qt::black;
    image = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    image.fill(Qt::white);
    lastPixel = QPoint(-1, -1);
}

void Canvas::setPenColor(QColor newColor)
{
    penColor = newColor;
}

void Canvas::setPixel(QColor color, QPoint pixel)
{
    setPenColor(color);
    drawPixel(pixel);
}

void Canvas::setImage(QImage image)
{
    this->image = QImage(image);
    update();
}

void Canvas::clearImage()
{
    image = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    image.fill(Qt::lightGray);
    update();
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPoint currentPixel(event->position().toPoint().x() / scaleFactor,
                            event->position().toPoint().y() / scaleFactor);

        drawPixel(currentPixel);
        emit updatePixelSignal(penColor, currentPixel);
        isDrawing = true;
    }
}

void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    if ((event->buttons() & Qt::LeftButton) && isDrawing) {
        QPoint currentPixel(event->position().toPoint().x() / scaleFactor,
                            event->position().toPoint().y() / scaleFactor);

        if (currentPixel != lastPixel) {
            drawPixel(currentPixel);
            emit updatePixelSignal(penColor, currentPixel);
        }
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isDrawing)
        isDrawing = false;
}

void Canvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawImage(event->rect(), image);
}

void Canvas::drawPixel(const QPoint &currentPixel)
{
    QPainter painter(&image);
    painter.eraseRect(currentPixel.x() * scaleFactor,
                      currentPixel.y() * scaleFactor,
                      scaleFactor,
                      scaleFactor);
    painter.fillRect(currentPixel.x() * scaleFactor,
                     currentPixel.y() * scaleFactor,
                     scaleFactor,
                     scaleFactor,
                     penColor);
    modified = true;
    lastPixel = currentPixel;

    update();
}
