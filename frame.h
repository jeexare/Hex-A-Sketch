// * Checked by Adlyn Holmes
#ifndef FRAME_H
#define FRAME_H

#include <QPoint>
#include <QColor>
#include <QJsonObject>

/**
 * @brief The Frame class - Represents a single frame within a sprite editor
 * project. This includes logic for modifying the state of a Frame.
 *
 * @authors Adlyn Holmes, Akshat Dhiman, Gabriela Rubio,
 * Joshua Buckner, Matthew Bigelow, and Zachary Mattson.
 * @version 03/30/2026
 */
class Frame
{
public:
    /**
     * @brief Frame - Constructs a new, empty, square frame.
     */
    Frame();

    /**
     * @brief getPixel - Returns the color value (QColor)
     * of the given point in this Frame.
     *
     * @param point - The given point.
     * @return The color at the given point.
     */
    QColor getPixel(QPoint point);

    /**
     * @brief setPixel - Sets the pixel at the given point to the given color.
     *
     * @param point - The given coordinate to set the color to.
     * @param point - The given color to set the point to.
     */
    void setPixel(QColor color, QPoint point);

    /**
     * @brief removePixel - Erases the pixel at the given coordinates, replacing the
     * color at the given pixel with fully transparent image data (draws with transparency).
     *
     * @param point - The given point to set to transparent/remove.
     */
    void removePixel(QPoint point);

    /**
     * @brief serialize - Serializes the current frame.
     *
     * @return A serialized QJsonObject representing the current frame (JSON formatting).
     */
    QJsonObject serialize() const;

private:
    /**
     * @brief canvas - The collection of pixels with their
     * corresponding color valuesin this Frame.
     */
    QHash<QPoint, QColor> canvas;
};

#endif // FRAME_H
