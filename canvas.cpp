#include "canvas.h"
#include <iostream>

Canvas::Canvas(QWidget *parent)
    : QWidget{parent}
    , canvasSize{500}
{
    // Default image size: 32x32
    imageSize = 10;
    scaleFactor = canvasSize / imageSize;

    isDrawing = false;
    modified = false;
    penColor = Qt::black;
    image = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    image.fill(Qt::white);
    lastPixel = QPoint(-1, -1);
}

void Canvas::setPenColor(const QColor &newColor)
{
    penColor = newColor;
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPoint currentPixel(event->position().toPoint().x() / scaleFactor,
                            event->position().toPoint().y() / scaleFactor);

        drawPixel(currentPixel);
        isDrawing = true;
    }
}

void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    if ((event->buttons() & Qt::LeftButton) && isDrawing) {
        QPoint currentPixel(event->position().toPoint().x() / scaleFactor,
                            event->position().toPoint().y() / scaleFactor);

        if (currentPixel != lastPixel && currentPixel.x() >= 0 && currentPixel.x() < imageSize
            && currentPixel.y() >= 0 && currentPixel.y() < imageSize) {
            std::cout << "Drawing at (" << currentPixel.x() << ", " << currentPixel.y() << ") ";
            drawPixel(currentPixel);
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
    painter.drawImage(rect(), image);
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
