#include "mainWindow.h"

#include <iostream>
#include <fstream>

#include <QFileDialog>

#include "drawingArea.h"
#include "toolBar.h"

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