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
    QVector<Frame> frames = {frame};

    currFrameIndex = 0;

    isMirrorHorizontal = false;
    isMirrorVertical = false;

    //TODO: We need a signal from the file picker dialogue to the model to communicate the size
    //      of the image.
    //int imageSize;
}

void Model::updatePixel(QColor color, QPoint point)
{
    frames[currFrameIndex].setPixel(color, point);
}

void Model::addFrame()
{
    //TODO: Here, we are assuming that the behavior of adding a new frame also selects
    //      the newly added frame as the current frame. May be incorrect.
    Frame newFrame;
    frames.push_back(newFrame);
    currFrameIndex = frames.size() - 1;
    changeFrame(currFrameIndex);
}

void Model::deleteFrame()
{
    frames.erase(frames.begin() + currFrameIndex);
    if(currFrameIndex != 0){
        currFrameIndex--;
    }
    changeFrame(currFrameIndex);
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
    modelJsonObject["imageSize"] = imageSize;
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
    qDebug() << "In load: " << fileContent;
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
