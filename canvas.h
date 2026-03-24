#ifndef CANVAS_H
#define CANVAS_H

#include <QWidget>

class Canvas : public QWidget
{
    Q_OBJECT
public:
    Canvas(QWidget *parent = nullptr);
    void setPenColor(const QColor &newColor);
    bool isModified() const { return modified; }
    QColor getPenColor() const { return penColor; }
    QImage getImage() const { return image; }
    void clearImage();

private:
    int imageSize;
    const int canvasSize;
    int scaleFactor;
    bool isDrawing;
    bool modified;
    QColor penColor;
    QImage image;
    QPoint point;

    void drawLineTo(const QPoint &endPoint);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

public slots:
    void changeCanvasFrame(QImage image);

signals:
    void updatePixelSignal(QColor color, QPoint point);
};

#endif // CANVAS_H
