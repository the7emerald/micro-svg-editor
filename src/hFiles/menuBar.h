#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include "parser.h"
#include <QPushButton>

class DrawingArea;

class MenuBar : public QWidget
{
protected:
    QPushButton *newButton ;
    QPushButton *openButton ;
    QPushButton *saveButton ;
    QPushButton *saveAsButton;
    QPushButton *closeButton;
    QPushButton *cutButton ;
    QPushButton *copyButton ;
    QPushButton *pasteButton;
    QPushButton *undoButton;
    QPushButton *redoButton ;
    DrawingArea *window;

private slots:
    void openFile();
    void closeFile();

public:
    MenuBar(QWidget *parent = nullptr, DrawingArea *window = nullptr);
};


#endif