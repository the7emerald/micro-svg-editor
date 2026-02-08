#ifndef LINE_H
#define LINE_H

#include "graphicsObject.h"

class Line : public GraphicsObject
{
private:
    ld x1, y1, x2, y2;

public:
    Line(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void drawShape(QPainter &painter) override;

    void drawBoundingBox(QPainter &painter) override;

    bool underMouse(int x, int y) override;
    void moveObject(int x, int y) override;

    void setX1(ld x1);
    void setY1(ld y1);
    void setX2(ld x2);
    void setY2(ld y2);
};

#endif