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

    MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
    {
        QWidget *central = new QWidget(this);
        setCentralWidget(central);
        central->setStyleSheet("background-color: #2d2d2d;"); // bg color

        auto *mainLayout = new QGridLayout(central);
        auto *toolBar = new ToolBar();
        auto *canvas = new DrawingArea(file);
        auto *menuBar = new MenuBar(nullptr, canvas);

        mainLayout->addWidget(menuBar, 0, 1);
        mainLayout->addWidget(canvas, 1, 1, Qt::AlignCenter);
        mainLayout->addWidget(toolBar, 1, 0);
    }
