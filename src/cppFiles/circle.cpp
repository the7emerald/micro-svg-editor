#include "circle.h"
#include "parser.h"
#include "boundingBox.h"
#include "shapeEnums.h"

#include <iostream>
#include <sstream>
#include <QDebug>

Circle::Circle(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Circle);
}

Circle::Circle(ld x, ld y, int layer, ld r, std::string fill, std::string stroke, ld strokeWidth)
{
    this->x = x + r;
    this->y = y + r;
    this->layer = layer;
    this->r = r;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->initalCoords = {x, y};
    setId(generateRandomId());
    print();
    setBoundingBox();
}

void Circle::startScaling(int x, int y)
{
    GraphicsObject::startScaling(x, y);
    initalCoords = {this->x, this->y};
    scalingRadius = this->r;
}

void Circle::scaleObject(int x, int y)
{
    if (anchorPoint.scaleY == 0)
        anchorPoint.scaleY = anchorPoint.scaleX;
    if (anchorPoint.scaleX == 0)
        anchorPoint.scaleX = anchorPoint.scaleY;
    x = x - scalingMouseCoord.first;
    y = y - scalingMouseCoord.second;
    ld maxDist = std::max(abs(x), abs(y));
    if (abs(x) == maxDist)
    {
        y = x * anchorPoint.scaleX * anchorPoint.scaleY;
    }
    else
        x = y * anchorPoint.scaleX * anchorPoint.scaleY;
    this->x = initalCoords.first + maxDist / 2 * abs(x) / x;
    this->y = initalCoords.second + maxDist / 2 * abs(y) / y;
    x *= anchorPoint.scaleX;
    y *= anchorPoint.scaleY;
    this->r = scalingRadius + maxDist / 2 * abs(x) / x;
    setBoundingBox();
}

bool Circle::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "cx")
        this->setX(std::stold(propValue));
    else if (propName == "cy")
        this->setY(std::stold(propValue));
    else if (propName == "r")
        this->setRadius(std::stold(propValue));
    else
        return false;
    return true;
}

void Circle::print() const
{
    GraphicsObject::print();
    std::cout << "Radius: " << this->r << std::endl;
}

std::string Circle::getPersonalXML() const
{
    std::ostringstream buff;
    buff << "circle cx=\"" << x << "\" cy=\"" << y << "\" r=\"" << r << "\"";
    return buff.str();
}

void Circle::drawShape(QPainter &painter)
{
    qDebug() << "Drawing circle at (" << (double)x << ", " << (double)y << ") with radius " << (double)r;
    painter.drawEllipse(x - r, y - r, 2 * r, 2 * r);
}

void Circle::setBoundingBox()
{
    boundingBox->update(std::pair<ld, ld>(x - r - 0.5 * strokeWidth, y - r - 0.5 * strokeWidth), std::pair<ld, ld>(x + r + 0.5 * strokeWidth, y + r + 0.5 * strokeWidth));
}

bool Circle::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    ld dx = x - this->x;
    ld dy = y - this->y;
    ld dist = dx * dx + dy * dy;
    if (fill == "none")
        return ((((r - selectTolerance) * (r - selectTolerance)) <= dist) && (dist <= (r + strokeWidth + selectTolerance) * (r + strokeWidth + selectTolerance)));
    return ((dx * dx + dy * dy) <= (r + strokeWidth) * (r + strokeWidth));
}

void Circle::creatingObject(int x, int y)
{
    int dx = x - initalCoords.first;
    int dy = y - initalCoords.second;
    ld maxDist = std::max(abs(dx), abs(dy));
    this->x = initalCoords.first + maxDist / 2 * (abs(dx) / dx);
    this->y = initalCoords.second + maxDist / 2 * (abs(dy) / dy);
    this->r = maxDist / 2;
    setBoundingBox();
}

void Circle::setRadius(ld r) { this->r = r; }
ld Circle::getRadius() { return r; }
