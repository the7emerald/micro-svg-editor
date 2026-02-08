#ifndef BOUNDINGBOX_H
#define BOUNDINGBOX_H

#include <QWidget>
#include <QPainter>

typedef long double ld;

class BoundingBox : QWidget
{
private:
    ld cornerRadius = 5;
    ld strokeWidth = 1;
    std::string color = "black";
    ld x1, x2, y1, y2;
    bool checkCircle(int x, int y, int xm, int ym);

public:
    BoundingBox(std::pair<ld, ld> c1, std::pair<ld, ld> c2);
    bool underMouse(int x, int y, ld &anchorX, ld &anchorY, int &scaleAnchorX, int &scaleAnchorY);
    void draw(QPainter &painter, ld scaleX, ld scaleY, ld translateX, ld translateY);
    ld getX1();
    ld getY1();
    ld getX2();
    ld getY2();
};

#endif