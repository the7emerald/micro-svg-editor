#include "mainWindow.h"

#include <iostream>
#include <fstream>

#include <QWidget>
#include <QPushButton>
#include <QMainWindow>
#include <QGridLayout>
#include <QFileDialog>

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
}

// save the xml string to svg file
void MainWindow::saveXMlToSVGFile(std::string xml, std::string filePath)
{
    if (filePath.find(".svg") == std::string::npos || filePath.substr(filePath.size() - 4) != ".svg")
    {
        std::cerr << "Error: Invalid file type. Please select an SVG file." << std::endl;
        return;
    }
    std::ofstream file(filePath);
    if (file.is_open())
    {
        file << xml;
        file.close();
    }
    else
    {
        std::cerr << "Error: Unable to open file for writing." << std::endl;
    }
}

// open a file dialog to select an svg file and open it in the drawing area
void MainWindow::openFile()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "./", tr("SVG (*.svg)"));
    if (filePath.isEmpty() || !filePath.endsWith(".svg", Qt::CaseInsensitive))
        return;
    this->openFilePath = filePath.toStdString();       // update the file path
    this->currentFileState = CurrentFileState::Opened; // update the file state
    drawingArea->updateFilePath(openFilePath);
    toolBar->toggleCanvas(true); // enable the toolbar buttons as a file is now open
}

// close the file
void MainWindow::closeFile()
{
    this->openFilePath = "";
    this->currentFileState = CurrentFileState::None;
    drawingArea->updateFilePath(openFilePath);
    toolBar->toggleCanvas(false); // disable the toolbar buttons as no file is open
}

// save the file
void MainWindow::saveFile()
{
    if (currentFileState == CurrentFileState::None) // no canvas was open - nothing to save
        return;
    if (currentFileState == CurrentFileState::New) // canvas was new and not saved before - open save as dialog
        return saveFileAs();
    saveXMlToSVGFile(drawingArea->getXML(), openFilePath);
}

// save file as -- open a file dailgo to take in input
void MainWindow::saveFileAs()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("Save SVG"), "./hehe.svg", tr("SVG (*.svg)"));
    if (filePath.isEmpty())
        return;
    if (!filePath.endsWith(".svg", Qt::CaseInsensitive))
        filePath += ".svg";
    saveXMlToSVGFile(drawingArea->getXML(), filePath.toStdString());
    this->openFilePath = filePath.toStdString();
    this->currentFileState = CurrentFileState::Opened;
    drawingArea->updateFilePath(openFilePath);
}

//create a new canvas
void MainWindow::newFile()
{
    this->openFilePath = "";
    this->currentFileState = CurrentFileState::New;
    drawingArea->newCanvas();
    toolBar->toggleCanvas(true);
}

void MainWindow::toggleShapeEditTools(bool toggle) { toolBar->toggleShapeEditTools(toggle); }