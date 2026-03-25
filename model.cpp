#include "model.h"
#include "frame.h"

Model::Model(QObject *parent)
    : QObject{parent}
{
    Frame frame;
    vector<Frame> frames = {frame};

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

void Model::save()
{

}

void Model::load()
{

}
