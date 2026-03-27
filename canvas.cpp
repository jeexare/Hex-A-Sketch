#include "canvas.h"

Canvas::Canvas(QWidget *parent)
    : QWidget{parent}
{}

Canvas::Canvas(QWidget *parent, int imageSize, int canvasSize)
    : QWidget{parent}
{
    this->imageSize = imageSize;
    this->canvasSize = canvasSize;
    scaleFactor = (double) canvasSize / imageSize;

    backgroundImage = QImage("://resources/Backgrounds/Transparent.jpg");
    image = QImage(canvasSize, canvasSize, QImage::Format_ARGB32_Premultiplied);

    isDrawing = false;
    isMirroredHorizontal = false;
    isMirroredVertical = false;

    penColor = Qt::black;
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

void Canvas::mirrorHorizontal(bool isMirroredHorizontal)
{
    this->isMirroredHorizontal = isMirroredHorizontal;
}

void Canvas::mirrorVertical(bool isMirroredVertical)
{
    this->isMirroredVertical = isMirroredVertical;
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
    painter.drawImage(event->rect(), backgroundImage);
    painter.drawImage(event->rect(), image);
    painter.end();
}

void Canvas::drawPixel(const QPoint &currentPixel)
{
    int currentPixelX = currentPixel.x();
    int currentPixelY = currentPixel.y();

    fillPixel(currentPixel);

    if (isMirroredVertical) {
        QPoint mirroredVertical(currentPixelX * scaleFactor,
                                (imageSize - currentPixelY) * scaleFactor);
        fillPixel(mirroredVertical);
    }

    if (isMirroredHorizontal) {
        QPoint mirroredHorizontal((imageSize - currentPixelX) * scaleFactor,
                                  currentPixelY * scaleFactor);
        fillPixel(mirroredHorizontal);
    }

    if (isMirroredVertical && isMirroredHorizontal) {
        QPoint mirroredVerticalHorizontal((imageSize - currentPixelX) * scaleFactor,
                                          (imageSize - currentPixelY) * scaleFactor);
        fillPixel(mirroredVerticalHorizontal);
    }

    lastPixel = currentPixel;
    update();
}

void Canvas::fillPixel(QPoint pixel)
{
    QPainter painter(&image);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.fillRect(pixel.x() * scaleFactor,
                     pixel.y() * scaleFactor,
                     scaleFactor,
                     scaleFactor,
                     penColor);
    emit updatePixelSignal(penColor, pixel);
    painter.end();
}
