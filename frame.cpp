#include "frame.h"

#include<QJsonArray>

Frame::Frame() {
    QHash<QPoint, QColor> canvas;
}

QColor Frame::getPixel(QPoint point){
    if(canvas.contains(point)){
        return canvas[point];
    }
    return QColor(0, 0, 0, 0);
}

void Frame::setPixel(QColor color, QPoint point){
    canvas.insert(point, color);
}

void Frame::removePixel(QPoint point){
    canvas.remove(point);
}

QJsonObject Frame::serialize() const{
    QJsonObject frameJsonObject;
    QJsonObject pixelsObject;
    //QJsonArray pixelArray;

    for(auto currentPixel = canvas.begin(); currentPixel != canvas.end(); currentPixel++){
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
