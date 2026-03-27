// #include "frame.h"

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
    QJsonArray pixelArray;

    for(auto currentPixel = canvas.begin(); currentPixel != canvas.end(); currentPixel++){
        QJsonObject pixel;
        pixel["x"] = currentPixel.key().x();
        pixel["y"] = currentPixel.key().y();
        pixel["r"] = currentPixel.value().red();
        pixel["g"] = currentPixel.value().green();
        pixel["b"] = currentPixel.value().blue();
        pixel["a"] = currentPixel.value().alpha();
        pixelArray.append(pixel);
    }

    frameJsonObject["pixels"] = pixelArray;
    return frameJsonObject;
}
