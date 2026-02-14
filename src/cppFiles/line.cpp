#include "line.h"
#include "parser.h"
#include "boundingBox.h"
#include "shapeEnums.h"

#include <iostream>
#include <sstream>
#include <QLineF>
#include <cmath>
#include <QDebug>

Line::Line(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Line);
}

Line::Line(ld x, ld y,int layer, std::string fill, std::string stroke, ld strokeWidth)
{
    this->x1 = x;
    this->y1 = y;
    this->x2 = x;
    this->y2 = y;
    this->layer = layer;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->initalCoords = {x, y};
    setId(generateRandomId());
    print();
    setBoundingBox();
}

void Line::setShapeTransform()
{
    setX1(getGlobalX(x1));
    setY1(getGlobalY(y1));
    setX2(getGlobalX(x2));
    setY2(getGlobalY(y2));

    parsedTransform.translate.x = 0;
    parsedTransform.translate.y = 0;
    parsedTransform.scale.x = 1;
    parsedTransform.scale.y = 1;
}

bool Line::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "x1")
        setX1(std::stold(propValue));
    else if (propName == "y1")
        setY1(std::stold(propValue));
    else if (propName == "x2")
        setX2(std::stold(propValue));
    else if (propName == "y2")
        setY2(std::stold(propValue));
    else
        return false;
    return true;
}

void Line::print() const
{
    GraphicsObject::print() ;
    std::cout << "x1: " << x1 << ", y1: " << y1 << ", x2: " << x2 << ", y2: " << y2 << std::endl;
}

std::string Line::getPersonalXML() const
{
    std::ostringstream buff;
    buff << "line x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 << "\" y2=\"" << y2 << "\"";
    return buff.str();
}

void Line::drawShape(QPainter &painter)
{
    qDebug() << "Drawing line from (" << (double)x1 << ", " << (double)y1 << ") to (" << (double)x2 << ", " << (double)y2 << ")";
    painter.drawLine(x1, y1, x2, y2);
}

void Line::setBoundingBox()
{
    boundingBox = new BoundingBox(std::pair<ld, ld>(std::min(x1, x2) - 0.5 * strokeWidth, std::min(y1, y2) - 0.5 * strokeWidth), std::pair<ld, ld>(std::max(x1, x2) + 0.5 * strokeWidth, std::max(y1, y2) + 0.5 * strokeWidth));
}

bool Line::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    ld num = abs((x2 - x1) * (y1 - y) - (x1 - x) * (y2 - y1));
    ld den = std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
    ld distFromLine = num / den;

    // find coords of perepneciular to the line
    ld xp = x1 + ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) / (pow(x2 - x1, 2) + pow(y2 - y1, 2)) * (x2 - x1);
    ld yp = y1 + ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) / (pow(x2 - x1, 2) + pow(y2 - y1, 2)) * (y2 - y1);

    ld distFrom1 = std::sqrt(pow(xp - x1, 2) + pow(yp - y1, 2));
    ld distFrom2 = std::sqrt(pow(xp - x2, 2) + pow(yp - y2, 2));
    // abv two ka sum shd be equal to line lengthelse perpenciudlar shd lie on the line segment

    std::cout << "Line length: " << den << ", distFromLine: " << distFromLine << ", distFrom1: " << distFrom1 << ", distFrom2: " << distFrom2 << std::endl;

    if (distFrom1 + distFrom2 > den + selectTolerance)
        return false;

    return (distFromLine <= selectTolerance + strokeWidth / 2);
}

void Line::creatingObject(int x, int y)
{
    this->x1 = initalCoords.first;
    this->y1 = initalCoords.second;
    this->x2 = x;
    this->y2 = y;
    setBoundingBox();
}

void Line::setX1(ld x1) { this->x1 = x1; }
void Line::setY1(ld y1) { this->y1 = y1; }
void Line::setX2(ld x2) { this->x2 = x2; }
void Line::setY2(ld y2) { this->y2 = y2; }
