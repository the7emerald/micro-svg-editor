#include "circle.h"

#include <iostream>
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

void Circle::draw(QPainter &painter)
{
    GraphicsObject::draw(painter);
    qDebug() << "Drawing circle at (" << (double)x << ", " << (double)y << ") with radius " << (double)r;
    painter.drawEllipse(x - r, y - r, 2 * r, 2 * r);
}

void Circle::setRadius(ld r) { this->r = r; }
ld Circle::getRadius() { return r; }
