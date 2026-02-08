#include "circle.h"
#include "parser.h"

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

void Circle::showBoundingBox(QPainter &painter)
{
    painter.setBrush(Qt::NoBrush);
    QPen pen;

    pen.setColor(toQColor("grey"));
    pen.setWidthF(1);
    painter.setPen(pen);

    painter.drawRect(x - r, y - r, 2 * r, 2 * r);
}

bool Circle::underMouse(int x, int y)
{
    ld dx = x - this->x;
    ld dy = y - this->y;
    ld dist = dx * dx + dy * dy;
    if (fill == "none")
        return ((((r - selectTolerance) * (r - selectTolerance)) <= dist) && (dist <= (r + strokeWidth + selectTolerance) * (r + strokeWidth + selectTolerance)));
    return ((dx * dx + dy * dy) <= (r + strokeWidth) * (r + strokeWidth));
}

void Circle::moveObject(int x, int y)
{
    setX(this->x + x);
    setY(this->y + y);
}

void Circle::setRadius(ld r) { this->r = r; }
ld Circle::getRadius() { return r; }
