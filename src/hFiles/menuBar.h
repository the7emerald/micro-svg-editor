#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include <QPushButton>

class MenuBar : public QWidget
{
protected:
    QPushButton *newButton = new QPushButton("New");
    QPushButton *openButton = new QPushButton("Open");
    QPushButton *saveButton = new QPushButton("Save");
    QPushButton *saveAsButton = new QPushButton("Save As");
    QPushButton *closeButton = new QPushButton("Close");
    QPushButton *cutButton = new QPushButton("Cut");
    QPushButton *copyButton = new QPushButton("Copy");
    QPushButton *pasteButton = new QPushButton("Paste");
    QPushButton *undoButton = new QPushButton("Undo");
    QPushButton *redoButton = new QPushButton("Redo");

public:
    QPushButton *getOpenButton() const;
    QPushButton *getCloseButton() const;
    QPushButton *getSaveButton() const;
    QPushButton *getSaveAsButton() const;
    QPushButton *getNewButton() const;
    QPushButton *getUndoButton() const;
    QPushButton *getRedoButton() const;
    QPushButton *getCutButton() const;
    QPushButton *getCopyButton() const;
    QPushButton *getPasteButton() const;


public:
    MenuBar(QWidget *parent = nullptr);
};

#endif