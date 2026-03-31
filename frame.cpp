// * Checked by Adlyn Holmes
#include "frame.h"

/**
 * @brief The Frame class - Represents a single frame within a sprite editor
 * project. This includes logic for modifying the state of a Frame.
 *
 * @authors Adlyn Holmes, Akshat Dhiman, Gabriela Rubio,
 * Joshua Buckner, Matthew Bigelow, and Zachary Mattson.
 * @version 03/30/2026
 */
Frame::Frame()
{
    QHash<QPoint, QColor> canvas;
}

QColor Frame::getPixel(QPoint point)
{
    // If the canvas is drawn to on this point, return the color.
    if(canvas.contains(point))
        return canvas[point];

    // Otherwise, the color is transparent.
    return QColor(0, 0, 0, 0);
}

void Frame::setPixel(QColor color, QPoint point)
{
    canvas.insert(point, color);
}

void Frame::removePixel(QPoint point)
{
    canvas.remove(point);
}

QJsonObject Frame::serialize() const
{
    QJsonObject frameJsonObject;
    QJsonObject pixelsObject;

    // Loop through each pixel in this Frame to serialize.
    for(auto currentPixel = canvas.begin(); currentPixel != canvas.end(); currentPixel++)
    {
        QPoint point = currentPixel.key();
        QColor color = currentPixel.value();

        QString pointString = QString::number(point.x()) + "," + QString::number(point.y());

        QJsonObject pixelColor;
        pixelColor["red"] = color.red();
        pixelColor["green"] = color.green();
        pixelColor["blue"] = color.blue();
        pixelColor["alpha"] = color.alpha();

        pixelsObject[pointString] = pixelColor;
    }

    frameJsonObject["pixels"] = pixelsObject;
    return frameJsonObject;
}
