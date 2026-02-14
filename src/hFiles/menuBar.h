#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include <QPushButton>

class MenuBar : public QWidget
{
    Q_OBJECT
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

signals:
    void clickedOpenButton();
    void clickedCloseButton();
    void clickedSaveButton();
    void clickedSaveAsButton();
    void clickedNewButton();
    void clickedUndoButton();
    void clickedRedoButton();
    void clickedCutButton();
    void clickedCopyButton();
    void clickedPasteButton();

public:
    MenuBar(QWidget *parent = nullptr);
    ~MenuBar() = default;
};

#endif