#include "mainwindow.h"
#include "model.h"
#include <QApplication>
// #include "newspritedialog.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Model model;
    MainWindow w(&model);
    // newSpriteDialog popup();
    w.show();
    // popup.show();
    return a.exec();
}
