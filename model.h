#ifndef MODEL_H
#define MODEL_H

#include "frame.h"
#include <QObject>

#include <string>
using std::string;
//#include <vector> //TODO: Changed from std::vector to QVector for frames to support serialization


//using std::vector;

/**
 * @brief The Model class - Contains the logic for the Model. The Model handles the logic for
 * file management and the modification of images, as well as controlling the state of images
 * and frames within a sprite editor project.
 *
 * @authors Akshat Dhiman and Matthew Bigelow
 * @version 03/24/2026
 */
class Model : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Model - Constructor for the Model.
     *
     * @param parent - Pointer provided by Qt.
     */
    explicit Model(QObject *parent = nullptr);


    /**
     * @brief getImageSize - Gets the image size of the sprite.
     */
    int getImageSize();


public slots:
    /**
     * @brief updatePixel - Updates the pixel at the given coordinates with the given color.
     *
     * @param color - The given color.
     * @param point - The given coordinates.
     */
    void updatePixel(QColor color, QPoint point);

    /**
     * @brief addFrame - Adds a Frame to the current collection of Frames.
     */
    void addFrame();

    /**
     * @brief deleteFrame - Deletes the currently selected Frame from the collection of Frames.
     */
    void deleteFrame();

    /**
     * @brief save - Saves the current project to an .ssp file.
     *
     * @param filename - The name of the file to save.
     */
    void save(QString filename);

    /**
     * @brief load - Loads a project from the selected .ssp file.
     *
     * @param fileContent - The content of the file to be parsed.
     */
    void load(const QByteArray &fileContent);

    /**
     * @brief changeFrame - Gets the selected frame from the view.
     *
     * @param currentFrameIndex - The index of the selected Frame.
     */
    void changeFrame(int currentFrameIndex);

    /**
     * @brief clearModelSlot - Clears the Model of all data.
     */
    void clearModelSlot();

    /**
     * @brief setImageSizeSlot - Sets the image size.
     *
     * @param Image Size
     */
    void setImageSizeSlot(int size);

    //Add a slot called getImageSize or imageSizeSlot with an int param

signals:
    /**
     * @brief pixelUpdatedSignal - Sends a signal to notify the View that a pixel has been updated when loading.
     *
     * @param color - The color of the updated pixel.
     * @param point - The coordinates of the updated pixel.
     */
    void pixelUpdatedSignal(QColor color, QPoint point);

    /**
     * @brief updatePixelSignal - Sends a signal to notify the View that a pixel has been updated.
     */
    void updatePixelSignal();


    void imageSizeSignal(int size);

    void endOfLoadSignal();

    void frameIndexSignal(int frameIndex);

private:
    /**
     * @brief frames - The collection of Frames in this project.
     */
    QVector<Frame> frames;

    /**
     * @brief currFrameIndex - The index of the currently selected Frame (Between 1-64, inclusive.).
     */
    int currFrameIndex;

    /**
     * @brief maxFrames - The maximum number of Frames allowed in a project (64).
     */
    const int maxFrames = 64;

    /**
     * @brief isMirrorHorizontal - The boolean flag representing if the horizontal mirror tool is currently selected.
     */
    bool isMirrorHorizontal;

    /**
     * @brief isMirrorVertical - The boolean flag representing if the vertical mirror tool is currently selected.
     */
    bool isMirrorVertical;

    /**
     * @brief imageSize - The size of the sprite image (e.g., 8x8, 128x128).
     */
    int imageSize;

    //Operator overload for JSON serialization
    // friend QDataStream &operator<<(QDataStream &out, const Model &);
    // friend QDataStream &operator>>(QDataStream &in, Model &);
};

#endif // MODEL_H
