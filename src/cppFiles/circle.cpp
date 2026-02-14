#include "circle.h"

#include "shapeEnums.h"
#include "boundingBox.h"
#include "helperFunctions.h"

Circle::Circle(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Circle);
}

Circle::Circle(ld x, ld y, int layer, ld r, std::string fill, std::string stroke, ld strokeWidth)
{
    this->x = x + r;
    this->y = y + r;
    this->layer = layer;
    this->shapeType = ShapeType::Circle;
    this->r = r;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->initalCoords = {x, y}; // the intial coordinates from where we start creating th eobject
    setId(generateRandomId());
    setBoundingBox();
}

// custom variables of circle tag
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

// serialize circle specific properties to XML
std::string Circle::getPersonalXML() const
{
    return getShapeTag(shapeType) + " cx=\"" + std::to_string(x) + "\" cy=\"" + std::to_string(y) + "\" r=\"" + std::to_string(r) + "\"";
}

// render using QPainter functions
void Circle::drawShape(QPainter &painter)
{
    painter.drawEllipse(x - r, y - r, 2 * r, 2 * r);
}

// special scaling for circle to maintain 1:1 ratio
void Circle::startScaling(int x, int y)
{
    GraphicsObject::startScaling(x, y); // save the intial mouse click coordinates
    initalCoords = {this->x, this->y};  // intial coords of the circle before scaling starts
    scalingRadius = this->r;
}

void Circle::scaleObject(int x, int y)
{
    if (anchorPoint.scaleX == 0 && anchorPoint.scaleY == 0)
        return;
    if (anchorPoint.scaleY == 0)
        anchorPoint.scaleY = anchorPoint.scaleX;
    if (anchorPoint.scaleX == 0)
        anchorPoint.scaleX = anchorPoint.scaleY;
    x = x - scalingMouseCoord.first; // find deltas
    y = y - scalingMouseCoord.second;
    ld maxDist = std::max(abs(x), abs(y)); // maintain aspect ratio -- dont allow ellipse. find the maximum distance in x and y direction and scale according to that
    if (abs(x) == maxDist)
        y = x * anchorPoint.scaleX * anchorPoint.scaleY; // get the corresponding y according to the anchor directions
    else
        x = y * anchorPoint.scaleX * anchorPoint.scaleY;
    this->x = initalCoords.first + maxDist / 2 * (x / abs(x));  // update the center according to choosen anchor points
    this->y = initalCoords.second + maxDist / 2 * (y / abs(y)); // directions of delx and dely wud be same as direction of move of (x,y)
    x *= anchorPoint.scaleX;                                    // multiply with anchor scales to interpret reducing or increasing size
    y *= anchorPoint.scaleY;
    this->r = scalingRadius + maxDist / 2 * abs(x) / x; // update radius accordingly
}

// update the bounding box to circle attribute
void Circle::setBoundingBox()
{
    boundingBox->update(std::pair<ld, ld>(x - r - 0.5 * strokeWidth, y - r - 0.5 * strokeWidth), std::pair<ld, ld>(x + r + 0.5 * strokeWidth, y + r + 0.5 * strokeWidth));
}

// check if mouse is over circle
bool Circle::underMouse(int x, int y)
{
    getLocalMouse(x, y); // convert mouse coordinates to local coordinates
    ld dx = x - this->x;
    ld dy = y - this->y;
    ld dist = dx * dx + dy * dy; // circle equation: x^2 + y^2 = r^2
    if (fill == "none")          // allow clicking only on the stroke of the circle if fill is none
        return ((((r - selectTolerance) * (r - selectTolerance)) <= dist) && (dist <= (r + strokeWidth + selectTolerance) * (r + strokeWidth + selectTolerance)));
    return ((dx * dx + dy * dy) <= (r + strokeWidth) * (r + strokeWidth)); // else allow clicking anywhere on or in the circle
}

// creating circle
void Circle::creatingObject(int x, int y)
{
    int dx = x - initalCoords.first; // find the delta in the mouse movement
    int dy = y - initalCoords.second;
    ld maxDist = std::max(abs(dx), abs(dy)); // maintain aspect ratio -- dont allow ellipse
    this->x = initalCoords.first + maxDist / 2 * (abs(dx) / dx);
    this->y = initalCoords.second + maxDist / 2 * (abs(dy) / dy);
    this->r = maxDist / 2;
    setBoundingBox(); // update the bounding box according to the new coordinates and radius
}

void Circle::setRadius(ld r) { this->r = r; }
ld Circle::getRadius() const { return r; }
