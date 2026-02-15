#include "mainWindow.h"

#include <QWidget>
#include <QMainWindow>
#include <QGridLayout>

#include "drawingArea.h"
#include "toolBar.h"
#include "menuBar.h"

// construct the whole window that the user sees
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    QWidget *central = new QWidget(this); // declare a central widget to hold the menu, toolbar and drawing area
    setCentralWidget(central);
    central->setStyleSheet("background-color: #2d2d2d;"); // bg color
    auto *mainLayout = new QGridLayout(central);          // use grid layout for ease of UI design
    drawingArea = new DrawingArea(this);                  // no need of unique ptrs as Qt parent-child system will handle
    toolBar = new ToolBar(this, drawingArea);
    menuBar = new MenuBar(this);
    mainLayout->addWidget(menuBar, 0, 1);
    mainLayout->addWidget(drawingArea, 1, 1, Qt::AlignCenter);
    mainLayout->addWidget(toolBar, 1, 0);
    // connect the menubar signals to functions
    connect(menuBar, &MenuBar::clickedOpenButton, this, &MainWindow::openFile);
    connect(menuBar, &MenuBar::clickedNewButton, this, &MainWindow::newFile);
    connect(menuBar, &MenuBar::clickedCloseButton, this, &MainWindow::closeFile);
    connect(menuBar, &MenuBar::clickedSaveButton, this, &MainWindow::saveFile);
    connect(menuBar, &MenuBar::clickedSaveAsButton, this, &MainWindow::saveFileAs);
    connect(menuBar, &MenuBar::clickedUndoButton, drawingArea, &DrawingArea::undo);
    connect(menuBar, &MenuBar::clickedRedoButton, drawingArea, &DrawingArea::redo);
    connect(menuBar, &MenuBar::clickedCutButton, drawingArea, &DrawingArea::cutObject);
    connect(menuBar, &MenuBar::clickedCopyButton, drawingArea, &DrawingArea::copyObject);
    connect(menuBar, &MenuBar::clickedPasteButton, drawingArea, &DrawingArea::pasteObject);
    // connect the shortcuts
    connect(saveShortcut, &QShortcut::activated, this, &MainWindow::saveFile);
    connect(closeShortcut, &QShortcut::activated, this, &MainWindow::closeFile);
    connect(saveAsShortcut, &QShortcut::activated, this, &MainWindow::saveFileAs);
    connect(openShortcut, &QShortcut::activated, this, &MainWindow::openFile);
    connect(newShortcut, &QShortcut::activated, this, &MainWindow::newFile);
    connect(deselectShortcut, &QShortcut::activated, drawingArea, &DrawingArea::deselect);
    connect(undoShortcut, &QShortcut::activated, drawingArea, &DrawingArea::undo);
    connect(redoShortcut, &QShortcut::activated, drawingArea, &DrawingArea::redo);
    connect(cutShortcut, &QShortcut::activated, drawingArea, &DrawingArea::cutObject);
    connect(copyShortcut, &QShortcut::activated, drawingArea, &DrawingArea::copyObject);
    connect(pasteShortcut, &QShortcut::activated, drawingArea, &DrawingArea::pasteObject);
    //connect drawing canvas events
    connect(drawingArea, &DrawingArea::shapeSelected, toolBar, &ToolBar::toggleShapeEditTools);
    connect(drawingArea, &DrawingArea::textSelected, toolBar, &ToolBar::toggleTextEditTools);
    connect(drawingArea, &DrawingArea::rectSelected, toolBar, &ToolBar::toggleRectEditTools);
}