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
#include "parser.h"
#include "mainWindow.h"
#include "drawingArea.h"
#include "toolBar.h"
#include "menuBar.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    central->setStyleSheet("background-color: #2d2d2d;"); // bg color

    auto *mainLayout = new QGridLayout(central);
    toolBar = new ToolBar();
    canvas = new DrawingArea(file);
    menuBar = new MenuBar(nullptr);

    mainLayout->addWidget(menuBar, 0, 1);
    mainLayout->addWidget(canvas, 1, 1, Qt::AlignCenter);
    mainLayout->addWidget(toolBar, 1, 0);

    connect(menuBar->getOpenButton(), &QPushButton::clicked, this, &MainWindow::openFile);
    connect(menuBar->getCloseButton(), &QPushButton::clicked, this, &MainWindow::closeFile);
}

void MainWindow::openFile()
{
    PRINT("hehe opening");
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "./", tr("SVG (*.svg)"));
    if (filePath.isEmpty())
        return;
    std::cout << "opening: " << filePath.toStdString();
    this->file = filePath.toStdString();
    canvas->updateFilePath(file);
}

void MainWindow::closeFile()
{
    PRINT("hehe closing");
    this->file = "";
    canvas->updateFilePath(file);
}
