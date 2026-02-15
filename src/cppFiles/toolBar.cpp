#include "toolBar.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>

#include "drawingArea.h"

ToolBar::ToolBar(QWidget *parent, DrawingArea *drawingArea) : QWidget(parent)
{
	this->drawingArea = drawingArea;
	auto *layout = new QVBoxLayout(this);
	for (auto btn : shapeButtons)
		layout->addWidget(btn);
	for (auto btn : shapeEditButtons)
		layout->addWidget(btn);
	for (auto btn : textEditButtons)
		layout->addWidget(btn);
	for (auto btn : rectEditButtons)
		layout->addWidget(btn);
	layout->addStretch();
	toggleCanvas(false);
	setAttribute(Qt::WA_StyledBackground, true); // set bg color using the stylesheet
	this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");

	// connect each shape edit button to a lambda function/or a tool bar function
	connect(fillButton, &QPushButton::clicked, this, &ToolBar::fillBtnClicked);
	connect(strokeButton, &QPushButton::clicked, this, &ToolBar::strokeBtnClicked);
	connect(strokeNoneButton, &QPushButton::clicked, this, [this]
			{this->resetShapeOnCanvas(); if (isValidSelection()) this->drawingArea->updateStroke("none"); });
	connect(fillNoneButton, &QPushButton::clicked, this, [this]
			{this->resetShapeOnCanvas(); if (isValidSelection()) this->drawingArea->updateFill("none"); });
	connect(strokeWidthButton, &QPushButton::clicked, this, [this]
			{ updateNumDialogProprty([this]
									 {this->resetShapeOnCanvas(); return this->drawingArea->getSelectedStrokeWidth(); },
									 [this](double newWidth)
									 { this->drawingArea->updateStrokeWidth(newWidth); }, "Stroke Width", "Enter new stroke width:"); });
	connect(fontSizeButton, &QPushButton::clicked, this, [this]
			{ updateNumDialogProprty([this]
									 {this->resetShapeOnCanvas(); return this->drawingArea->getSelectedFontSize(); }, [this](double newWidth)
									 { this->drawingArea->updateFontSize(newWidth); }, "Font Size", "Enter new font size:"); });
	connect(editTextButton, &QPushButton::clicked, this, &ToolBar::editTextBtnClicked);
	connect(rxButton, &QPushButton::clicked, this, [this]
			{ updateNumDialogProprty([this]
									 { this->resetShapeOnCanvas(); return this->drawingArea->getSelectedRx(); }, [this](double newWidth)
									 { this->drawingArea->updateRx(newWidth); }, "Rx", "Enter new rx:"); });
	connect(ryButton, &QPushButton::clicked, this, [this]
			{ updateNumDialogProprty([this]
									 { this->resetShapeOnCanvas(); return this->drawingArea->getSelectedRy(); }, [this](double newWidth)
									 { this->drawingArea->updateRy(newWidth); }, "Ry", "Enter new ry:"); });

	// connect each shape creatiion button to the drawingarea
	connect(circleButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::Circle); });
	connect(rectButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::Rect); });
	connect(roundedRectButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::RoundedRect); });
	connect(lineButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::Line); });
	connect(textButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::Text); });
	connect(polylineButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::Polyline); });
	connect(polygonButton, &QPushButton::clicked, this, [this]
			{if (isValidCanvas()) this->drawingArea->updateCreatingShape(ShapeType::Polygon); });
}
// TODO: deselect the shape when a shape edit is clicked
//  toggle the enabled state of shape creation buttons based on whether a canvas is open or not
void ToolBar::toggleCanvas(bool toggle)
{
	for (auto btn : shapeButtons)
		btn->setEnabled(toggle);
	toggleShapeEditTools(false);
	toggleTextEditTools(false);
	toggleRectEditTools(false);
}

// toogle the shape edit tools
void ToolBar::toggleShapeEditTools(bool toggle)
{
	for (auto btn : shapeEditButtons)
		btn->setEnabled(toggle);
}

void ToolBar::toggleTextEditTools(bool toggle)
{
	for (auto btn : textEditButtons)
		btn->setEnabled(toggle);
}

void ToolBar::toggleRectEditTools(bool toggle)
{
	for (auto btn : rectEditButtons)
		btn->setEnabled(toggle);
}

// check for valid selection ; check if the canvas has an object selected
bool ToolBar::isValidCanvas() const { return drawingArea != nullptr; }
bool ToolBar::isValidSelection() const { return isValidCanvas() && drawingArea->isValidSelection(); }
void ToolBar::resetShapeOnCanvas() { drawingArea->updateCreatingShape(ShapeType::Unknown); }