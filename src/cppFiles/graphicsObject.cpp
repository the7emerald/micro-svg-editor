#include "graphicsObject.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>

#include "boundingBox.h"
#include "shapeTransform.h"
#include "helperFunctions.h"
#include "shapeEnums.h"

GraphicsObject::GraphicsObject()
{
    // intialize the unique pointers
    parsedTransform = std::make_unique<ShapeTransform>();
    boundingBox = std::make_unique<BoundingBox>(std::make_pair(0, 0), std::make_pair(0, 0));
    shapeType = ShapeType::Unknown;
}

void GraphicsObject::print() const {}

void GraphicsObject::undoRedo(std::string xml)
{
    // for undo and redo, we will just reparse the object with the new xml
    init(xml, layer, shapeType);
}

// setters
void GraphicsObject::setId(std::string id) { this->id = id; }
void GraphicsObject::setX(double x) { this->x = x; }
void GraphicsObject::setY(double y) { this->y = y; }
void GraphicsObject::setFill(std::string fill) { this->fill = fill; }
void GraphicsObject::setStroke(std::string stroke) { this->stroke = stroke; }
void GraphicsObject::setStrokeWidth(double strokeWidth) { this->strokeWidth = strokeWidth; }
void GraphicsObject::setLayer(int layer) { this->layer = layer; }

// getters - dont modify the object and hecnce const type
std::string GraphicsObject::getId() const { return id; }
double GraphicsObject::getX() const { return x; }
double GraphicsObject::getY() const { return y; }
std::string GraphicsObject::getFill() const { return fill; }
std::string GraphicsObject::getStroke() const { return stroke; }
double GraphicsObject::getStrokeWidth() const { return strokeWidth; }
int GraphicsObject::getLayer() const { return layer; }
ShapeType GraphicsObject::getShapeType() const { return shapeType; }
