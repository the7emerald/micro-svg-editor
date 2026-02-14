#include "toolBar.h"

#include <iostream>

#include <QColor>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QColorDialog>
#include <QInputDialog>

#include "drawingArea.h"

ToolBar::ToolBar(QWidget *parent, DrawingArea *drawingArea) : QWidget(parent)
{
    this->drawingArea = drawingArea;
    auto *layout = new QVBoxLayout(this);
    for (auto btn : shapeButtons)
        layout->addWidget(btn);
    for (auto btn : shapeEditButtons)
        layout->addWidget(btn);
    layout->addStretch();
    toggleCanvas(false);
    setAttribute(Qt::WA_StyledBackground, true); // set bg color using the stylesheet
    this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");

    // connect each shape edit button to a lambda function/or a tool bar function
    connect(fillButton, &QPushButton::clicked, this, &ToolBar::fillBtnClicked);
    connect(strokeButton, &QPushButton::clicked, this, &ToolBar::strokeBtnClicked);
    connect(strokeNoneButton, &QPushButton::clicked, this, [this]
            {if (isValidSelection()) this->drawingArea->updateStroke("none"); });
    connect(fillNoneButton, &QPushButton::clicked, this, [this]
            {if (isValidSelection()) this->drawingArea->updateFill("none"); });
    connect(strokeWidthButton, &QPushButton::clicked, this, [this]
            { updateNumDialogProprty([this]
                                     { return this->drawingArea->getSelectedStrokeWidth(); }, [this](ld newWidth)
                                     { this->drawingArea->updateStrokeWidth(newWidth); }, "Stroke Width", "Enter new stroke width:"); });
    connect(fontSizeButton, &QPushButton::clicked, this, [this]
            { updateNumDialogProprty([this]
                                     { return this->drawingArea->getSelectedFontSize(); }, [this](ld newWidth)
                                     { this->drawingArea->updateFontSize(newWidth); }, "Font Size", "Enter new font size:"); });
    connect(editTextButton, &QPushButton::clicked, this, &ToolBar::editTextBtnClicked);
    connect(rxButton, &QPushButton::clicked, this, [this]
            { updateNumDialogProprty([this]
                                     { return this->drawingArea->getSelectedRx(); }, [this](ld newWidth)
                                     { this->drawingArea->updateRx(newWidth); }, "Rx", "Enter new rx:"); });
    connect(ryButton, &QPushButton::clicked, this, [this]
            { updateNumDialogProprty([this]
                                     { return this->drawingArea->getSelectedRy(); }, [this](ld newWidth)
                                     { this->drawingArea->updateRy(newWidth); }, "Ry", "Enter new ry:"); });

    //connect each shape creatiion button to the drawingarea
    connect(circleButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createCircle(); });
    connect(rectButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createRect(); });
    connect(roundedRectButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createRoundedRect(); });
    connect(lineButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createLine(); });
    connect(textButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createText(); });
    connect(polylineButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createPolyline(); });
    connect(polygonButton, &QPushButton::clicked, this, [this]
            {if (isValidCanvas()) this->drawingArea->createPolygon(); });
}

void ToolBar::toggleCanvas(bool toggle)
{
    for (auto btn : shapeButtons)
        btn->setEnabled(toggle);
    toggleShapeEditTools(false);
}

void ToolBar::toggleShapeEditTools(bool toggle)
{
    for (auto btn : shapeEditButtons)
        btn->setEnabled(toggle);
}

bool ToolBar::isValidCanvas() { return drawingArea != nullptr; }
bool ToolBar::isValidSelection() { return isValidCanvas() && drawingArea->isValidSelection(); }

ld ToolBar::openNumInputDialog(std::string title, std::string labelText, ld defaultValue, ld minVal, ld maxVal)
{
    bool validInput;
    ld num = QInputDialog::getDouble(this, title.c_str(), labelText.c_str(), defaultValue, minVal, maxVal, 2, &validInput);
    if (validInput)
        return num;
    else
        return defaultValue;
}

std::string ToolBar::openStrInputDialog(std::string title, std::string labelText, std::string defaultValue)
{
    bool validInput;
    QString str = QInputDialog::getText(this, title.c_str(), labelText.c_str(), QLineEdit::Normal, defaultValue.c_str(), &validInput);
    if (validInput)
        return str.toStdString();
    else
        return defaultValue;
}

void ToolBar::fillBtnClicked()
{
    if (!isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedFill().c_str()), this, "Select Fill Color");
    if (color.isValid())
        drawingArea->updateFill(color.name().toStdString());
}

void ToolBar::strokeBtnClicked()
{
    if (!isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedStroke().c_str()), this, "Select Stroke Color");
    if (color.isValid())
        drawingArea->updateStroke(color.name().toStdString());
}

void ToolBar::editTextBtnClicked()
{
    if (!isValidSelection())
        return;
    std::string currText = drawingArea->getSelectedText();
    std::string newText = openStrInputDialog("Edit Text", "Enter new text:", currText);
    drawingArea->updateText(newText);
}

void ToolBar::updateNumDialogProprty(std::function<ld()> getCurrValue, std::function<void(ld)> updateFunc, std::string title, std::string labelText)
{
    if (!isValidSelection())
        return;
    ld currValue = getCurrValue();
    ld newValue = openNumInputDialog(title, labelText, currValue, 0.1, 1000.0);
    updateFunc(newValue);
}