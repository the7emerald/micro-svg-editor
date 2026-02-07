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
#include "menuBar.h"
#include "parser.h"
#include "drawingArea.h"

    void MenuBar::openFile()
    {
        PRINT("hehe opening");
        QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "./", tr("SVG (*.svg)"));
        if (filePath.isEmpty())
            return;
        std::cout << "opening: " << filePath.toStdString();
        window->updateFilePath(filePath.toStdString());
    }
    void MenuBar::closeFile()
    {
        PRINT("hehe closing");
        window->updateFilePath("");
    }

    MenuBar::MenuBar(QWidget *parent , DrawingArea *window) : QWidget(parent)
    {
         newButton = new QPushButton("New");
    openButton = new QPushButton("Open");
    saveButton = new QPushButton("Save");
    saveAsButton = new QPushButton("Save As");
    closeButton = new QPushButton("Close");
    cutButton = new QPushButton("Cut");
    copyButton = new QPushButton("Copy");
    pasteButton = new QPushButton("Paste");
    undoButton = new QPushButton("Undo");
    redoButton = new QPushButton("Redo");
        auto *layout = new QHBoxLayout(this);
        layout->addWidget(newButton);
        layout->addWidget(openButton);
        layout->addWidget(saveButton);
        layout->addWidget(saveAsButton);
        layout->addWidget(closeButton);
        layout->addWidget(cutButton);
        layout->addWidget(copyButton);
        layout->addWidget(pasteButton);
        layout->addWidget(undoButton);
        layout->addWidget(redoButton);
        this->window = window;

        layout->addStretch();
        this->setStyleSheet("background-color: #898989; border-bottom: 1px solid black;");

        connect(openButton, &QPushButton::clicked, this, &MenuBar::openFile);
        connect(closeButton, &QPushButton::clicked, this, &MenuBar::closeFile);
    }
