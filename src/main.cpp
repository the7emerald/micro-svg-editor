#include <iostream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include "parser.h"
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QGridLayout>
#include <QFileDialog>
#include "mainWindow.h"
#include "parser.h"

typedef long double ld;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv); // create a qt application which will hold everything -- kind of the main window

    MainWindow w(nullptr);
    w.showMaximized();

    return app.exec();
    return 0;
}