#include "line.h"

#include <sstream>
#include <cmath>

#include <QLineF>

#include "helperFunctions.h"
#include "boundingBox.h"
#include "shapeEnums.h"

Line::Line(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Line);
}

Line::Line(double x, double y, int layer, std::string fill, std::string stroke, double strokeWidth)
{
    this->x1 = x;
    this->y1 = y;
    this->x2 = x;
    this->y2 = y;
    this->layer = layer;
    this->shapeType = ShapeType::Line;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->mouseStartCreatingCoords = {x, y};
    setId(generateRandomId());
}

void Line::updateShapeForRender()
{
    setX1(getGlobalX(x1)); // update coordinates according to the transform
    setY1(getGlobalY(y1));
    setX2(getGlobalX(x2));
    setY2(getGlobalY(y2));
    parsedTransform->reset(); //reset transform as now the coordinates are updated according to the transform
}

bool Line::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "x1")
        setX1(std::stod(propValue));
    else if (propName == "y1")
        setY1(std::stod(propValue));
    else if (propName == "x2")
        setX2(std::stod(propValue));
    else if (propName == "y2")
        setY2(std::stod(propValue));
    else
        return false;
    return true;
}

std::string Line::getPersonalXML() const
{
    std::ostringstream buff;
    buff << getShapeTag(shapeType) << " x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 << "\" y2=\"" << y2 << "\"";
    return buff.str();
}

void Line::drawShape(QPainter &painter) { painter.drawLine(x1, y1, x2, y2); }

void Line::updateBoundingBox()
{
    boundingBox->update(std::pair<double, double>(std::min(x1, x2) - 0.5 * strokeWidth, std::min(y1, y2) - 0.5 * strokeWidth), std::pair<double, double>(std::max(x1, x2) + 0.5 * strokeWidth, std::max(y1, y2) + 0.5 * strokeWidth));
}

bool Line::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    double num = abs((x2 - x1) * (y1 - y) - (x1 - x) * (y2 - y1));
    double den = std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
    double distFromLine = num / den;
    // find coords of perepneciular to the line
    double xp = x1 + ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) / (pow(x2 - x1, 2) + pow(y2 - y1, 2)) * (x2 - x1);
    double yp = y1 + ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) / (pow(x2 - x1, 2) + pow(y2 - y1, 2)) * (y2 - y1);
    double distFrom1 = std::sqrt(pow(xp - x1, 2) + pow(yp - y1, 2));
    double distFrom2 = std::sqrt(pow(xp - x2, 2) + pow(yp - y2, 2));
    // abv two ka sum shd be equal to line lengthelse perpenciudlar shd lie on the line segment
    if (distFrom1 + distFrom2 > den + SELECT_TOLERANCE)
        return false;
    return (distFromLine <= SELECT_TOLERANCE + strokeWidth / 2);
}

void Line::creatingObject(int x, int y)
{
    this->x1 = mouseStartCreatingCoords.first;
    this->y1 = mouseStartCreatingCoords.second;
    this->x2 = x;
    this->y2 = y;
}

void Line::setX1(double x1) { this->x1 = x1; }
void Line::setY1(double y1) { this->y1 = y1; }
void Line::setX2(double x2) { this->x2 = x2; }
void Line::setY2(double y2) { this->y2 = y2; }
