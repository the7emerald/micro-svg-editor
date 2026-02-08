#include "circle.h"
#include "parser.h"
#include "boundingBox.h"

#include <iostream>
#include <sstream>
#include <QDebug>

Circle::Circle(std::string xml, int layer)
{
    init(xml, layer);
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

void Circle::print()
{
    GraphicsObject::print();
    std::cout << "Radius: " << this->r << std::endl;
}

std::string Circle::getPersonalXML()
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
    boundingBox = new BoundingBox(std::pair<ld, ld>(x - r - 0.5 * strokeWidth, y - r - 0.5 * strokeWidth), std::pair<ld, ld>(x + r + 0.5 * strokeWidth, y + r + 0.5 * strokeWidth));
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

void Circle::setRadius(ld r) { this->r = r; }
ld Circle::getRadius() { return r; }
