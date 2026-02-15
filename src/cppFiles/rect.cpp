#include "rect.h"

#include <sstream>

#include "helperFunctions.h"
#include "boundingBox.h"
#include "shapeEnums.h"

Rect::Rect(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Rect);
    if (rx == -1 && ry == -1) // svg by default copies the rx to ry and vice versa if only one of them is stated
        rx = 0;
    if (ry == -1)
        ry = rx;
    if (rx == -1)
        rx = ry;
}

Rect::Rect(double x, double y, int layer, double w, double h, double rx, double ry, std::string fill, std::string stroke, double strokeWidth)
{
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
    this->rx = rx;
    this->ry = ry;
    this->shapeType = ShapeType::Rect;
    this->layer = layer;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->mouseStartCreatingCoords = {x, y};
    setId(generateRandomId());
}

void Rect::updateShapeForRender() // local to global
{
    setX(getGlobalX(x));
    setY(getGlobalY(y));
    setWidth(getGlobalLenX(w));
    setHeight(getGlobalLenY(h));
    setRx(getGlobalLenX(rx));
    setRy(getGlobalLenY(ry));
    parsedTransform->reset();
}

bool Rect::setPropValuePair(std::string propName, std::string propValue) // parse the attributes
{
    if (propName == "x")
        setX(std::stod(propValue));
    else if (propName == "y")
        setY(std::stod(propValue));
    else if (propName == "width")
        setWidth(std::stod(propValue));
    else if (propName == "height")
        setHeight(std::stod(propValue));
    else if (propName == "rx")
        setRx(std::stod(propValue));
    else if (propName == "ry")
        setRy(std::stod(propValue));
    else
        return false;
    return true;
}

std::string Rect::getPersonalXML() const
{
    std::ostringstream buff;
    buff << getShapeTag(shapeType) << " x=\"" << x << "\" y=\"" << y << "\" width=\"" << w << "\" height=\"" << h << "\" rx=\"" << rx << "\" ry=\"" << ry << "\"";
    return buff.str();
}

void Rect::drawShape(QPainter &painter)
{
    painter.drawRoundedRect(x, y, w, h, rx, ry);
}

void Rect::updateBoundingBox()
{
    boundingBox->update(std::pair<double, double>(x - 0.5 * strokeWidth, y - 0.5 * strokeWidth), std::pair<double, double>(x + w + 0.5 * strokeWidth, y + h + 0.5 * strokeWidth));
}

bool Rect::underMouse(int x, int y) // cehcke if under mouse -- pure maths
{
    getLocalMouse(x, y);
    bool xDir = (x <= this->x + w + strokeWidth) && (x >= this->x - strokeWidth);
    bool yDir = (y <= this->y + h + strokeWidth) && (y >= this->y - strokeWidth);
    return xDir && yDir;
}

void Rect::creatingObject(int x, int y) // set values while creating object
{
    int dx = x - mouseStartCreatingCoords.first;
    int dy = y - mouseStartCreatingCoords.second;
    if (dx < 0 || dy < 0) // dont allow negative values as svg doesnt support them
        return;
    this->w = dx;
    this->h = dy;
}

void Rect::setHeight(double h) { this->h = h; }
void Rect::setWidth(double w) { this->w = w; }
void Rect::setRx(double rx) { this->rx = rx; }
void Rect::setRy(double ry) { this->ry = ry; }
double Rect::getRx() const { return rx; }
double Rect::getRy() const { return ry; }
