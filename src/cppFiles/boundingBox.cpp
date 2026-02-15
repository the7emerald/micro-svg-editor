#include "boundingBox.h"
#include "circle.h"
#include "rect.h"
#include "parser.h"
#include <iostream>
#include "shapeTransform.h"

ld getGlobalPntX(ld x, ld scaleX, ld translateX)
{
    return x * scaleX + translateX;
}

ld getGlobalPntY(ld y, ld scaleY, ld translateY)
{
    return y * scaleY + translateY;
}

BoundingBox::BoundingBox(std::pair<ld, ld> c1, std::pair<ld, ld> c2)
{
    x1 = c1.first;
    y1 = c1.second;
    x2 = c2.first;
    y2 = c2.second;
}

void BoundingBox::update(std::pair<ld, ld> c1, std::pair<ld, ld> c2)
{
    x1 = c1.first;
    y1 = c1.second;
    x2 = c2.first;
    y2 = c2.second;
}

bool BoundingBox::underMouse(int x, int y, AnchorPoint &anchorPoint)
{
    if (checkCircle(x, y, x1, y1))
    {
        anchorPoint.x = x2;
        anchorPoint.y = y2;
        anchorPoint.scaleX = -1;
        anchorPoint.scaleY = -1;
        return true;
    }
    if (checkCircle(x, y, x2, y1))
    {
        anchorPoint.x = x1;
        anchorPoint.y = y2;
        anchorPoint.scaleX = 1;
        anchorPoint.scaleY = -1;
        return true;
    }
    if (checkCircle(x, y, x1, y2))
    {
        anchorPoint.x = x2;
        anchorPoint.y = y1;
        anchorPoint.scaleX = -1;
        anchorPoint.scaleY = 1;
        return true;
    }
    if (checkCircle(x, y, x2, y2))
    {
        anchorPoint.x = x1;
        anchorPoint.y = y1;
        anchorPoint.scaleX = 1;
        anchorPoint.scaleY = 1;
        return true;
    }
    if (checkCircle(x, y, (x1 + x2) / 2, y2))
    {
        anchorPoint.x = (x1 + x2) / 2;
        anchorPoint.y = y1;
        anchorPoint.scaleX = 0;
        anchorPoint.scaleY = 1;
        return true;
    }
    if (checkCircle(x, y, (x1 + x2) / 2, y1))
    {
        anchorPoint.x = (x1 + x2) / 2;
        anchorPoint.y = y2;
        anchorPoint.scaleX = 0;
        anchorPoint.scaleY = -1;
        return true;
    }
    if (checkCircle(x, y, x1, (y1 + y2) / 2))
    {
        anchorPoint.x = x2;
        anchorPoint.y = (y1 + y2) / 2;
        anchorPoint.scaleX = -1;
        anchorPoint.scaleY = 0;
        return true;
    }
    if (checkCircle(x, y, x2, (y1 + y2) / 2))
    {
        anchorPoint.x = x1;
        anchorPoint.y = (y1 + y2) / 2;
        anchorPoint.scaleX = 1;
        anchorPoint.scaleY = 0;
        return true;
    }
    return false;
}

void BoundingBox::draw(QPainter &painter, const ShapeTransform &transform)
{
    std::cout << "Drawing bounding box with corners (" << (double)x1 << ", " << (double)y1 << ") and (" << (double)x2 << ", " << (double)y2 << ")" << std::endl;
    painter.setBrush(Qt::NoBrush);
    QPen pen;
    pen.setJoinStyle(Qt::MiterJoin);
    pen.setColor(toQColor(color));
    pen.setWidthF(strokeWidth);
    pen.setCosmetic(true);
    painter.setPen(pen);
    ld _x1 = getGlobalPntX(x1, transform.Scale.x, transform.Translate.x);
    ld _y1 = getGlobalPntY(y1, transform.Scale.y, transform.Translate.y);
    ld _x2 = getGlobalPntX(x2, transform.Scale.x, transform.Translate.x);
    ld _y2 = getGlobalPntY(y2, transform.Scale.y, transform.Translate.y);
    painter.drawRect(_x1, _y1, _x2 - _x1, _y2 - _y1);
    painter.setBrush(toQColor("#d8d8d8"));
    painter.drawEllipse(_x1 - cornerRadius, _y1 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(_x2 - cornerRadius, _y1 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(_x1 - cornerRadius, _y2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(_x2 - cornerRadius, _y2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);

    painter.drawEllipse((_x1 + _x2) / 2 - cornerRadius, _y1 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse((_x1 + _x2) / 2 - cornerRadius, _y2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(_x1 - cornerRadius, (_y1 + _y2) / 2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(_x2 - cornerRadius, (_y1 + _y2) / 2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
}

bool BoundingBox::checkCircle(int x, int y, int xm, int ym)
{
    ld dx = x - xm;
    ld dy = y - ym;
    ld distance = dx * dx + dy * dy;
    return distance <= cornerRadius * cornerRadius;
}

ld BoundingBox::getX1() { return x1; }
ld BoundingBox::getY1() { return y1; }
ld BoundingBox::getX2() { return x2; }
ld BoundingBox::getY2() { return y2; }