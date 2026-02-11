#include <iostream>
#include <fstream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QGridLayout>
#include <QFileDialog>

#include "mainWindow.h"
#include "drawingArea.h"
#include "toolBar.h"
#include "menuBar.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    central->setStyleSheet("background-color: #2d2d2d;"); // bg color

    auto *mainLayout = new QGridLayout(central);
    drawingArea = new DrawingArea(this);
    toolBar = new ToolBar(nullptr, drawingArea);
    menuBar = new MenuBar(nullptr);

    mainLayout->addWidget(menuBar, 0, 1);
    mainLayout->addWidget(drawingArea, 1, 1, Qt::AlignCenter);
    mainLayout->addWidget(toolBar, 1, 0);

    connect(menuBar->getOpenButton(), &QPushButton::clicked, this, &MainWindow::openFile);
    connect(menuBar->getNewButton(), &QPushButton::clicked, this, &MainWindow::newFile);
    connect(menuBar->getCloseButton(), &QPushButton::clicked, this, &MainWindow::closeFile);
    connect(menuBar->getSaveButton(), &QPushButton::clicked, this, &MainWindow::saveFile);
    connect(menuBar->getSaveAsButton(), &QPushButton::clicked, this, &MainWindow::saveFileAs);
    connect(menuBar->getUndoButton(), &QPushButton::clicked, drawingArea, &DrawingArea::undo);
    connect(menuBar->getRedoButton(), &QPushButton::clicked, drawingArea, &DrawingArea::redo);
    connect(menuBar->getCutButton(), &QPushButton::clicked, drawingArea, &DrawingArea::cutObject);
    connect(menuBar->getCopyButton(), &QPushButton::clicked, drawingArea, &DrawingArea::copyObject);
    connect(menuBar->getPasteButton(), &QPushButton::clicked, drawingArea, &DrawingArea::pasteObject);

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

void MainWindow::updateFileXML(std::string xml, std::string filePath)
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
        std::cout << "File saved successfully to " << filePath << std::endl;
    }
    else
    {
        std::cerr << "Error: Unable to open file for writing." << std::endl;
    }
}

void MainWindow::openFile()
{
    std::cout << "hehe opening" << std::endl;
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "./", tr("SVG (*.svg)"));
    if (filePath.isEmpty() || !filePath.endsWith(".svg", Qt::CaseInsensitive))
        return;
    std::cout << "opening: " << filePath.toStdString() << std::endl;
    this->file = filePath.toStdString();
    drawingArea->updateFilePath(file);
    toolBar->openCanvas();
}

void MainWindow::closeFile()
{
    std::cout << "hehe closing" << std::endl;
    this->file = "";
    drawingArea->updateFilePath(file);
    toolBar->closeCanvas();
}

void MainWindow::saveFile()
{
    if (file == "")
        return;
    if (file == "!new!")
        return saveFileAs();
    std::cout << "hehe saving" << std::endl;
    std::cout << drawingArea->getXML();
    updateFileXML(drawingArea->getXML(), file);
    // drawingArea->updateFilePath(file);
}

void MainWindow::saveFileAs()
{
    std::cout << "hehe saving as" << std::endl;
    QString filePath = QFileDialog::getSaveFileName(this, tr("Save SVG"), "./hehe.svg", tr("SVG (*.svg)"));
    if (filePath.isEmpty())
        return;
    if (!filePath.endsWith(".svg", Qt::CaseInsensitive))
        filePath += ".svg";
    updateFileXML(drawingArea->getXML(), filePath.toStdString());
    this->file = filePath.toStdString();
    drawingArea->updateFilePath(file);
}

void MainWindow::newFile()
{
    std::cout << "hehe new file" << std::endl;
    this->file = "!new!";
    drawingArea->newCanvas();
    toolBar->openCanvas();
}

void MainWindow::showShapeEditTools() {
    toolBar->showShapeEditTools();
}
void MainWindow::hideShapeEditTools() {
    toolBar->hideShapeEditTools();
}
