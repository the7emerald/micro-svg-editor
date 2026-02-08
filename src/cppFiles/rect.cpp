#include "rect.h"
#include "parser.h"

#include <iostream>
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

void Rect::draw(QPainter &painter)
{
    GraphicsObject::draw(painter);
    qDebug() << "Drawing rect at (" << (double)x << ", " << (double)y << ") with width " << (double)w << ") with height " << (double)h;
    painter.drawRoundedRect(x, y, w, h, rx, ry);
}

void Rect::showBoundingBox(QPainter &painter)
{
    painter.setBrush(Qt::NoBrush);
    QPen pen;

    pen.setColor(toQColor("grey"));
    pen.setWidthF(1);
    painter.setPen(pen);

    painter.drawRect(x - strokeWidth * 0.5, y - strokeWidth * 0.5, w + strokeWidth, h + strokeWidth);
}

bool Rect::underMouse(int x, int y)
{
    // if (fill == "none")
    // {
    //     bool xDir = ((x <= this->x + w + strokeWidth + 10) && (x >= this->x + w - strokeWidth - 10)) || ((x >= this->x - strokeWidth - 10) && (x <= this->x + strokeWidth * 0.5 + 10));
    //     bool yDir = ((y <= this->y + h + strokeWidth + 10) && (y >= this->y + h - strokeWidth - 10)) || ((y >= this->y - strokeWidth - 10) && (y <= this->y + strokeWidth * 0.5 + 10));
    //     return xDir && yDir;
    // }
    bool xDir = (x <= this->x + w + strokeWidth) && (x >= this->x - strokeWidth);
    bool yDir = (y <= this->y + h + strokeWidth) && (y >= this->y - strokeWidth);
    return xDir && yDir;
}

void Rect::moveObject(int x, int y)
{
    setX(this->x + x);
    setY(this->y + y);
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
