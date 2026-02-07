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
#include "toolBar.h"

    ToolBar::ToolBar(QWidget *parent) : QWidget(parent)
    {
        auto *layout = new QVBoxLayout(this);
        layout->addWidget(new QPushButton("Rectangle"));
        layout->addWidget(new QPushButton("Circle"));
        layout->addStretch();
        this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");
    }
