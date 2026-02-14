#include "graphicsObject.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>

#include "boundingBox.h"
#include "heheTransform.h"
#include "helperFunctions.h"
#include "shapeEnums.h"

GraphicsObject::GraphicsObject() {}
GraphicsObject::~GraphicsObject()
{
    if (boundingBox != nullptr)
        delete boundingBox;
}

void GraphicsObject::print() const{}

void GraphicsObject::undoRedo(std::string xml)
{
    init(xml, layer, shapeType);
}

void GraphicsObject::setId(std::string id) { this->id = id; }
void GraphicsObject::setX(ld x) { this->x = x; }
void GraphicsObject::setY(ld y) { this->y = y; }
void GraphicsObject::setFill(std::string fill) { this->fill = fill; }
void GraphicsObject::setStroke(std::string stroke) { this->stroke = stroke; }
void GraphicsObject::setStrokeWidth(ld strokeWidth)
{
    this->strokeWidth = strokeWidth;
    setBoundingBox();
}
void GraphicsObject::setLayer(int layer) { this->layer = layer; }

std::string GraphicsObject::getId() const { return id; }
ld GraphicsObject::getX() const { return x; }
ld GraphicsObject::getY() const { return y; }
std::string GraphicsObject::getFill() const { return fill; }
std::string GraphicsObject::getStroke() const { return stroke; }
ld GraphicsObject::getStrokeWidth() const { return strokeWidth; }
int GraphicsObject::getLayer() const { return layer; }
