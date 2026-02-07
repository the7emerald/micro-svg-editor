#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QWidget>
#include "parser.h"
#include <QMainWindow>

typedef long double ld;

class MainWindow : public QMainWindow
{
protected:
    std::string file;

public:
    MainWindow(QWidget *parent);
    void updateFilePath(std::string file);
};


#endif