#include <QApplication>
#include <QMainWindow>
#include "mainWindow.h"
#include "parser.h"

typedef long double ld;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv); // create a qt application which will hold everything -- kind of the main window

    MainWindow w(nullptr); //instatntiate the main window
    w.showMaximized();

    return app.exec();
}