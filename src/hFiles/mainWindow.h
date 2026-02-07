#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QWidget>
#include "parser.h"
#include <QMainWindow>

class DrawingArea;
class MenuBar;
class ToolBar;

class MainWindow : public QMainWindow
{
protected:
    std::string file;
    DrawingArea *canvas;
    MenuBar *menuBar;
    ToolBar *toolBar;

public:
    MainWindow(QWidget *parent);

private slots:
    void openFile();
    void closeFile();
};


#endif