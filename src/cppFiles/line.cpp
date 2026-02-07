#include "line.h"

#include <iostream>
#include <QDebug>

Line::Line(std::string xml, int layer)
{
    init(xml, layer);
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

void Line::print()
{
    GraphicsObject::print();
    std::cout << "x1: " << x1 << ", y1: " << y1 << ", x2: " << x2 << ", y2: " << y2 << std::endl;
}

void Line::draw(QPainter &painter)
{
    GraphicsObject::draw(painter);
    qDebug() << "Drawing line from (" << (double)x1 << ", " << (double)y1 << ") to (" << (double)x2 << ", " << (double)y2 << ")";
    painter.drawLine(x1, y1, x2, y2);
}

void Line::setX1(ld x1) { this->x1 = x1; }
void Line::setY1(ld y1) { this->y1 = y1; }
void Line::setX2(ld x2) { this->x2 = x2; }
void Line::setY2(ld y2) { this->y2 = y2; }
