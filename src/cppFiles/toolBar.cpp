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
#include <QColorDialog>

#include "toolBar.h"
#include "drawingArea.h"

ToolBar::ToolBar(QWidget *parent, DrawingArea *drawingArea) : QWidget(parent)
{
    this->drawingArea = drawingArea;
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(fillButton);
    layout->addWidget(strokeButton);
    layout->addWidget(circleButton);
    layout->addWidget(rectButton);
    layout->addStretch();
    this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");

    connect(fillButton, &QPushButton::clicked, this, &ToolBar::fillBtnClicked);
    connect(strokeButton, &QPushButton::clicked, this, &ToolBar::strokeBtnClicked);
    connect(circleButton, &QPushButton::clicked, this, &ToolBar::circleBtnClicked);
    connect(rectButton, &QPushButton::clicked, this, &ToolBar::rectBtnClicked);
}

void ToolBar::fillBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedFill().c_str()), this, "Select Fill Color");
    if (color.isValid())
        drawingArea->updateFill(color.name().toStdString());
}

void ToolBar::strokeBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedStroke().c_str()), this, "Select Stroke Color");
    if (color.isValid())
        drawingArea->updateStroke(color.name().toStdString());
}

void ToolBar::circleBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createCircle();
}

void ToolBar::rectBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createRect();
}