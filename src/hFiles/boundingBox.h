#ifndef BOUNDINGBOX_H
#define BOUNDINGBOX_H

#include <QWidget>
#include <QPainter>

class ShapeTransform;
struct AnchorPoint;

class BoundingBox : QWidget
{
private:
    double cornerRadius = 5;
    double strokeWidth = 1;
    std::string color = "black";
    double x1, x2, y1, y2;
    QPen pen;
    bool checkCircle(int x, int y, int xm, int ym);

public:
    BoundingBox(std::pair<double, double> c1, std::pair<double, double> c2);
    void update(std::pair<double, double> c1, std::pair<double, double> c2);
    bool underMouse(int x, int y, AnchorPoint& anchorPoint);
    void draw(QPainter &painter, const ShapeTransform& transform);
    double getX1() const;
    double getY1() const;
    double getX2() const;
    double getY2() const;
};

#endif