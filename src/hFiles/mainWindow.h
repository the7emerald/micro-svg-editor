#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QMainWindow>

class DrawingArea;
class MenuBar;
class ToolBar;

class MainWindow : public QMainWindow
{
protected:
    std::string file;
    DrawingArea *drawingArea;
    MenuBar *menuBar;
    ToolBar *toolBar;

public:
    MainWindow(QWidget *parent);

private:
    void updateFileXML(std::string xml, std::string filePath);

private slots:
    void openFile();
    void closeFile();
    void saveFile();
    void saveFileAs();
};

#endif