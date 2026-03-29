#include "canvas.h"

Canvas::Canvas(QWidget *parent)
    : QWidget{parent}
{
    image = QImage(500, 500, QImage::Format_ARGB32_Premultiplied);
}

Canvas::Canvas(QWidget *parent, int imageSize, int canvasSize)
    : QWidget{parent}
{
    // Set the sizes of the image and canvas
    this->imageSize = imageSize;
    this->canvasSize = canvasSize;
    scaleFactor = (double) canvasSize / imageSize;

    // Initialize all member variables
    image = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    image.fill(QColor(0, 0, 0, 0));
    onionImage = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    onionImage.fill(QColor(0, 0, 0, 0));
    backgroundImage = QImage(":/resources/backgrounds/transparent.png");

    isDrawing = false;
    isMirroredHorizontal = false;
    isMirroredVertical = false;
    onionOpacity = 50;
    penColor = Qt::black;
    lastPixel = QPoint(-1, -1);
}

Canvas::~Canvas()
{
    delete this;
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

void Canvas::setOnionImage(QImage onionImage)
{
    this->onionImage = onionImage;
    update();
}

void Canvas::setOnionOpacity(int value)
{
    onionOpacity = value;
    update();
}

void Canvas::clearImage()
{
    image = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    image.fill(QColor(0, 0, 0, 0));
    update();
}

void Canvas::clearOnionImage()
{
    onionImage = QImage(canvasSize, canvasSize, QImage::Format_ARGB32);
    onionImage.fill(QColor(0, 0, 0, 0));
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

void Canvas::onionSkin(bool isOnionSkin)
{
    this->isOnionSkin = isOnionSkin;
    update();
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    // Check for mouse press and draw corresponding pixel.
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
    // Check for mouse move and draw corresponding pixel.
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
    // Check for mouse release and stop drawing.
    if (event->button() == Qt::LeftButton && isDrawing)
        isDrawing = false;
}

void Canvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawImage(event->rect(), backgroundImage);
    painter.drawImage(event->rect(), image);

    if (isOnionSkin) {
        painter.setOpacity((double) onionOpacity / 100);
        painter.drawImage(event->rect(), onionImage);
    }

    painter.setOpacity(0);
    painter.end();
}

void Canvas::drawPixel(const QPoint &currentPixel)
{
    int currentPixelX = currentPixel.x();
    int currentPixelY = currentPixel.y();

    fillPixel(currentPixel);

    if (isMirroredVertical) {
        QPoint mirroredVertical(imageSize - currentPixelX - 1, currentPixelY);
        fillPixel(mirroredVertical);
    }

    if (isMirroredHorizontal) {
        QPoint mirroredHorizontal(currentPixelX, imageSize - currentPixelY - 1);
        fillPixel(mirroredHorizontal);
    }

    if (isMirroredVertical && isMirroredHorizontal) {
        QPoint mirroredVerticalHorizontal(imageSize - currentPixelX - 1,
                                          imageSize - currentPixelY - 1);
        fillPixel(mirroredVerticalHorizontal);
    }

    lastPixel = currentPixel;
}

void Canvas::fillPixel(QPoint pixel)
{
    // Draw pixel in full size.
    QPainter painter(&image);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.fillRect(pixel.x() * scaleFactor,
                     pixel.y() * scaleFactor,
                     scaleFactor,
                     scaleFactor,
                     penColor);
    emit updatePixelSignal(penColor, pixel);
    update();
    painter.end();
}
