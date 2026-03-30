#include "model.h"
#include "frame.h"

#include<QJsonDocument>
#include<QJsonObject>
#include<QJsonArray>
#include<QFile>
#include <QDebug>

Model::Model(QObject *parent)
    : QObject{parent}
{
    Frame frame;
    frames = {frame};

    currFrameIndex = 0;

    isMirrorHorizontal = false;
    isMirrorVertical = false;

    //TODO: We need a signal from the file picker dialogue to the model to communicate the size
    //      of the image.
    int imageSize = 32;

    //The default project will be given by the new dialogue which is the first window served to the user
    //So this will come from the getImageSize slot at project initialization

    //We also need a slot which receieves resetModelSignal with int imageSize param.
    //Which will correspond to new image size.
    //should reset the state of the model. For wiping the canvas

    //We also need to create a slot to recieve selected frame, we might have this ...
}

void Model::updatePixel(QColor color, QPoint point) //Make all of these slots!
{
    if(frames[currFrameIndex].getPixel(point) == color)
        return;

    frames[currFrameIndex].setPixel(color, point);
    emit updatePixelSignal();
}

void Model::addFrame()
{
    //TODO: Here, we are assuming that the behavior of adding a new frame also selects
    //      the newly added frame as the current frame. May be incorrect.
    Frame newFrame;
    frames.push_back(newFrame);
}

void Model::deleteFrame()
{
    frames.erase(frames.begin() + currFrameIndex);
    if(currFrameIndex != 0){
        currFrameIndex--;
    }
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
    //TODO: Replace with user chosen path from param
    QFile saveFile(filename);

    if(!saveFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)){
        //TODO: Determine how we want to handle errors, should live in style sheet for assignment 8 submission
        return;
    }

    QJsonObject modelJsonObject;
    modelJsonObject["size"] = imageSize;
    //Serialize frame data
    QJsonArray framesJsonArray;
    for(const Frame &frame : std::as_const(frames)){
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

    if(doc.isObject())
    {
        frames.clear();
        Frame frame;
        frames = {frame};

        currFrameIndex = 0;

        isMirrorHorizontal = false;
        isMirrorVertical = false;

     QJsonObject obj = doc.object();

        if(obj.contains("size")){
                int currImageSize = obj["size"].toInt();
                imageSize = currImageSize;
                emit imageSizeSignal(imageSize);
            }

        if(obj.contains("frames"))
        {
             QJsonArray framesArray = obj["frames"].toArray();
            for(const QJsonValue &frame : framesArray)
             {
                emit frameIndexSignal(currFrameIndex);
                Frame currentFrame;
                QJsonObject frameObj = frame.toObject();
                //QJsonArray pixelsArray = frameObj["pixels"].toArray();
                QJsonObject pixelsObject = frameObj["pixels"].toObject();
                for(auto it = pixelsObject.begin(); it != pixelsObject.end(); ++it){
                    QString pointString = it.key();
                    QStringList coordList = pointString.split(',');


                    //int x = pixel["x"].toInt();
                    int x = coordList[0].toInt();
                    //int y = pixel["y"].toInt();
                    int y = coordList[1].toInt();
                    QPoint currentPoint(x, y);

                    QJsonObject colorObject = it.value().toObject();
                    //pixelsObject[pointString] = pixelColor;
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
        //Set currFrameIndex to final frame after loading
        currFrameIndex--;
        emit endOfLoadSignal();
    }
}

void Model::changeFrame(int currentFrameIndex)
{
    currFrameIndex = currentFrameIndex;
}


// QDataStream &operator<<(QDataStream &out, const Model &item){
//     out << item.frames;
//     out << item.imageSize;
//     return out;
// }


// QDataStream &operator>>(QDataStream &in, Model &item){
//     in >> item.frames;
//     in >> item.imageSize;
//     return in;
// }
