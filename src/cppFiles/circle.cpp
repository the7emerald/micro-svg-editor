#include "circle.h"

#include "shapeEnums.h"
#include "boundingBox.h"
#include "helperFunctions.h"

Circle::Circle(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Circle);
}

Circle::Circle(double x, double y, int layer, double r, std::string fill, std::string stroke, double strokeWidth)
{
    this->x = x + r;
    this->y = y + r;
    this->layer = layer;
    this->shapeType = ShapeType::Circle;
    this->r = r;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->mouseStartCreatingCoords = {x, y}; // the intial coordinates from where we start creating th eobject
    setId(generateRandomId());
}

// custom variables of circle tag
bool Circle::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "cx")
        this->setX(std::stod(propValue));
    else if (propName == "cy")
        this->setY(std::stod(propValue));
    else if (propName == "r")
        this->setRadius(std::stod(propValue));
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
void Circle::prepareForScaling(int x, int y)
{
    GraphicsObject::prepareForScaling(x, y); // save the intial mouse click coordinates
    mouseStartCreatingCoords = {this->x, this->y};  // intial coords of the circle before scaling starts
    scalingRadius = this->r;
}

void Circle::scaleObject(int x, int y)
{
    AnchorSign anchorSign = getAnchorSign(this->anchorPoint.type);
    if (anchorSign.scaleX == AnchorScaleValues::Zero && anchorSign.scaleY == AnchorScaleValues::Zero)
        return;
    if (anchorSign.scaleY == AnchorScaleValues::Zero)
        anchorSign.scaleY = anchorSign.scaleX;
    if (anchorSign.scaleX == AnchorScaleValues::Zero)
        anchorSign.scaleX = anchorSign.scaleY;
    x = x - scalingMouseCoord.first; // find deltas
    y = y - scalingMouseCoord.second;
    double maxDist = std::max(abs(x), abs(y)); // maintain aspect ratio -- dont allow ellipse. find the maximum distance in x and y direction and scale according to that
    if (abs(x) == maxDist)
        y = x * static_cast<int>(anchorSign.scaleX) * static_cast<int>(anchorSign.scaleY); // get the corresponding y according to the anchor directions
    else
        x = y * static_cast<int>(anchorSign.scaleX) * static_cast<int>(anchorSign.scaleY);
    this->x = mouseStartCreatingCoords.first + maxDist / 2 * (x / abs(x));  // update the center according to choosen anchor points
    this->y = mouseStartCreatingCoords.second + maxDist / 2 * (y / abs(y)); // directions of delx and dely wud be same as direction of move of (x,y)
    x *= static_cast<int>(anchorSign.scaleX);                                    // multiply with anchor scales to interpret reducing or increasing size
    y *= static_cast<int>(anchorSign.scaleY);
    this->r = abs(scalingRadius + maxDist / 2 * abs(x) / x); // update radius accordingly
}

// update the bounding box to circle attribute
void Circle::updateBoundingBox()
{
    boundingBox->update(std::pair<double, double>(x - r - 0.5 * strokeWidth, y - r - 0.5 * strokeWidth), std::pair<double, double>(x + r + 0.5 * strokeWidth, y + r + 0.5 * strokeWidth));
}

// check if mouse is over circle
bool Circle::underMouse(int x, int y)
{
    getLocalMouse(x, y); // convert mouse coordinates to local coordinates
    double dx = x - this->x;
    double dy = y - this->y;
    double dist = dx * dx + dy * dy; // circle equation: x^2 + y^2 = r^2
    if (fill == "none")          // allow clicking only on the stroke of the circle if fill is none
        return ((((r - SELECT_TOLERANCE) * (r - SELECT_TOLERANCE)) <= dist) && (dist <= (r + strokeWidth + SELECT_TOLERANCE) * (r + strokeWidth + SELECT_TOLERANCE)));
    return ((dx * dx + dy * dy) <= (r + strokeWidth) * (r + strokeWidth)); // else allow clicking anywhere on or in the circle
}

// creating circle
void Circle::creatingObject(int x, int y)
{
    int dx = x - mouseStartCreatingCoords.first; // find the delta in the mouse movement
    int dy = y - mouseStartCreatingCoords.second;
    double maxDist = std::max(abs(dx), abs(dy)); // maintain aspect ratio -- dont allow ellipse
    this->x = mouseStartCreatingCoords.first + maxDist / 2 * (abs(dx) / dx);
    this->y = mouseStartCreatingCoords.second + maxDist / 2 * (abs(dy) / dy);
    this->r = maxDist / 2;
}

void Circle::setRadius(double r) { this->r = r; }
double Circle::getRadius() const { return r; }
