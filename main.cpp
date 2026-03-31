// * Checked by Matthew Bigelow
#include "mainwindow.h"
#include "model.h"
#include <QApplication>

/**
 * @authors Adlyn Holmes and Gabriela Rubio.
 * @version 03/25/2026
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Model model;
    MainWindow w(&model);
    w.show();
    return a.exec();
}
