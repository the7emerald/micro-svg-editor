#ifndef BOUNDINGBOX_H
#define BOUNDINGBOX_H

#include <QWidget>
#include <QPainter>

typedef double ld;
class ShapeTransform;
struct AnchorPoint;

class BoundingBox : QWidget
{
private:
    ld cornerRadius = 5;
    ld strokeWidth = 1;
    std::string color = "black";
    ld x1, x2, y1, y2;
    QPen pen;
    bool checkCircle(int x, int y, int xm, int ym);

public:
    BoundingBox(std::pair<ld, ld> c1, std::pair<ld, ld> c2);
    void update(std::pair<ld, ld> c1, std::pair<ld, ld> c2);
    bool underMouse(int x, int y, AnchorPoint& anchorPoint);
    void draw(QPainter &painter, const ShapeTransform& transform);
    ld getX1() const;
    ld getY1() const;
    ld getX2() const;
    ld getY2() const;
};

#endif