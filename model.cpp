// * Checked by Gabriela Rubio

#include "model.h"
#include "frame.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>

/**
 * @authors Adlyn Holmes, Akshat Dhiman, Gabriela Rubio, Joshua Buckner, Matthew Bigelow, and Zach Mattson.
 * @version 03/30/2026
 */

Model::Model(QObject *parent)
    : QObject{parent}
{
    Frame frame;
    frames = {frame};

    currFrameIndex = 0;

    isMirrorHorizontal = false;
    isMirrorVertical = false;
}

void Model::updatePixel(QColor color, QPoint point)
{
    if (frames[currFrameIndex].getPixel(point) == color)
        return;

    if (color.alpha() == 0 &&
        color.green() == 0 &&
        color.blue() == 0 &&
        color.red() == 0)
        frames[currFrameIndex].removePixel(point);
    else
        frames[currFrameIndex].setPixel(color, point);

    emit updatePixelSignal();
}

void Model::addFrame()
{
    Frame newFrame;
    frames.push_back(newFrame);
}

void Model::deleteFrame()
{
    frames.erase(frames.begin() + currFrameIndex);
    if (currFrameIndex != 0)
        currFrameIndex--;
}

void Model::clearModelSlot()
{
    frames.clear();
    Frame frame;
    frames = {frame};

    currFrameIndex = 0;

    isMirrorHorizontal = false;
    isMirrorVertical = false;
}

void Model::setImageSizeSlot(int size)
{
    imageSize = size;
}

void Model::save(QString filename)
{
    QFile saveFile(filename);

    if (!saveFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
        return;

    QJsonObject modelJsonObject;
    modelJsonObject["size"] = imageSize;

    // Serialize frame data.
    QJsonArray framesJsonArray;
    for (const Frame &frame : std::as_const(frames))
    {
        QJsonObject frameJsonObject = frame.serialize();
        framesJsonArray.append(frameJsonObject);
    }
    modelJsonObject["frames"] = framesJsonArray;

    QJsonDocument jsonDoc(modelJsonObject);
    saveFile.write(jsonDoc.toJson());
    saveFile.close();
}

void Model::load(const QByteArray &fileContent)
{
    QJsonDocument doc = QJsonDocument::fromJson(fileContent);

    if (doc.isObject())
    {
        frames.clear();
        Frame frame;
        frames = {frame};

        currFrameIndex = 0;

        isMirrorHorizontal = false;
        isMirrorVertical = false;

        QJsonObject obj = doc.object();

        if (obj.contains("size"))
        {
                int currImageSize = obj["size"].toInt();
                imageSize = currImageSize;
                emit imageSizeSignal(imageSize);
        }

        if (obj.contains("frames"))
        {
             QJsonArray framesArray = obj["frames"].toArray();
            for (const QJsonValue &frame : std::as_const(framesArray))
             {
                emit frameIndexSignal(currFrameIndex);
                Frame currentFrame;
                QJsonObject frameObj = frame.toObject();
                QJsonObject pixelsObject = frameObj["pixels"].toObject();
                for (auto it = pixelsObject.begin(); it != pixelsObject.end(); ++it){
                    QString pointString = it.key();
                    QStringList coordList = pointString.split(',');

                    int x = coordList[0].toInt();
                    int y = coordList[1].toInt();
                    QPoint currentPoint(x, y);

                    QJsonObject colorObject = it.value().toObject();
                    int r = colorObject["red"].toInt();
                    int g = colorObject["green"].toInt();
                    int b = colorObject["blue"].toInt();
                    int a = colorObject["alpha"].toInt();
                    QColor currentColor(r, g, b, a);

                    currentFrame.setPixel(currentColor, currentPoint);
                    emit pixelUpdatedSignal(currentColor, currentPoint);
                }
                frames.push_back(currentFrame);
                currFrameIndex++;
            }
        }
        frames.remove(0);

        // Set currFrameIndex to final frame after loading.
        currFrameIndex--;
        emit endOfLoadSignal();
    }
}

void Model::changeFrame(int currentFrameIndex)
{
    currFrameIndex = currentFrameIndex;
}
