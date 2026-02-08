#include "rect.h"
#include "parser.h"
#include "boundingBox.h"

#include <iostream>
#include <sstream>
#include <QDebug>

Rect::Rect(std::string xml, int layer)
{
    init(xml, layer);
}

bool Rect::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "x")
        setX(std::stold(propValue));
    else if (propName == "y")
        setY(std::stold(propValue));
    else if (propName == "width")
        setWidth(std::stold(propValue));
    else if (propName == "height")
        setHeight(std::stold(propValue));
    else if (propName == "rx")
        setRx(std::stold(propValue));
    else if (propName == "ry")
        setRy(std::stold(propValue));
    else
        return false;
    return true;
}

void Rect::print()
{
    GraphicsObject::print();
    std::cout << "Width: " << w << ", Height: " << h << ", Rx: " << rx << ", Ry: " << ry << std::endl;
}

std::string Rect::getPersonalXML()
{
    std::ostringstream buff;
    buff << "rect x=\"" << x << "\" y=\"" << y << "\" width=\"" << w << "\" height=\"" << h << "\" rx=\"" << rx << "\" ry=\"" << ry << "\"";
    return buff.str();
}

void Rect::drawShape(QPainter &painter)
{
    qDebug() << "Drawing rect at (" << (double)x << ", " << (double)y << ") with width " << (double)w << ") with height " << (double)h;
    painter.drawRoundedRect(x, y, w, h, rx, ry);
}

void Rect::setBoundingBox()
{
    boundingBox=new BoundingBox(std::pair<ld, ld>(x - 0.5 * strokeWidth, y - 0.5 * strokeWidth), std::pair<ld, ld>(x + w + 0.5 * strokeWidth, y + h + 0.5 * strokeWidth));
}

bool Rect::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    bool xDir = (x <= this->x + w + strokeWidth) && (x >= this->x - strokeWidth);
    bool yDir = (y <= this->y + h + strokeWidth) && (y >= this->y - strokeWidth);
    return xDir && yDir;
}

void Rect::setHeight(ld h) { this->h = h; }
void Rect::setWidth(ld w) { this->w = w; }
void Rect::setRx(ld rx)
{
    this->rx = rx;
    if (ry == 0)
        ry = rx;
}
void Rect::setRy(ld ry)
{
    this->ry = ry;
    if (rx == 0)
        rx = ry;
}
ld Rect::getHeight() { return h; }
ld Rect::getWidth() { return w; }
