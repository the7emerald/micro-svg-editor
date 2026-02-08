#include "boundingBox.h"
#include "circle.h"
#include "rect.h"
#include "parser.h"
#include <iostream>

BoundingBox::BoundingBox(std::pair<ld, ld> c1, std::pair<ld, ld> c2)
{
    x1 = c1.first;
    y1 = c1.second;
    x2 = c2.first;
    y2 = c2.second;
}

bool BoundingBox::underMouse(int x, int y, ld &anchorX, ld &anchorY, int &scaleAnchorX, int &scaleAnchorY)
{
    if (checkCircle(x, y, x1, y1))
    {
        anchorX = x2;
        anchorY = y2;
        scaleAnchorX = -1;
        scaleAnchorY = -1;
        return true;
    }
    if (checkCircle(x, y, x2, y1))
    {
        anchorX = x1;
        anchorY = y2;
        scaleAnchorX = 1;
        scaleAnchorY = -1;
        return true;
    }
    if (checkCircle(x, y, x1, y2))
    {
        anchorX = x2;
        anchorY = y1;
        scaleAnchorX = -1;
        scaleAnchorY = 1;
        return true;
    }
    if (checkCircle(x, y, x2, y2))
    {
        anchorX = x1;
        anchorY = y1;
        scaleAnchorX = 1;
        scaleAnchorY = 1;
        return true;
    }
    return false;
}

void BoundingBox::draw(QPainter &painter)
{
    painter.setBrush(Qt::NoBrush);
    QPen pen;
    pen.setJoinStyle(Qt::MiterJoin);
    pen.setColor(toQColor(color));
    pen.setWidthF(strokeWidth);
    painter.setPen(pen);
    std::cout << "Drawing bounding box with corners (" << (double)x1 << ", " << (double)y1 << ") and (" << (double)x2 << ", " << (double)y2 << ")" << std::endl;
    painter.drawRect(x1, y1, x2 - x1, y2 - y1);
    painter.drawEllipse(x1 - cornerRadius, y1 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(x2 - cornerRadius, y1 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(x1 - cornerRadius, y2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
    painter.drawEllipse(x2 - cornerRadius, y2 - cornerRadius, 2 * cornerRadius, 2 * cornerRadius);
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