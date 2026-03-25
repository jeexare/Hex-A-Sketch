#include "frame.h"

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
