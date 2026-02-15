#include "boundingBox.h"

#include "helperFunctions.h"
#include "shapeTransform.h"
#include "anchorPoint.h"

double getGlobalPntX(double x, const ShapeTransform &transform) { return x * transform.Scale.x + transform.Translate.x; }
double getGlobalPntY(double y, const ShapeTransform &transform) { return y * transform.Scale.y + transform.Translate.y; }

BoundingBox::BoundingBox(std::pair<double, double> c1, std::pair<double, double> c2)
{
    update(c1, c2);
    pen.setJoinStyle(Qt::MiterJoin);
    pen.setColor(toQColor(color));
    pen.setWidthF(strokeWidth);
    pen.setCosmetic(true);
}

void BoundingBox::update(std::pair<double, double> c1, std::pair<double, double> c2)
{
    x1 = c1.first;
    y1 = c1.second;
    x2 = c2.first;
    y2 = c2.second;
}

bool BoundingBox::underMouse(int x, int y, AnchorPoint &anchorPoint)
{
    //vector of all handles
    std::vector<AnchorHandle> anchors = {
        {x1, y1, x2, y2, AnchorType::TopLeft},
        {(x1 + x2) / 2, y1, x2, y2, AnchorType::Top},
        {x2, y1, x1, y2, AnchorType::TopRight},
        {x2, (y1 + y2) / 2, x1, y1, AnchorType::Right},
        {x2, y2, x1, y1, AnchorType::BottomRight},
        {(x1 + x2) / 2, y2, x1, y1, AnchorType::Bottom},
        {x1, y2, x2, y1, AnchorType::BottomLeft},
        {x1, (y1 + y2) / 2, x2, y2, AnchorType::Left}};

    for (auto &anchor : anchors)
    {
        if (checkCircle(x, y, anchor.x, anchor.y)) //check which handle clicked
        {
            anchorPoint.x = anchor.point.x;
            anchorPoint.y = anchor.point.y;
            anchorPoint.type = anchor.point.type;
            return true;
        }
    }
    return false;
}

void BoundingBox::draw(QPainter &painter, const ShapeTransform &transform)
{
    //draw the bbox
    painter.setBrush(Qt::NoBrush);
    painter.setPen(pen);
    double _x1 = getGlobalPntX(x1, transform);
    double _y1 = getGlobalPntY(y1, transform);
    double _x2 = getGlobalPntX(x2, transform);
    double _y2 = getGlobalPntY(y2, transform);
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
    //cehck if mouse clicking the anchor circle
    double dx = x - xm;
    double dy = y - ym;
    double distance = dx * dx + dy * dy;
    return distance <= cornerRadius * cornerRadius;
}

double BoundingBox::getX1() const { return x1; }
double BoundingBox::getY1() const { return y1; }
double BoundingBox::getX2() const { return x2; }
double BoundingBox::getY2() const { return y2; }