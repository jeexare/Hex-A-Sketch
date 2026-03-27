#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QColor color;

private slots:
    void on_selectColor_clicked();

    void on_eraserButton_clicked();

    void on_penButton_clicked();

    void on_verticalMirrorButton_clicked();

    void on_horizontalMirrorButton_clicked();

private:
    Ui::MainWindow *ui;
    int canvasSize;
    QImage temp;
};
#endif // MAINWINDOW_H
