#include <iostream>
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
    toolBar = new ToolBar();
    drawingArea = new DrawingArea(file);
    menuBar = new MenuBar(nullptr);

    mainLayout->addWidget(menuBar, 0, 1);
    mainLayout->addWidget(drawingArea, 1, 1, Qt::AlignCenter);
    mainLayout->addWidget(toolBar, 1, 0);

    connect(menuBar->getOpenButton(), &QPushButton::clicked, this, &MainWindow::openFile);
    connect(menuBar->getCloseButton(), &QPushButton::clicked, this, &MainWindow::closeFile);
    connect(menuBar->getSaveButton(), &QPushButton::clicked, this, &MainWindow::saveFile);
}

void MainWindow::openFile()
{
    std::cout << "hehe opening" << std::endl;
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "./", tr("SVG (*.svg)"));
    if (filePath.isEmpty())
        return;
    std::cout << "opening: " << filePath.toStdString() << std::endl;
    this->file = filePath.toStdString();
    drawingArea->updateFilePath(file);
}

void MainWindow::closeFile()
{
    std::cout << "hehe closing" << std::endl;
    this->file = "";
    drawingArea->updateFilePath(file);
}

void MainWindow::saveFile()
{
    std::cout << "hehe saving" << std::endl;
    std::cout<<drawingArea->getXML();
}