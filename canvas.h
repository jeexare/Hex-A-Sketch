// * Checked by Akshat Dhiman.
#ifndef CANVAS_H
#define CANVAS_H

#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>
/**
 * @brief The Canvas Class - Represents the canvas to draw on.
 *
 * @authors Adlyn Holmes, Akshat Dhiman, Gabriela Rubio,
 * Joshua Buckner, Matthew Bigelow, and Zach Mattson.
 *
 * @version 03/30/2026
 */
class Canvas : public QWidget
{
    Q_OBJECT
public:
    /**
     * @brief Canvas - Default constructor.
     *
     * @param parent - The given parent widget of the Canvas.
     */
    Canvas(QWidget *parent = nullptr);

    /**
     * @brief Canvas - Constructs a canvas with a given canvas size and image size.
     *
     * @param parent - The given parent widget of the Canvas.
     * @param imageSize - The given image size. 
     * @param canvasSize - The given canvas size. 
     */
    Canvas(QWidget *parent, int imageSize);

    /**
     * @brief getImage - Returns the image. 
     *
     * @return The image of the canvas.
     */
    QImage getImage() const { return image; }

    /**
     * @brief getMirroredVertical - Getter for isMirroredVertical.
     *
     * @return Returns the value of isMirroredHorizontal.
     */
    bool getMirroredVertical() const { return isMirroredVertical; }

    /**
     * @brief getMirroredHorizontal - Getter for isMirroredHorizontal.
     *
     * @return Returns the value of isMirroredHorizontal.
     */
    bool getMirroredHorizontal() const { return isMirroredHorizontal; }

    /**
     * @brief setPenColor - Sets the color of the pen to the given color.
     *
     * @param newColor - The given color.
     */
    void setPenColor(QColor newColor);

    /**
     * @brief setPixel - Sets the pixel to the given color at the given pixel.
     *
     * @param color - The given color.
     * @param pixel - The given pixel.
     */
    void setPixel(QColor color, QPoint pixel);

    /**
     * @brief setImage - Sets the image of the canvas to the given image. 
     *
     * @param image - The given image. 
     */
    void setImage(QImage image);

    /**
     * @brief setOnionImage - Sets the onion skin image to the given image.
     *
     * @param onionImage - The given image.
     */
    void setOnionImage(QImage onionImage);

    /**
     * @brief clearImage - Clears all the contents of the canvas and the image. 
     */
    void clearImage();

    /**
     * @brief mirrorHorizontal - Enables horizontal mirroring.
     *
     * @param isMirroredHorizontal - True if horizontal mirroring should be enabled; false otherwise. 
     */
    void mirrorHorizontal(bool isMirroredHorizontal);

    /**
     * @brief mirrorVertical - Enables vertical mirroring.
     *
     * @param isMirroredVertical - True if vertical mirroring should be enabled; false otherwise. 
     */
    void mirrorVertical(bool isMirroredVertical);

    /**
     * @brief onionSkin - Enables onion skin.
     *
     * @param isOnionSkin - True is onion skin should be enabled; false otherwise.
     */
    void onionSkin(bool isOnionSkin);

    /**
     * @brief setOnionOpacity - Sets the opacity of the onion skin.
     *
     * @param value - The given opacity of the onion skin. 
     */
    void setOnionOpacity(int value);

private:
    /**
     * @brief imageSize - The size of the image in pixels. 
     */
    int imageSize;

    /**
     * @brief canvasSize - The size of the canvas. 
     */
    int const canvasSize = 512;

    /**
     * @brief scaleFactor - The ratio of the canvas size and the image size. 
     */
    double scaleFactor;

    /**
     * @brief isDrawing - True if the canvas is currently being drawn to; false otherwise. 
     */
    bool isDrawing;

    /**
     * @brief penColor - The current color of the pen. 
     */
    QColor penColor;

    /**
     * @brief image - The underlying image that stores the pixel data. 
     */
    QImage image;

    /**
     * @brief onionImage - The image to display under the current image as the onion skin.
     */
    QImage onionImage;

    /**
     * @brief onionOpacity - The opacity of the onion skin.
     */
    int onionOpacity;

    /**
     * @brief backgroundImage - The background image.
     */
    QImage backgroundImage;

    /**
     * @brief lastPixel - The last drawn pixel.
     */
    QPoint lastPixel;

    /**
     * @brief isMirroredHorizontal - True if horizontal mirroring is currently enabled; false otherwise.  
     */
    bool isMirroredHorizontal;

    /**
     * @brief isMirroredVertical - True if vertical mirroring is currently enabled; false otherwise. 
     */
    bool isMirroredVertical;

    /**
     * @brief isOnionSkin - True if onion skin is currently enabled; false otherwise.
     */
    bool isOnionSkin;

    /**
     * @brief drawPixel - Draws the given pixel to the image.
     *
     * @param currentPixel - The given pixel.
     */
    void drawPixel(const QPoint &currentPixel);

    /**
     * @brief fillPixel - Fills the given pixel to image.
     *
     * @param pixel - The given pixel.
     */
    void fillPixel(QPoint pixel);

protected:
    /**
     * @brief mousePressEvent - Handles mouse press events.
     *
     * @param event - The mouse event containing information about the press.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief mousePressEvent - Handles mouse move events.
     *
     * @param event - The mouse event containing information about the movement.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

    /**
     * @brief mousePressEvent - Handles mouse release events.
     *
     * @param event - The mouse event containing information about the release.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

    /**
     * @brief paintEvent - Handles repaint requests when update() is called and draws the image to the canvas.
     *
     * @param event - The paint event containing region information.
     */
    void paintEvent(QPaintEvent *event) override;

signals:

    /**
     * @brief updatePixelSignal - Signifies that a pixel has been updated. 
     *
     * @param color - The color of the pixel.
     * @param point - The coordinates of the pixel.
     */
    void updatePixelSignal(QColor color, QPoint point);
};

#endif // CANVAS_H
