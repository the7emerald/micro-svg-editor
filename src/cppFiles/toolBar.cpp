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
#include <QDoubleSpinBox>

#include "toolBar.h"
#include "drawingArea.h"

ToolBar::ToolBar(QWidget *parent, DrawingArea *drawingArea) : QWidget(parent)
{
    this->drawingArea = drawingArea;
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(circleButton);
    layout->addWidget(rectButton);
    layout->addWidget(lineButton);
    
    layout->addWidget(fillButton);
    layout->addWidget(strokeButton);
    strokeWidthInput->setRange(0.0, 1000.0);
    strokeWidthInput->setValue(1.0);
    strokeWidthInput->setSingleStep(0.5);
    strokeWidthInput->setSuffix(" px");
    layout->addWidget(strokeWidthInput);

    layout->addStretch();
    closeCanvas();
    this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");

    connect(fillButton, &QPushButton::clicked, this, &ToolBar::fillBtnClicked);
    connect(strokeButton, &QPushButton::clicked, this, &ToolBar::strokeBtnClicked);
    connect(circleButton, &QPushButton::clicked, this, &ToolBar::circleBtnClicked);
    connect(rectButton, &QPushButton::clicked, this, &ToolBar::rectBtnClicked);
    connect(lineButton, &QPushButton::clicked, this, &ToolBar::lineBtnClicked);

    connect(strokeWidthInput, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ToolBar::strokeWidthUpdated);
}

void ToolBar::closeCanvas()
{
    circleButton->setEnabled(false);
    rectButton->setEnabled(false);
    lineButton->setEnabled(false);
    hideShapeEditTools();
}

void ToolBar::openCanvas()
{
    circleButton->setEnabled(true);
    rectButton->setEnabled(true);
    lineButton->setEnabled(true);
    hideShapeEditTools();
}

void ToolBar::showShapeEditTools(double currStrokeWidth) {
fillButton->setEnabled(true);
strokeButton->setEnabled(true);
strokeWidthInput->setValue(currStrokeWidth);
strokeWidthInput->setEnabled(true);
}

void ToolBar::hideShapeEditTools(){
fillButton->setEnabled(false);
strokeButton->setEnabled(false);
strokeWidthInput->setEnabled(false);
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

void ToolBar::strokeWidthUpdated(double newWidth)
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    drawingArea->updateStrokeWidth(newWidth);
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

void ToolBar::lineBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createLine();
}