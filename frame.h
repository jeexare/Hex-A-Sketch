#ifndef FRAME_H
#define FRAME_H

#include <QHash>
#include <QPoint>
#include <QColor>
#include <QDataStream>
#include <QJsonObject>

/**
 * @brief The Frame class - Represents a single frame within a sprite editor
 * project. This includes logic for modifying the state of a Frame.
 *
 * @authors Akshat Dhiman and Matthew Bigelow
 * @version 03/24/2026
 */
class Frame
{
public:
    /**
     * @brief Frame - Constructs a new, empty, square frame with the given size.
     *
     * @param size - The given size.
     */
    Frame();

    /**
     * @brief getPixel - Returns the color value of the given point in this Frame.
     *
     * @param point - The given point.
     * @return the color at the given point.
     */
    QColor getPixel(QPoint point);

    /**
     * @brief setPixel - Sets the pixel at the given coordinates to the given color.
     *
     * @param point - The given coordinates.
     * @param point - The given color.
     */
    void setPixel(QColor color, QPoint point);

    /**
     * @brief removePixel - Erases the pixel at the given coordinates, replacing the
     * color at the given pixel with fully transparent image data.
     *
     * @param point - the given coordiantes.
     */
    void removePixel(QPoint point);

    //TODO: Talk about this approach, breaks from UML / Assignment 7 submission
    //Can also rename this :D
    QJsonObject serialize() const;

private:
    /**
     * @brief canvas - The collection of pixels in this Frame.
     */
    QHash<QPoint, QColor> canvas;

    //Operator overload for JSON serialization
    friend QDataStream &operator<<(QDataStream &out, const Frame &frame);
    friend QDataStream &operator>>(QDataStream &in, Frame &frame);
};

QDataStream &operator<<(QDataStream &out, const Frame &frame);
QDataStream &operator>>(QDataStream &in, Frame &frame);

#endif // FRAME_H
