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
#include <QInputDialog>

#include "toolBar.h"
#include "drawingArea.h"

ToolBar::ToolBar(QWidget *parent, DrawingArea *drawingArea) : QWidget(parent)
{
    this->drawingArea = drawingArea;
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(circleButton);
    layout->addWidget(rectButton);
    layout->addWidget(roundedRectButton);
    layout->addWidget(lineButton);
    layout->addWidget(textButton);
    layout->addWidget(polylineButton);
    layout->addWidget(polygonButton);
    layout->addWidget(fillButton);
    layout->addWidget(fillNoneButton);
    layout->addWidget(strokeButton);
    layout->addWidget(strokeNoneButton);
    layout->addWidget(strokeWidthButton);
    layout->addWidget(fontSizeButton);
    layout->addWidget(editTextButton);
    layout->addWidget(rxButton);
    layout->addWidget(ryButton);

    layout->addStretch();
    closeCanvas();
    this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");

    connect(fillButton, &QPushButton::clicked, this, &ToolBar::fillBtnClicked);
    connect(fillNoneButton, &QPushButton::clicked, this, &ToolBar::fillNoneBtnClicked);
    connect(strokeButton, &QPushButton::clicked, this, &ToolBar::strokeBtnClicked);
    connect(strokeNoneButton, &QPushButton::clicked, this, &ToolBar::strokeNoneBtnClicked);
    connect(circleButton, &QPushButton::clicked, this, &ToolBar::circleBtnClicked);
    connect(rectButton, &QPushButton::clicked, this, &ToolBar::rectBtnClicked);
    connect(roundedRectButton, &QPushButton::clicked, this, &ToolBar::roundedRectBtnClicked);
    connect(lineButton, &QPushButton::clicked, this, &ToolBar::lineBtnClicked);
    connect(textButton, &QPushButton::clicked, this, &ToolBar::textBtnClicked);
    connect(polylineButton, &QPushButton::clicked, this, &ToolBar::polylineBtnClicked);
    connect(polygonButton, &QPushButton::clicked, this, &ToolBar::polygonBtnClicked);
    connect(strokeWidthButton, &QPushButton::clicked, this, &ToolBar::strokeWidthBtnClicked);
    connect(fontSizeButton, &QPushButton::clicked, this, &ToolBar::fontSizeBtnClicked);
    connect(editTextButton, &QPushButton::clicked, this, &ToolBar::editTextBtnClicked);
    connect(rxButton, &QPushButton::clicked, this, &ToolBar::rxBtnClicked);
    connect(ryButton, &QPushButton::clicked, this, &ToolBar::ryBtnClicked);
}

void ToolBar::closeCanvas()
{
    circleButton->setEnabled(false);
    rectButton->setEnabled(false);
    roundedRectButton->setEnabled(false);
    lineButton->setEnabled(false);
    textButton->setEnabled(false);
    polylineButton->setEnabled(false);
    polygonButton->setEnabled(false);
    hideShapeEditTools();
}

void ToolBar::openCanvas()
{
    circleButton->setEnabled(true);
    rectButton->setEnabled(true);
    roundedRectButton->setEnabled(true);
    lineButton->setEnabled(true);
    textButton->setEnabled(true);
    polylineButton->setEnabled(true);
    polygonButton->setEnabled(true);
    hideShapeEditTools();
}

void ToolBar::showShapeEditTools()
{
    fillButton->setEnabled(true);
    fillNoneButton->setEnabled(true);
    strokeButton->setEnabled(true);
    strokeNoneButton->setEnabled(true);
    strokeWidthButton->setEnabled(true);
    fontSizeButton->setEnabled(true);
    editTextButton->setEnabled(true);
    rxButton->setEnabled(true);
    ryButton->setEnabled(true);
}

void ToolBar::hideShapeEditTools()
{
    fillButton->setEnabled(false);
    fillNoneButton->setEnabled(false);
    strokeButton->setEnabled(false);
    strokeNoneButton->setEnabled(false);
    strokeWidthButton->setEnabled(false);
    fontSizeButton->setEnabled(false);
    editTextButton->setEnabled(false);
    rxButton->setEnabled(false);
    ryButton->setEnabled(false);
}

void ToolBar::fillBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedFill().c_str()), this, "Select Fill Color");
    if (color.isValid())
        drawingArea->updateFill(color.name().toStdString());
}

void ToolBar::fillNoneBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    drawingArea->updateFill("none");
}

void ToolBar::strokeBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedStroke().c_str()), this, "Select Stroke Color");
    if (color.isValid())
        drawingArea->updateStroke(color.name().toStdString());
}

void ToolBar::strokeNoneBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    drawingArea->updateStroke("none");
}

ld ToolBar::openNumInputDialog(std::string title, std::string labelText, ld defaultValue, ld minVal, ld maxVal)
{
    bool ok;
    ld num = QInputDialog::getDouble(this, title.c_str(), labelText.c_str(), defaultValue, minVal, maxVal, 2, &ok);
    if (ok)
        return num;
    else
        return defaultValue;
}

std::string ToolBar::openStrInputDialog(std::string title, std::string labelText, std::string defaultValue)
{
    bool ok;
    QString str = QInputDialog::getText(this, title.c_str(), labelText.c_str(),QLineEdit::Normal, defaultValue.c_str(), &ok);
    if (ok)
        return str.toStdString();
    else
        return defaultValue;
}

void ToolBar::strokeWidthBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    ld currWidth = drawingArea->getSelectedStrokeWidth();
    ld newWidth = openNumInputDialog("Stroke Width", "Enter new stroke width:", currWidth, 0.1, 100.0);
    drawingArea->updateStrokeWidth(newWidth);
}

void ToolBar::fontSizeBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    ld currWidth = drawingArea->getSelectedFontSize();
    ld newWidth = openNumInputDialog("Font Size", "Enter new font size:", currWidth, 0.1, 100.0);
    drawingArea->updateFontSize(newWidth);
}

void ToolBar::editTextBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    std::string currText = drawingArea->getSelectedText();
    std::string newText = openStrInputDialog("Edit Text", "Enter new text:", currText);
    drawingArea->updateText(newText);
}

void ToolBar::rxBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    ld currWidth = drawingArea->getSelectedRx();
    ld newWidth = openNumInputDialog("Rx", "Enter new rx:", currWidth, 0.1, 1000.0);
    drawingArea->updateRx(newWidth);
}

void ToolBar::ryBtnClicked()
{
    if (drawingArea == nullptr || !drawingArea->isValidSelection())
        return;
    ld currWidth = drawingArea->getSelectedRy();
    ld newWidth = openNumInputDialog("Ry", "Enter new ry:", currWidth, 0.1, 1000.0);
    drawingArea->updateRy(newWidth);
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

void ToolBar::textBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createText();
}

void ToolBar::polylineBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createPolyline();
}

void ToolBar::roundedRectBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createRoundedRect();
}

void ToolBar::polygonBtnClicked()
{
    if (drawingArea == nullptr)
        return;
    drawingArea->createPolygon();
}